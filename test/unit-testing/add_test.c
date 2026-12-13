/* ex: ft=c: -*- mode: c; -*- */
/*****************************************************************************/
/*  LibreDWG - free implementation of the DWG file format                    */
/*                                                                           */
/*  Copyright (C) 2020-2026 Free Software Foundation, Inc.                   */
/*                                                                           */
/*  This library is free software, licensed under the terms of the GNU       */
/*  General Public License as published by the Free Software Foundation,     */
/*  either version 3 of the License, or (at your option) any later version.  */
/*  You should have received a copy of the GNU General Public License        */
/*  along with this program.  If not, see <http://www.gnu.org/licenses/>.    */
/*****************************************************************************/

/* Test the dwg_add API for properly written DWG and DXF files */
/* written by: Reini Urban */

#define ADD_TEST_C
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <assert.h>
#ifndef _WIN32
#  include <setjmp.h>
#  include <signal.h>
#endif

// extern unsigned int loglevel;
static int tracelevel;
static int debug;
static int cnt = 0;

#include "config.h"
#ifdef HAVE_UNISTD_H
#  include <unistd.h>
#endif
#include "../../programs/my_stat.h"
#include "dwg.h"
#include "tests_common.h"
#include "dwg_api.h"
#include "classes.h"
#include "bits.h"
#include "out_dxf.h"
#ifndef DISABLE_JSON
#  include "in_json.h"
#  include "out_json.h"
#endif
#ifndef DISABLE_DXF
#  include "decode.h"
#  include "in_dxf.h"
#endif

enum _temp_complex_types
{ // and test-cases
  TEMP_ELLIPTICAL_CONE = 4000,
  TEMP_ELLIPTICAL_CYLINDER,
  TEMP_EXTRUDED_SOLID,
  TEMP_EXTRUDED_PATH,
  TEMP_REVOLVED_SOLID,
  TEMP_PDFDEFINITION1,
  TEMP_PDFDEFINITION2,
  TEMP_PDFDEFINITION3,
  TEMP_XREF,
};

static unsigned
num_objects (void *vents)
{
  unsigned i = 0;
  Dwg_Object_DICTIONARY **ents = (Dwg_Object_DICTIONARY **)vents;
  if (!ents)
    return 0;
  while (*ents)
    {
      i++;
      ents++;
    };
  return i;
}

/* DXF has no REPEAT/ENDREP. They are written as one arrayed INSERT, which
   is imported as MINSERT. */
static void
test_repeat_array (Dwg_Object_Ref *restrict mspace_ref)
{
  Dwg_Entity_MINSERT **ins = dwg_getall_MINSERT (mspace_ref);
  if (!ins || !ins[0] || ins[1])
    fail ("found no single arrayed INSERT for REPEAT");
  else if (ins[0]->num_cols == 2 && ins[0]->num_rows == 3
           && ins[0]->col_spacing == 1.25 && ins[0]->row_spacing == 2.5)
    ok ("REPEAT written as arrayed INSERT");
  else
    fail ("REPEAT array changed to %d,%d %.9g,%.9g", ins[0]->num_cols,
          ins[0]->num_rows, ins[0]->col_spacing, ins[0]->row_spacing);
  free (ins);
}

/* The profile REGION of the extruded and revolved solids: a rectangle 1-4 x
   0-2 with a circular hole */
static const char add_profile_sat[]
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

/* The LINEs and MTEXTs of the TABLE block. Returns 1 if an MTEXT has the
   text. */
static int
table_block_entities (Dwg_Data *restrict dwg,
                      const Dwg_Entity_TABLE *restrict table,
                      int *restrict lines, int *restrict mtexts,
                      const char *restrict text)
{
  Dwg_Object *blk
      = table->block_header ? dwg_ref_object (dwg, table->block_header) : NULL;
  Dwg_Object *o;
  int found = 0;
  *lines = *mtexts = -1;
  if (!blk || blk->fixedtype != DWG_TYPE_BLOCK_HEADER)
    return 0;
  *lines = *mtexts = 0;
  for (o = get_first_owned_entity (blk); o; o = get_next_owned_entity (blk, o))
    if (o->fixedtype == DWG_TYPE_LINE)
      (*lines)++;
    else if (o->fixedtype == DWG_TYPE_MTEXT)
      {
        Dwg_Entity_MTEXT *mtext = o->tio.entity->tio.MTEXT;
        (*mtexts)++;
        if (mtext->text && bit_eq_T (mtext->text, text))
          found = 1;
      }
  return found;
}

/* Add a LIGHT, SUN, CAMERA or GEODATA as in test_add. */
static void
add_render_obj (Dwg_Data *dwg, Dwg_Object_BLOCK_HEADER *hdr,
                const Dwg_Object_Type type)
{
  const dwg_point_3d pos = { 1.5, 2.5, 10.0 };
  const dwg_point_3d target = { 1.5, 2.5, 0.0 };
  const dwg_point_3d design = { 10.0, 20.0, 0.0 };
  const dwg_point_3d ref = { -122.394, 37.795, 0.0 };
  switch ((int)type)
    {
    case DWG_TYPE_LIGHT:
      if (!dwg_add_LIGHT (hdr, "Spotlight1", LIGHT_TYPE_SPOT, &pos, &target,
                          0.8, M_PI_2 / 2.0, 0.87266462599716477))
        fail ("dwg_add_LIGHT");
      break;
    case DWG_TYPE_SUN:
      if (!dwg_add_SUN (dwg, NULL, 1, 2456039, 36000000, 1.0))
        fail ("dwg_add_SUN");
      // update, not add
      else if (!dwg_add_SUN (dwg, NULL, 1, 2456040, 36000000, 1.0))
        fail ("dwg_add_SUN again");
      break;
    case DWG_TYPE_CAMERA:
      {
        Dwg_Object_VIEW *view = dwg_add_VIEW (dwg, "Camera1");
        if (!view || !dwg_add_CAMERA (hdr, view))
          fail ("dwg_add_CAMERA");
      }
      break;
    case DWG_TYPE_GEODATA:
      if (!dwg_add_GEODATA (hdr, 1, NULL, &design, &ref, 1.0, 6))
        fail ("dwg_add_GEODATA");
      else if (dwg_add_GEODATA (hdr, 1, NULL, &design, &ref, 1.0, 6))
        fail ("dwg_add_GEODATA twice");
      break;
    default:
      break;
    }
}

/* Check the LIGHT, SUN, CAMERA or GEODATA of add_render_obj after a
   re-read. links: the r2007+ VPORT.sun and the CAMERA.view, not in r2000
   or the DXF. */
static void
check_render_obj (Dwg_Data *dwg, const Dwg_Object_Type type, const int links)
{
  Dwg_Object_Ref *mspace_ref = dwg_model_space_ref (dwg);
  switch ((int)type)
    {
    case DWG_TYPE_LIGHT:
      {
        Dwg_Entity_LIGHT **ents = dwg_getall_LIGHT (mspace_ref);
        Dwg_Entity_LIGHT *l = ents && ents[0] && !ents[1] ? ents[0] : NULL;
        if (l && l->type == LIGHT_TYPE_SPOT && l->status
            && bit_eq_T (l->name, "Spotlight1") && l->intensity == 0.8
            && l->position.z == 10.0 && l->target.y == 2.5
            && fabs (l->hotspot_angle - M_PI_2 / 2.0) < 1e-9
            && fabs (l->falloff_angle - 0.87266462599716477) < 1e-9
            && l->light_color.index == 7)
          ok ("found 1 LIGHT");
        else
          fail ("LIGHT %p", (void *)l);
        free (ents);
      }
      break;
    case DWG_TYPE_SUN:
      {
        Dwg_Object_SUN **objs = dwg_getall_SUN (dwg);
        Dwg_Object_SUN *sun = objs && objs[0] && !objs[1] ? objs[0] : NULL;
        if (sun && sun->is_on && sun->julian_day == 2456040
            && sun->msecs == 36000000 && sun->intensity == 1.0)
          ok ("found 1 SUN");
        else
          fail ("SUN %p", (void *)sun);
        if (sun && links)
          {
            BITCODE_H ref = dwg_find_tablehandle (dwg, "*Active", "VPORT");
            Dwg_Object *vp = ref ? dwg_ref_object (dwg, ref) : NULL;
            Dwg_Object *o
                = vp && vp->fixedtype == DWG_TYPE_VPORT
                          && vp->tio.object->tio.VPORT->sun
                      ? dwg_ref_object (dwg, vp->tio.object->tio.VPORT->sun)
                      : NULL;
            if (o && o->tio.object->tio.SUN == sun)
              ok ("*Active VPORT.sun");
            else
              fail ("*Active VPORT.sun");
          }
        free (objs);
      }
      break;
    case DWG_TYPE_CAMERA:
      {
        Dwg_Entity_CAMERA **ents = dwg_getall_CAMERA (mspace_ref);
        Dwg_Entity_CAMERA *cam = ents && ents[0] && !ents[1] ? ents[0] : NULL;
        if (cam)
          ok ("found 1 CAMERA");
        else
          fail ("found no single CAMERA");
        if (cam && links)
          {
            Dwg_Object *o = cam->view ? dwg_ref_object (dwg, cam->view) : NULL;
            if (o && o->fixedtype == DWG_TYPE_VIEW)
              ok ("CAMERA.view");
            else
              fail ("CAMERA.view");
          }
        free (ents);
      }
      break;
    case DWG_TYPE_GEODATA:
      {
        Dwg_Object_GEODATA **objs = dwg_getall_GEODATA (dwg);
        Dwg_Object_GEODATA *geo = objs && objs[0] && !objs[1] ? objs[0] : NULL;
        Dwg_Object *mspace = dwg_model_space_object (dwg);
        BITCODE_H xdic = mspace ? mspace->tio.object->xdicobjhandle : NULL;
        if (geo && geo->coord_type == 1 && geo->ref_pt.y == 37.795
            && geo->design_pt.x == 10.0 && geo->units_value_horiz == 6
            && geo->unit_scale_horiz == 1.0 && geo->host_block && mspace
            && geo->host_block->absolute_ref == mspace->handle.value)
          ok ("found 1 GEODATA");
        else
          fail ("GEODATA %u %f %f %u %f " FORMAT_RLLx,
                geo ? geo->coord_type : 0, geo ? geo->ref_pt.y : 0.0,
                geo ? geo->design_pt.x : 0.0, geo ? geo->units_value_horiz : 0,
                geo ? geo->unit_scale_horiz : 0.0,
                geo && geo->host_block ? geo->host_block->absolute_ref : 0);
        if (xdic && dwg_find_dicthandle (dwg, xdic, "ACAD_GEOGRAPHICDATA"))
          ok ("*Model_Space xdict ACAD_GEOGRAPHICDATA");
        else
          fail ("*Model_Space xdict ACAD_GEOGRAPHICDATA");
        free (objs);
      }
      break;
    default:
      break;
    }
}

/* The LIGHT, SUN, CAMERA and GEODATA together in an r2007+ DWG */
static int
test_add_render (const Dwg_Version_Type version, const char *restrict dwgfile)
{
  const Dwg_Object_Type types[]
      = { DWG_TYPE_LIGHT, DWG_TYPE_SUN, DWG_TYPE_CAMERA, DWG_TYPE_GEODATA };
  Dwg_Data *dwg = dwg_new_Document (version, 0, tracelevel);
  Dwg_Object *mspace = dwg ? dwg_model_space_object (dwg) : NULL;
  unsigned i;
  int error;

  failed = 0;
  if (!mspace)
    {
      fail ("%s mspace", dwgfile);
      return 1;
    }
  for (i = 0; i < sizeof (types) / sizeof (types[0]); i++)
    add_render_obj (dwg, mspace->tio.object->tio.BLOCK_HEADER, types[i]);
  unlink (dwgfile);
  error = dwg_write_file (dwgfile, dwg);
  dwg_free (dwg);
  if (error >= DWG_ERR_CRITICAL)
    fail ("write %s: %x", dwgfile, error);
  else if (dwg_read_file (dwgfile, dwg) >= DWG_ERR_CRITICAL)
    fail ("read %s", dwgfile);
  else
    {
      for (i = 0; i < sizeof (types) / sizeof (types[0]); i++)
        check_render_obj (dwg, types[i], 1);
      dwg_free (dwg);
    }
  free (dwg);
  if (!failed && (!debug || debug != -1))
    unlink (dwgfile);
  return failed;
}

static int
test_add (const Dwg_Object_Type type, const char *restrict file,
          const int as_dxf)
{
  int error;
  struct stat attrib;
  const char *name = dwg_type_name (type);
  Dwg_Data *dwg;
  Dwg_Object *mspace;
  Dwg_Object_Ref *mspace_ref;
  dwg_point_3d pt1 = { 1.5, 2.5, 0.2 };
  dwg_point_3d pt2 = { 2.5, 1.5, 0.0 };
  Dwg_Object_BLOCK_HEADER *hdr;
  int n_failed;
  char dwgfile[256];
  int todo = 0;

  strcpy (dwgfile, file);
  // dwg_type_name has "INVALID" for the temp. types
  if (!name || (int)type >= (int)TEMP_ELLIPTICAL_CONE)
    {
      switch ((enum _temp_complex_types)type)
        {
        case TEMP_ELLIPTICAL_CONE:
          name = "ELLIPTICAL_CONE";
          break;
        case TEMP_ELLIPTICAL_CYLINDER:
          name = "ELLIPTICAL_CYLINDER";
          break;
        case TEMP_EXTRUDED_SOLID:
          name = "EXTRUDED_SOLID";
          break;
        case TEMP_EXTRUDED_PATH:
          name = "EXTRUDED_PATH";
          break;
        case TEMP_REVOLVED_SOLID:
          name = "REVOLVED_SOLID";
          break;
        case TEMP_PDFDEFINITION1:
        case TEMP_PDFDEFINITION2:
        case TEMP_PDFDEFINITION3:
          name = "PDFDEFINITION";
          break;
        case TEMP_XREF:
          name = "XREF";
          break;
        default:
          assert (name);
        }
    }
  assert (name);
  failed = 0;
  cnt++;
  if (debug)
    {
      if (debug && debug != cnt && debug != -1)
        {
          ok ("cnt %d %s skipped", cnt, name);
          return 0;
        }
      ok ("LIBREDWG_DEBUG cnt %d %s", cnt, name);
    }

  dwg = dwg_new_Document (type == DWG_TYPE__3DLINE ? R_9
                          : type == DWG_TYPE_REPEAT || type == DWG_TYPE_ENDREP
                              ? R_2_10
                          : as_dxf ? R_2018
                                   : R_2000,
                          0 /*metric/iso */, tracelevel);
  mspace = dwg_model_space_object (dwg);
  mspace_ref = dwg_model_space_ref (dwg);
  if (!mspace)
    {
      fail ("empty mspace");
      return 1;
    }
  hdr = mspace->tio.object->tio.BLOCK_HEADER;
  switch ((int)type)
    {
    case DWG_TYPE_LINE:
      dwg_add_LINE (hdr, &pt1, &pt2);
      break;
    case DWG_TYPE_TEXT:
      dwg_add_TEXT (hdr, "testtekst", &pt1, 0.5);
      break;
    case DWG_TYPE_CIRCLE:
      dwg_add_CIRCLE (hdr, &pt1, 0.5);
      break;
    case DWG_TYPE_ARC:
      dwg_add_ARC (hdr, &pt1, 0.5, 0.0, M_PI_2);
      break;
    case DWG_TYPE_LWPOLYLINE:
      {
        const dwg_point_2d pts[] = {
          { 0.0, 0.0 }, { 2.5, 0.0 }, { 2.5, 2.0 }, { 0.0, 2.0 }, { 1.5, 1.0 }
        };
        dwg_add_LWPOLYLINE (hdr, 5, pts);
      }
      break;
    case DWG_TYPE_POLYLINE_2D:
      {
        const dwg_point_2d pts[] = {
          { 0.0, 0.0 }, { 2.5, 0.0 }, { 2.5, 2.0 }, { 0.0, 2.0 }, { 1.5, 1.0 }
        };
        dwg_add_POLYLINE_2D (hdr, 5, pts);
      }
      break;
    case DWG_TYPE_POLYLINE_3D:
      {
        const dwg_point_3d pts[] = { { 0.0, 0.0, 0.0 },
                                     { 2.5, 0.0, 0.0 },
                                     { 2.5, 2.0, 1.0 },
                                     { 0.5, 2.0, 1.0 },
                                     { 1.5, 1.0, 0.0 } };
        dwg_add_POLYLINE_3D (hdr, 5, pts);
      }
      break;
    case DWG_TYPE_POLYLINE_PFACE:
      {
        const dwg_point_3d verts[] = { { 0.0, 0.0, 0.0 },
                                       { 2.5, 0.0, 0.0 },
                                       { 2.5, 2.0, 1.0 },
                                       { 0.5, 2.0, 1.0 },
                                       { 1.5, 1.0, 0.0 } };
        const dwg_face faces[]
            = { { 0, 1, 2, 3 }, { 1, 2, 3, 4 }, { 2, 3, 4, 5 } };
        dwg_add_POLYLINE_PFACE (hdr, 5, 3, verts, faces);
      }
      break;
    case DWG_TYPE_POLYLINE_MESH:
      {
        const dwg_point_3d verts[]
            = { { 0.0, 0.0, 0.0 }, { 2.5, 0.0, 0.0 }, { 2.5, 2.0, 0.0 },
                { 0.5, 2.0, 0.0 }, { 1.5, 1.0, 0.0 }, { 0.0, 1.0, 0.0 } };
        dwg_add_POLYLINE_MESH (hdr, 3, 2, verts);
      }
      break;
    case DWG_TYPE_SPLINE:
      {
        const dwg_point_3d fit_pts[]
            = { { 0.0, 0.0, 0.0 }, { 2.5, 0.0, 0.0 }, { 2.5, 2.0, 0.0 },
                { 0.5, 2.0, 0.0 }, { 1.5, 1.0, 0.0 }, { 0.0, 1.0, 0.0 } };
        dwg_add_SPLINE (hdr, 6, fit_pts, &pt1, &pt2);
      }
      break;
    case DWG_TYPE_INSERT:
      {
        Dwg_Object_BLOCK_HEADER *blk;
        blk = dwg_add_BLOCK_HEADER (dwg, "bloko");
        dwg_add_BLOCK (blk, "bloko");
        dwg_add_LINE (blk, &pt1, &pt2);
        dwg_add_ENDBLK (blk);
        dwg_add_INSERT (hdr, &pt1, "bloko", 1.0, 1.0, 1.0, 0.0);
      }
      break;
    case DWG_TYPE_REPEAT:
      {
        dwg_add_REPEAT (hdr);
        dwg_add_LINE (hdr, &pt1, &pt2);
        dwg_add_ENDREP (hdr, 2, 3, 1.25, 2.5);
      }
      break;
    case DWG_TYPE_ENDREP:
      {
        dwg_add_REPEAT (hdr);
        dwg_add_LINE (hdr, &pt1, &pt2);
        dwg_add_ENDREP (hdr, 2, 3, 1.25, 2.5);
      }
      break;
    case DWG_TYPE_MINSERT:
      {
        Dwg_Object_BLOCK_HEADER *blk;
        blk = dwg_add_BLOCK_HEADER (dwg, "bloko");
        dwg_add_BLOCK (blk, "bloko");
        dwg_add_LINE (blk, &pt1, &pt2);
        dwg_add_ENDBLK (blk);
        dwg_add_MINSERT (hdr, &pt1, "bloko", 1.0, 1.0, 1.0, 0.0, 2, 1, 1.0,
                         0.0);
      }
      break;
    case DWG_TYPE_ATTRIB:
      {
        Dwg_Entity_INSERT *insert;
        Dwg_Object_BLOCK_HEADER *newhdr;
        newhdr = dwg_add_BLOCK_HEADER (dwg, "bloko");
        dwg_add_BLOCK (newhdr, "bloko");
        dwg_add_LINE (newhdr, &pt1, &pt2);
        dwg_add_ENDBLK (newhdr);
        insert = dwg_add_INSERT (hdr, &pt1, "bloko", 1.0, 1.0, 1.0, 0.0);
        // adds ATTDEF to BLOCK, redefines it (??)
        dwg_add_Attribute (insert, 1.0, 0, "blokoprompt", &pt1, "blokotag",
                           "blokotekst");
      }
      break;
    case DWG_TYPE_DIMENSION_ALIGNED:
      {
        const dwg_point_3d text_midpt = { 2.5, 0.0, 0.0 };
        dwg_add_DIMENSION_ALIGNED (hdr, &pt1, &pt2, &text_midpt);
      }
      break;
    case DWG_TYPE_DIMENSION_ANG2LN:
      {
        const dwg_point_3d center_pt = { 2.5, 0.0, 0.0 };
        const dwg_point_3d text_midpt = { 2.5, 0.0, 0.0 };
        dwg_add_DIMENSION_ANG2LN (hdr, &center_pt, &pt1, &pt2, &text_midpt);
      }
      break;
    case DWG_TYPE_DIMENSION_ANG3PT:
      {
        const dwg_point_3d center_pt = { 2.5, 0.0, 0.0 };
        const dwg_point_3d text_midpt = { 2.5, 0.0, 0.0 };
        dwg_add_DIMENSION_ANG3PT (hdr, &center_pt, &pt1, &pt2, &text_midpt);
      }
      break;
    case DWG_TYPE_DIMENSION_DIAMETER:
      dwg_add_DIMENSION_DIAMETER (hdr, &pt1, &pt2, 2.0);
      break;
    case DWG_TYPE_DIMENSION_ORDINATE:
      dwg_add_DIMENSION_ORDINATE (hdr, &pt1, &pt2, true);
      break;
    case DWG_TYPE_DIMENSION_RADIUS:
      dwg_add_DIMENSION_RADIUS (hdr, &pt1, &pt2, 2.0);
      break;
    case DWG_TYPE_ARC_DIMENSION:
      {
        const dwg_point_3d center = { 0.0, 0.0, 0.0 };
        const dwg_point_3d first = { 2.0, 0.0, 0.0 };
        const dwg_point_3d second = { 0.0, 2.0, 0.0 };
        const dwg_point_3d arcpt = { 2.0, 2.0, 0.0 };
        dwg_add_ARC_DIMENSION (hdr, &center, &first, &second, &arcpt);
      }
      break;
    case TEMP_XREF:
      if (!dwg_add_XREF (hdr, "xref/xref_target.dwg", "xref_target", &pt1, 1.0,
                         1.0, 1.0, 0.0, 1, NULL))
        fail ("dwg_add_XREF");
      break;
    case DWG_TYPE_DIMENSION_LINEAR:
      {
        const dwg_point_3d def_pt = { 2.5, 0.0, 0.0 };
        dwg_add_DIMENSION_LINEAR (hdr, &pt1, &pt2, &def_pt, deg2rad (90.0));
      }
      break;
    case DWG_TYPE_POINT:
      dwg_add_POINT (hdr, &pt1);
      break;
    case DWG_TYPE__3DFACE:
      {
        const dwg_point_3d pt3 = { 2.5, 0.0, 0.0 };
        dwg_add_3DFACE (hdr, &pt1, &pt2, &pt3, NULL);
      }
      break;
    case DWG_TYPE__3DLINE:
      {
        const dwg_point_3d pt3d_1 = { 1.0, 2.0, 3.0 };
        const dwg_point_3d pt3d_2 = { 4.0, 5.0, 6.0 };
        dwg_add_3DLINE (hdr, &pt3d_1, &pt3d_2);
      }
      break;
    case DWG_TYPE_SOLID:
      {
        const dwg_point_2d pt2_2d = { 1.5, 0.0 };
        const dwg_point_2d pt3 = { 2.5, 0.0 };
        const dwg_point_2d pt4 = { 3.5, 2.0 };
        dwg_add_SOLID (hdr, &pt1, &pt2_2d, &pt3, &pt4);
      }
      break;
    case DWG_TYPE_TRACE:
      {
        const dwg_point_2d pt2_2d = { 1.5, 0.0 };
        const dwg_point_2d pt3 = { 2.5, 0.0 };
        const dwg_point_2d pt4 = { 3.5, 2.0 };
        dwg_add_TRACE (hdr, &pt1, &pt2_2d, &pt3, &pt4);
      }
      break;
    case DWG_TYPE_SHAPE:
      dwg_add_SHAPE (hdr, "romand.shx", &pt1, 1.0, 0.0); //??
      break;
    case DWG_TYPE_VIEWPORT:
      dwg_add_VIEWPORT (hdr, "viewport1"); // FIXME
      break;
    case DWG_TYPE_ELLIPSE:
      {
        const dwg_point_3d ctr = { 11.143259, 9.537395, 0.0 };
        dwg_add_ELLIPSE (hdr, &ctr, -8.750802, 0.336109);
      }
      break;
    case DWG_TYPE_REGION:
      dwg_add_REGION (
          hdr,
          "400 26 1 0\n"
          "8 LibreDWG 20 ASM 223.0.1.1930 OSX 24 Wed Mar 18 07:23:29 2020 \n"
          "1 9.999999999999999547e-07 1.000000000000000036e-10 \n"
          "body $-1 $1 $-1 $-1 #\n"
          "lump $-1 $-1 $2 $0 #\n"
          "shell $-1 $-1 $-1 $3 $-1 $1 #\n"
          "face $-1 $-1 $4 $2 $-1 $5 forward double out #\n"
          "loop $-1 $-1 $6 $3 #\n"
          "plane-surface $-1 -5234.186669031270867 1968.766094356862595 0 0 0 "
          "1 1 0 0 forward_v I I I I #\n"
          "coedge $-1 $7 $8 $-1 $9 reversed $4 $-1 #\n"
          "coedge $-1 $10 $6 $-1 $11 reversed $4 $-1 #\n"
          "coedge $-1 $6 $10 $-1 $12 reversed $4 $-1 #\n"
          "edge $-1 $13 $14 $6 $15 forward #\n"
          "coedge $-1 $8 $7 $-1 $16 reversed $4 $-1 #\n"
          "edge $-1 $17 $13 $7 $18 forward #\n"
          "edge $-1 $14 $19 $8 $20 forward #\n"
          "vertex $-1 $9 $21 #\n"
          "vertex $-1 $9 $22 #\n"
          "straight-curve $-1 -6836.331483613786986 3983.339979056661832 0 1 "
          "0 0 I I #\n"
          "edge $-1 $19 $17 $10 $23 forward #\n"
          "vertex $-1 $16 $24 #\n"
          "straight-curve $-1 -6836.331483613786986 -45.80779034293664154 0 0 "
          "1 0 I I #\n"
          "vertex $-1 $12 $25 #\n"
          "straight-curve $-1 -3632.041854448754748 3983.339979056661832 0 0 "
          "-1 0 I I #\n"
          "point $-1 -6836.331483613786986 3983.339979056661832 0 #\n"
          "point $-1 -3632.041854448754748 3983.339979056661832 0 #\n"
          "straight-curve $-1 -3632.041854448754748 -45.80779034293664154 0 "
          "-1 0 0 I I #\n"
          "point $-1 -6836.331483613786986 -45.80779034293664154 0 #\n"
          "point $-1 -3632.041854448754748 -45.80779034293664154 0 #\n");
      break;
    case DWG_TYPE_RAY:
      dwg_add_RAY (hdr, &pt1, &pt2);
      break;
    case DWG_TYPE_XLINE:
      dwg_add_XLINE (hdr, &pt1, &pt2);
      break;
    case DWG_TYPE_DICTIONARY:
      dwg_add_DICTIONARY (dwg, "TEST_DICT", "testkey", 0);
      break;
    case DWG_TYPE_DICTIONARYWDFLT:
      dwg_add_DICTIONARYWDFLT (dwg, "TEST_DICT", "testkey", 0);
      break;
    // case DWG_TYPE_DICTIONARYVAR:
    //  {
    //    dwg_add_DICTIONARYVAR (dict, "teststring");
    //  }
    //  break;
    case DWG_TYPE_XRECORD:
      {
        // but you can also add a DICT to any object/entity to its
        // xdicobjhandle
        Dwg_Object_DICTIONARY *dict
            = dwg_add_DICTIONARY (dwg, "ACAD_MATERIAL", "Global", 0);
        Dwg_Object_XRECORD *xrecord = dwg_add_XRECORD (dict, "REFRACTIONTILE");
        dwg_add_XRECORD_int16 (xrecord, 270, 1);
        dwg_add_XRECORD_int32 (xrecord, 90, 1);
      }
      break;
    case DWG_TYPE_OLE2FRAME:
      dwg_add_OLE2FRAME (hdr, &pt1, &pt2);
      break;
    case DWG_TYPE_MTEXT:
      dwg_add_MTEXT (hdr, &pt1, 10.0, "test\ntext");
      break;
    case DWG_TYPE_LEADER:
      {
        const dwg_point_3d pts[] = { { 2.5, 0.0, 0.0 }, { 0.5, 0.0, 0.0 } };
        Dwg_Entity_MTEXT *annot
            = dwg_add_MTEXT (hdr, &pt1, 10.0, "test\ntext");
        dwg_add_LEADER (hdr, 2, pts, annot, 15);
      }
      break;
    case DWG_TYPE_TOLERANCE:
      dwg_add_TOLERANCE (hdr, "testtekst", &pt1, NULL);
      break;
    case DWG_TYPE_MLINESTYLE:
      {
        Dwg_Object_MLINESTYLE *mlsty = dwg_add_MLINESTYLE (dwg, "Double");
        mlsty->start_angle = deg2rad (15.0);
      }
      break;
    case DWG_TYPE_MLINE:
      {
        const dwg_point_3d pts[] = { { 3467.902646, 1494.544557, 0.0 },
                                     { 3975.226253, 1705.812678, 0.0 },
                                     { 4186.611142, 1579.051827, 0.0 },
                                     { 3763.841434, 1198.769165, 0.0 } };
        dwg_add_MLINE (hdr, 4, pts);
      }
      break;
    case DWG_TYPE_MLEADERSTYLE:
      {
        Dwg_Object_MLEADERSTYLE *mlsty
            = dwg_add_MLEADERSTYLE (dwg, "Standard");
        if (!mlsty)
          fail ("dwg_add_MLEADERSTYLE");
      }
      break;
    case DWG_TYPE_MULTILEADER:
      {
        const dwg_point_3d pts[] = { { 1.0, 1.0, 0.0 },
                                     { 1.0, 2.0, 0.0 },
                                     { 2.0, 2.0, 0.0 },
                                     { 3.0, 2.0, 0.0 },
                                     { 4.0, 4.0, 0.0 } };
        int line_index = -1;
        Dwg_Entity_MULTILEADER *ml
            = dwg_add_MULTILEADER (hdr, 5, pts, &line_index);
        if (!ml)
          fail ("dwg_add_MULTILEADER");
        else if (line_index != 0)
          fail ("dwg_add_MULTILEADER leader_line_index %d", line_index);
      }
      break;
    case DWG_TYPE_DIMSTYLE:
      {
        Dwg_Object_DIMSTYLE *dim = dwg_add_DIMSTYLE (dwg, "dim1");
        dim->DIMSCALE = 2.0;
        dim->DIMUPT = 1;
      }
      break;
    case DWG_TYPE_UCS:
      {
        const dwg_point_3d ydir = { 2.5, 0.0, 0.0 };
        Dwg_Object_UCS *ucs = dwg_add_UCS (dwg, &pt1, &pt2, &ydir, "ucs1");
        ucs->ucs_elevation = 1.0;
      }
      break;
      // VX_TABLE_RECORD
    case DWG_TYPE_HATCH:
      {
        const dwg_point_2d pts[] = {
          { 0.0, 0.0 }, { 2.5, 0.0 }, { 2.5, 2.0 }, { 0.0, 2.0 }, { 1.5, 1.0 }
        };
        BITCODE_2RD *seeds
            = malloc (sizeof (BITCODE_2RD)); // this cannot be constant
        Dwg_Entity_HATCH *hatch;
        Dwg_Entity_LWPOLYLINE *pline = dwg_add_LWPOLYLINE (hdr, 5, pts);
        Dwg_Object *obj;
        const Dwg_Object *objs[1];
        pline->flag |= 512; // closed
        obj = dwg_obj_generic_to_object ((const dwg_obj_generic *)pline,
                                         &error);
        objs[0] = obj;
        hatch = dwg_add_HATCH (hdr, 1, "SOLID", true, 1, objs);
        hatch->num_seeds = 1;
        seeds[0] = (BITCODE_2RD){ 1.5, 0.3 }; // a pick point
        hatch->seeds = seeds;
      }
      break;
    case DWG_TYPE_VBA_PROJECT:
      {
        // VBAProject Section from some example dwg (in MS-CFB format, as hex)
        // https://github.com/microsoft/compoundfilereader/blob/master/src/include/compoundfilereader.h
        // cfb signature at offset 0x10
        // Interesting are the VBA_Project/VBA/ThisDrawing and
        // VBA_Project/VBA/_VBA_PROJECT streams eg: pip install compoundfiles
        char hex[]
            = "0000000000000000001C000019000000D0CF11E0A1B11AE1000000000000000"
              "000000000000000003E000300FEFF0900060000000000000000000000010000"
              "000100000000000000001000000200000001000000FEFFFFFF0000000000000"
              "000FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF"
              "FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF"
              "FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF"
              "FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF"
              "FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF"
              "FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF"
              "FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF"
              "FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF"
              "FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF"
              "FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF"
              "FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF"
              "FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF"
              "FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF"
              "FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFDFFFFFF0400000"
              "0FEFFFFFF050000000C000000060000000700000008000000090000000A0000"
              "000B000000FEFFFFFFFEFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF"
              "FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF"
              "FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF"
              "FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF"
              "FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF"
              "FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF"
              "FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF"
              "FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF"
              "FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF"
              "FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF"
              "FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF"
              "FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF"
              "FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF"
              "FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF"
              "FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF"
              "F52006F006F007400200045006E007400720079000000000000000000000000"
              "000000000000000000000000000000000000000000000000000000000000000"
              "00016000500FFFFFFFFFFFFFFFF010000000000000000000000000000000000"
              "0000000000000000000000000000A03A4BF06E1CD50103000000800E0000000"
              "000005600420041005F00500072006F006A0065006300740000000000000000"
              "000000000000000000000000000000000000000000000000000000000000000"
              "000000018000101FFFFFFFF0200000007000000000000000000000000000000"
              "0000000000000000602D48F06E1CD501602D48F06E1CD501000000000000000"
              "0000000005600420041005F00500072006F006A006500630074005F00560065"
              "007200730069006F006E0000000000000000000000000000000000000000000"
              "0000000000028000200FFFFFFFFFFFFFFFFFFFFFFFF00000000000000000000"
              "0000000000000000000000000000000000000000000000000000000000000C0"
              "000000000000056004200410000000000000000000000000000000000000000"
              "000000000000000000000000000000000000000000000000000000000000000"
              "00000000000000008000100FFFFFFFFFFFFFFFF050000000000000000000000"
              "000000000000000000000000008369457AA6D301602D48F06E1CD5010000000"
              "00000000000000000FEFFFFFF02000000030000000400000005000000FEFFFF"
              "FF0700000008000000090000000A0000000B0000000C0000000D0000000E000"
              "0000F000000100000001100000012000000130000001400000015000000FEFF"
              "FFFF1700000018000000190000001A0000001B0000001C0000001D0000001E0"
              "000001F00000020000000210000002200000023000000240000002500000026"
              "0000002700000028000000290000002A0000002B0000002C0000002D0000002"
              "E0000002F000000300000003100000032000000FEFFFFFF3400000035000000"
              "360000003700000038000000FEFFFFFFFEFFFFFFFFFFFFFFFFFFFFFFFFFFFFF"
              "FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF"
              "FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF"
              "FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF"
              "FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF"
              "FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF"
              "FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF"
              "FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF"
              "FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF"
              "FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF110000000000000040000000000000"
              "000000000000000000000000000000000000000000000000000000000000000"
              "000000000000000000000000000000000000138B1800100040000000100302A"
              "020290090070140648030082020064E40404000B001C004143414450726F6A1"
              "0656374050038000040D5021406020A3D020A07027401140A080612090212C0"
              "E1F7502846000C024A3C020A16000101727374646F6C653E010219730074006"
              "4006F00006C0065000D00680500255E00032A5C477B3000303032303433302D"
              "3B0008040443000A020E011230300034367D23322E3023003023433A5C57696"
              "E00646F77735C7379734074656D33325C036532002E746C62234F4C45002041"
              "75746F6D617458696F6E003000010F027401440013820381781902785400686"
              "9734472617769A06E67470016001354004A0069007300440072000061007700"
              "69006E00A867001A0D163218161C002328000048820231828C25035800001E8"
              "204010A2C82407F549A2282102B8202108202000000000116010000F0000000"
              "C4020000D400000000020000FFFFFFFFCB0200001F030000000000000100000"
              "081787F9A0000FFFF2300000088000000B600FFFF010100000000FFFFFFFF00"
              "000000FFFFFFFFFFFF000000000000000000000000000000000000000000000"
              "000000000000000000000000000000000000000000000000064006900720000"
              "000000000000000000000000000000000000000000000000000000000000000"
              "00000000000000000000000000000000000000000000000000008000200FFFF"
              "FFFFFFFFFFFFFFFFFFFF0000000000000000000000000000000000000000000"
              "00000000000000000000000000000010000003C010000000000005400680069"
              "007300440072006100770069006E00670000000000000000000000000000000"
              "000000000000000000000000000000000000000000000000000000018000201"
              "0400000006000000FFFFFFFF000000000000000000000000000000000000000"
              "00000000000000000000000000000000006000000E5030000000000005F0056"
              "00420041005F00500052004F004A00450043005400000000000000000000000"
              "000000000000000000000000000000000000000000000000000000000001A00"
              "0200FFFFFFFFFFFFFFFFFFFFFFFF00000000000000000000000000000000000"
              "0000000000000000000000000000000000000160000002C0700000000000050"
              "0052004F004A004500430054000000000000000000000000000000000000000"
              "000000000000000000000000000000000000000000000000000000000000000"
              "100002010300000008000000FFFFFFFF0000000000000000000000000000000"
              "000000000000000000000000000000000000000003300000041010000000000"
              "000000000000000010000000030000000500000007000000FFFFFFFFFFFFFFF"
              "F010108000000FFFFFFFF780000000800000000000000000000000000000000"
              "00000000000000000000000000000000FFFF000000004D450000FFFFFFFFFFF"
              "F00000000FFFF00000000FFFF010100000000DF00FFFF000000000C00FFFFFF"
              "FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF"
              "FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF"
              "FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF"
              "FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF28"
              "0000000200534CFFFFFFFF000001005310FFFFFFFF000001005394FFFFFFFF0"
              "0000000023CFFFFFFFF0000FFFF01010000000001004E0030007B0038004500"
              "3700350044003900310033002D0033004400320031002D00310031004400320"
              "02D0038003500430034002D0030003800300030003000390041003000430036"
              "00320036007D0000000000FFFFFFFF0101380000000280FEFFFFFFFFFF1000F"
              "FFF280000000201FFFF0000000000000000FFFFFFFFFFFFFFFF000000001D00"
              "000025000000FFFFFFFF480000000000FFFF000001000000000000000000FFF"
              "FFFFFFFFFFFFFFFFFFFFF00000000FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF"
              "FFFFFF00000000FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF000000000"
              "0000000FFFFFFFFFFFFFFFF00000000FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF"
              "FFFFFFFFFFFFFFFFFFFFFFFFFFFF000000000000DF000000000000000000000"
              "000000000000000000000000000000000000000000000000000000000000000"
              "000000000000000000000000000000000000FECA01000000FFFFFFFF0101080"
              "00000FFFFFFFF78000000FFFFFFFF000001BCB0004174747269627574006520"
              "56425F4E616D0065203D2022546869007344726177696E6788220D0A0A88426"
              "173028800307B3845373544390031332D334432312D00313144322D38354300"
              "342D303830303039804130433632367D0D7C40476C6F62616C01CE530870616"
              "3019246616C7302650C6443726561746104626C151F507265646548636C6100"
              "06496400B0540472750D424578706F730265141C54656D706C6180746544657"
              "2697602120192427573746F6D697A0304440332000000000000000000000000"
              "000000000000000000000000000000CC616D00000100FF0A0C000009040000E"
              "40401000000000000000000010003000200FA002A005C0047007B0030003000"
              "3000320030003400450046002D0030003000300030002D00300030003000300"
              "02D0043003000300030002D0030003000300030003000300030003000300030"
              "00340036007D00230034002E00300023003900230043003A005C00500052004"
              "F004700520041007E0032005C0043004F004D004D004F004E007E0031005C00"
              "4D004900430052004F0053007E0031005C005600420041005C0056004200410"
              "036005C0056004200450036002E0044004C004C002300560069007300750061"
              "006C00200042006100730069006300200046006F00720020004100700070006"
              "C00690063006100740069006F006E0073000000000000000000000000001601"
              "2A005C0047007B00310045004600440038004500380035002D0037004600330"
              "042002D0034003800450036002D0039003300340031002D0033004300380042"
              "00320046003600300031003300360042007D00230031002E003100230030002"
              "30043003A005C00500072006F006700720061006D002000460069006C006500"
              "73002000280078003800360029005C0043006F006D006D006F006E002000460"
              "069006C00650073005C004100750074006F006400650073006B002000530068"
              "0061007200650064005C0061006300610078003100360065006E0075002E007"
              "4006C00620023004100750074006F0043004100440020003200300030003600"
              "2000540079007000650020004C0069006200720061007200790000000000000"
              "0000000000000BC002A005C0047007B00300030003000320030003400330030"
              "002D0030003000300030002D0030003000300030002D0043003000300030002"
              "D003000300030003000300030003000300030003000340036007D0023003200"
              "2E00300023003000230043003A005C00570069006E0064006F00770073005C0"
              "0730079007300740065006D00330032005C007300740064006F006C00650032"
              "002E0074006C00620023004F004C00450020004100750074006F006D0061007"
              "40069006F006E00000000000000000000000000010002000400040200000602"
              "0100080200000A0201000C02FFFFFFFFFFFF00000000FFFF0000C0E1F750460"
              "0FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF"
              "FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF0000FFFFFFFFF"
              "FFF010000000000000000000000000000000000000081780100160054006800"
              "69007300440072006100770069006E006700140030003100350063003500620"
              "03100300065006500FFFF110216005400680069007300440072006100770069"
              "006E006700FFFF7F9A000000000000000200000025030000FFFFFFFFFFFF010"
              "120020000FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF"
              "FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF"
              "FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF"
              "FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF"
              "FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF"
              "FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF"
              "FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF"
              "FFFFFFFFFFFFFFFFFFFFFFFF00020000FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF"
              "FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF"
              "FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF"
              "FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF"
              "FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF"
              "FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF"
              "FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF"
              "FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF"
              "FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF"
              "FFFFFFFFFFFFFFFFFFFFFFFFFEA84FC4325F81B43A95792F0F8815206FFFFFF"
              "FF01000000FFFFFFFF600000008000000000000A010B00FF006025000007044"
              "175746F43414422F810000304564241F7E21000050457696E3136C17E100005"
              "0457696E3332077F100003044D6163B3B21000040456424136AD2310000B044"
              "143414450726F6A656374A6D4100006007374646F6C65936010000B04546869"
              "7344726177696E67B935100009800000FF03FFFF5F4576616C7561746518D91"
              "0000C0441636164446F63756D656E741B5A100002FFFF01013C000000FFFFFF"
              "FFFFFFFFFFFFFFFFFF0C02FFFFFFFF0E020200FFFF110200000400FFFFFFFFF"
              "FFF00020100FFFF02020000FFFFFFFFFFFFFFFFFFFFFFFFFFFF04000A000000"
              "010012000000000000000000000000000000000000000000000000000000000"
              "000000000000000000000000049443D227B32464644323531392D383032362D"
              "344132362D383141352D4239353537373836374145317D220D0A446F63756D6"
              "56E743D5468697344726177696E672F264830303030303030300D0A4E616D65"
              "3D224143414450726F6A656374220D0A48656C70436F6E7465787449443D223"
              "0220D0A56657273696F6E436F6D70617469626C6533323D2233393332323230"
              "3030220D0A434D473D224139414231333631313736313137363131373631313"
              "7220D0A4450423D22353235304538413339304134393041343930220D0A4743"
              "3D22464246393431314145423142454231423134220D0A0D0A5B486F7374204"
              "57874656E64657220496E666F5D0D0A264830303030303030313D7B33383332"
              "443634302D434639302D313143462D384534332D30304130433931313030354"
              "17D3B5642453B264830303030303030300D0A00000000000000000000000000"
              "000000000000000000000000000000000000000000000000000000000000000"
              "00000000000000000000000000000000000005468697344726177696E670054"
              "00680069007300440072006100770069006E006700000000000000000000000"
              "000000000000000000000000000000000000000000000000000000000000000"
              "000000000000000000000000000000000000000000000000000000000000000"
              "000000000000000000000000000000000000000000000000000000000000000"
              "000000000000000000000000000000000000000000000000000000000000000"
              "000000000000000000000000000000000000000000000000000000000000000"
              "000000000000000000000000000000000000000000000000000000000000000"
              "000000000000000000000000000000000000000000000000000000000000000"
              "000000000000000000000000000000000000000000000000000000000000000"
              "000000000000000000000000000000000000000000000000000000000000000"
              "000000000000000000000000000000000000000000000000000000000000000"
              "000000000000000000000000000000000000000000000000000000000000000"
              "000000000000000000000000000000000000000000000000000000000000000"
              "000000000000000000000000000000000000000000000000000500052004F00"
              "4A0045004300540077006D00000000000000000000000000000000000000000"
              "0000000000000000000000000000000000000000000000000000014000200FF"
              "FFFFFFFFFFFFFFFFFFFFFF00000000000000000000000000000000000000000"
              "000000000000000000000000000000039000000260000000000000000000000"
              "000000000000000000000000000000000000000000000000000000000000000"
              "000000000000000000000000000000000000000000000000000000000000000"
              "00FFFFFFFFFFFFFFFFFFFFFFFF0000000000000000000000000000000000000"
              "000000000000000000000000000000000000000000000000000000000000000"
              "000000000000000000000000000000000000000000000000000000000000000"
              "000000000000000000000000000000000000000000000000000000000000000"
              "000000FFFFFFFFFFFFFFFFFFFFFFFF000000000000000000000000000000000"
              "000000000000000000000000000000000000000000000000000000000000000"
              "000000000000000000000000000000000000000000000000000000000000000"
              "000000000000000000000000000000000000000000000000000000000000000"
              "0000000000FFFFFFFFFFFFFFFFFFFFFFFF00000000000000000000000000000"
              "000000000000000000000000000000000000000000000000000000000000000"
              "000000000000";
        const BITCODE_BL blen = ((sizeof (hex) - 1) / 2) & 0xFFFFFFFF;
        BITCODE_TF data = malloc (blen + 1);
        in_hex2bin (data, hex, blen);
        dwg_add_VBA_PROJECT (dwg, blen, data);
        free (data);
      }
      break;
    case DWG_TYPE_SECTIONOBJECT:
      {
        const dwg_point_3d vec = { 0.0, 0.0, 2.0 };
        dwg_add_SECTIONOBJECT (hdr, &pt1, &pt2, &vec);
      }
      break;
    case DWG_TYPE_LIGHT:
    case DWG_TYPE_SUN:
    case DWG_TYPE_CAMERA:
    case DWG_TYPE_GEODATA:
      add_render_obj (dwg, hdr, type);
      break;
    case DWG_TYPE_MATERIAL:
      if (!dwg_add_MATERIAL (dwg, "Testmaterial"))
        fail ("dwg_add_MATERIAL");
      // existing
      else if (!dwg_add_MATERIAL (dwg, "Global"))
        fail ("dwg_add_MATERIAL Global");
      break;
    case DWG_TYPE_PLOTSETTINGS:
      if (!dwg_add_PLOTSETTINGS (dwg, "Setup1", 0))
        fail ("dwg_add_PLOTSETTINGS");
      break;
    case DWG_TYPE_LAYOUT:
      {
        Dwg_Object *ps = dwg_paper_space_object (dwg);
        if (ps)
          dwg_add_LAYOUT (ps, "Layout2", "ANSI_A_(8.50_x_11.00_Inches)");
        else
          fail ("no *Paper_Space BLOCK_HEADER found");
      }
      break;
    case TEMP_PDFDEFINITION3: // same def
      dwg_add_PDFUNDERLAY (hdr, "test.pdf", &pt2, 1.0, 0);
      /* fallthrough */
    case TEMP_PDFDEFINITION2: // new def
      dwg_add_PDFUNDERLAY (hdr, "test1.pdf", &pt1, 1.0, 0);
      /* fallthrough */
    case TEMP_PDFDEFINITION1: // same base => "test - 2"
      dwg_add_PDFUNDERLAY (hdr, "../test.pdf", &pt2, 1.0, 0);
      /* fallthrough */
    case DWG_TYPE_PDFUNDERLAY:
      dwg_add_PDFUNDERLAY (hdr, "test.pdf", &pt1, 1.0, 0);
      break;
    case DWG_TYPE_ACSH_TORUS_CLASS:
      {
        const dwg_point_3d pt = { 1383.62, 418.5, 1158.76 };
        dwg_add_TORUS (hdr, &pt, NULL, 19.0, 2.789983);
      }
      break;
    case DWG_TYPE_ACSH_SPHERE_CLASS:
      {
        const dwg_point_3d pt = { 10.0, 10.0, 0 };
        dwg_add_SPHERE (hdr, &pt, NULL, 15.0);
      }
      break;
    case DWG_TYPE_ACSH_CYLINDER_CLASS:
      {
        const dwg_point_3d pt = { 10.0, 10.0, 0 };
        dwg_add_CYLINDER (hdr, &pt, NULL, 15.0, 5.0, 5.0, 5.0);
      }
      break;
    case DWG_TYPE_ACSH_CONE_CLASS:
      {
        const dwg_point_3d pt = { 10.0, 10.0, 0 };
        dwg_add_CONE (hdr, &pt, NULL, 15.0, 5.0, 5.0, 0.0);
      }
      break;
    case DWG_TYPE_ACSH_WEDGE_CLASS:
      {
        const dwg_point_3d pt = { 10.0, 10.0, 0 };
        dwg_add_WEDGE (hdr, &pt, NULL, 3.348158, 2.489864, 4.886064);
      }
      break;
    case DWG_TYPE_ACSH_BOX_CLASS:
      {
        const dwg_point_3d pt = { 7.791946, 11.0222066, 1.271660 };
        dwg_add_BOX (hdr, &pt, NULL, 4.416106, 2.044413, 2.543320);
      }
      break;
    case DWG_TYPE_ACSH_PYRAMID_CLASS:
      {
        const dwg_point_3d pt = { 7.791946, 11.0222066, 1.271660 };
        dwg_add_PYRAMID (hdr, &pt, NULL, 4.5, 4, 2.0, 2.5);
      }
      break;
    case DWG_TYPE_ACSH_CHAMFER_CLASS:
      {
        const dwg_point_3d pt = { 7.791946, 11.0222066, 1.271660 };
        const int32_t edges[] = { 151 };
        //?? normally you chamfer an existing 3dsolid
        // dwg_add_CHAMFER (hdr, &pt, NULL, 1, 10.0, 10.0, 1, edges, 152);
      }
      break;
    case DWG_TYPE_WIPEOUTVARIABLES:
      dwg_add_WIPEOUTVARIABLES (dwg);
      break;
    case DWG_TYPE_WIPEOUT:
      {
        const dwg_point_2d pts[]
            = { { 0.0, 0.0 }, { 2.5, 0.0 }, { 2.5, 2.0 }, { 1.5, 1.0 } };
        if (!dwg_add_WIPEOUT (hdr, 4, pts))
          fail ("dwg_add_WIPEOUT");
      }
      break;
    case DWG_TYPE_MESH:
      {
        // a tetrahedron
        const dwg_point_3d verts[] = { { 0.0, 0.0, 0.0 },
                                       { 2.0, 0.0, 0.0 },
                                       { 1.0, 2.0, 0.0 },
                                       { 1.0, 1.0, 2.0 } };
        const BITCODE_BL faces[]
            = { 3, 0, 2, 1, 3, 0, 1, 3, 3, 1, 2, 3, 3, 2, 0, 3 };
        if (!dwg_add_MESH (hdr, 4, verts, 16, faces, 0))
          fail ("dwg_add_MESH");
      }
      break;
    case DWG_TYPE_HELIX:
      if (!dwg_add_HELIX (hdr, &pt1, &pt2, 1.0, 1.0, 2.5, 0.25, 0, 0))
        fail ("dwg_add_HELIX");
      break;
    case DWG_TYPE_TABLESTYLE:
      dwg_add_TABLESTYLE (dwg, "Standard");
      break;
    case DWG_TYPE_TABLE:
      {
        // with a smaller row height than the Standard style minimum
        Dwg_Entity_TABLE *table = dwg_add_TABLE (hdr, &pt1, 5, 3, 0.5, 2.5);
        Dwg_Color red, yellow;
        if (!table)
          break;
        memset (&red, 0, sizeof (red));
        memset (&yellow, 0, sizeof (yellow));
        red.index = 1;
        yellow.index = 2;
        dwg_add_STYLE (dwg, "Bold");
        if (dwg_ent_table_set_text (table, 0, 0, "Title")
            || dwg_ent_table_set_text (table, 1, 0, "Header")
            || dwg_ent_table_set_cell_value_double (table, 2, 1, 1.5)
            || dwg_ent_table_set_cell_value_long (table, 3, 2, 42)
            || dwg_ent_table_set_row_height (table, 2, 12.0)
            || dwg_ent_table_set_column_width (table, 1, 30.0)
            || dwg_ent_table_set_cell_text_height (table, 2, 1, 3.0)
            || dwg_ent_table_set_cell_alignment (table, 2, 1, 5)
            || dwg_ent_table_merge_cells (table, 3, 4, 0, 1)
            || dwg_ent_table_insert_rows (table, 5, 9.0, 1)
            || dwg_ent_table_insert_columns (table, 1, 20.0, 2)
            || dwg_ent_table_delete_columns (table, 1, 2)
            || dwg_ent_table_insert_rows (table, 1, 9.0, 1)
            || dwg_ent_table_delete_rows (table, 1, 1)
            || dwg_ent_table_set_cell_content_color (table, 1, 0, &red)
            || dwg_ent_table_set_cell_background_color (table, 1, 0, &yellow)
            || dwg_ent_table_set_cell_text_style (table, 1, 1, "Bold")
            || dwg_ent_table_set_cell_grid_lineweight (table, 2, 2, 4, 30)
            || dwg_ent_table_set_cell_grid_visibility (table, 5, 0, 8, 0)
            || dwg_ent_table_set_vertcellmargin (table, 1.0))
          fail ("TABLE setters");
      }
      break;
    case TEMP_ELLIPTICAL_CONE:
      {
        const dwg_point_3d pt = { 10.0, 10.0, 0 };
        dwg_add_ELLIPTICAL_CONE (hdr, &pt, NULL, 5.0, 3.0, 15.0);
      }
      break;
    case TEMP_ELLIPTICAL_CYLINDER:
      {
        const dwg_point_3d pt = { 10.0, 10.0, 0 };
        dwg_add_ELLIPTICAL_CYLINDER (hdr, &pt, NULL, 5.0, 3.0, 15.0);
      }
      break;
    case TEMP_EXTRUDED_SOLID:
    case TEMP_EXTRUDED_PATH:
    case TEMP_REVOLVED_SOLID:
      {
        Dwg_Entity_REGION *region = dwg_add_REGION (hdr, add_profile_sat);
        Dwg_Object *profile
            = region ? dwg_obj_generic_to_object (region, &error) : NULL;
        if (!profile)
          fail ("profile REGION");
        else if ((int)type == (int)TEMP_EXTRUDED_SOLID)
          dwg_add_EXTRUDED_SOLID (hdr, profile, 3.0, 0.1);
        else if ((int)type == (int)TEMP_REVOLVED_SOLID)
          {
            const dwg_point_3d axis_pt = { 0.0, 0.0, 0.0 };
            const dwg_point_3d axis_dir = { 0.0, 1.0, 0.0 };
            dwg_add_REVOLVED_SOLID (hdr, profile, &axis_pt, &axis_dir,
                                    1.5 * M_PI);
          }
        else
          {
            // a path in the YZ plane, oblique to the profile
            const dwg_point_2d pts[]
                = { { 0.0, 0.0 }, { 0.5, 2.0 }, { 0.5, 4.0 } };
            Dwg_Entity_LWPOLYLINE *pl = dwg_add_LWPOLYLINE (hdr, 3, pts);
            Dwg_Object *path;
            if (!pl)
              {
                fail ("path LWPOLYLINE");
                break;
              }
            pl->extrusion.x = 1.0;
            pl->extrusion.y = 0.0;
            pl->extrusion.z = 0.0;
            pl->flag |= 1;
            // the objects may have been moved
            profile = dwg_obj_generic_to_object (region, &error);
            path = dwg_obj_generic_to_object (pl, &error);
            dwg_add_EXTRUDED_PATH (hdr, profile, path);
          }
      }
      break;
    case DWG_TYPE_ACSH_FILLET_CLASS:
    case DWG_TYPE_TABLECONTENT:
    case DWG_TYPE_TABLEGEOMETRY:
    case DWG_TYPE_LAYER_FILTER:
    case DWG_TYPE_LAYER_INDEX:
    case DWG_TYPE_SPATIAL_FILTER:
    case DWG_TYPE_SPATIAL_INDEX:

    default:
      fail ("No add method yet type %s", name);
    }

  if (as_dxf)
    strcat (dwgfile, ".dxf");
  else
    strcat (dwgfile, ".dwg");
  unlink (dwgfile); // may not exist
  if (as_dxf)
    {
#ifndef DISABLE_DXF
      error = dxf_write_file (dwgfile, dwg, 0);
#endif
    }
  else
    error = dwg_write_file (dwgfile, dwg);
  if (error >= DWG_ERR_CRITICAL)
    {
      fail ("write %s to %s: %x", name, dwgfile, error);
      return 1;
    }
  else
    ok ("write %s to %s", name, dwgfile);
  dwg_free (dwg);

#ifndef DISABLE_DXF
  if (as_dxf)
    error = dxf_read_file (dwgfile, dwg);
  else
#endif
    error = dwg_read_file (dwgfile, dwg);
  if (error >= DWG_ERR_CRITICAL)
    {
      // TODO GH #572 flaky dxf tests
#ifndef DISABLE_DXF
      if (as_dxf && error == 0x800
          && (type == DWG_TYPE_MTEXT || type == DWG_TYPE_LEADER))
        {
          ok ("TODO dxfread %s from %s: %x (GH #572)", name, dwgfile, error);
          todo = 1;
        }
      else
#endif
        {
          fail ("read %s from %s: %x", name, dwgfile, error);
          return 1;
        }
    }
  else
    ok ("read %s from %s", name, dwgfile);
  // now we have a different ref!
  mspace_ref = dwg_model_space_ref (dwg);

// look for a single written entity
#define TEST_ENTITY(token)                                                    \
  case DWG_TYPE_##token:                                                      \
    {                                                                         \
      Dwg_Entity_##token **objs = dwg_getall_##token (mspace_ref);            \
      if (objs && objs[0] && !objs[1])                                        \
        ok ("found 1 " #token);                                               \
      else if (todo)                                                          \
        ok ("TODO found no " #token);                                         \
      else if (!objs)                                                         \
        fail ("found no " #token " at all (mspace %p)", mspace_ref);          \
      else if (!objs[0])                                                      \
        fail ("found no " #token);                                            \
      else if (objs && objs[0] && objs[1])                                    \
        ok ("found many " #token "'s");                                       \
      free (objs);                                                            \
    }                                                                         \
    break

// look for a single written object
#define TEST_OBJECT(token)                                                    \
  case DWG_TYPE_##token:                                                      \
    {                                                                         \
      Dwg_Object_##token **objs = dwg_getall_##token (dwg);                   \
      if (objs && objs[0] && !objs[1])                                        \
        ok ("found 1 " #token);                                               \
      else if (!objs)                                                         \
        fail ("found no " #token " at all");                                  \
      else if (!objs[0])                                                      \
        fail ("found no " #token);                                            \
      else if (objs && objs[0] && objs[1])                                    \
        ok ("found many " #token "'s");                                       \
      free (objs);                                                            \
    }                                                                         \
    break

  switch ((int)type)
    {
      TEST_ENTITY (LINE);
      TEST_ENTITY (TEXT);
      TEST_ENTITY (CIRCLE);
      TEST_ENTITY (ARC);
      TEST_ENTITY (LWPOLYLINE);
      TEST_ENTITY (POLYLINE_2D);
      TEST_ENTITY (POLYLINE_3D);
      TEST_ENTITY (POLYLINE_MESH);
      TEST_ENTITY (POLYLINE_PFACE);
      TEST_ENTITY (SPLINE);
      TEST_ENTITY (INSERT);
    case DWG_TYPE_REPEAT:
      if (as_dxf)
        {
          test_repeat_array (mspace_ref);
          break;
        }
      {
        Dwg_Entity_REPEAT **reps = dwg_getall_REPEAT (mspace_ref);
        Dwg_Entity_ENDREP **ends = dwg_getall_ENDREP (mspace_ref);
        if (reps && reps[0] && !reps[1])
          ok ("found 1 REPEAT");
        else if (!reps)
          fail ("found no REPEAT at all");
        else if (!reps[0])
          fail ("found no REPEAT");
        else
          fail ("found many REPEAT's");
        if (ends && ends[0] && !ends[1])
          ok ("found 1 ENDREP");
        else if (!ends)
          fail ("found no ENDREP at all");
        else if (!ends[0])
          fail ("found no ENDREP");
        else
          fail ("found many ENDREP's");
        free (reps);
        free (ends);
      }
      break;
    case DWG_TYPE_ENDREP:
      if (as_dxf)
        {
          test_repeat_array (mspace_ref);
          break;
        }
      {
        Dwg_Entity_REPEAT **reps = dwg_getall_REPEAT (mspace_ref);
        Dwg_Entity_ENDREP **ends = dwg_getall_ENDREP (mspace_ref);
        Dwg_Entity_ENDREP *end;
        if (reps && reps[0] && !reps[1])
          ok ("found 1 REPEAT");
        else if (!reps)
          fail ("found no REPEAT at all");
        else if (!reps[0])
          fail ("found no REPEAT");
        else
          fail ("found many REPEAT's");
        if (ends && ends[0] && !ends[1])
          ok ("found 1 ENDREP");
        else if (!ends)
          fail ("found no ENDREP at all");
        else if (!ends[0])
          fail ("found no ENDREP");
        else
          fail ("found many ENDREP's");
        end = ends && ends[0] ? ends[0] : NULL;
        if (end && end->numcols == 2 && end->numrows == 3
            && end->colspacing == 1.25 && end->rowspacing == 2.5)
          ok ("ENDREP fields preserved");
        else if (end)
          fail ("ENDREP fields changed to %d,%d %.9g,%.9g", end->numcols,
                end->numrows, end->colspacing, end->rowspacing);
        free (reps);
        free (ends);
      }
      break;
      TEST_ENTITY (MINSERT);
      TEST_ENTITY (ATTRIB);
      TEST_ENTITY (DIMENSION_ALIGNED);
      TEST_ENTITY (DIMENSION_ANG2LN);
      TEST_ENTITY (DIMENSION_ANG3PT);
      TEST_ENTITY (DIMENSION_DIAMETER);
      TEST_ENTITY (DIMENSION_ORDINATE);
      TEST_ENTITY (DIMENSION_RADIUS);
      TEST_ENTITY (ARC_DIMENSION);
    case TEMP_XREF:
      {
        Dwg_Entity_INSERT **objs = dwg_getall_INSERT (mspace_ref);
        Dwg_Object *blk = objs && objs[0] && objs[0]->block_header
                              ? dwg_ref_object (dwg, objs[0]->block_header)
                              : NULL;
        Dwg_Object_BLOCK_HEADER *_blk
            = blk && blk->fixedtype == DWG_TYPE_BLOCK_HEADER
                  ? blk->tio.object->tio.BLOCK_HEADER
                  : NULL;
        if (!_blk)
          fail ("found no xref INSERT block");
        else if (!_blk->blkisxref || !_blk->xrefoverlaid || !_blk->xref_pname)
          fail ("xref block flags %d %d %p", _blk->blkisxref,
                _blk->xrefoverlaid, _blk->xref_pname);
        else if (_blk->xref_pname->width == 1
                 && strcmp (_blk->xref_pname->str, "xref/xref_target.dwg"))
          fail ("xref_pname %s", _blk->xref_pname->str);
        else
          ok ("found xref INSERT to overlaid xref block");
        free (objs);
      }
      break;
      TEST_ENTITY (DIMENSION_LINEAR);
      TEST_ENTITY (POINT);
      TEST_ENTITY (_3DFACE);
      TEST_ENTITY (_3DLINE);
      TEST_ENTITY (SOLID);
      TEST_ENTITY (TRACE);
      TEST_ENTITY (SHAPE);
      TEST_ENTITY (VIEWPORT);
      TEST_ENTITY (ELLIPSE);
      TEST_ENTITY (REGION);
      TEST_ENTITY (RAY);
      TEST_ENTITY (XLINE);
      TEST_OBJECT (DICTIONARY);
      TEST_OBJECT (DICTIONARYWDFLT);
      TEST_OBJECT (DICTIONARYVAR);
      TEST_ENTITY (OLE2FRAME);
      TEST_ENTITY (MTEXT);
      TEST_ENTITY (LEADER);
      TEST_ENTITY (TOLERANCE);
      TEST_OBJECT (MLINESTYLE);
    case DWG_TYPE_MLINE:
      {
        Dwg_Entity_MLINE **ents = dwg_getall_MLINE (mspace_ref);
        Dwg_Object_MLINESTYLE **objs = dwg_getall_MLINESTYLE (dwg);
        if (ents && ents[0] && !ents[1])
          ok ("found 1 "
              "MLINE");
        else if (!ents)
          fail ("found no "
                "MLINE"
                " at all");
        else if (!ents[0])
          fail ("found no "
                "MLINE");
        free (ents);
        if (objs && objs[0] && !objs[1])
          ok ("found 1 "
              "MLINESTYLE");
        else if (!objs)
          fail ("found no "
                "MLINESTYLE"
                " at all");
        else if (!objs[0])
          fail ("found no "
                "MLINESTYLE");
        free (objs);
      }
      break;
    case DWG_TYPE_MLEADERSTYLE:
      {
        Dwg_Object_MLEADERSTYLE **objs = dwg_getall_MLEADERSTYLE (dwg);
        BITCODE_H dict = dwg_find_dictionary (dwg, "ACAD_MLEADERSTYLE");
        if (objs && objs[0] && !objs[1])
          {
            Dwg_Object_MLEADERSTYLE *s = objs[0];
            ok ("found 1 MLEADERSTYLE");
            if (s->content_type == 2 && s->max_points == 2
                && s->landing_gap == 0.09 && s->landing_dist == 0.36
                && s->arrow_head_size == 0.18 && s->text_height == 0.18
                && s->has_landing && s->has_dogleg && s->text_style)
              ok ("MLEADERSTYLE Standard defaults");
            else
              fail ("MLEADERSTYLE Standard defaults");
          }
        else
          fail ("found %u MLEADERSTYLE", num_objects (objs));
        if (dict && dwg_find_dicthandle (dwg, dict, "Standard"))
          ok ("ACAD_MLEADERSTYLE Standard");
        else
          fail ("no ACAD_MLEADERSTYLE Standard");
        free (objs);
      }
      break;
    case DWG_TYPE_MULTILEADER:
      {
        Dwg_Entity_MULTILEADER **ents = dwg_getall_MULTILEADER (mspace_ref);
        Dwg_Object_MLEADERSTYLE **objs = dwg_getall_MLEADERSTYLE (dwg);
        Dwg_Entity_MULTILEADER *ml
            = ents && ents[0] && !ents[1] ? ents[0] : NULL;
        Dwg_Object *style = ml ? dwg_ref_object (dwg, ml->mleaderstyle) : NULL;
        if (!ml)
          fail ("found %u MULTILEADER", num_objects (ents));
        else if (ml->ctx.num_leaders != 1 || !ml->ctx.leaders
                 || ml->ctx.leaders[0].num_lines != 1
                 || !ml->ctx.leaders[0].lines
                 || ml->ctx.leaders[0].lines[0].num_points != 4
                 || !ml->ctx.leaders[0].lines[0].points)
          fail ("MULTILEADER leader lines");
        else
          {
            Dwg_LEADER_Node *node = &ml->ctx.leaders[0];
            BITCODE_3DPOINT *p = node->lines[0].points;
            ok ("found 1 MULTILEADER");
            if (p[0].x == 1.0 && p[0].y == 1.0 && p[3].x == 3.0
                && p[3].y == 2.0 && node->has_lastleaderlinepoint
                && node->lastleaderlinepoint.x == 4.0
                && node->lastleaderlinepoint.y == 4.0
                && node->dogleg_vector.x == 1.0)
              ok ("MULTILEADER points");
            else
              fail ("MULTILEADER points");
            if (ml->ctx.has_content_txt && ml->style_content == 2)
              ok ("MULTILEADER mtext content");
            else
              fail ("MULTILEADER content %d", ml->style_content);
          }
        if (style && style->fixedtype == DWG_TYPE_MLEADERSTYLE)
          ok ("MULTILEADER.mleaderstyle");
        else if (ml)
          fail ("MULTILEADER.mleaderstyle");
        if (objs && objs[0] && !objs[1])
          ok ("found 1 MLEADERSTYLE");
        else
          fail ("found %u MLEADERSTYLE", num_objects (objs));
        free (ents);
        free (objs);
      }
      break;
      TEST_OBJECT (DIMSTYLE);
      TEST_OBJECT (UCS);
      // TEST_OBJECT (VX_TABLE_RECORD);
      TEST_ENTITY (HATCH);
      TEST_OBJECT (XRECORD);
      TEST_OBJECT (VBA_PROJECT);
      TEST_OBJECT (LAYOUT);
      TEST_OBJECT (PLOTSETTINGS);
    case DWG_TYPE_LIGHT:
    case DWG_TYPE_SUN:
    case DWG_TYPE_CAMERA:
    case DWG_TYPE_GEODATA:
      check_render_obj (dwg, type, 0);
      break;
    case DWG_TYPE_SECTIONOBJECT:
      {
        Dwg_Entity_SECTIONOBJECT **ents
            = dwg_getall_SECTIONOBJECT (mspace_ref);
        Dwg_Object_SECTION_MANAGER **mgrs = dwg_getall_SECTION_MANAGER (dwg);
        Dwg_Entity_SECTIONOBJECT *sect
            = ents && ents[0] && !ents[1] ? ents[0] : NULL;
        Dwg_Object *settings
            = sect && sect->section_settings
                  ? dwg_ref_object (dwg, sect->section_settings)
                  : NULL;
        if (!sect)
          fail ("found no single SECTIONOBJECT");
        else if (sect->num_verts != 2 || sect->verts[1].x != pt2.x
                 || sect->vert_dir.z != 1.0)
          fail ("SECTIONOBJECT fields %u %f %f", sect->num_verts,
                sect->num_verts > 1 ? sect->verts[1].x : 0.0,
                sect->vert_dir.z);
        else
          ok ("found 1 SECTIONOBJECT");
        if (settings && settings->fixedtype == DWG_TYPE_SECTION_SETTINGS)
          ok ("found its SECTION_SETTINGS");
        else
          fail ("found no SECTION_SETTINGS");
        if (mgrs && mgrs[0] && !mgrs[1] && mgrs[0]->num_sections == 1
            && dwg_find_dictionary (dwg, "ACAD_SECTION_MANAGER"))
          ok ("found 1 SECTION_MANAGER in the NOD");
        else
          fail ("found no SECTION_MANAGER with 1 section");
        free (ents);
        free (mgrs);
      }
      break;
    case DWG_TYPE_MATERIAL:
      {
        Dwg_Object_MATERIAL **objs = dwg_getall_MATERIAL (dwg);
        unsigned numobjs = num_objects (objs);
        if (numobjs == 4 && dwg_find_dictionary (dwg, "ACAD_MATERIAL"))
          ok ("found 4 MATERIAL in ACAD_MATERIAL");
        else
          fail ("found %u MATERIAL", numobjs);
        free (objs);
      }
      break;
      TEST_ENTITY (PDFUNDERLAY);
    case TEMP_PDFDEFINITION3: // 2 defs, 4 ents
    case TEMP_PDFDEFINITION2: // 2 defs (test1 - 1), 3 ents
    case TEMP_PDFDEFINITION1: // 2 defs (test -2), 2 ents
      {
        Dwg_Entity_PDFUNDERLAY **ents = dwg_getall_PDFUNDERLAY (mspace_ref);
        Dwg_Object_PDFDEFINITION **objs = dwg_getall_PDFDEFINITION (dwg);
        Dwg_Object_DICTIONARY **dicts = dwg_getall_DICTIONARY (dwg);
        unsigned numents = num_objects (ents);
        unsigned numobjs = num_objects (objs);
        unsigned numdicts = num_objects (dicts);
        if (numents == 2 && (int)type == (int)TEMP_PDFDEFINITION1)
          ok ("found 2 PDFUNDERLAY");
        else if (numents == 3 && (int)type == (int)TEMP_PDFDEFINITION2)
          ok ("found 3 PDFUNDERLAY");
        else if (numents == 4 && (int)type == (int)TEMP_PDFDEFINITION3)
          ok ("found 4 PDFUNDERLAY");
        else
          fail ("found %d PDFUNDERLAY", numents);
        if (numobjs == 3 && (int)type != (int)TEMP_PDFDEFINITION1)
          ok ("found 3 PDFDEFINITION");
        else if (numobjs == 2 && (int)type == (int)TEMP_PDFDEFINITION1)
          ok ("found 1 PDFDEFINITION");
        else
          fail ("found %d PDFDEFINITION", numobjs);
        if (numdicts == 6)
          ok ("found 6 DICTIONARY");
        else
          fail ("found %d DICTIONARY, not 6", numdicts);
        free (ents);
        free (objs);
        free (dicts);
      }
      break;
      // TEST_OBJECT (LAYER_FILTER);
      // TEST_OBJECT (LAYER_INDEX);
      // TEST_OBJECT (SPATIAL_FILTER);
      // TEST_OBJECT (SPATIAL_INDEX);
      TEST_OBJECT (ACSH_TORUS_CLASS);
      TEST_OBJECT (ACSH_SPHERE_CLASS);
      TEST_OBJECT (ACSH_CYLINDER_CLASS);
      TEST_OBJECT (ACSH_CONE_CLASS);
      TEST_OBJECT (ACSH_WEDGE_CLASS);
      TEST_OBJECT (ACSH_BOX_CLASS);
      TEST_OBJECT (ACSH_PYRAMID_CLASS);
      // TEST_OBJECT (ACSH_CHAMFER_CLASS);
      // TEST_OBJECT (ACSH_FILLET_CLASS);
      TEST_OBJECT (WIPEOUTVARIABLES);
      TEST_ENTITY (WIPEOUT);
      TEST_ENTITY (MESH);
      TEST_ENTITY (HELIX);
    case DWG_TYPE_TABLESTYLE:
      {
        Dwg_Object_TABLESTYLE **objs = dwg_getall_TABLESTYLE (dwg);
        BITCODE_H vars = dwg_find_dictionary (dwg, "AcDbVariableDictionary");
        BITCODE_H dict = dwg_find_dictionary (dwg, "ACAD_TABLESTYLE");
        if (objs && objs[0] && !objs[1])
          {
            Dwg_Object_TABLESTYLE *sty = objs[0];
            ok ("found 1 TABLESTYLE");
            // metric Standard
            if (sty->horiz_cell_margin == 1.5
                && sty->data_rowstyle.text_height == 4.5
                && sty->title_rowstyle.text_height == 6.0
                && sty->title_rowstyle.text_alignment == 5
                && sty->data_rowstyle.bot_border.linewt == -2
                && sty->data_rowstyle.bot_border.visible == 1)
              ok ("TABLESTYLE Standard defaults");
            else
              fail ("TABLESTYLE defaults %g %g %g %u %d %u",
                    sty->horiz_cell_margin, sty->data_rowstyle.text_height,
                    sty->title_rowstyle.text_height,
                    sty->title_rowstyle.text_alignment,
                    sty->data_rowstyle.bot_border.linewt,
                    sty->data_rowstyle.bot_border.visible);
          }
        else
          fail ("found %u TABLESTYLE, not 1", num_objects (objs));
        if (dict && dwg_find_dicthandle (dwg, dict, "Standard"))
          ok ("ACAD_TABLESTYLE.Standard");
        else
          fail ("no ACAD_TABLESTYLE.Standard");
        if (vars && dwg_find_dicthandle (dwg, vars, "CTABLESTYLE"))
          ok ("CTABLESTYLE");
        else
          fail ("no CTABLESTYLE");
        free (objs);
      }
      break;
    case DWG_TYPE_TABLE:
      {
        Dwg_Entity_TABLE **ents = dwg_getall_TABLE (mspace_ref);
        Dwg_Entity_TABLE *table = ents && ents[0] && !ents[1] ? ents[0] : NULL;
        Dwg_Object *sty, *blk;
        if (table)
          ok ("found 1 TABLE");
        else
          fail ("found %u TABLE, not 1", num_objects (ents));
        // the row heights are at least the style minimum
        if (table && table->num_rows == 6 && table->num_cols == 3
            && table->row_heights && table->col_widths && table->cells
            && fabs (table->row_heights[0] - 11.0) < 1e-9
            && fabs (table->row_heights[4] - 9.0) < 1e-9
            && table->col_widths[2] == 2.5
            && table->cells[0].merged_width_flag == 3
            && table->cells[1].is_merged_value)
          ok ("TABLE 6 rows, 3 columns, merged title");
        else if (table)
          fail ("TABLE %u rows, %u columns", table->num_rows, table->num_cols);
        if (table)
          {
            char *text = NULL;
            double value = 0.0, height = 0.0, width = 0.0;
            BITCODE_BL data_type = 0, r0, r1, c0, c1;
            BITCODE_BS alignment = 0;
            int merged = 0, lines, mtexts;
            if (!dwg_ent_table_get_text (table, 0, 0, &text) && text
                && strEQc (text, "Title"))
              ok ("TABLE text Title");
            else
              fail ("TABLE text %s", text ? text : "");
            free (text);
            text = NULL;
            if (!dwg_ent_table_get_text (table, 1, 0, &text) && text
                && strEQc (text, "Header"))
              ok ("TABLE text Header");
            else
              fail ("TABLE text %s", text ? text : "");
            free (text);
            text = NULL;
            // r2000 DWGs have only the text of the values
            if (!dwg_ent_table_get_cell_value (table, 2, 1, &data_type, &value,
                                               &text)
                && text && strEQc (text, "1.5")
                && (data_type == 2 ? value == 1.5 : data_type == 4))
              ok ("TABLE value 1.5");
            else
              fail ("TABLE value %s type %u", text ? text : "",
                    (unsigned)data_type);
            free (text);
            text = NULL;
            if (!dwg_ent_table_get_cell_value (table, 3, 2, &data_type, &value,
                                               &text)
                && text && strEQc (text, "42")
                && (data_type == 1 ? value == 42.0 : data_type == 4))
              ok ("TABLE value 42");
            else
              fail ("TABLE value %s type %u", text ? text : "",
                    (unsigned)data_type);
            free (text);
            if (!dwg_ent_table_get_height (table, &height) && height == 59.0
                && !dwg_ent_table_get_width (table, &width) && width == 35.0)
              ok ("TABLE height 59, width 35");
            else
              fail ("TABLE height %g, width %g", height, width);
            if (!dwg_ent_table_get_cell_text_height (table, 2, 1, &height)
                && height == 3.0
                && !dwg_ent_table_get_cell_alignment (table, 2, 1, &alignment)
                && alignment == 5)
              ok ("TABLE cell text height 3, alignment 5");
            else
              fail ("TABLE cell text height %g, alignment %u", height,
                    (unsigned)alignment);
            if (!dwg_ent_table_is_merged_cell (table, 4, 1, &r0, &r1, &c0, &c1,
                                               &merged)
                && merged && r0 == 3 && r1 == 4 && c0 == 0 && c1 == 1)
              ok ("TABLE merged cells 3-4, 0-1");
            else
              fail ("TABLE merged %d %u-%u, %u-%u", merged, (unsigned)r0,
                    (unsigned)r1, (unsigned)c0, (unsigned)c1);
            {
              Dwg_Color color;
              BITCODE_BSd linewt = 0;
              int none = 1, visible = 1;
              text = NULL;
              if (!dwg_ent_table_get_cell_content_color (table, 1, 0, &color)
                  && color.index == 1
                  && !dwg_ent_table_get_cell_background_color (table, 1, 0,
                                                               &color)
                  && color.index == 2
                  && !dwg_ent_table_get_cell_background_color_none (table, 1,
                                                                    0, &none)
                  && !none)
                ok ("TABLE cell colors");
              else
                fail ("TABLE cell colors %d none %d", color.index, none);
              if (!dwg_ent_table_get_cell_grid_lineweight (table, 2, 2, 4,
                                                           &linewt)
                  && linewt == 30
                  && !dwg_ent_table_get_cell_grid_visibility (table, 5, 0, 8,
                                                              &visible)
                  && !visible
                  // the shared edges: the bottom of 2,2 is the top of 3,2
                  && !dwg_ent_table_get_cell_grid_lineweight (table, 3, 2, 1,
                                                              &linewt)
                  && linewt == 30)
                ok ("TABLE cell grid");
              else
                fail ("TABLE cell grid lineweight %d, visibility %d", linewt,
                      visible);
              if (!dwg_ent_table_get_cell_text_style (table, 1, 1, &text)
                  && text && strEQc (text, "Bold"))
                ok ("TABLE cell text style Bold");
              else
                fail ("TABLE cell text style %s", text ? text : "");
              free (text);
              text = NULL;
              // the DXF importer does not read the table overrides
              if (!dwg_ent_table_get_vertcellmargin (table, &height)
                  && (as_dxf || height == 1.0)
                  && !dwg_ent_table_get_style_name (table, &text) && text
                  && strEQc (text, "Standard"))
                ok ("TABLE vertical margin %g, style Standard", height);
              else
                fail ("TABLE vertical margin %g, style %s", height,
                      text ? text : "");
              free (text);
            }
            // 8 horizontal (one split by the lineweight) and 5 vertical
            // grid lines, 4 texts
            if (table_block_entities (dwg, table, &lines, &mtexts, "Title")
                && lines == 13 && mtexts == 4)
              ok ("TABLE block with 13 grid lines and 4 texts");
            else
              fail ("TABLE block with %d grid lines and %d texts", lines,
                    mtexts);
          }
        sty = table && table->tablestyle
                  ? dwg_ref_object (dwg, table->tablestyle)
                  : NULL;
        if (sty && sty->fixedtype == DWG_TYPE_TABLESTYLE)
          ok ("TABLE.tablestyle");
        else
          fail ("TABLE.tablestyle");
        blk = table && table->block_header
                  ? dwg_ref_object (dwg, table->block_header)
                  : NULL;
        if (!blk || blk->fixedtype != DWG_TYPE_BLOCK_HEADER)
          fail ("TABLE.block_header");
        free (ents);
      }
      break;

    case TEMP_ELLIPTICAL_CONE:
    case TEMP_ELLIPTICAL_CYLINDER:
    case TEMP_EXTRUDED_SOLID:
    case TEMP_EXTRUDED_PATH:
    case TEMP_REVOLVED_SOLID:
      {
        Dwg_Entity__3DSOLID **solids = dwg_getall__3DSOLID (mspace_ref);
        void *hist;
        // the expected lateral surface of the hole or ellipse
        const char *surface = "cone-surface";
        if ((int)type == (int)TEMP_ELLIPTICAL_CONE)
          hist = dwg_getall_ACSH_CONE_CLASS (dwg);
        else if ((int)type == (int)TEMP_ELLIPTICAL_CYLINDER)
          hist = dwg_getall_ACSH_CYLINDER_CLASS (dwg);
        else if ((int)type == (int)TEMP_EXTRUDED_SOLID)
          hist = dwg_getall_ACSH_EXTRUSION_CLASS (dwg);
        else if ((int)type == (int)TEMP_EXTRUDED_PATH)
          hist = dwg_getall_ACSH_SWEEP_CLASS (dwg);
        else
          {
            hist = dwg_getall_ACSH_REVOLVE_CLASS (dwg);
            surface = "torus-surface";
          }
        if (num_objects (solids) == 1)
          ok ("found 1 3DSOLID of %s", name);
        else
          fail ("found %u 3DSOLID of %s", num_objects (solids), name);
        if (num_objects (hist) == 1)
          ok ("found 1 history of %s", name);
        else
          fail ("found %u history of %s", num_objects (hist), name);
        // the generated ACIS 400 data, the DXF variant is r2018
        if (!as_dxf && solids && solids[0])
          {
            const char *sat = (const char *)solids[0]->acis_data;
            if (sat && !memcmp (sat, "400 ", 4) && strstr (sat, surface))
              ok ("%s ACIS 400 with a %s", name, surface);
            else
              fail ("%s ACIS %.20s", name, sat ? sat : "(null)");
          }
        free (solids);
        free (hist);
      }
      break;
    // TEST_OBJECT (TABLECONTENT);
    // TEST_OBJECT (TABLEGEOMETRY);
    default:
      fail ("No test yet for type %s", name);
    }

  ok ("read %s", name);
  dwg_free (dwg);
  free (dwg);
  if (debug >= 2)
    {
      char cmd[280];
      snprintf (cmd, sizeof (cmd), "../../oda %s", dwgfile);
      if (system (cmd))
        fail ("oda %s", dwgfile);
    }

  n_failed = numfailed ();
  if (!n_failed && (!debug || debug != -1))
    unlink (dwgfile);
  return n_failed;
}

/* The sort handle of the entity in the SORTENTSTABLE, else its own. */
static BITCODE_RLL
sortents_key (const Dwg_Object_SORTENTSTABLE *restrict tbl,
              const BITCODE_RLL handle)
{
  BITCODE_BL i;
  for (i = 0; i < tbl->num_ents; i++)
    if (tbl->ents[i] && tbl->sort_ents[i]
        && tbl->ents[i]->absolute_ref == handle)
      return tbl->sort_ents[i]->absolute_ref;
  return handle;
}

/* DGN and DWF underlays with their definitions, a draw order, annotation
   scales and a visual style, written as version, and read back. */
static int
test_add_underlays_drawobjs (const Dwg_Version_Type version,
                             const char *restrict dwgfile)
{
  const dwg_point_3d pt1 = { 1.5, 2.5, 0.0 };
  const dwg_point_3d pt2 = { 10.0, 5.0, 0.0 };
  Dwg_Data *dwg = dwg_new_Document (version, 0, tracelevel);
  Dwg_Object *mspace = dwg ? dwg_model_space_object (dwg) : NULL;
  Dwg_Object_BLOCK_HEADER *hdr;
  Dwg_Object_Ref *mspace_ref;
  Dwg_Entity_LINE *line1, *line2;
  Dwg_Entity_CIRCLE *circle;
  Dwg_Entity_DGNUNDERLAY *dgn1, *dgn2;
  Dwg_Entity_DWFUNDERLAY *dwf;
  Dwg_Object_SORTENTSTABLE *tbl;
  Dwg_Object_SCALE *scale;
  Dwg_Object_VISUALSTYLE *vstyle;
  Dwg_Entity_DGNUNDERLAY **dgns;
  Dwg_Entity_DWFUNDERLAY **dwfs;
  Dwg_Object_DGNDEFINITION **dgndefs;
  Dwg_Object_DWFDEFINITION **dwfdefs;
  Dwg_Object_SORTENTSTABLE **tbls;
  Dwg_Object_SCALE **scales;
  Dwg_Object_VISUALSTYLE **vstyles;
  BITCODE_RLL h_line1 = 0, h_line2 = 0, h_circle = 0, h_dwf = 0;
  int error;

  failed = 0;
  if (!mspace)
    {
      fail ("%s mspace", dwgfile);
      return 1;
    }
  hdr = mspace->tio.object->tio.BLOCK_HEADER;
  line1 = dwg_add_LINE (hdr, &pt1, &pt2);
  line2 = dwg_add_LINE (hdr, &pt2, &pt1);
  circle = dwg_add_CIRCLE (hdr, &pt1, 2.0);
  dgn1 = dwg_add_DGNUNDERLAY (hdr, "test.dgn", &pt1, 2.0, 0.5);
  // same base: a new definition with the key "test - 2"
  dgn2 = dwg_add_DGNUNDERLAY (hdr, "../test.dgn", &pt2, 1.0, 0.0);
  dwf = dwg_add_DWFUNDERLAY (hdr, "test.dwf", &pt2, 0.5, 0.0);
  if (!line1 || !line2 || !circle || !dgn1 || !dgn2 || !dwf)
    fail ("%s: dwg_add_ entities", dwgfile);
  h_line1 = line1 ? dwg_obj_generic_handlevalue (line1) : 0;
  h_line2 = line2 ? dwg_obj_generic_handlevalue (line2) : 0;
  h_circle = circle ? dwg_obj_generic_handlevalue (circle) : 0;
  h_dwf = dwf ? dwg_obj_generic_handlevalue (dwf) : 0;
  // the existing definition of the first underlay, and a new sheet
  if (dgn1)
    {
      Dwg_Object_DGNDEFINITION *def
          = dwg_add_DGNDEFINITION (dwg, "test.dgn", "Default");
      if (!def || !dgn1->definition_id
          || dwg_obj_generic_handlevalue (def)
                 != dgn1->definition_id->absolute_ref)
        fail ("dwg_add_DGNDEFINITION existing");
    }
  if (!dwg_add_DWFDEFINITION (dwg, "test.dwf", "Sheet2"))
    fail ("dwg_add_DWFDEFINITION");
  if (!dwg_add_SCALE (dwg, "1:1", 1.0, 1.0))
    fail ("dwg_add_SCALE 1:1");
  scale = dwg_add_SCALE (dwg, "1:2", 1.0, 2.0);
  if (!scale || dwg_add_SCALE (dwg, "1:2", 1.0, 4.0) != scale)
    fail ("dwg_add_SCALE 1:2 existing");
  vstyle = dwg_add_VISUALSTYLE (dwg, "Custom1", 10);
  if (!vstyle || dwg_add_VISUALSTYLE (dwg, "Custom1", 0) != vstyle)
    fail ("dwg_add_VISUALSTYLE existing");
  tbl = dwg_add_SORTENTSTABLE (hdr);
  if (!tbl || dwg_add_SORTENTSTABLE (hdr) != tbl)
    fail ("dwg_add_SORTENTSTABLE existing");
  else
    {
      // the objects may have moved with each add
      const Dwg_Object *bottom[1], *top[1], *noent[1];
      bottom[0] = dwg_resolve_handle (dwg, h_circle);
      top[0] = dwg_resolve_handle (dwg, h_line1);
      noent[0] = dwg_model_space_object (dwg);
      // new order: circle line2 dgn1 dgn2 dwf line1
      if (dwg_SORTENTSTABLE_moveToBottom (tbl, 1, bottom)
          || dwg_SORTENTSTABLE_moveToTop (tbl, 1, top))
        fail ("dwg_SORTENTSTABLE_moveTo");
      else if (!dwg_SORTENTSTABLE_moveToTop (tbl, 1, noent))
        fail ("dwg_SORTENTSTABLE_moveToTop of a non-entity");
    }
  unlink (dwgfile);
  error = dwg_write_file (dwgfile, dwg);
  dwg_free (dwg);
  if (error >= DWG_ERR_CRITICAL)
    {
      fail ("write %s: %x", dwgfile, error);
      free (dwg);
      return 1;
    }
  error = dwg_read_file (dwgfile, dwg);
  if (error >= DWG_ERR_CRITICAL)
    {
      fail ("read %s: %x", dwgfile, error);
      free (dwg);
      return 1;
    }
  mspace_ref = dwg_model_space_ref (dwg);
  dgns = dwg_getall_DGNUNDERLAY (mspace_ref);
  dwfs = dwg_getall_DWFUNDERLAY (mspace_ref);
  dgndefs = dwg_getall_DGNDEFINITION (dwg);
  dwfdefs = dwg_getall_DWFDEFINITION (dwg);
  tbls = dwg_getall_SORTENTSTABLE (dwg);
  scales = dwg_getall_SCALE (dwg);
  vstyles = dwg_getall_VISUALSTYLE (dwg);
  if (num_objects (dgns) == 2 && num_objects (dgndefs) == 2
      && dwg_find_dictionary (dwg, "ACAD_DGNDEFINITIONS"))
    {
      const Dwg_Entity_DGNUNDERLAY *u = dgns[0];
      const Dwg_Object *def = dwg_ref_object (dwg, u->definition_id);
      const Dwg_Object_DGNDEFINITION *_def
          = def && def->fixedtype == DWG_TYPE_DGNDEFINITION
                ? def->tio.object->tio.DGNDEFINITION
                : NULL;
      if (u->ins_pt.x == pt1.x && u->scale.x == 2.0 && u->scale.y == 2.0
          && u->angle == 0.5 && u->flag == 2 && u->contrast == 100
          && u->extrusion.z == 1.0 && _def
          && bit_eq_T (_def->filename, "test.dgn")
          && bit_eq_T (_def->name, "Default")
          && def->tio.object->num_reactors == 2)
        ok ("%s: 2 DGNUNDERLAY, 2 DGNDEFINITION", dwgfile);
      else
        fail ("%s: DGNUNDERLAY fields %f %f %u", dwgfile, u->ins_pt.x,
              u->scale.x, (unsigned)u->flag);
    }
  else
    fail ("%s: %u DGNUNDERLAY, %u DGNDEFINITION", dwgfile, num_objects (dgns),
          num_objects (dgndefs));
  if (num_objects (dwfs) == 1 && num_objects (dwfdefs) == 2
      && dwg_find_dictionary (dwg, "ACAD_DWFDEFINITIONS")
      && dwfs[0]->scale.x == 0.5 && bit_eq_T (dwfdefs[0]->filename, "test.dwf")
      && bit_eq_T (dwfdefs[0]->name, "Model")
      && bit_eq_T (dwfdefs[1]->name, "Sheet2"))
    ok ("%s: 1 DWFUNDERLAY, 2 DWFDEFINITION", dwgfile);
  else
    fail ("%s: %u DWFUNDERLAY, %u DWFDEFINITION", dwgfile, num_objects (dwfs),
          num_objects (dwfdefs));
  if (num_objects (tbls) == 1 && tbls[0]->block_owner
      && tbls[0]->block_owner->absolute_ref == mspace_ref->absolute_ref)
    {
      const Dwg_Object_SORTENTSTABLE *t = tbls[0];
      const Dwg_Object *ms = dwg_model_space_object (dwg);
      const Dwg_Object *xdic
          = ms && ms->tio.object->xdicobjhandle
                ? dwg_ref_object (dwg, ms->tio.object->xdicobjhandle)
                : NULL;
      // circle drawn first, with the lowest sort handle, line1 last
      if (t->num_ents == 5 && sortents_key (t, h_circle) == h_line1
          && sortents_key (t, h_line2) == h_line2
          && sortents_key (t, h_line1) == h_dwf && xdic
          && xdic->fixedtype == DWG_TYPE_DICTIONARY
          && dwg_find_dicthandle (dwg, ms->tio.object->xdicobjhandle,
                                  "ACAD_SORTENTS"))
        ok ("%s: SORTENTSTABLE draw order", dwgfile);
      else
        fail ("%s: SORTENTSTABLE %u entries", dwgfile, t->num_ents);
    }
  else
    fail ("%s: %u SORTENTSTABLE", dwgfile, num_objects (tbls));
  if (num_objects (scales) == 2 && dwg_find_dictionary (dwg, "ACAD_SCALELIST")
      && bit_eq_T (scales[1]->name, "1:2") && scales[1]->paper_units == 1.0
      && scales[1]->drawing_units == 2.0 && !scales[1]->is_unit_scale
      && scales[0]->is_unit_scale)
    ok ("%s: 2 SCALE in ACAD_SCALELIST", dwgfile);
  else
    fail ("%s: %u SCALE", dwgfile, num_objects (scales));
  if (num_objects (vstyles) == 1
      && dwg_find_dictionary (dwg, "ACAD_VISUALSTYLE")
      && bit_eq_T (vstyles[0]->description, "Custom1")
      && vstyles[0]->style_type == 10 && vstyles[0]->face_lighting_model == 2
      && vstyles[0]->edge_overhang == 6)
    ok ("%s: VISUALSTYLE in ACAD_VISUALSTYLE", dwgfile);
  else
    fail ("%s: %u VISUALSTYLE", dwgfile, num_objects (vstyles));
  free (dgns);
  free (dwfs);
  free (dgndefs);
  free (dwfdefs);
  free (tbls);
  free (scales);
  free (vstyles);
  dwg_free (dwg);
  free (dwg);
  if (!failed && (!debug || debug != -1))
    unlink (dwgfile);
  return failed;
}

/* The add API solids and a REGION in a r2018 DWG: their SAT is converted to
   the SAB of the AcDs section, and read back unchanged. Writing does not
   change the document: then written as r2000, the SATs are still there.
   The solids have the wires of the isolines of their curved faces, as
   AutoCAD writes them, also after reading them back. */
#define NUM_R2018_SOLIDS 15
/* the isolines with ISOLINES 4: lines, circles and arcs */
static const unsigned solid_wires[NUM_R2018_SOLIDS][3] = {
  { 0, 0, 0 }, // BOX: planar faces only
  { 0, 0, 0 }, // WEDGE
  { 0, 3, 4 }, // SPHERE: 3 parallels, 4 meridians
  { 0, 8, 0 }, // ring TORUS: 4 around the tube, 4 around the axis
  { 0, 4, 4 }, // spindle TORUS
  { 0, 0, 0 }, // PYRAMID
  { 0, 0, 0 }, // PYRAMID frustum
  { 4, 0, 0 }, // CONE: 4 lines to the apex
  { 4, 0, 0 }, // CYLINDER: 4 generator lines
  { 4, 0, 0 }, // ELLIPTICAL_CONE
  { 4, 0, 0 }, // ELLIPTICAL_CYLINDER
  { 0, 0, 0 }, // REGION
  { 4, 0, 0 }, // EXTRUDED_SOLID: the hole of the profile
  { 6, 0, 7 }, // REVOLVED_SOLID
  { 4, 0, 0 }, // EXTRUDED_PATH: the hole
};

static void
check_solid_wires (const char *when, const unsigned i,
                   const Dwg_Entity_3DSOLID *sol)
{
  unsigned k, types[4] = { 0, 0, 0, 0 }, markers = 0;
  const unsigned *want = solid_wires[i];
  for (k = 0; k < sol->num_wires; k++)
    {
      const Dwg_3DSOLID_wire *w = &sol->wires[k];
      if (w->type >= 1 && w->type <= 3)
        types[w->type]++;
      if (w->selection_marker < 0 && w->acis_index == -1)
        markers++;
    }
  if (sol->num_wires == want[0] + want[1] + want[2] && types[1] == want[0]
      && types[2] == want[1] && types[3] == want[2]
      && markers == sol->num_wires)
    ok ("%s solid %u: %u wires", when, i, sol->num_wires);
  else
    fail ("%s solid %u: %u wires, %u lines, %u circles, %u arcs, %u face "
          "markers",
          when, i, sol->num_wires, types[1], types[2], types[3], markers);
}

static int
test_add_solids_r2018 (void)
{
  const char *dwgfile = "add_solids_2018.dwg";
  const char *dwgfile2000 = "add_solids_2000.dwg";
  Dwg_Data *dwg = dwg_new_Document (R_2018, 0, tracelevel);
  Dwg_Object *mspace = dwg ? dwg_model_space_object (dwg) : NULL;
  Dwg_Object_BLOCK_HEADER *hdr;
  const dwg_point_3d pt = { 10.0, 10.0, 0.0 };
  const dwg_point_3d axis_pt = { 0.0, 0.0, 0.0 };
  const dwg_point_3d axis_dir = { 0.0, 1.0, 0.0 };
  const dwg_point_3d line_end = { 2.0, 1.0, 5.0 };
  Dwg_Entity_3DSOLID *solids[NUM_R2018_SOLIDS];
  BITCODE_RLL handles[NUM_R2018_SOLIDS];
  char *sats[NUM_R2018_SOLIDS];
  Dwg_Entity_REGION *region;
  Dwg_Entity_LINE *line;
  unsigned i, n = 0;
  int error;

  failed = 0;
  if (!mspace)
    {
      fail ("r2018 mspace");
      return 1;
    }
  hdr = mspace->tio.object->tio.BLOCK_HEADER;
  solids[n++] = dwg_add_BOX (hdr, &pt, NULL, 4.4, 2.0, 2.5);
  solids[n++] = dwg_add_WEDGE (hdr, &pt, NULL, 3.3, 2.4, 4.8);
  solids[n++] = dwg_add_SPHERE (hdr, &pt, NULL, 15.0);
  solids[n++] = dwg_add_TORUS (hdr, &pt, NULL, 19.0, 2.78);
  solids[n++] = dwg_add_TORUS (hdr, &pt, NULL, 5.0, 7.0); // spindle
  solids[n++] = dwg_add_PYRAMID (hdr, &pt, NULL, 4.5, 4, 2.0, 0.0);
  solids[n++] = dwg_add_PYRAMID (hdr, &pt, NULL, 4.5, 6, 2.0, 1.0);
  solids[n++] = dwg_add_CONE (hdr, &pt, NULL, 15.0, 5.0, 5.0, 0.0);
  solids[n++] = dwg_add_CYLINDER (hdr, &pt, NULL, 15.0, 5.0, 5.0, 5.0);
  solids[n++] = dwg_add_ELLIPTICAL_CONE (hdr, &pt, NULL, 5.0, 3.0, 15.0);
  solids[n++] = dwg_add_ELLIPTICAL_CYLINDER (hdr, &pt, NULL, 5.0, 3.0, 15.0);
  region = dwg_add_REGION (hdr, add_profile_sat);
  solids[n++] = region;
  line = dwg_add_LINE (hdr, &axis_pt, &line_end);
  // the objects may move with each add
  solids[n++] = dwg_add_EXTRUDED_SOLID (
      hdr, dwg_obj_generic_to_object (region, &error), 3.0, 0.1);
  solids[n++] = dwg_add_REVOLVED_SOLID (
      hdr, dwg_obj_generic_to_object (region, &error), &axis_pt, &axis_dir,
      1.5 * M_PI);
  solids[n++] = line ? dwg_add_EXTRUDED_PATH (
                           hdr, dwg_obj_generic_to_object (region, &error),
                           dwg_obj_generic_to_object (line, &error))
                     : NULL;
  for (i = 0; i < n; i++)
    {
      sats[i] = NULL;
      if (!solids[i] || !solids[i]->acis_data)
        {
          fail ("r2018 solid %u not added", i);
          handles[i] = 0;
          continue;
        }
      handles[i] = dwg_obj_generic_handlevalue (solids[i]);
      sats[i] = strdup ((char *)solids[i]->acis_data);
      check_solid_wires ("added", i, solids[i]);
    }
  unlink (dwgfile);
  unlink (dwgfile2000);
  error = dwg_write_file (dwgfile, dwg);
  if (error < DWG_ERR_CRITICAL)
    {
      // the same document again, as r2000
      dwg->header.version = R_2000;
      error = dwg_write_file (dwgfile2000, dwg);
    }
  dwg_free (dwg);
  if (error >= DWG_ERR_CRITICAL)
    fail ("write %s, %s: %x", dwgfile, dwgfile2000, error);
  else if (dwg_read_file (dwgfile2000, dwg) >= DWG_ERR_CRITICAL)
    fail ("read %s", dwgfile2000);
  else
    {
      for (i = 0; i < n; i++)
        {
          const Dwg_Object *obj
              = handles[i] ? dwg_resolve_handle (dwg, handles[i]) : NULL;
          const Dwg_Entity_3DSOLID *sol
              = obj && obj->supertype == DWG_SUPERTYPE_ENTITY
                    ? obj->tio.entity->tio._3DSOLID
                    : NULL;
          if (!sats[i])
            continue;
          if (sol && sol->version == 1 && sol->acis_data
              && !strcmp ((const char *)sol->acis_data, sats[i]))
            ok ("r2000 after r2018 %s %u: same SAT", obj->name, i);
          else
            fail ("r2000 after r2018 solid %u: SAT changed", i);
          if (sol)
            check_solid_wires ("r2000", i, sol);
        }
      dwg_free (dwg);
    }
  if (error >= DWG_ERR_CRITICAL)
    ;
  else if (dwg_read_file (dwgfile, dwg) >= DWG_ERR_CRITICAL)
    fail ("read %s", dwgfile);
  else
    {
      for (i = 0; i < n; i++)
        {
          const Dwg_Object *obj
              = handles[i] ? dwg_resolve_handle (dwg, handles[i]) : NULL;
          const unsigned char *data;
          BITCODE_RC *sab = NULL;
          BITCODE_BL size, sab_size;
          if (!sats[i])
            continue;
          if (obj && obj->supertype == DWG_SUPERTYPE_ENTITY)
            check_solid_wires ("r2018", i, obj->tio.entity->tio._3DSOLID);
          if (!obj || !dwg_obj_get_sab (obj, &data, &size))
            fail ("r2018 solid %u: no SAB", i);
          else if (dwg_convert_SAT_to_SAB (sats[i], &sab, &sab_size))
            fail ("r2018 solid %u: SAT not converted", i);
          else if (size == sab_size && !memcmp (data, sab, size))
            ok ("r2018 %s %u: SAB of %u bytes", obj->name, i, size);
          else
            fail ("r2018 %s %u: SAB of %u bytes, not %u", obj->name, i, size,
                  sab_size);
          free (sab);
        }
      dwg_free (dwg);
    }
  free (dwg);
  for (i = 0; i < n; i++)
    free (sats[i]);
  if (!failed && (!debug || debug != -1))
    {
      unlink (dwgfile);
      unlink (dwgfile2000);
    }
  return failed;
}

/* A WIPEOUT, a MESH cube and a cone HELIX, written as version, and read
   back. */
static int
test_add_wipeout_mesh_helix (const Dwg_Version_Type version,
                             const char *restrict dwgfile)
{
  const dwg_point_2d wpts[]
      = { { 0.0, 0.0 }, { 4.0, 0.0 }, { 4.0, 2.0 }, { 0.0, 2.0 } };
  const dwg_point_3d verts[]
      = { { 0.0, 0.0, 0.0 }, { 1.0, 0.0, 0.0 }, { 1.0, 1.0, 0.0 },
          { 0.0, 1.0, 0.0 }, { 0.0, 0.0, 1.0 }, { 1.0, 0.0, 1.0 },
          { 1.0, 1.0, 1.0 }, { 0.0, 1.0, 1.0 } };
  const BITCODE_BL faces[] = { 4, 0, 3, 2, 1, 4, 4, 5, 6, 7, 4, 0, 1, 5, 4,
                               4, 1, 2, 6, 5, 4, 2, 3, 7, 6, 4, 3, 0, 4, 7 };
  const dwg_point_3d axis_pt = { 1.0, 2.0, 0.0 };
  const dwg_point_3d start_pt = { 4.0, 2.0, 0.0 };
  Dwg_Data *dwg = dwg_new_Document (version, 0, tracelevel);
  Dwg_Object *mspace = dwg ? dwg_model_space_object (dwg) : NULL;
  Dwg_Object_BLOCK_HEADER *hdr;
  Dwg_Object_Ref *mspace_ref;
  Dwg_Entity_WIPEOUT **wipeouts;
  Dwg_Entity_MESH **meshes;
  Dwg_Entity_HELIX **helices;
  Dwg_Object_WIPEOUTVARIABLES **vars;
  int error;

  failed = 0;
  if (!mspace)
    {
      fail ("%s mspace", dwgfile);
      return 1;
    }
  hdr = mspace->tio.object->tio.BLOCK_HEADER;
  if (!dwg_add_WIPEOUT (hdr, 4, wpts))
    fail ("dwg_add_WIPEOUT");
  if (!dwg_add_MESH (hdr, 8, verts, 30, faces, 1))
    fail ("dwg_add_MESH");
  if (!dwg_add_HELIX (hdr, &axis_pt, &start_pt, 0.0, 1.5, 3.0, 0.5, 1, 1))
    fail ("dwg_add_HELIX");
  unlink (dwgfile);
  error = dwg_write_file (dwgfile, dwg);
  dwg_free (dwg);
  if (error >= DWG_ERR_CRITICAL)
    {
      fail ("write %s: %x", dwgfile, error);
      free (dwg);
      return 1;
    }
  error = dwg_read_file (dwgfile, dwg);
  if (error >= DWG_ERR_CRITICAL)
    {
      fail ("read %s: %x", dwgfile, error);
      free (dwg);
      return 1;
    }
  mspace_ref = dwg_model_space_ref (dwg);
  wipeouts = dwg_getall_WIPEOUT (mspace_ref);
  meshes = dwg_getall_MESH (mspace_ref);
  helices = dwg_getall_HELIX (mspace_ref);
  vars = dwg_getall_WIPEOUTVARIABLES (dwg);
  if (wipeouts && wipeouts[0] && !wipeouts[1])
    {
      const Dwg_Entity_WIPEOUT *w = wipeouts[0];
      if (w->num_clip_verts == 4 && w->clip_boundary_type == 2
          && w->origin.x == 0.0 && w->origin.y == 0.0 && w->uvec.x == 4.0
          && w->vvec.y == 4.0 && w->clip_verts[0].x == -0.5
          && w->clip_verts[0].y == 0.5 && w->clip_verts[2].x == 0.5
          && w->clip_verts[2].y == 0.0 && w->clip_verts[3].x == -0.5
          && w->clip_verts[3].y == 0.0)
        ok ("%s: WIPEOUT", dwgfile);
      else
        fail ("%s: WIPEOUT fields %u %f %f", dwgfile, w->num_clip_verts,
              w->uvec.x, w->num_clip_verts ? w->clip_verts[0].x : 0.0);
    }
  else
    fail ("%s: found no single WIPEOUT", dwgfile);
  if (vars && vars[0] && !vars[1] && vars[0]->display_frame == 1
      && dwg_find_dictionary (dwg, "ACAD_WIPEOUT_VARS"))
    ok ("%s: ACAD_WIPEOUT_VARS", dwgfile);
  else
    fail ("%s: no ACAD_WIPEOUT_VARS", dwgfile);
  if (meshes && meshes[0] && !meshes[1])
    {
      const Dwg_Entity_MESH *m = meshes[0];
      if (m->num_vertex == 8 && m->num_faces == 30 && m->num_edges == 12
          && m->num_crease == 12 && m->num_subdiv_vertex == 1 && m->dlevel == 2
          && m->vertex[6].z == 1.0 && !memcmp (m->faces, faces, sizeof (faces))
          && m->edges[0].idxfrom == 0 && m->edges[0].idxto == 3
          && m->edges[11].idxfrom == 3 && m->edges[11].idxto == 7)
        ok ("%s: MESH", dwgfile);
      else
        fail ("%s: MESH fields %u %u %u %u", dwgfile, m->num_vertex,
              m->num_faces, m->num_edges, m->num_crease);
    }
  else
    fail ("%s: found no single MESH", dwgfile);
  if (helices && helices[0] && !helices[1])
    {
      const Dwg_Entity_HELIX *h = helices[0];
      const Dwg_SPLINE_control_point *last
          = h->num_ctrl_pts ? &h->ctrl_pts[h->num_ctrl_pts - 1] : NULL;
      // 24 segments, ends 3 turns later at the top radius, 1.5 higher
      if (h->num_ctrl_pts == 50 && h->num_knots == 54 && h->degree == 3
          && h->ctrl_pts[0].x == 4.0 && h->ctrl_pts[0].y == 2.0
          && h->start_pt.x == 4.0 && h->radius == 1.5 && h->turns == 3.0
          && h->turn_height == 0.5 && h->handedness == 1
          && h->constraint_type == 1 && h->axis_vector.z == 1.0
          && fabs (last->x - 2.5) < 1e-9 && fabs (last->y - 2.0) < 1e-9
          && fabs (last->z - 1.5) < 1e-9
          && fabs (h->knots[53] - 6.0 * M_PI) < 1e-9
          // counter-clockwise
          && h->ctrl_pts[1].y > 2.0)
        ok ("%s: HELIX", dwgfile);
      else
        fail ("%s: HELIX fields %u %u %f", dwgfile, h->num_ctrl_pts,
              h->num_knots, h->radius);
    }
  else
    fail ("%s: found no single HELIX", dwgfile);
  free (wipeouts);
  free (meshes);
  free (helices);
  free (vars);
  dwg_free (dwg);
  free (dwg);
  if (!failed && (!debug || debug != -1))
    unlink (dwgfile);
  return failed;
}

/* Dynamic blocks: the versions to write and re-read */
static const Dwg_Version_Type dynblock_versions[]
    = { R_2018, R_2010, R_2007, R_2000 };
static const char *const dynblock_vnames[]
    = { "2018", "2010", "2007", "2000" };
#define NUM_DYNBLOCK_VERSIONS 4

/* The graph of the dynamic block name, and its block record */
static const Dwg_Object_EVALUATION_GRAPH *
dynblock_test_graph (Dwg_Data *restrict dwg, const char *restrict name,
                     Dwg_Object **restrict blkp)
{
  BITCODE_H ref = dwg_find_tablehandle (dwg, name, "BLOCK");
  Dwg_Object *blk = ref ? dwg_resolve_handle (dwg, ref->absolute_ref) : NULL;
  Dwg_Object *xd = blk && blk->tio.object->xdicobjhandle
                       ? dwg_resolve_handle (
                             dwg, blk->tio.object->xdicobjhandle->absolute_ref)
                       : NULL;
  const Dwg_Object_DICTIONARY *dict
      = xd && xd->fixedtype == DWG_TYPE_DICTIONARY
            ? xd->tio.object->tio.DICTIONARY
            : NULL;
  *blkp = blk;
  if (!dict || dict->numitems != 3)
    return NULL;
  for (BITCODE_BL i = 0; i < dict->numitems; i++)
    if (bit_eq_T (dict->texts[i], "ACAD_ENHANCEDBLOCK"))
      {
        Dwg_Object *g
            = dwg_resolve_handle (dwg, dict->itemhandles[i]->absolute_ref);
        return g && g->fixedtype == DWG_TYPE_EVALUATION_GRAPH
                   ? g->tio.object->tio.EVALUATION_GRAPH
                   : NULL;
      }
  return NULL;
}

/* The handles of the first max entities of a block (r2004+ entities[],
   else the entity chain). Returns their number. */
static BITCODE_BL
dynblock_test_entities (Dwg_Object *restrict blk, BITCODE_RLL *restrict hdls,
                        const BITCODE_BL max)
{
  const Dwg_Object_BLOCK_HEADER *hdr = blk->tio.object->tio.BLOCK_HEADER;
  BITCODE_BL n = 0;
  if (hdr->num_owned)
    {
      for (; n < hdr->num_owned && n < max; n++)
        hdls[n] = hdr->entities[n]->absolute_ref;
      return hdr->num_owned;
    }
  for (Dwg_Object *ent = get_first_owned_entity (blk); ent;
       ent = get_next_owned_entity (blk, ent), n++)
    if (n < max)
      hdls[n] = ent->handle.value;
  return n;
}

/* The element object of node i */
static Dwg_Object *
dynblock_test_node (Dwg_Data *restrict dwg,
                    const Dwg_Object_EVALUATION_GRAPH *restrict graph,
                    const BITCODE_BL i)
{
  return i < graph->num_nodes && graph->nodes[i].evalexpr
             ? dwg_resolve_handle (dwg, graph->nodes[i].evalexpr->absolute_ref)
             : NULL;
}

/* Check the nodes (types, expr ids 1..n, owner, in/out edge lists) and the
   edges {src, dst, count, 5 links} of a graph */
static int
dynblock_check_graph (Dwg_Data *restrict dwg, const char *restrict what,
                      const Dwg_Object_EVALUATION_GRAPH *restrict graph,
                      const BITCODE_BL num_nodes,
                      const Dwg_Object_Type *restrict types,
                      const int (*nodes)[4], const BITCODE_BL num_edges,
                      const int (*edges)[8])
{
  int bad = 0;
  const BITCODE_RLL ghdl = dwg_obj_generic_handlevalue ((void *)graph);
  if (graph->num_nodes != num_nodes || graph->num_edges != num_edges
      || graph->first_nodeid != (BITCODE_BLd)num_nodes
      || graph->first_nodeid_copy != (BITCODE_BLd)num_nodes)
    {
      fail ("%s: graph %u nodes, %u edges, ids %d %d", what, graph->num_nodes,
            graph->num_edges, graph->first_nodeid, graph->first_nodeid_copy);
      return 1;
    }
  for (BITCODE_BL i = 0; i < num_nodes; i++)
    {
      const Dwg_EVAL_Node *n = &graph->nodes[i];
      const Dwg_Object *o = dynblock_test_node (dwg, graph, i);
      if (n->id != i || n->edge_flags != 32 || n->nextid != (BITCODE_BLd)i + 1
          || !o || o->fixedtype != types[i]
          || o->tio.object->tio.BLOCKGRIPLOCATIONCOMPONENT->evalexpr.nodeid
                 != i + 1
          || !o->tio.object->ownerhandle
          || o->tio.object->ownerhandle->absolute_ref != ghdl
          || n->node[0] != nodes[i][0] || n->node[1] != nodes[i][1]
          || n->node[2] != nodes[i][2] || n->node[3] != nodes[i][3])
        {
          fail ("%s: node %u %s id %u nextid %d [%d %d %d %d]", what, i,
                o ? o->name : "?", n->id, n->nextid, n->node[0], n->node[1],
                n->node[2], n->node[3]);
          bad++;
        }
    }
  for (BITCODE_BL i = 0; i < num_edges; i++)
    {
      const Dwg_EVAL_Edge *e = &graph->edges[i];
      int linkbad = 0;
      for (int j = 0; j < 5; j++)
        if (e->out_edge[j] != edges[i][3 + j])
          linkbad++;
      if (e->id != i || e->nextid != 0 || e->source_node != edges[i][0]
          || e->destination_node != edges[i][1]
          || e->incoming_edge != edges[i][2] || linkbad)
        {
          fail ("%s: edge %u %d->%d (%d) [%d %d %d %d %d]", what, i,
                e->source_node, e->destination_node, e->incoming_edge,
                e->out_edge[0], e->out_edge[1], e->out_edge[2], e->out_edge[3],
                e->out_edge[4]);
          bad++;
        }
    }
  if (!bad)
    ok ("%s: graph %u nodes, %u edges", what, num_nodes, num_edges);
  return bad;
}

/* The AcDbBlockRepETag xdata 1070 1, 1071 value [, 1005 own handle] */
static int
dynblock_check_etag (Dwg_Data *restrict dwg, const char *restrict what,
                     const Dwg_Object *restrict obj, const BITCODE_BL value)
{
  BITCODE_H appid = dwg_find_tablehandle (dwg, "AcDbBlockRepETag", "APPID");
  const int is_ent = obj->supertype == DWG_SUPERTYPE_ENTITY;
  const Dwg_Eed *eed = is_ent ? obj->tio.entity->eed : obj->tio.object->eed;
  const BITCODE_BL num_eed
      = is_ent ? obj->tio.entity->num_eed : obj->tio.object->num_eed;
  for (BITCODE_BL i = 0; appid && i < num_eed; i++)
    if (eed[i].size && eed[i].handle.value == appid->absolute_ref)
      {
        if (i + 2 + is_ent <= num_eed && eed[i].data && eed[i].data->code == 70
            && eed[i].data->u.eed_70.rs == 1 && eed[i + 1].data
            && eed[i + 1].data->code == 71
            && eed[i + 1].data->u.eed_71.rl == value
            && (!is_ent
                || (eed[i + 2].data && eed[i + 2].data->code == 5
                    && eed[i + 2].data->u.eed_5.entity == obj->handle.value)))
          return 0;
        break;
      }
  fail ("%s: %s " FORMAT_HV " AcDbBlockRepETag %u", what, obj->name,
        obj->handle.value, value);
  return 1;
}

static int
dynblock_check_conn (const char *restrict what, const char *restrict field,
                     const BITCODE_BL code, const BITCODE_T name,
                     const BITCODE_BL want_code, const char *restrict want)
{
  if (code == want_code && bit_eq_T (name, want))
    return 0;
  fail ("%s: %s %u %s", what, field, code, want);
  return 1;
}

/* (a): block with a rectangle LWPOLYLINE and a LINE, a linear parameter
   with 2 grips, a stretch action on its end point and a move action. */
static int
check_dynblock_linear (Dwg_Data *restrict dwg, const char *restrict what)
{
  static const Dwg_Object_Type types[] = { DWG_TYPE_BLOCKLINEARPARAMETER,
                                           DWG_TYPE_BLOCKLINEARGRIP,
                                           DWG_TYPE_BLOCKGRIPLOCATIONCOMPONENT,
                                           DWG_TYPE_BLOCKGRIPLOCATIONCOMPONENT,
                                           DWG_TYPE_BLOCKLINEARGRIP,
                                           DWG_TYPE_BLOCKGRIPLOCATIONCOMPONENT,
                                           DWG_TYPE_BLOCKGRIPLOCATIONCOMPONENT,
                                           DWG_TYPE_BLOCKSTRETCHACTION,
                                           DWG_TYPE_BLOCKMOVEACTION };
  // first_in, last_in, first_out, last_out
  static const int nodes[][4]
      = { { 2, 5, 0, 7 },   { -1, -1, 2, 2 }, { 0, 0, -1, -1 },
          { 1, 1, -1, -1 }, { -1, -1, 5, 5 }, { 3, 3, -1, -1 },
          { 4, 4, -1, -1 }, { 6, 8, -1, -1 }, { 7, 7, 8, 8 } };
  // src, dst, count, prev_in, next_in, prev_out, next_out, -1
  static const int edges[][8]
      = { { 0, 2, 1, -1, -1, -1, 1, -1 }, { 0, 3, 1, -1, -1, 0, 3, -1 },
          { 1, 0, 2, -1, 5, -1, -1, -1 }, { 0, 5, 1, -1, -1, 1, 4, -1 },
          { 0, 6, 1, -1, -1, 3, 6, -1 },  { 4, 0, 2, 2, -1, -1, -1, -1 },
          { 0, 7, 2, -1, 8, 4, 7, -1 },   { 0, 8, 2, -1, -1, 6, -1, -1 },
          { 8, 7, 1, 6, -1, -1, -1, -1 } };
  static const char *const comps[]
      = { "UpdatedEndX", "UpdatedEndY", "UpdatedBaseX", "UpdatedBaseY" };
  Dwg_Object *blk, *o;
  const Dwg_Object_EVALUATION_GRAPH *graph
      = dynblock_test_graph (dwg, "DynLinear", &blk);
  const Dwg_Object_BLOCKLINEARPARAMETER *param;
  const Dwg_Object_BLOCKLINEARGRIP *grip;
  const Dwg_Object_BLOCKSTRETCHACTION *stretch;
  const Dwg_Object_BLOCKMOVEACTION *move;
  BITCODE_RLL hdls[2];
  BITCODE_BL nents;
  int bad;

  if (!graph)
    {
      fail ("%s: no DynLinear ACAD_EVALUATION_GRAPH", what);
      return 1;
    }
  bad = dynblock_check_graph (dwg, what, graph, 9, types, nodes, 9, edges);
  if (bad)
    return bad;
  nents = dynblock_test_entities (blk, hdls, 2);
  if (nents != 2)
    {
      fail ("%s: DynLinear %u entities", what, nents);
      return 1;
    }
  bad += dynblock_check_etag (dwg, what, blk, 2);
  for (BITCODE_BL i = 0; i < 2; i++)
    {
      bad += dynblock_check_etag (dwg, what, dwg_resolve_handle (dwg, hdls[i]),
                                  i);
    }

  o = dynblock_test_node (dwg, graph, 0);
  param = o->tio.object->tio.BLOCKLINEARPARAMETER;
  if (!bit_eq_T (param->name, "Linear")
      || !bit_eq_T (param->distance_name, "Length") || param->distance != -5.0
      || param->def_basept.x != 0.0 || param->def_endpt.x != 30.0
      || param->def_endpt.y != 0.0 || !param->show_properties
      || param->chain_actions || param->evalexpr.major != 33
      || param->be_major != 33 || param->be_minor != 29 || !param->prop_states
      || param->prop_states[0] != 5 || param->prop_states[1] != 2
      || param->prop_states[2] || param->prop_states[3]
      || param->prop1.num_connections != 1 || param->prop2.num_connections != 1
      || param->prop3.num_connections != 1 || param->prop4.num_connections != 1
      || dynblock_check_conn (what, "prop1", param->prop1.connections[0].code,
                              param->prop1.connections[0].name, 5,
                              "DisplacementX")
      || dynblock_check_conn (what, "prop2", param->prop2.connections[0].code,
                              param->prop2.connections[0].name, 5,
                              "DisplacementY")
      || dynblock_check_conn (what, "prop3", param->prop3.connections[0].code,
                              param->prop3.connections[0].name, 2,
                              "DisplacementX")
      || dynblock_check_conn (what, "prop4", param->prop4.connections[0].code,
                              param->prop4.connections[0].name, 2,
                              "DisplacementY")
      || param->value_set.flags != 8 || param->value_set.num_valuelist != 3
      || param->value_set.valuelist[0] != 20.0
      || param->value_set.valuelist[2] != 40.0)
    {
      fail ("%s: BLOCKLINEARPARAMETER fields", what);
      bad++;
    }
  for (BITCODE_BL i = 1; i <= 4; i += 3)
    {
      const double x = i == 1 ? 30.0 : 0.0;
      o = dynblock_test_node (dwg, graph, i);
      grip = o->tio.object->tio.BLOCKLINEARGRIP;
      if (!bit_eq_T (grip->name, i == 1 ? "End Grip" : "Base Grip")
          || grip->bg_bl91 != i + 2 || grip->bg_bl92 != i + 3
          || grip->bg_location.x != x || grip->bg_insert_cycling
          || grip->bg_insert_cycling_weight != -1
          || grip->orientation.x != (i == 1 ? 30.0 : -30.0))
        {
          fail ("%s: BLOCKLINEARGRIP %u fields", what, i);
          bad++;
        }
    }
  for (BITCODE_BL i = 0; i < 4; i++)
    {
      const Dwg_Object_BLOCKGRIPLOCATIONCOMPONENT *comp;
      o = dynblock_test_node (dwg, graph, i < 2 ? i + 2 : i + 3);
      comp = o->tio.object->tio.BLOCKGRIPLOCATIONCOMPONENT;
      if (comp->grip_type != 1 || !bit_eq_T (comp->grip_expr, comps[i])
          || comp->evalexpr.value_code != -9999)
        {
          fail ("%s: BLOCKGRIPLOCATIONCOMPONENT %s", what, comps[i]);
          bad++;
        }
    }
  o = dynblock_test_node (dwg, graph, 7);
  stretch = o->tio.object->tio.BLOCKSTRETCHACTION;
  if (!bit_eq_T (stretch->name, "Stretch") || stretch->num_actions
      || stretch->num_deps != 3 || stretch->deps[0]->absolute_ref != hdls[0]
      || stretch->deps[1]->absolute_ref != hdls[1]
      || stretch->deps[2]->absolute_ref
             != graph->nodes[1].evalexpr->absolute_ref
      || stretch->display_location.x != 40.0
      || dynblock_check_conn (what, "stretch", stretch->conn_pts[0].code,
                              stretch->conn_pts[0].name, 1, "EndXDelta")
      || dynblock_check_conn (what, "stretch", stretch->conn_pts[1].code,
                              stretch->conn_pts[1].name, 1, "EndYDelta")
      || stretch->num_pts != 2 || stretch->pts[0].x != 25.0
      || stretch->pts[1].y != 12.0 || stretch->num_hdls != 2
      || stretch->hdls[0].hdl->absolute_ref != hdls[0]
      || stretch->hdls[0].num_indexes != 2 || stretch->hdls[0].indexes[0] != 1
      || stretch->hdls[0].indexes[1] != 2
      || stretch->hdls[1].hdl->absolute_ref != hdls[1]
      || stretch->hdls[1].num_indexes != 1 || stretch->hdls[1].indexes[0] != 1
      || stretch->num_codes || stretch->distance_multiplier != 1.0)
    {
      fail ("%s: BLOCKSTRETCHACTION fields", what);
      bad++;
    }
  o = dynblock_test_node (dwg, graph, 8);
  move = o->tio.object->tio.BLOCKMOVEACTION;
  if (!bit_eq_T (move->name, "Move") || move->num_actions != 1
      || move->actions[0] != 8 || move->num_deps != 2
      || move->deps[0]->absolute_ref != hdls[1]
      || move->deps[1]->absolute_ref != graph->nodes[7].evalexpr->absolute_ref
      || move->display_location.y != -5.0
      || dynblock_check_conn (what, "move", move->conn_pts[0].code,
                              move->conn_pts[0].name, 1, "EndXDelta")
      || dynblock_check_conn (what, "move", move->conn_pts[1].code,
                              move->conn_pts[1].name, 1, "EndYDelta")
      || move->distance_multiplier != 1.0)
    {
      fail ("%s: BLOCKMOVEACTION fields", what);
      bad++;
    }
  if (!bad)
    ok ("%s: DynLinear elements", what);
  return bad;
}

/* (b): block with a CIRCLE, a LINE and an ARC, and a visibility parameter
   with the states Circle {circle, line} and Arc {arc, line}, Arc current. */
static int
check_dynblock_visibility (Dwg_Data *restrict dwg, const char *restrict what)
{
  static const Dwg_Object_Type types[]
      = { DWG_TYPE_BLOCKVISIBILITYPARAMETER, DWG_TYPE_BLOCKVISIBILITYGRIP,
          DWG_TYPE_BLOCKGRIPLOCATIONCOMPONENT,
          DWG_TYPE_BLOCKGRIPLOCATIONCOMPONENT };
  static const int nodes[][4] = {
    { 0, 0, 1, 2 }, { -1, -1, 0, 0 }, { 1, 1, -1, -1 }, { 2, 2, -1, -1 }
  };
  static const int edges[][8] = { { 1, 0, 1, -1, -1, -1, -1, -1 },
                                  { 0, 2, 1, -1, -1, -1, 2, -1 },
                                  { 0, 3, 1, -1, -1, 1, -1, -1 } };
  Dwg_Object *blk, *o;
  const Dwg_Object_EVALUATION_GRAPH *graph
      = dynblock_test_graph (dwg, "DynVis", &blk);
  const Dwg_Object_BLOCKVISIBILITYPARAMETER *vis;
  const Dwg_Object_BLOCKVISIBILITYGRIP *grip;
  BITCODE_RLL hdls[3];
  BITCODE_BL nents;
  int bad;

  if (!graph)
    {
      fail ("%s: no DynVis ACAD_EVALUATION_GRAPH", what);
      return 1;
    }
  bad = dynblock_check_graph (dwg, what, graph, 4, types, nodes, 3, edges);
  if (bad)
    return bad;
  nents = dynblock_test_entities (blk, hdls, 3);
  if (nents != 3)
    {
      fail ("%s: DynVis %u entities", what, nents);
      return 1;
    }
  bad += dynblock_check_etag (dwg, what, blk, 3);
  for (BITCODE_BL i = 0; i < 3; i++)
    {
      const Dwg_Object *ent = dwg_resolve_handle (dwg, hdls[i]);
      bad += dynblock_check_etag (dwg, what, ent, i);
      // circle invisible in the current state Arc
      if (ent->tio.entity->invisible != (i == 0 ? 1 : 0))
        {
          fail ("%s: %s invisible %d", what, ent->name,
                ent->tio.entity->invisible);
          bad++;
        }
    }
  o = dynblock_test_node (dwg, graph, 0);
  vis = o->tio.object->tio.BLOCKVISIBILITYPARAMETER;
  if (!bit_eq_T (vis->name, "Visibility State")
      || !bit_eq_T (vis->blockvisi_name, "Shape") || !vis->is_initialized
      || vis->next_nodeid != 2 || vis->def_pt.y != 8.0 || vis->cur_state != 1
      || vis->num_blocks != 3 || vis->blocks[0]->absolute_ref != hdls[0]
      || vis->blocks[1]->absolute_ref != hdls[1]
      || vis->blocks[2]->absolute_ref != hdls[2] || vis->num_states != 2
      || !bit_eq_T (vis->states[0].name, "Circle")
      || !bit_eq_T (vis->states[1].name, "Arc")
      || vis->states[0].num_blocks != 2
      || vis->states[0].blocks[0]->absolute_ref != hdls[0]
      || vis->states[1].num_blocks != 2
      || vis->states[1].blocks[0]->absolute_ref != hdls[2]
      || vis->states[0].num_params || vis->states[1].num_params)
    {
      fail ("%s: BLOCKVISIBILITYPARAMETER fields", what);
      bad++;
    }
  o = dynblock_test_node (dwg, graph, 1);
  grip = o->tio.object->tio.BLOCKVISIBILITYGRIP;
  if (!bit_eq_T (grip->name, "Grip") || grip->bg_bl91 != 3
      || grip->bg_bl92 != 4 || grip->bg_location.y != 8.0)
    {
      fail ("%s: BLOCKVISIBILITYGRIP fields", what);
      bad++;
    }
  for (BITCODE_BL i = 2; i < 4; i++)
    {
      const Dwg_Object_BLOCKGRIPLOCATIONCOMPONENT *comp;
      o = dynblock_test_node (dwg, graph, i);
      comp = o->tio.object->tio.BLOCKGRIPLOCATIONCOMPONENT;
      if (comp->grip_type != 1
          || !bit_eq_T (comp->grip_expr, i == 2 ? "UpdatedX" : "UpdatedY"))
        {
          fail ("%s: BLOCKGRIPLOCATIONCOMPONENT %u", what, i);
          bad++;
        }
    }
  if (!bad)
    ok ("%s: DynVis elements", what);
  return bad;
}

/* Writes the document as r2018, r2010, r2007 and r2000, re-reads each file
   and checks it */
static int
dynblock_roundtrip (Dwg_Data *restrict dwg, const char *restrict base,
                    int (*check) (Dwg_Data *restrict, const char *restrict))
{
  char files[NUM_DYNBLOCK_VERSIONS][64];
  int error = 0;
  for (int v = 0; v < NUM_DYNBLOCK_VERSIONS; v++)
    {
      snprintf (files[v], sizeof (files[v]), "%s_%s.dwg", base,
                dynblock_vnames[v]);
      unlink (files[v]);
      dwg->header.version = dynblock_versions[v];
      error = dwg_write_file (files[v], dwg);
      if (error >= DWG_ERR_CRITICAL)
        {
          fail ("write %s: 0x%x", files[v], error);
          files[v][0] = '\0';
        }
    }
  dwg_free (dwg);
  for (int v = 0; v < NUM_DYNBLOCK_VERSIONS; v++)
    {
      if (!files[v][0])
        continue;
      memset (dwg, 0, sizeof (Dwg_Data));
      dwg->opts = tracelevel;
      error = dwg_read_file (files[v], dwg);
      if (error >= DWG_ERR_CRITICAL)
        fail ("read %s: 0x%x", files[v], error);
      else
        check (dwg, files[v]);
      dwg_free (dwg);
    }
  free (dwg);
  for (int v = 0; v < NUM_DYNBLOCK_VERSIONS; v++)
    if (files[v][0] && !failed && !debug)
      unlink (files[v]);
  return failed;
}

static int
test_add_dynblock_linear (void)
{
  Dwg_Data *dwg = dwg_new_Document (R_2018, 0, tracelevel);
  Dwg_Object *mspace = dwg ? dwg_model_space_object (dwg) : NULL;
  Dwg_Object_BLOCK_HEADER *hdr, *blk;
  Dwg_Entity_LWPOLYLINE *pline;
  Dwg_Entity_LINE *line;
  Dwg_Object_BLOCKLINEARPARAMETER *param;
  Dwg_Object_BLOCKSTRETCHACTION *stretch;
  Dwg_Object_BLOCKMOVEACTION *move;
  const Dwg_Object_EVALUATION_GRAPH *graph;
  Dwg_Object *blkobj;
  const dwg_point_2d rect[4]
      = { { 0.0, 0.0 }, { 30.0, 0.0 }, { 30.0, 10.0 }, { 0.0, 10.0 } };
  const dwg_point_3d base_pt = { 0.0, 0.0, 0.0 }, end_pt = { 30.0, 0.0, 0.0 };
  const dwg_point_3d l1 = { 0.0, 5.0, 0.0 }, l2 = { 30.0, 5.0, 0.0 };
  const dwg_point_3d ins_pt = { 100.0, 100.0, 0.0 };
  const dwg_point_3d disp1 = { 40.0, 0.0, 0.0 }, disp2 = { 40.0, -5.0, 0.0 };
  const dwg_point_2d f1 = { 25.0, -2.0 }, f2 = { 35.0, 12.0 };
  const double values[3] = { 20.0, 30.0, 40.0 };
  const Dwg_Object *ents[3];
  int error;

  failed = 0;
  if (!mspace)
    {
      fail ("dynblock mspace");
      return 1;
    }
  hdr = mspace->tio.object->tio.BLOCK_HEADER;
  blk = dwg_add_BLOCK_HEADER (dwg, "DynLinear");
  dwg_add_BLOCK (blk, "DynLinear");
  pline = dwg_add_LWPOLYLINE (blk, 4, rect);
  pline->flag |= 512; // closed
  line = dwg_add_LINE (blk, &l1, &l2);
  dwg_add_ENDBLK (blk);
  param = dwg_add_BLOCKLINEARPARAMETER (blk, "Length", &base_pt, &end_pt, -5.0,
                                        2);
  if (!param)
    {
      fail ("dwg_add_BLOCKLINEARPARAMETER");
      return 1;
    }
  if (dwg_set_BLOCKLINEARPARAMETER_valueset (param, 8, 0.0, 0.0, 0.0, 3,
                                             values))
    fail ("dwg_set_BLOCKLINEARPARAMETER_valueset");
  graph = dynblock_test_graph (dwg, "DynLinear", &blkobj);
  // the objects move with each add: get them right before
  ents[0] = dwg_obj_generic_to_object (pline, &error);
  ents[1] = dwg_obj_generic_to_object (line, &error);
  ents[2] = dwg_resolve_handle (dwg, graph->nodes[1].evalexpr->absolute_ref);
  stretch = dwg_add_BLOCKSTRETCHACTION (
      dwg_obj_generic_to_object (param, &error), 1, &f1, &f2, 3, ents, &disp1);
  if (!stretch)
    {
      fail ("dwg_add_BLOCKSTRETCHACTION");
      return 1;
    }
  ents[0] = dwg_obj_generic_to_object (line, &error);
  ents[1] = dwg_obj_generic_to_object (stretch, &error);
  move = dwg_add_BLOCKMOVEACTION (dwg_obj_generic_to_object (param, &error), 1,
                                  2, ents, &disp2);
  if (!move)
    {
      fail ("dwg_add_BLOCKMOVEACTION");
      return 1;
    }
  if (dwg_add_dynblock (blk) != graph)
    fail ("dwg_add_dynblock not idempotent");
  dwg_add_INSERT (hdr, &ins_pt, "DynLinear", 1.0, 1.0, 1.0, 0.0);
  check_dynblock_linear (dwg, "dynblock_linear");
  return dynblock_roundtrip (dwg, "add_dynblock_linear",
                             check_dynblock_linear);
}

static int
test_add_dynblock_visibility (void)
{
  Dwg_Data *dwg = dwg_new_Document (R_2018, 0, tracelevel);
  Dwg_Object *mspace = dwg ? dwg_model_space_object (dwg) : NULL;
  Dwg_Object_BLOCK_HEADER *hdr, *blk;
  Dwg_Entity_CIRCLE *circle;
  Dwg_Entity_LINE *line;
  Dwg_Entity_ARC *arc;
  Dwg_Object_BLOCKVISIBILITYPARAMETER *vis;
  const dwg_point_3d center = { 0.0, 0.0, 0.0 }, pt = { 0.0, 8.0, 0.0 };
  const dwg_point_3d l1 = { -5.0, 0.0, 0.0 }, l2 = { 5.0, 0.0, 0.0 };
  const dwg_point_3d ins_pt = { 100.0, 50.0, 0.0 };
  const Dwg_Object *ents[2];
  int error;

  failed = 0;
  if (!mspace)
    {
      fail ("dynblock mspace");
      return 1;
    }
  hdr = mspace->tio.object->tio.BLOCK_HEADER;
  blk = dwg_add_BLOCK_HEADER (dwg, "DynVis");
  dwg_add_BLOCK (blk, "DynVis");
  circle = dwg_add_CIRCLE (blk, &center, 5.0);
  line = dwg_add_LINE (blk, &l1, &l2);
  arc = dwg_add_ARC (blk, &center, 5.0, 0.0, M_PI);
  dwg_add_ENDBLK (blk);
  vis = dwg_add_BLOCKVISIBILITYPARAMETER (blk, "Shape", &pt);
  if (!vis)
    {
      fail ("dwg_add_BLOCKVISIBILITYPARAMETER");
      return 1;
    }
  ents[0] = dwg_obj_generic_to_object (circle, &error);
  ents[1] = dwg_obj_generic_to_object (line, &error);
  if (dwg_add_BLOCKVISIBILITYPARAMETER_state (vis, "Circle", 2, ents))
    fail ("dwg_add_BLOCKVISIBILITYPARAMETER_state Circle");
  ents[0] = dwg_obj_generic_to_object (arc, &error);
  if (dwg_add_BLOCKVISIBILITYPARAMETER_state (vis, "Arc", 2, ents))
    fail ("dwg_add_BLOCKVISIBILITYPARAMETER_state Arc");
  if (!dwg_add_BLOCKVISIBILITYPARAMETER_state (vis, "Arc", 2, ents))
    fail ("dwg_add_BLOCKVISIBILITYPARAMETER_state duplicate Arc");
  if (!arc->parent->invisible || circle->parent->invisible)
    fail ("first state Circle not current");
  if (dwg_set_BLOCKVISIBILITYPARAMETER_current (vis, "Arc"))
    fail ("dwg_set_BLOCKVISIBILITYPARAMETER_current Arc");
  dwg_add_INSERT (hdr, &ins_pt, "DynVis", 1.0, 1.0, 1.0, 0.0);
  check_dynblock_visibility (dwg, "dynblock_visibility");
  return dynblock_roundtrip (dwg, "add_dynblock_vis",
                             check_dynblock_visibility);
}

/* The item handle of key in the DICTIONARY hdl, which must be owned by
   owner (with owner as reactor if reactor), or 0 */
static BITCODE_RLL
dynblock_test_dict_item (Dwg_Data *restrict dwg, const char *restrict what,
                         const BITCODE_RLL hdl, const BITCODE_RLL owner,
                         const int reactor, const BITCODE_BL numitems,
                         const char *restrict key)
{
  const Dwg_Object *o = hdl ? dwg_resolve_handle (dwg, hdl) : NULL;
  const Dwg_Object_DICTIONARY *dict;
  if (!o || o->fixedtype != DWG_TYPE_DICTIONARY || !o->tio.object->ownerhandle
      || o->tio.object->ownerhandle->absolute_ref != owner
      || (reactor
          && (o->tio.object->num_reactors != 1
              || o->tio.object->reactors[0]->absolute_ref != owner))
      || (!reactor && o->tio.object->num_reactors))
    {
      fail ("%s: DICTIONARY " FORMAT_HV " of %s owner", what, hdl, key);
      return 0;
    }
  dict = o->tio.object->tio.DICTIONARY;
  if (dict->numitems != numitems || !dict->is_hardowner || !dict->cloning)
    {
      fail ("%s: DICTIONARY of %s %u items", what, key, dict->numitems);
      return 0;
    }
  for (BITCODE_BL i = 0; i < dict->numitems; i++)
    if (bit_eq_T (dict->texts[i], key))
      return dict->itemhandles[i]->absolute_ref;
  fail ("%s: no DICTIONARY item %s", what, key);
  return 0;
}

/* The ACAD_ENHANCEDBLOCKDATA XRECORD of an element: 1071 a, 1071 b, 70 25,
   70 104, then the points of pts (or a double with num_pts -1), and the
   string str. */
static int
dynblock_test_xrecord (Dwg_Data *restrict dwg, const char *restrict what,
                       const BITCODE_RLL hdl, const BITCODE_RLL owner,
                       const BITCODE_BL a, const BITCODE_BL b,
                       const int num_pts, const BITCODE_3DPOINT *pts,
                       const char *restrict str)
{
  const Dwg_Object *o = dwg_resolve_handle (dwg, hdl);
  const Dwg_Object_XRECORD *xr;
  const Dwg_Resbuf *rb;
  int bad = 0;
  if (!o || o->fixedtype != DWG_TYPE_XRECORD || !o->tio.object->ownerhandle
      || o->tio.object->ownerhandle->absolute_ref != owner
      || o->tio.object->num_reactors != 1
      || o->tio.object->reactors[0]->absolute_ref != owner)
    {
      fail ("%s: XRECORD " FORMAT_HV, what, hdl);
      return 1;
    }
  xr = o->tio.object->tio.XRECORD;
  rb = xr->xdata;
  if (!rb || rb->type != 1071 || (BITCODE_BL)rb->value.i32 != a
      || !(rb = rb->nextrb) || rb->type != 1071
      || (BITCODE_BL)rb->value.i32 != b || !(rb = rb->nextrb) || rb->type != 70
      || rb->value.i16 != 25 || !(rb = rb->nextrb) || rb->type != 70
      || rb->value.i16 != 104)
    bad++;
  for (int i = 0; !bad && i < num_pts; i++)
    if (!(rb = rb->nextrb) || rb->type != 10 || rb->value.pt[0] != pts[i].x
        || rb->value.pt[1] != pts[i].y || rb->value.pt[2] != pts[i].z)
      bad++;
  if (!bad && num_pts < 0
      && (!(rb = rb->nextrb) || rb->type != 40 || rb->value.dbl != pts[0].x))
    bad++;
  if (!bad && str)
    {
      if (!(rb = rb->nextrb) || rb->type != 1)
        bad++;
      else if (rb->value.str.is_tu)
        {
          char *u8
              = bit_TU_to_utf8_len (rb->value.str.u.wdata, rb->value.str.size);
          if (!u8 || strcmp (u8, str))
            bad++;
          free (u8);
        }
      else if (rb->value.str.size != strlen (str)
               || memcmp (rb->value.str.u.data, str, rb->value.str.size))
        bad++;
    }
  if (!bad && rb->nextrb)
    bad++;
  if (bad)
    fail ("%s: XRECORD " FORMAT_HV " %u %u", what, hdl, a, b);
  return bad;
}

/* (c): INSERTs of a dynamic block with a LINE, CIRCLE, ARC, LWPOLYLINE,
   TEXT and SOLID, a linear parameter with a stretch action, and a
   visibility parameter with the states Round {line, circle, arc, text}
   (current) and Square {line, lwpolyline, solid, text}. At x=100 the
   default INSERT, at 200 set to Square, at 300 to Square and back to
   Round. */
static int
check_dynblock_insert (Dwg_Data *restrict dwg, const char *restrict what)
{
  static const Dwg_Object_Type types[]
      = { DWG_TYPE_LINE,       DWG_TYPE_CIRCLE, DWG_TYPE_ARC,
          DWG_TYPE_LWPOLYLINE, DWG_TYPE_TEXT,   DWG_TYPE_SOLID };
  static const BITCODE_B round_inv[] = { 0, 0, 0, 1, 0, 1 };
  static const BITCODE_B square_inv[] = { 0, 1, 1, 0, 0, 0 };
  Dwg_Object *blk, *ins[3] = { NULL, NULL, NULL };
  const Dwg_Object_EVALUATION_GRAPH *graph
      = dynblock_test_graph (dwg, "DynVisI", &blk);
  const Dwg_Object_BLOCK_HEADER *def;
  BITCODE_RLL defhdl, hdls[6];
  BITCODE_H btag;
  int bad = 0;

  if (!graph)
    {
      fail ("%s: no DynVisI ACAD_EVALUATION_GRAPH", what);
      return 1;
    }
  def = blk->tio.object->tio.BLOCK_HEADER;
  defhdl = blk->handle.value;
  if (dynblock_test_entities (blk, hdls, 6) != 6)
    {
      fail ("%s: DynVisI entities", what);
      return 1;
    }
  for (BITCODE_BL i = 0; i < dwg->num_objects; i++)
    {
      Dwg_Object *o = &dwg->object[i];
      if (o->fixedtype == DWG_TYPE_INSERT)
        {
          const int x = (int)o->tio.entity->tio.INSERT->ins_pt.x;
          if (x == 100 || x == 200 || x == 300)
            ins[x / 100 - 1] = o;
        }
    }
  if (!ins[0] || !ins[1] || !ins[2])
    {
      fail ("%s: INSERTs", what);
      return 1;
    }
  // the default INSERT references the definition, without xdict
  if (ins[0]->tio.entity->tio.INSERT->block_header->absolute_ref != defhdl
      || (ins[0]->tio.entity->xdicobjhandle
          && ins[0]->tio.entity->xdicobjhandle->absolute_ref))
    {
      fail ("%s: default INSERT", what);
      bad++;
    }
  if (dwg->header.version >= R_2004
      && (def->num_inserts != 1
          || def->inserts[0]->absolute_ref != ins[0]->handle.value))
    {
      fail ("%s: DynVisI BLKREFS %u", what, def->num_inserts);
      bad++;
    }
  btag = dwg_find_tablehandle (dwg, "AcDbBlockRepBTag", "APPID");
  if (!btag)
    {
      fail ("%s: no APPID AcDbBlockRepBTag", what);
      return bad + 1;
    }
  for (int k = 1; k < 3; k++)
    {
      const BITCODE_B *inv = k == 1 ? square_inv : round_inv;
      const char *state = k == 1 ? "Square" : "Round";
      const BITCODE_RLL inshdl = ins[k]->handle.value;
      Dwg_Object *u = dwg_resolve_handle (
          dwg, ins[k]->tio.entity->tio.INSERT->block_header->absolute_ref);
      const Dwg_Object_BLOCK_HEADER *ublk;
      const Dwg_Object *bobj;
      const Dwg_Object_Object *uo;
      BITCODE_RLL uhdls[6], xd, rep, app, data, hdl;
      BITCODE_BL nkeys = 0;
      BITCODE_BL keys[16];
      int found = 0;
      if (!u || u->fixedtype != DWG_TYPE_BLOCK_HEADER || u == blk)
        {
          fail ("%s: INSERT %s no *U block", what, state);
          bad++;
          continue;
        }
      ublk = u->tio.object->tio.BLOCK_HEADER;
      uo = u->tio.object;
      bobj = ublk->block_entity
                 ? dwg_resolve_handle (dwg, ublk->block_entity->absolute_ref)
                 : NULL;
      if (!ublk->anonymous || !bobj || bobj->fixedtype != DWG_TYPE_BLOCK
          || !bobj->tio.entity->tio.BLOCK->name)
        {
          fail ("%s: *U BLOCK_HEADER", what);
          bad++;
        }
      else
        {
          int isnew = 0;
          char *name
              = dwg_string_utf8 (bobj->tio.entity->tio.BLOCK->name, &isnew);
          if (!name || strncmp (name, "*U", 2) || atoi (&name[2]) < 1)
            {
              fail ("%s: *U BLOCK name %s", what, name ? name : "");
              bad++;
            }
          if (isnew)
            free (name);
        }
      // AcDbBlockRepBTag 1070 1, 1005 the definition
      for (BITCODE_BL i = 0; i < uo->num_eed; i++)
        if (uo->eed[i].size && uo->eed[i].handle.value == btag->absolute_ref
            && i + 1 < uo->num_eed && uo->eed[i].data
            && uo->eed[i].data->code == 70 && uo->eed[i].data->u.eed_70.rs == 1
            && uo->eed[i + 1].data && uo->eed[i + 1].data->code == 5
            && uo->eed[i + 1].data->u.eed_5.entity == defhdl)
          found = 1;
      if (!found)
        {
          fail ("%s: *U AcDbBlockRepBTag", what);
          bad++;
        }
      if (dwg->header.version >= R_2004
          && (ublk->num_inserts != 1
              || ublk->inserts[0]->absolute_ref != inshdl))
        {
          fail ("%s: *U BLKREFS %u", what, ublk->num_inserts);
          bad++;
        }
      // the clones with the ETags of the definition, and the state
      if (dynblock_test_entities (u, uhdls, 6) != 6)
        {
          fail ("%s: *U entities", what);
          bad++;
          continue;
        }
      for (BITCODE_BL i = 0; i < 6; i++)
        {
          const Dwg_Object *e = dwg_resolve_handle (dwg, uhdls[i]);
          const Dwg_Object *s = dwg_resolve_handle (dwg, hdls[i]);
          if (!e || !s || e->fixedtype != types[i] || s->fixedtype != types[i]
              || e->tio.entity->ownerhandle->absolute_ref != u->handle.value
              || e->tio.entity->invisible != inv[i])
            {
              fail ("%s: *U %s entity %u", what, state, i);
              bad++;
              continue;
            }
          bad += dynblock_check_etag (dwg, what, e, i);
        }
      {
        const Dwg_Entity_LINE *l
            = dwg_resolve_handle (dwg, uhdls[0])->tio.entity->tio.LINE;
        const Dwg_Entity_CIRCLE *c
            = dwg_resolve_handle (dwg, uhdls[1])->tio.entity->tio.CIRCLE;
        const Dwg_Entity_LWPOLYLINE *pl
            = dwg_resolve_handle (dwg, uhdls[3])->tio.entity->tio.LWPOLYLINE;
        const Dwg_Entity_TEXT *t
            = dwg_resolve_handle (dwg, uhdls[4])->tio.entity->tio.TEXT;
        const Dwg_Entity_SOLID *so
            = dwg_resolve_handle (dwg, uhdls[5])->tio.entity->tio.SOLID;
        if (l->end.x != 10.0 || c->radius != 3.0 || c->center.y != 5.0
            || pl->num_points != 4 || pl->points[2].y != 10.0
            || !(pl->flag & 512) || !bit_eq_T (t->text_value, "Label")
            || t->height != 2.0 || so->corner4.x != 10.0)
          {
            fail ("%s: *U geometry", what);
            bad++;
          }
      }
      // the xdict chain
      xd = ins[k]->tio.entity->xdicobjhandle
               ? ins[k]->tio.entity->xdicobjhandle->absolute_ref
               : 0;
      rep = dynblock_test_dict_item (dwg, what, xd, inshdl, 0, 1,
                                     "AcDbBlockRepresentation");
      hdl = dynblock_test_dict_item (dwg, what, rep, xd, 1, 2, "AcDbRepData");
      app = dynblock_test_dict_item (dwg, what, rep, xd, 1, 2, "AppDataCache");
      if (!hdl || !app)
        {
          bad++;
          continue;
        }
      {
        const Dwg_Object *r = dwg_resolve_handle (dwg, hdl);
        if (!r || r->fixedtype != DWG_TYPE_BLOCKREPRESENTATION
            || r->tio.object->tio.BLOCKREPRESENTATION->flag != 1
            || r->tio.object->tio.BLOCKREPRESENTATION->block->absolute_ref
                   != defhdl
            || r->tio.object->ownerhandle->absolute_ref != rep
            || r->tio.object->num_reactors != 1
            || r->tio.object->reactors[0]->absolute_ref != rep)
          {
            fail ("%s: BLOCKREPRESENTATION", what);
            bad++;
          }
      }
      // the cached elements: linear parameter, stretch action, visibility
      // parameter, keyed by the expr ids in string order
      for (BITCODE_BL i = 0; i < graph->num_nodes; i++)
        {
          const Dwg_Object *o = dynblock_test_node (dwg, graph, i);
          if (o
              && (o->fixedtype == DWG_TYPE_BLOCKLINEARPARAMETER
                  || o->fixedtype == DWG_TYPE_BLOCKSTRETCHACTION
                  || o->fixedtype == DWG_TYPE_BLOCKVISIBILITYPARAMETER))
            {
              char ki[16], kj[16];
              BITCODE_BL j = nkeys++;
              snprintf (ki, sizeof (ki), "%d", graph->nodes[i].nextid);
              // insertion sort by string
              while (j > 0)
                {
                  snprintf (kj, sizeof (kj), "%u", keys[j - 1]);
                  if (strcmp (kj, ki) <= 0)
                    break;
                  keys[j] = keys[j - 1];
                  j--;
                }
              keys[j] = (BITCODE_BL)graph->nodes[i].nextid;
            }
        }
      data = dynblock_test_dict_item (dwg, what, app, rep, 1, 1,
                                      "ACAD_ENHANCEDBLOCKDATA");
      if (!data || nkeys != 3)
        {
          fail ("%s: ACAD_ENHANCEDBLOCKDATA %u keys", what, nkeys);
          bad++;
          continue;
        }
      {
        const Dwg_Object *d = dwg_resolve_handle (dwg, data);
        const Dwg_Object_DICTIONARY *dict = d->tio.object->tio.DICTIONARY;
        if (dict->numitems != nkeys || !dict->is_hardowner
            || d->tio.object->ownerhandle->absolute_ref != app)
          {
            fail ("%s: ACAD_ENHANCEDBLOCKDATA %u items", what, dict->numitems);
            bad++;
            continue;
          }
        for (BITCODE_BL i = 0; i < nkeys; i++)
          {
            char key[16];
            const Dwg_Object *el
                = dynblock_test_node (dwg, graph, (BITCODE_BL)keys[i] - 1);
            snprintf (key, sizeof (key), "%u", keys[i]);
            if (!bit_eq_T (dict->texts[i], key) || !el)
              {
                fail ("%s: ACAD_ENHANCEDBLOCKDATA key[%u] %s", what, i, key);
                bad++;
                continue;
              }
            hdl = dict->itemhandles[i]->absolute_ref;
            if (el->fixedtype == DWG_TYPE_BLOCKLINEARPARAMETER)
              {
                const BITCODE_3DPOINT pts[3] = { { 0.0, 0.0, 0.0 },
                                                 { 10.0, 0.0, 0.0 },
                                                 { 0.0, 0.0, -1.0 } };
                bad += dynblock_test_xrecord (dwg, what, hdl, data, 18597260,
                                              25303744, 3, pts, NULL);
              }
            else if (el->fixedtype == DWG_TYPE_BLOCKSTRETCHACTION)
              {
                const BITCODE_3DPOINT pts[1] = { { 0.0, 0.0, 0.0 } };
                bad += dynblock_test_xrecord (dwg, what, hdl, data, 6895636,
                                              9291323, -1, pts, NULL);
              }
            else
              {
                const BITCODE_3DPOINT pts[1] = { { 0.0, -5.0, 0.0 } };
                bad += dynblock_test_xrecord (dwg, what, hdl, data, 135625452,
                                              184556386, 1, pts, state);
              }
          }
      }
    }
  if (!bad)
    ok ("%s: DynVisI INSERTs", what);
  return bad;
}

static int
test_add_dynblock_insert (void)
{
  Dwg_Data *dwg = dwg_new_Document (R_2018, 0, tracelevel);
  Dwg_Object *mspace = dwg ? dwg_model_space_object (dwg) : NULL;
  Dwg_Object_BLOCK_HEADER *hdr, *blk;
  Dwg_Entity_LINE *line;
  Dwg_Entity_CIRCLE *circle;
  Dwg_Entity_ARC *arc;
  Dwg_Entity_LWPOLYLINE *pline;
  Dwg_Entity_TEXT *text;
  Dwg_Entity_SOLID *solid;
  Dwg_Entity_INSERT *ins[3];
  Dwg_Object_BLOCKLINEARPARAMETER *param;
  Dwg_Object_BLOCKVISIBILITYPARAMETER *vis;
  const dwg_point_2d rect[4]
      = { { 0.0, 0.0 }, { 10.0, 0.0 }, { 10.0, 10.0 }, { 0.0, 10.0 } };
  const dwg_point_3d l1 = { 0.0, 0.0, 0.0 }, l2 = { 10.0, 0.0, 0.0 };
  const dwg_point_3d center = { 5.0, 5.0, 0.0 }, text_pt = { 0.0, 12.0, 0.0 };
  const dwg_point_3d vis_pt = { 0.0, -5.0, 0.0 }, disp = { 12.0, -3.0, 0.0 };
  const dwg_point_2d s2 = { 10.0, 0.0 }, s3 = { 0.0, 10.0 },
                     s4 = { 10.0, 10.0 };
  const dwg_point_2d f1 = { 8.0, -1.0 }, f2 = { 12.0, 11.0 };
  const Dwg_Object *ents[4];
  int error;

  failed = 0;
  if (!mspace)
    {
      fail ("dynblock mspace");
      return 1;
    }
  hdr = mspace->tio.object->tio.BLOCK_HEADER;
  blk = dwg_add_BLOCK_HEADER (dwg, "DynVisI");
  dwg_add_BLOCK (blk, "DynVisI");
  line = dwg_add_LINE (blk, &l1, &l2);
  circle = dwg_add_CIRCLE (blk, &center, 3.0);
  arc = dwg_add_ARC (blk, &center, 4.0, 0.0, M_PI);
  pline = dwg_add_LWPOLYLINE (blk, 4, rect);
  pline->flag |= 512; // closed
  text = dwg_add_TEXT (blk, "Label", &text_pt, 2.0);
  solid = dwg_add_SOLID (blk, &l1, &s2, &s3, &s4);
  dwg_add_ENDBLK (blk);
  param = dwg_add_BLOCKLINEARPARAMETER (blk, "Width", &l1, &l2, -3.0, 1);
  if (!param)
    {
      fail ("dwg_add_BLOCKLINEARPARAMETER");
      return 1;
    }
  ents[0] = dwg_obj_generic_to_object (pline, &error);
  if (!dwg_add_BLOCKSTRETCHACTION (dwg_obj_generic_to_object (param, &error),
                                   1, &f1, &f2, 1, ents, &disp))
    fail ("dwg_add_BLOCKSTRETCHACTION");
  vis = dwg_add_BLOCKVISIBILITYPARAMETER (blk, "Shape", &vis_pt);
  if (!vis)
    {
      fail ("dwg_add_BLOCKVISIBILITYPARAMETER");
      return 1;
    }
  ents[0] = dwg_obj_generic_to_object (line, &error);
  ents[1] = dwg_obj_generic_to_object (circle, &error);
  ents[2] = dwg_obj_generic_to_object (arc, &error);
  ents[3] = dwg_obj_generic_to_object (text, &error);
  if (dwg_add_BLOCKVISIBILITYPARAMETER_state (vis, "Round", 4, ents))
    fail ("dwg_add_BLOCKVISIBILITYPARAMETER_state Round");
  ents[1] = dwg_obj_generic_to_object (pline, &error);
  ents[2] = dwg_obj_generic_to_object (solid, &error);
  if (dwg_add_BLOCKVISIBILITYPARAMETER_state (vis, "Square", 4, ents))
    fail ("dwg_add_BLOCKVISIBILITYPARAMETER_state Square");
  for (int i = 0; i < 3; i++)
    {
      const dwg_point_3d ins_pt = { 100.0 * (i + 1), 0.0, 0.0 };
      ins[i] = dwg_add_INSERT (hdr, &ins_pt, "DynVisI", 1.0, 1.0, 1.0, 0.0);
    }
  if (dwg_set_INSERT_dynblock_visibility (ins[0], "Round"))
    fail ("dwg_set_INSERT_dynblock_visibility default Round");
  if (!dwg_set_INSERT_dynblock_visibility (ins[1], "Triangle"))
    fail ("dwg_set_INSERT_dynblock_visibility unknown state");
  if (dwg_set_INSERT_dynblock_visibility (ins[1], "Square"))
    fail ("dwg_set_INSERT_dynblock_visibility Square");
  if (dwg_set_INSERT_dynblock_visibility (ins[2], "Square")
      || dwg_set_INSERT_dynblock_visibility (ins[2], "Round"))
    fail ("dwg_set_INSERT_dynblock_visibility Square, Round");
  {
    const dwg_point_3d ins_pt = { 0.0, 50.0, 0.0 };
    Dwg_Object_BLOCK_HEADER *plain = dwg_add_BLOCK_HEADER (dwg, "Plain");
    Dwg_Entity_INSERT *pins;
    dwg_add_BLOCK (plain, "Plain");
    dwg_add_LINE (plain, &l1, &l2);
    dwg_add_ENDBLK (plain);
    pins = dwg_add_INSERT (hdr, &ins_pt, "Plain", 1.0, 1.0, 1.0, 0.0);
    if (!dwg_set_INSERT_dynblock_visibility (pins, "Round"))
      fail ("dwg_set_INSERT_dynblock_visibility of a plain block");
  }
  check_dynblock_insert (dwg, "dynblock_insert");
  return dynblock_roundtrip (dwg, "add_dynblock_insert",
                             check_dynblock_insert);
}

/* (c) Door-like: a LINE and an ARC, a linear parameter with an end grip,
   a flip parameter, an alignment parameter, a scale action on the linear
   parameter, a base point, and a flip action selecting the entities, the
   scale action and the base point. */
static int
check_dynblock_flip (Dwg_Data *restrict dwg, const char *restrict what)
{
  static const Dwg_Object_Type types[] = {
    DWG_TYPE_BLOCKLINEARPARAMETER,       DWG_TYPE_BLOCKLINEARGRIP,
    DWG_TYPE_BLOCKGRIPLOCATIONCOMPONENT, DWG_TYPE_BLOCKGRIPLOCATIONCOMPONENT,
    DWG_TYPE_BLOCKFLIPPARAMETER,         DWG_TYPE_BLOCKFLIPGRIP,
    DWG_TYPE_BLOCKGRIPLOCATIONCOMPONENT, DWG_TYPE_BLOCKGRIPLOCATIONCOMPONENT,
    DWG_TYPE_BLOCKGRIPLOCATIONCOMPONENT, DWG_TYPE_BLOCKALIGNMENTPARAMETER,
    DWG_TYPE_BLOCKALIGNMENTGRIP,         DWG_TYPE_BLOCKGRIPLOCATIONCOMPONENT,
    DWG_TYPE_BLOCKGRIPLOCATIONCOMPONENT, DWG_TYPE_BLOCKSCALEACTION,
    DWG_TYPE_BLOCKBASEPOINTPARAMETER,    DWG_TYPE_BLOCKFLIPACTION
  };
  // first_in, last_in, first_out, last_out
  static const int nodes[][4]
      = { { 2, 2, 0, 10 },   { -1, -1, 2, 2 },   { 0, 0, -1, -1 },
          { 1, 1, -1, -1 },  { 6, 6, 3, 11 },    { -1, -1, 6, 6 },
          { 5, 5, -1, -1 },  { 3, 3, -1, -1 },   { 4, 4, -1, -1 },
          { 7, 7, 8, 9 },    { -1, -1, 7, 7 },   { 8, 8, -1, -1 },
          { 9, 9, -1, -1 },  { 10, 12, -1, -1 }, { 13, 13, -1, -1 },
          { 11, 11, 12, 13 } };
  // src, dst, count, prev_in, next_in, prev_out, next_out, -1
  static const int edges[][8] = {
    { 0, 2, 1, -1, -1, -1, 1, -1 },    { 0, 3, 1, -1, -1, 0, 10, -1 },
    { 1, 0, 2, -1, -1, -1, -1, -1 },   { 4, 7, 1, -1, -1, -1, 4, -1 },
    { 4, 8, 1, -1, -1, 3, 5, -1 },     { 4, 6, 1, -1, -1, 4, 11, -1 },
    { 5, 4, 1, -1, -1, -1, -1, -1 },   { 10, 9, 1, -1, -1, -1, -1, -1 },
    { 9, 11, 1, -1, -1, -1, 9, -1 },   { 9, 12, 1, -1, -1, 8, -1, -1 },
    { 0, 13, 5, -1, 12, 1, -1, -1 },   { 4, 15, 4, -1, -1, 5, -1, -1 },
    { 15, 13, 1, 10, -1, -1, 13, -1 }, { 15, 14, 1, -1, -1, 12, -1, -1 }
  };
  static const char *const comps[]
      = { "UpdatedFlip", "UpdatedBaseX", "UpdatedBaseY" };
  static const char *const scale_names[]
      = { "UpdatedBaseX", "UpdatedBaseY", "Scale", "XScale", "YScale" };
  static const char *const flip_names[]
      = { "Flip", "UpdatedFlip", "UpdatedBase", "UpdatedEnd" };
  Dwg_Object *blk, *o;
  const Dwg_Object_EVALUATION_GRAPH *graph
      = dynblock_test_graph (dwg, "DynFlip", &blk);
  const Dwg_Object_BLOCKFLIPPARAMETER *flip;
  const Dwg_Object_BLOCKFLIPGRIP *fgrip;
  const Dwg_Object_BLOCKALIGNMENTPARAMETER *align;
  const Dwg_Object_BLOCKALIGNMENTGRIP *agrip;
  const Dwg_Object_BLOCKSCALEACTION *scale;
  const Dwg_Object_BLOCKBASEPOINTPARAMETER *basept;
  const Dwg_Object_BLOCKFLIPACTION *flipact;
  BITCODE_RLL hdls[2];
  BITCODE_BL nents;
  int bad;

  if (!graph)
    {
      fail ("%s: no DynFlip ACAD_EVALUATION_GRAPH", what);
      return 1;
    }
  bad = dynblock_check_graph (dwg, what, graph, 16, types, nodes, 14, edges);
  if (bad)
    return bad;
  nents = dynblock_test_entities (blk, hdls, 2);
  if (nents != 2)
    {
      fail ("%s: DynFlip %u entities", what, nents);
      return 1;
    }
  bad += dynblock_check_etag (dwg, what, blk, 2);

  o = dynblock_test_node (dwg, graph, 4);
  flip = o->tio.object->tio.BLOCKFLIPPARAMETER;
  if (!bit_eq_T (flip->name, "Flip") || !bit_eq_T (flip->flip_label, "Hinge")
      || !bit_eq_T (flip->base_state_label, "Left")
      || !bit_eq_T (flip->flipped_state_label, "Right")
      || !bit_eq_T (flip->updated_flip_name, "UpdatedFlip")
      || flip->updated_flip_code != 6 || flip->def_basept.y != -5.0
      || flip->def_endpt.x != 30.0 || flip->def_label_pt.x != 15.0
      || flip->def_label_pt.y != -8.0 || !flip->show_properties
      || !flip->prop_states || flip->prop_states[0] != 6
      || flip->prop_states[1] || flip->prop1.num_connections
      || flip->prop3.num_connections)
    {
      fail ("%s: BLOCKFLIPPARAMETER fields", what);
      bad++;
    }
  o = dynblock_test_node (dwg, graph, 5);
  fgrip = o->tio.object->tio.BLOCKFLIPGRIP;
  if (!bit_eq_T (fgrip->name, "Grip") || fgrip->bg_bl91 != 8
      || fgrip->bg_bl92 != 9 || fgrip->combined_state != 7
      || fgrip->bg_location.y != -5.0 || fgrip->bg_insert_cycling
      || fgrip->orientation.x != 30.0 || fgrip->orientation.y != 0.0)
    {
      fail ("%s: BLOCKFLIPGRIP fields", what);
      bad++;
    }
  for (BITCODE_BL i = 0; i < 3; i++)
    {
      const Dwg_Object_BLOCKGRIPLOCATIONCOMPONENT *comp;
      o = dynblock_test_node (dwg, graph, 6 + i);
      comp = o->tio.object->tio.BLOCKGRIPLOCATIONCOMPONENT;
      if (comp->grip_type != 5 || !bit_eq_T (comp->grip_expr, comps[i]))
        {
          fail ("%s: flip BLOCKGRIPLOCATIONCOMPONENT %s", what, comps[i]);
          bad++;
        }
    }
  o = dynblock_test_node (dwg, graph, 9);
  align = o->tio.object->tio.BLOCKALIGNMENTPARAMETER;
  if (!bit_eq_T (align->name, "Alignment") || !align->align_perpendicular
      || align->def_endpt.x != 30.0 || !align->prop_states
      || align->prop_states[0] != 11)
    {
      fail ("%s: BLOCKALIGNMENTPARAMETER fields", what);
      bad++;
    }
  o = dynblock_test_node (dwg, graph, 10);
  agrip = o->tio.object->tio.BLOCKALIGNMENTGRIP;
  if (agrip->bg_bl91 != 12 || agrip->bg_bl92 != 13 || !agrip->bg_insert_cycling
      || agrip->orientation.x != 30.0)
    {
      fail ("%s: BLOCKALIGNMENTGRIP fields", what);
      bad++;
    }
  for (BITCODE_BL i = 0; i < 2; i++)
    {
      const Dwg_Object_BLOCKGRIPLOCATIONCOMPONENT *comp;
      o = dynblock_test_node (dwg, graph, 11 + i);
      comp = o->tio.object->tio.BLOCKGRIPLOCATIONCOMPONENT;
      if (comp->grip_type != 10 || !bit_eq_T (comp->grip_expr, comps[1 + i]))
        {
          fail ("%s: alignment BLOCKGRIPLOCATIONCOMPONENT %u", what, i);
          bad++;
        }
    }
  o = dynblock_test_node (dwg, graph, 13);
  scale = o->tio.object->tio.BLOCKSCALEACTION;
  if (!bit_eq_T (scale->name, "Scale") || scale->num_actions
      || scale->num_deps != 1 || scale->deps[0]->absolute_ref != hdls[1]
      || !scale->dependent || scale->display_location.x != 40.0)
    {
      fail ("%s: BLOCKSCALEACTION fields", what);
      bad++;
    }
  for (int i = 0; i < 5; i++)
    bad += dynblock_check_conn (what, "scale", scale->conn_pts[i].code,
                                scale->conn_pts[i].name, 1, scale_names[i]);
  o = dynblock_test_node (dwg, graph, 14);
  basept = o->tio.object->tio.BLOCKBASEPOINTPARAMETER;
  if (!bit_eq_T (basept->name, "Base Point") || basept->next_nodeid
      || basept->def_pt.x != 2.0 || basept->pt.x != 2.0)
    {
      fail ("%s: BLOCKBASEPOINTPARAMETER fields", what);
      bad++;
    }
  o = dynblock_test_node (dwg, graph, 15);
  flipact = o->tio.object->tio.BLOCKFLIPACTION;
  if (!bit_eq_T (flipact->name, "Flip") || flipact->num_actions != 2
      || flipact->actions[0] != 14 || flipact->actions[1] != 15
      || flipact->num_deps != 4 || flipact->deps[0]->absolute_ref != hdls[0]
      || flipact->deps[1]->absolute_ref != hdls[1]
      || flipact->deps[2]->absolute_ref
             != graph->nodes[13].evalexpr->absolute_ref
      || flipact->deps[3]->absolute_ref
             != graph->nodes[14].evalexpr->absolute_ref
      || flipact->display_location.y != -10.0)
    {
      fail ("%s: BLOCKFLIPACTION fields", what);
      bad++;
    }
  for (int i = 0; i < 4; i++)
    bad += dynblock_check_conn (what, "flip", flipact->conn_pts[i].code,
                                flipact->conn_pts[i].name, 5, flip_names[i]);
  if (!bad)
    ok ("%s: DynFlip elements", what);
  return bad;
}

static int
test_add_dynblock_flip (void)
{
  Dwg_Data *dwg = dwg_new_Document (R_2018, 0, tracelevel);
  Dwg_Object *mspace = dwg ? dwg_model_space_object (dwg) : NULL;
  Dwg_Object_BLOCK_HEADER *hdr, *blk;
  Dwg_Entity_LINE *line;
  Dwg_Entity_ARC *arc;
  Dwg_Object_BLOCKLINEARPARAMETER *lin;
  Dwg_Object_BLOCKFLIPPARAMETER *flip;
  Dwg_Object_BLOCKSCALEACTION *scale;
  Dwg_Object_BLOCKBASEPOINTPARAMETER *basept;
  const dwg_point_3d origin = { 0.0, 0.0, 0.0 }, l2 = { 0.0, 30.0, 0.0 };
  const dwg_point_3d end_pt = { 30.0, 0.0, 0.0 };
  const dwg_point_3d fbase = { 0.0, -5.0, 0.0 }, fend = { 30.0, -5.0, 0.0 };
  const dwg_point_3d flabel = { 15.0, -8.0, 0.0 }, bpt = { 2.0, 0.0, 0.0 };
  const dwg_point_3d disp1 = { 40.0, 0.0, 0.0 }, disp2 = { 40.0, -10.0, 0.0 };
  const dwg_point_3d ins_pt = { 100.0, 0.0, 0.0 };
  const Dwg_Object *ents[4];
  int error;

  failed = 0;
  if (!mspace)
    {
      fail ("dynblock mspace");
      return 1;
    }
  hdr = mspace->tio.object->tio.BLOCK_HEADER;
  blk = dwg_add_BLOCK_HEADER (dwg, "DynFlip");
  dwg_add_BLOCK (blk, "DynFlip");
  line = dwg_add_LINE (blk, &origin, &l2);
  arc = dwg_add_ARC (blk, &origin, 30.0, 0.0, M_PI_2);
  dwg_add_ENDBLK (blk);
  lin = dwg_add_BLOCKLINEARPARAMETER (blk, "Size", &origin, &end_pt, -5.0, 1);
  flip = dwg_add_BLOCKFLIPPARAMETER (blk, "Hinge", &fbase, &fend, &flabel,
                                     "Left", "Right");
  if (!lin || !flip
      || !dwg_add_BLOCKALIGNMENTPARAMETER (blk, "Alignment", &origin, &end_pt,
                                           1))
    {
      fail ("dwg_add_BLOCK{LINEAR,FLIP,ALIGNMENT}PARAMETER");
      return 1;
    }
  ents[0] = dwg_obj_generic_to_object (arc, &error);
  scale = dwg_add_BLOCKSCALEACTION (dwg_obj_generic_to_object (lin, &error), 1,
                                    ents, &disp1);
  basept = dwg_add_BLOCKBASEPOINTPARAMETER (blk, &bpt);
  if (!scale || !basept)
    {
      fail ("dwg_add_BLOCKSCALEACTION, dwg_add_BLOCKBASEPOINTPARAMETER");
      return 1;
    }
  // invalid parameter types
  ents[0] = dwg_obj_generic_to_object (lin, &error);
  if (dwg_add_BLOCKFLIPACTION (ents[0], 0, NULL, &disp2)
      || dwg_add_BLOCKROTATEACTION (ents[0], 0, NULL, &disp2)
      || dwg_add_BLOCKSCALEACTION (dwg_obj_generic_to_object (flip, &error), 0,
                                   NULL, &disp2))
    fail ("action on an invalid parameter type");
  ents[0] = dwg_obj_generic_to_object (line, &error);
  ents[1] = dwg_obj_generic_to_object (arc, &error);
  ents[2] = dwg_obj_generic_to_object (scale, &error);
  ents[3] = dwg_obj_generic_to_object (basept, &error);
  if (!dwg_add_BLOCKFLIPACTION (dwg_obj_generic_to_object (flip, &error), 4,
                                ents, &disp2))
    {
      fail ("dwg_add_BLOCKFLIPACTION");
      return 1;
    }
  dwg_add_INSERT (hdr, &ins_pt, "DynFlip", 1.0, 1.0, 1.0, 0.0);
  check_dynblock_flip (dwg, "dynblock_flip");
  return dynblock_roundtrip (dwg, "add_dynblock_flip", check_dynblock_flip);
}

/* (d) Toilet-like: a LINE and a CIRCLE, a rotation parameter and a rotate
   action selecting both and the rotation grip. */
static int
check_dynblock_rotation (Dwg_Data *restrict dwg, const char *restrict what)
{
  static const Dwg_Object_Type types[]
      = { DWG_TYPE_BLOCKROTATIONPARAMETER, DWG_TYPE_BLOCKROTATIONGRIP,
          DWG_TYPE_BLOCKGRIPLOCATIONCOMPONENT,
          DWG_TYPE_BLOCKGRIPLOCATIONCOMPONENT, DWG_TYPE_BLOCKROTATEACTION };
  static const int nodes[][4] = { { 2, 2, 0, 3 },
                                  { -1, -1, 2, 2 },
                                  { 0, 0, -1, -1 },
                                  { 1, 1, -1, -1 },
                                  { 3, 3, -1, -1 } };
  static const int edges[][8] = { { 0, 2, 1, -1, -1, -1, 1, -1 },
                                  { 0, 3, 1, -1, -1, 0, 3, -1 },
                                  { 1, 0, 2, -1, -1, -1, -1, -1 },
                                  { 0, 4, 3, -1, -1, 1, -1, -1 } };
  static const char *const rot_names[]
      = { "UpdatedBaseX", "UpdatedBaseY", "AngleDelta" };
  Dwg_Object *blk, *o;
  const Dwg_Object_EVALUATION_GRAPH *graph
      = dynblock_test_graph (dwg, "DynRot", &blk);
  const Dwg_Object_BLOCKROTATIONPARAMETER *param;
  const Dwg_Object_BLOCKROTATIONGRIP *grip;
  const Dwg_Object_BLOCKROTATEACTION *rot;
  BITCODE_RLL hdls[2];
  BITCODE_BL nents;
  int bad;

  if (!graph)
    {
      fail ("%s: no DynRot ACAD_EVALUATION_GRAPH", what);
      return 1;
    }
  bad = dynblock_check_graph (dwg, what, graph, 5, types, nodes, 4, edges);
  if (bad)
    return bad;
  nents = dynblock_test_entities (blk, hdls, 2);
  if (nents != 2)
    {
      fail ("%s: DynRot %u entities", what, nents);
      return 1;
    }
  o = dynblock_test_node (dwg, graph, 0);
  param = o->tio.object->tio.BLOCKROTATIONPARAMETER;
  if (!bit_eq_T (param->name, "Rotation")
      || !bit_eq_T (param->angle_name, "Angle") || param->angle != 4.5
      || param->def_endpt.y != -20.0 || param->def_base_angle_pt.y != -20.0
      || param->angle_value_set.flags != 3
      || param->angle_value_set.maximum != 2.0 * M_PI || !param->prop_states
      || param->prop_states[0] || param->prop_states[1] != 2
      || param->prop1.num_connections || param->prop3.num_connections != 1
      || param->prop4.num_connections != 1
      || dynblock_check_conn (what, "prop3", param->prop3.connections[0].code,
                              param->prop3.connections[0].name, 2,
                              "DisplacementX")
      || dynblock_check_conn (what, "prop4", param->prop4.connections[0].code,
                              param->prop4.connections[0].name, 2,
                              "DisplacementY"))
    {
      fail ("%s: BLOCKROTATIONPARAMETER fields", what);
      bad++;
    }
  o = dynblock_test_node (dwg, graph, 1);
  grip = o->tio.object->tio.BLOCKROTATIONGRIP;
  if (!bit_eq_T (grip->name, "Grip") || grip->bg_bl91 != 3
      || grip->bg_bl92 != 4 || grip->bg_location.y != -20.0
      || !grip->bg_insert_cycling)
    {
      fail ("%s: BLOCKROTATIONGRIP fields", what);
      bad++;
    }
  for (BITCODE_BL i = 2; i < 4; i++)
    {
      const Dwg_Object_BLOCKGRIPLOCATIONCOMPONENT *comp;
      o = dynblock_test_node (dwg, graph, i);
      comp = o->tio.object->tio.BLOCKGRIPLOCATIONCOMPONENT;
      if (comp->grip_type != 1
          || !bit_eq_T (comp->grip_expr,
                        i == 2 ? "UpdatedEndX" : "UpdatedEndY"))
        {
          fail ("%s: rotation BLOCKGRIPLOCATIONCOMPONENT %u", what, i);
          bad++;
        }
    }
  o = dynblock_test_node (dwg, graph, 4);
  rot = o->tio.object->tio.BLOCKROTATEACTION;
  if (!bit_eq_T (rot->name, "Rotate") || rot->num_actions || rot->num_deps != 3
      || rot->deps[0]->absolute_ref != hdls[0]
      || rot->deps[1]->absolute_ref != hdls[1]
      || rot->deps[2]->absolute_ref != graph->nodes[1].evalexpr->absolute_ref
      || !rot->dependent || rot->display_location.x != 19.0)
    {
      fail ("%s: BLOCKROTATEACTION fields", what);
      bad++;
    }
  for (int i = 0; i < 3; i++)
    bad += dynblock_check_conn (what, "rotate", rot->conn_pts[i].code,
                                rot->conn_pts[i].name, 1, rot_names[i]);
  if (!bad)
    ok ("%s: DynRot elements", what);
  return bad;
}

static int
test_add_dynblock_rotation (void)
{
  Dwg_Data *dwg = dwg_new_Document (R_2018, 0, tracelevel);
  Dwg_Object *mspace = dwg ? dwg_model_space_object (dwg) : NULL;
  Dwg_Object_BLOCK_HEADER *hdr, *blk;
  Dwg_Entity_LINE *line;
  Dwg_Entity_CIRCLE *circle;
  Dwg_Object_BLOCKROTATIONPARAMETER *param;
  const Dwg_Object_EVALUATION_GRAPH *graph;
  Dwg_Object *blkobj;
  const dwg_point_3d origin = { 0.0, 0.0, 0.0 }, end_pt = { 0.0, -20.0, 0.0 };
  const dwg_point_3d disp = { 19.0, 0.0, 0.0 };
  const dwg_point_3d ins_pt = { 100.0, -50.0, 0.0 };
  const Dwg_Object *ents[3];
  int error;

  failed = 0;
  if (!mspace)
    {
      fail ("dynblock mspace");
      return 1;
    }
  hdr = mspace->tio.object->tio.BLOCK_HEADER;
  blk = dwg_add_BLOCK_HEADER (dwg, "DynRot");
  dwg_add_BLOCK (blk, "DynRot");
  line = dwg_add_LINE (blk, &origin, &end_pt);
  circle = dwg_add_CIRCLE (blk, &end_pt, 2.0);
  dwg_add_ENDBLK (blk);
  param = dwg_add_BLOCKROTATIONPARAMETER (blk, "Angle", &origin, &end_pt, 4.5);
  if (!param)
    {
      fail ("dwg_add_BLOCKROTATIONPARAMETER");
      return 1;
    }
  graph = dynblock_test_graph (dwg, "DynRot", &blkobj);
  ents[0] = dwg_obj_generic_to_object (line, &error);
  ents[1] = dwg_obj_generic_to_object (circle, &error);
  ents[2] = dwg_resolve_handle (dwg, graph->nodes[1].evalexpr->absolute_ref);
  if (!dwg_add_BLOCKROTATEACTION (dwg_obj_generic_to_object (param, &error), 3,
                                  ents, &disp))
    {
      fail ("dwg_add_BLOCKROTATEACTION");
      return 1;
    }
  dwg_add_INSERT (hdr, &ins_pt, "DynRot", 1.0, 1.0, 1.0, 0.0);
  check_dynblock_rotation (dwg, "dynblock_rotation");
  return dynblock_roundtrip (dwg, "add_dynblock_rot", check_dynblock_rotation);
}

/* The 2 grip location comps at the nodes i, i + 1 of the parameter with
   expr id param_id */
static int
dynblock_check_comps (Dwg_Data *restrict dwg, const char *restrict what,
                      const Dwg_Object_EVALUATION_GRAPH *restrict graph,
                      const BITCODE_BL i, const BITCODE_BL param_id,
                      const char *restrict xname, const char *restrict yname)
{
  int bad = 0;
  for (BITCODE_BL j = 0; j < 2; j++)
    {
      const Dwg_Object *o = dynblock_test_node (dwg, graph, i + j);
      const Dwg_Object_BLOCKGRIPLOCATIONCOMPONENT *comp
          = o->tio.object->tio.BLOCKGRIPLOCATIONCOMPONENT;
      if (comp->grip_type != param_id
          || !bit_eq_T (comp->grip_expr, j ? yname : xname))
        {
          fail ("%s: BLOCKGRIPLOCATIONCOMPONENT %s", what, j ? yname : xname);
          bad++;
        }
    }
  return bad;
}

/* (e): block with a CIRCLE and a LINE, a point parameter, a move action on
   it selecting the circle, and a stretch action on it selecting the line
   and the parameter. */
static int
check_dynblock_point (Dwg_Data *restrict dwg, const char *restrict what)
{
  static const Dwg_Object_Type types[] = { DWG_TYPE_BLOCKPOINTPARAMETER,
                                           DWG_TYPE_BLOCKXYGRIP,
                                           DWG_TYPE_BLOCKGRIPLOCATIONCOMPONENT,
                                           DWG_TYPE_BLOCKGRIPLOCATIONCOMPONENT,
                                           DWG_TYPE_BLOCKMOVEACTION,
                                           DWG_TYPE_BLOCKSTRETCHACTION };
  // as the point parameter in blocks_and_tables_-_metric
  static const int nodes[][4]
      = { { 2, 2, 0, 4 },   { -1, -1, 2, 2 }, { 0, 0, -1, -1 },
          { 1, 1, -1, -1 }, { 3, 3, -1, -1 }, { 4, 4, -1, -1 } };
  static const int edges[][8] = { { 0, 2, 1, -1, -1, -1, 1, -1 },
                                  { 0, 3, 1, -1, -1, 0, 3, -1 },
                                  { 1, 0, 2, -1, -1, -1, -1, -1 },
                                  { 0, 4, 2, -1, -1, 1, 4, -1 },
                                  { 0, 5, 2, -1, -1, 3, -1, -1 } };
  Dwg_Object *blk, *o;
  const Dwg_Object_EVALUATION_GRAPH *graph
      = dynblock_test_graph (dwg, "DynPoint", &blk);
  const Dwg_Object_BLOCKPOINTPARAMETER *param;
  const Dwg_Object_BLOCKXYGRIP *grip;
  const Dwg_Object_BLOCKMOVEACTION *move;
  const Dwg_Object_BLOCKSTRETCHACTION *stretch;
  BITCODE_RLL hdls[2];
  int bad;

  if (!graph)
    {
      fail ("%s: no DynPoint ACAD_EVALUATION_GRAPH", what);
      return 1;
    }
  bad = dynblock_check_graph (dwg, what, graph, 6, types, nodes, 5, edges);
  if (bad)
    return bad;
  if (dynblock_test_entities (blk, hdls, 2) != 2)
    {
      fail ("%s: DynPoint entities", what);
      return 1;
    }
  bad += dynblock_check_etag (dwg, what, blk, 2);
  o = dynblock_test_node (dwg, graph, 0);
  param = o->tio.object->tio.BLOCKPOINTPARAMETER;
  if (!bit_eq_T (param->name, "Point")
      || !bit_eq_T (param->position_name, "Position") || param->def_pt.x != 0.0
      || param->def_label_pt.y != -3.0 || param->next_nodeid != 2
      || !param->show_properties || param->prop1.num_connections != 1
      || param->prop2.num_connections != 1
      || dynblock_check_conn (what, "prop1", param->prop1.connections[0].code,
                              param->prop1.connections[0].name, 2,
                              "DisplacementX")
      || dynblock_check_conn (what, "prop2", param->prop2.connections[0].code,
                              param->prop2.connections[0].name, 2,
                              "DisplacementY"))
    {
      fail ("%s: BLOCKPOINTPARAMETER fields", what);
      bad++;
    }
  o = dynblock_test_node (dwg, graph, 1);
  grip = o->tio.object->tio.BLOCKXYGRIP;
  if (!bit_eq_T (grip->name, "Grip") || grip->bg_bl91 != 3
      || grip->bg_bl92 != 4 || grip->bg_location.x != 0.0
      || grip->bg_insert_cycling_weight != -1)
    {
      fail ("%s: BLOCKXYGRIP fields", what);
      bad++;
    }
  bad += dynblock_check_comps (dwg, what, graph, 2, 1, "UpdatedX", "UpdatedY");
  o = dynblock_test_node (dwg, graph, 4);
  move = o->tio.object->tio.BLOCKMOVEACTION;
  if (!bit_eq_T (move->name, "Move") || move->num_actions
      || move->num_deps != 1 || move->deps[0]->absolute_ref != hdls[0]
      || dynblock_check_conn (what, "move", move->conn_pts[0].code,
                              move->conn_pts[0].name, 1, "XDelta")
      || dynblock_check_conn (what, "move", move->conn_pts[1].code,
                              move->conn_pts[1].name, 1, "YDelta")
      || move->distance_multiplier != 1.0)
    {
      fail ("%s: BLOCKMOVEACTION fields", what);
      bad++;
    }
  o = dynblock_test_node (dwg, graph, 5);
  stretch = o->tio.object->tio.BLOCKSTRETCHACTION;
  if (!bit_eq_T (stretch->name, "Stretch") || stretch->num_actions != 1
      || stretch->actions[0] != 1 || stretch->num_deps != 2
      || dynblock_check_conn (what, "stretch", stretch->conn_pts[0].code,
                              stretch->conn_pts[0].name, 1, "XDelta")
      || dynblock_check_conn (what, "stretch", stretch->conn_pts[1].code,
                              stretch->conn_pts[1].name, 1, "YDelta")
      || stretch->num_hdls != 1
      || stretch->hdls[0].hdl->absolute_ref != hdls[1]
      || stretch->hdls[0].num_indexes != 1 || stretch->hdls[0].indexes[0] != 0
      || stretch->num_codes != 1 || stretch->codes[0].bl95 != 1
      || stretch->codes[0].num_indexes != 1
      || stretch->codes[0].indexes[0] != 0)
    {
      fail ("%s: BLOCKSTRETCHACTION fields", what);
      bad++;
    }
  if (!bad)
    ok ("%s: DynPoint elements", what);
  return bad;
}

static int
test_add_dynblock_point (void)
{
  Dwg_Data *dwg = dwg_new_Document (R_2018, 0, tracelevel);
  Dwg_Object *mspace = dwg ? dwg_model_space_object (dwg) : NULL;
  Dwg_Object_BLOCK_HEADER *hdr, *blk;
  Dwg_Entity_CIRCLE *circle;
  Dwg_Entity_LINE *line;
  Dwg_Object_BLOCKPOINTPARAMETER *param;
  const dwg_point_3d origin = { 0.0, 0.0, 0.0 }, l2 = { 10.0, 0.0, 0.0 };
  const dwg_point_3d label_pt = { 0.0, -3.0, 0.0 };
  const dwg_point_3d disp1 = { -3.0, 3.0, 0.0 }, disp2 = { 3.0, 3.0, 0.0 };
  const dwg_point_3d ins_pt = { 100.0, -50.0, 0.0 };
  const dwg_point_2d f1 = { -1.0, -1.0 }, f2 = { 1.0, 1.0 };
  const Dwg_Object *ents[2];
  int error;

  failed = 0;
  if (!mspace)
    {
      fail ("dynblock mspace");
      return 1;
    }
  hdr = mspace->tio.object->tio.BLOCK_HEADER;
  blk = dwg_add_BLOCK_HEADER (dwg, "DynPoint");
  dwg_add_BLOCK (blk, "DynPoint");
  circle = dwg_add_CIRCLE (blk, &origin, 2.0);
  line = dwg_add_LINE (blk, &origin, &l2);
  dwg_add_ENDBLK (blk);
  param = dwg_add_BLOCKPOINTPARAMETER (blk, "Position", &origin, &label_pt);
  if (!param)
    {
      fail ("dwg_add_BLOCKPOINTPARAMETER");
      return 1;
    }
  ents[0] = dwg_obj_generic_to_object (circle, &error);
  if (!dwg_add_BLOCKMOVEACTION (dwg_obj_generic_to_object (param, &error), 0,
                                1, ents, &disp1))
    {
      fail ("dwg_add_BLOCKMOVEACTION on a point parameter");
      return 1;
    }
  ents[0] = dwg_obj_generic_to_object (line, &error);
  ents[1] = dwg_obj_generic_to_object (param, &error);
  if (!dwg_add_BLOCKSTRETCHACTION (ents[1], 0, &f1, &f2, 2, ents, &disp2))
    {
      fail ("dwg_add_BLOCKSTRETCHACTION on a point parameter");
      return 1;
    }
  // no array or polar stretch on a point parameter
  if (dwg_add_BLOCKARRAYACTION (dwg_obj_generic_to_object (param, &error), 0,
                                NULL, 1.0, 1.0, &disp2)
      || dwg_add_BLOCKPOLARSTRETCHACTION (
          dwg_obj_generic_to_object (param, &error), &f1, &f2, 0, NULL, 0,
          NULL, &disp2))
    fail ("action on an invalid parameter type");
  dwg_add_INSERT (hdr, &ins_pt, "DynPoint", 1.0, 1.0, 1.0, 0.0);
  check_dynblock_point (dwg, "dynblock_point");
  return dynblock_roundtrip (dwg, "add_dynblock_point", check_dynblock_point);
}

/* (f): block with a rectangle LWPOLYLINE, an XY parameter with 2 grips, a
   stretch action on its end point and an array action. */
static int
check_dynblock_xy (Dwg_Data *restrict dwg, const char *restrict what)
{
  static const Dwg_Object_Type types[] = { DWG_TYPE_BLOCKXYPARAMETER,
                                           DWG_TYPE_BLOCKXYGRIP,
                                           DWG_TYPE_BLOCKGRIPLOCATIONCOMPONENT,
                                           DWG_TYPE_BLOCKGRIPLOCATIONCOMPONENT,
                                           DWG_TYPE_BLOCKXYGRIP,
                                           DWG_TYPE_BLOCKGRIPLOCATIONCOMPONENT,
                                           DWG_TYPE_BLOCKGRIPLOCATIONCOMPONENT,
                                           DWG_TYPE_BLOCKSTRETCHACTION,
                                           DWG_TYPE_BLOCKARRAYACTION };
  static const int nodes[][4]
      = { { 2, 5, 0, 7 },   { -1, -1, 2, 2 }, { 0, 0, -1, -1 },
          { 1, 1, -1, -1 }, { -1, -1, 5, 5 }, { 3, 3, -1, -1 },
          { 4, 4, -1, -1 }, { 6, 6, -1, -1 }, { 7, 7, -1, -1 } };
  static const int edges[][8]
      = { { 0, 2, 1, -1, -1, -1, 1, -1 }, { 0, 3, 1, -1, -1, 0, 3, -1 },
          { 1, 0, 2, -1, 5, -1, -1, -1 }, { 0, 5, 1, -1, -1, 1, 4, -1 },
          { 0, 6, 1, -1, -1, 3, 6, -1 },  { 4, 0, 2, 2, -1, -1, -1, -1 },
          { 0, 7, 2, -1, -1, 4, 7, -1 },  { 0, 8, 4, -1, -1, 6, -1, -1 } };
  static const char *const conns[4]
      = { "Base", "End", "UpdatedBase", "UpdatedEnd" };
  Dwg_Object *blk, *o;
  const Dwg_Object_EVALUATION_GRAPH *graph
      = dynblock_test_graph (dwg, "DynXY", &blk);
  const Dwg_Object_BLOCKXYPARAMETER *param;
  const Dwg_Object_BLOCKSTRETCHACTION *stretch;
  const Dwg_Object_BLOCKARRAYACTION *array;
  BITCODE_RLL hdls[1];
  int bad;

  if (!graph)
    {
      fail ("%s: no DynXY ACAD_EVALUATION_GRAPH", what);
      return 1;
    }
  bad = dynblock_check_graph (dwg, what, graph, 9, types, nodes, 8, edges);
  if (bad)
    return bad;
  if (dynblock_test_entities (blk, hdls, 1) != 1)
    {
      fail ("%s: DynXY entities", what);
      return 1;
    }
  bad += dynblock_check_etag (dwg, what, blk, 1);
  bad += dynblock_check_etag (dwg, what, dwg_resolve_handle (dwg, hdls[0]), 0);
  o = dynblock_test_node (dwg, graph, 0);
  param = o->tio.object->tio.BLOCKXYPARAMETER;
  if (!bit_eq_T (param->name, "XY") || !bit_eq_T (param->x_label, "Width")
      || !bit_eq_T (param->y_label, "Height") || param->def_endpt.x != 20.0
      || param->def_endpt.y != 10.0 || !param->prop_states
      || param->prop_states[0] != 5 || param->prop_states[1] != 2
      || param->prop1.num_connections != 1 || param->prop3.num_connections != 1
      || dynblock_check_conn (what, "prop1", param->prop1.connections[0].code,
                              param->prop1.connections[0].name, 5,
                              "DisplacementX")
      || dynblock_check_conn (what, "prop4", param->prop4.connections[0].code,
                              param->prop4.connections[0].name, 2,
                              "DisplacementY"))
    {
      fail ("%s: BLOCKXYPARAMETER fields", what);
      bad++;
    }
  for (BITCODE_BL i = 1; i <= 4; i += 3)
    {
      const Dwg_Object_BLOCKXYGRIP *grip;
      o = dynblock_test_node (dwg, graph, i);
      grip = o->tio.object->tio.BLOCKXYGRIP;
      if (!bit_eq_T (grip->name, i == 1 ? "End Grip" : "Base Grip")
          || grip->bg_bl91 != i + 2 || grip->bg_bl92 != i + 3
          || grip->bg_location.x != (i == 1 ? 20.0 : 0.0))
        {
          fail ("%s: BLOCKXYGRIP %u fields", what, i);
          bad++;
        }
    }
  bad += dynblock_check_comps (dwg, what, graph, 2, 1, "UpdatedEndX",
                               "UpdatedEndY");
  bad += dynblock_check_comps (dwg, what, graph, 5, 1, "UpdatedBaseX",
                               "UpdatedBaseY");
  o = dynblock_test_node (dwg, graph, 7);
  stretch = o->tio.object->tio.BLOCKSTRETCHACTION;
  if (dynblock_check_conn (what, "stretch", stretch->conn_pts[0].code,
                           stretch->conn_pts[0].name, 1, "EndXDelta")
      || stretch->num_hdls != 1 || stretch->hdls[0].num_indexes != 2
      || stretch->hdls[0].indexes[0] != 1 || stretch->hdls[0].indexes[1] != 2)
    {
      fail ("%s: BLOCKSTRETCHACTION fields", what);
      bad++;
    }
  o = dynblock_test_node (dwg, graph, 8);
  array = o->tio.object->tio.BLOCKARRAYACTION;
  if (!bit_eq_T (array->name, "Array") || array->num_deps != 1
      || array->deps[0]->absolute_ref != hdls[0] || array->num_actions
      || array->column_offset != 25.0 || array->row_offset != 15.0
      || array->display_location.x != 25.0)
    {
      fail ("%s: BLOCKARRAYACTION fields", what);
      bad++;
    }
  for (int i = 0; i < 4; i++)
    bad += dynblock_check_conn (what, "array", array->conn_pts[i].code,
                                array->conn_pts[i].name, 1, conns[i]);
  if (!bad)
    ok ("%s: DynXY elements", what);
  return bad;
}

static int
test_add_dynblock_xy (void)
{
  Dwg_Data *dwg = dwg_new_Document (R_2018, 0, tracelevel);
  Dwg_Object *mspace = dwg ? dwg_model_space_object (dwg) : NULL;
  Dwg_Object_BLOCK_HEADER *hdr, *blk;
  Dwg_Entity_LWPOLYLINE *pline;
  Dwg_Object_BLOCKXYPARAMETER *param;
  const dwg_point_2d rect[4]
      = { { 0.0, 0.0 }, { 20.0, 0.0 }, { 20.0, 10.0 }, { 0.0, 10.0 } };
  const dwg_point_3d base_pt = { 0.0, 0.0, 0.0 }, end_pt = { 20.0, 10.0, 0.0 };
  const dwg_point_3d disp1 = { 25.0, 12.0, 0.0 }, disp2 = { 25.0, 5.0, 0.0 };
  const dwg_point_3d ins_pt = { 150.0, 0.0, 0.0 };
  const dwg_point_2d f1 = { 15.0, -5.0 }, f2 = { 25.0, 15.0 };
  const Dwg_Object *ents[1];
  int error;

  failed = 0;
  if (!mspace)
    {
      fail ("dynblock mspace");
      return 1;
    }
  hdr = mspace->tio.object->tio.BLOCK_HEADER;
  blk = dwg_add_BLOCK_HEADER (dwg, "DynXY");
  dwg_add_BLOCK (blk, "DynXY");
  pline = dwg_add_LWPOLYLINE (blk, 4, rect);
  pline->flag |= 512; // closed
  dwg_add_ENDBLK (blk);
  if (dwg_add_BLOCKXYPARAMETER (blk, "Width", "Height", &base_pt, &end_pt, 3))
    fail ("dwg_add_BLOCKXYPARAMETER num_grips 3");
  param = dwg_add_BLOCKXYPARAMETER (blk, "Width", "Height", &base_pt, &end_pt,
                                    2);
  if (!param)
    {
      fail ("dwg_add_BLOCKXYPARAMETER");
      return 1;
    }
  ents[0] = dwg_obj_generic_to_object (pline, &error);
  if (!dwg_add_BLOCKSTRETCHACTION (dwg_obj_generic_to_object (param, &error),
                                   1, &f1, &f2, 1, ents, &disp1))
    {
      fail ("dwg_add_BLOCKSTRETCHACTION");
      return 1;
    }
  ents[0] = dwg_obj_generic_to_object (pline, &error);
  if (!dwg_add_BLOCKARRAYACTION (dwg_obj_generic_to_object (param, &error), 1,
                                 ents, 25.0, 15.0, &disp2))
    {
      fail ("dwg_add_BLOCKARRAYACTION");
      return 1;
    }
  dwg_add_INSERT (hdr, &ins_pt, "DynXY", 1.0, 1.0, 1.0, 0.0);
  check_dynblock_xy (dwg, "dynblock_xy");
  return dynblock_roundtrip (dwg, "add_dynblock_xy", check_dynblock_xy);
}

/* (g) as blockpolarstretchaction: a LINE with a SOLID arrow head and a
   CIRCLE at its end, a polar parameter with its end grip, a polar stretch
   action stretching the line and the arrow and rotating the circle, and an
   array action on the circle. */
static int
check_dynblock_polar (Dwg_Data *restrict dwg, const char *restrict what)
{
  static const Dwg_Object_Type types[] = {
    DWG_TYPE_BLOCKPOLARPARAMETER,        DWG_TYPE_BLOCKPOLARGRIP,
    DWG_TYPE_BLOCKGRIPLOCATIONCOMPONENT, DWG_TYPE_BLOCKGRIPLOCATIONCOMPONENT,
    DWG_TYPE_BLOCKPOLARSTRETCHACTION,    DWG_TYPE_BLOCKARRAYACTION
  };
  // as in blockpolarstretchaction
  static const int nodes[][4]
      = { { 2, 2, 0, 4 },   { -1, -1, 2, 2 }, { 0, 0, -1, -1 },
          { 1, 1, -1, -1 }, { 3, 3, -1, -1 }, { 4, 4, -1, -1 } };
  static const int edges[][8] = { { 0, 2, 1, -1, -1, -1, 1, -1 },
                                  { 0, 3, 1, -1, -1, 0, 3, -1 },
                                  { 1, 0, 2, -1, -1, -1, -1, -1 },
                                  { 0, 4, 6, -1, -1, 1, 4, -1 },
                                  { 0, 5, 4, -1, -1, 3, -1, -1 } };
  static const char *const conns[6] = { "EndXDelta",   "EndYDelta",
                                        "Base",        "End",
                                        "UpdatedBase", "UpdatedEnd" };
  Dwg_Object *blk, *o;
  const Dwg_Object_EVALUATION_GRAPH *graph
      = dynblock_test_graph (dwg, "DynPolar", &blk);
  const Dwg_Object_BLOCKPOLARPARAMETER *param;
  const Dwg_Object_BLOCKPOLARGRIP *grip;
  const Dwg_Object_BLOCKPOLARSTRETCHACTION *ps;
  const Dwg_Object_BLOCKARRAYACTION *array;
  BITCODE_RLL hdls[3]; // line, solid, circle
  int bad;

  if (!graph)
    {
      fail ("%s: no DynPolar ACAD_EVALUATION_GRAPH", what);
      return 1;
    }
  bad = dynblock_check_graph (dwg, what, graph, 6, types, nodes, 5, edges);
  if (bad)
    return bad;
  if (dynblock_test_entities (blk, hdls, 3) != 3)
    {
      fail ("%s: DynPolar entities", what);
      return 1;
    }
  bad += dynblock_check_etag (dwg, what, blk, 3);
  o = dynblock_test_node (dwg, graph, 0);
  param = o->tio.object->tio.BLOCKPOLARPARAMETER;
  if (!bit_eq_T (param->name, "Polar")
      || !bit_eq_T (param->distance_name, "Length")
      || !bit_eq_T (param->angle_name, "Angle") || param->offset != 10.0
      || param->def_endpt.x != 30.0 || !param->prop_states
      || param->prop_states[0] || param->prop_states[1] != 2
      || param->prop1.num_connections || param->prop2.num_connections
      || param->prop3.num_connections != 1 || param->prop4.num_connections != 1
      || dynblock_check_conn (what, "prop3", param->prop3.connections[0].code,
                              param->prop3.connections[0].name, 2, "UpdatedX")
      || dynblock_check_conn (what, "prop4", param->prop4.connections[0].code,
                              param->prop4.connections[0].name, 2, "UpdatedY")
      || param->distance_value_set.num_valuelist
      || param->angle_value_set.num_valuelist)
    {
      fail ("%s: BLOCKPOLARPARAMETER fields", what);
      bad++;
    }
  o = dynblock_test_node (dwg, graph, 1);
  grip = o->tio.object->tio.BLOCKPOLARGRIP;
  if (!bit_eq_T (grip->name, "End Grip") || grip->bg_bl91 != 3
      || grip->bg_bl92 != 4 || grip->bg_location.x != 30.0)
    {
      fail ("%s: BLOCKPOLARGRIP fields", what);
      bad++;
    }
  bad += dynblock_check_comps (dwg, what, graph, 2, 1, "UpdatedEndX",
                               "UpdatedEndY");
  o = dynblock_test_node (dwg, graph, 4);
  ps = o->tio.object->tio.BLOCKPOLARSTRETCHACTION;
  if (!bit_eq_T (ps->name, "Polar Stretch") || ps->num_actions
      || ps->num_deps != 4
      || ps->deps[0]->absolute_ref != graph->nodes[1].evalexpr->absolute_ref
      || ps->deps[1]->absolute_ref != hdls[0]
      || ps->deps[2]->absolute_ref != hdls[1]
      || ps->deps[3]->absolute_ref != hdls[2] || ps->num_pts != 2
      || ps->pts[0].x != 25.0 || ps->pts[1].y != 5.0
      || ps->num_rotate_hdls != 1
      || ps->rotate_hdls[0]->absolute_ref != hdls[2] || ps->num_hdls != 3
      || ps->hdls[0].hdl->absolute_ref != hdls[0]
      || ps->hdls[0].num_indexes != 1 || ps->hdls[0].indexes[0] != 1
      || ps->hdls[1].hdl->absolute_ref != hdls[1]
      || ps->hdls[1].num_indexes != 4 || ps->hdls[1].indexes[3] != 3
      || ps->hdls[2].hdl->absolute_ref != hdls[2]
      || ps->hdls[2].num_indexes != 1 || ps->hdls[2].indexes[0] != 0
      || ps->distance_multiplier != 1.0 || ps->bl77 || ps->bl78)
    {
      fail ("%s: BLOCKPOLARSTRETCHACTION fields", what);
      bad++;
    }
  for (int i = 0; i < 6; i++)
    bad += dynblock_check_conn (what, "polarstretch", ps->conn_pts[i].code,
                                ps->conn_pts[i].name, 1, conns[i]);
  o = dynblock_test_node (dwg, graph, 5);
  array = o->tio.object->tio.BLOCKARRAYACTION;
  if (!bit_eq_T (array->name, "Array") || array->num_deps != 1
      || array->deps[0]->absolute_ref != hdls[2] || array->column_offset != 5.0
      || array->row_offset != 0.0
      || dynblock_check_conn (what, "array", array->conn_pts[3].code,
                              array->conn_pts[3].name, 1, "UpdatedEnd"))
    {
      fail ("%s: BLOCKARRAYACTION fields", what);
      bad++;
    }
  if (!bad)
    ok ("%s: DynPolar elements", what);
  return bad;
}

static int
test_add_dynblock_polar (void)
{
  Dwg_Data *dwg = dwg_new_Document (R_2018, 0, tracelevel);
  Dwg_Object *mspace = dwg ? dwg_model_space_object (dwg) : NULL;
  Dwg_Object_BLOCK_HEADER *hdr, *blk;
  Dwg_Entity_LINE *line;
  Dwg_Entity_SOLID *solid;
  Dwg_Entity_CIRCLE *circle;
  Dwg_Object_BLOCKPOLARPARAMETER *param;
  Dwg_Object_BLOCKPOLARSTRETCHACTION *ps;
  const Dwg_Object_EVALUATION_GRAPH *graph;
  Dwg_Object *blkobj;
  const dwg_point_3d origin = { 0.0, 0.0, 0.0 }, end_pt = { 30.0, 0.0, 0.0 };
  const dwg_point_3d s1 = { 28.0, -1.0, 0.0 };
  const dwg_point_2d s2 = { 28.0, 1.0 }, s3 = { 30.0, 0.0 };
  const dwg_point_3d disp1 = { 30.0, -10.0, 0.0 }, disp2 = { 35.0, 5.0, 0.0 };
  const dwg_point_3d ins_pt = { 200.0, 0.0, 0.0 };
  const dwg_point_2d f1 = { 25.0, -5.0 }, f2 = { 35.0, 5.0 };
  const Dwg_Object *ents[3], *rents[1];
  int error;

  failed = 0;
  if (!mspace)
    {
      fail ("dynblock mspace");
      return 1;
    }
  hdr = mspace->tio.object->tio.BLOCK_HEADER;
  blk = dwg_add_BLOCK_HEADER (dwg, "DynPolar");
  dwg_add_BLOCK (blk, "DynPolar");
  line = dwg_add_LINE (blk, &origin, &end_pt);
  solid = dwg_add_SOLID (blk, &s1, &s2, &s3, &s3);
  circle = dwg_add_CIRCLE (blk, &end_pt, 1.0);
  dwg_add_ENDBLK (blk);
  param = dwg_add_BLOCKPOLARPARAMETER (blk, "Length", "Angle", &origin,
                                       &end_pt, 10.0, 1);
  if (!param)
    {
      fail ("dwg_add_BLOCKPOLARPARAMETER");
      return 1;
    }
  graph = dynblock_test_graph (dwg, "DynPolar", &blkobj);
  ents[0] = dwg_resolve_handle (dwg, graph->nodes[1].evalexpr->absolute_ref);
  ents[1] = dwg_obj_generic_to_object (line, &error);
  ents[2] = dwg_obj_generic_to_object (solid, &error);
  rents[0] = dwg_obj_generic_to_object (circle, &error);
  ps = dwg_add_BLOCKPOLARSTRETCHACTION (
      dwg_obj_generic_to_object (param, &error), &f1, &f2, 3, ents, 1, rents,
      &disp1);
  if (!ps)
    {
      fail ("dwg_add_BLOCKPOLARSTRETCHACTION");
      return 1;
    }
  ents[0] = dwg_obj_generic_to_object (circle, &error);
  if (!dwg_add_BLOCKARRAYACTION (dwg_obj_generic_to_object (param, &error), 1,
                                 ents, 5.0, 0.0, &disp2))
    {
      fail ("dwg_add_BLOCKARRAYACTION");
      return 1;
    }
  dwg_add_INSERT (hdr, &ins_pt, "DynPolar", 1.0, 1.0, 1.0, 0.0);
  check_dynblock_polar (dwg, "dynblock_polar");
  return dynblock_roundtrip (dwg, "add_dynblock_polar", check_dynblock_polar);
}

#ifndef DISABLE_DXF
/* A handle-less R12 DXF with a block holding a LINE and a POLYLINE, written
   as R2000 and read back. The block must keep its entities and the POLYLINE
   its vertices, and the DWG must be readable. */
static int
test_preR13_dxf_blocks_to_r2000 (void)
{
  static const char dxf[]
      = "  0\nSECTION\n  2\nHEADER\n  9\n$ACADVER\n  1\nAC1009\n  0\nENDSEC\n"
        "  0\nSECTION\n  2\nBLOCKS\n"
        "  0\nBLOCK\n  8\n0\n  2\nBLK\n 70\n     0\n 10\n0.0\n 20\n0.0\n"
        " 30\n0.0\n  3\nBLK\n"
        "  0\nLINE\n  8\n0\n 10\n0.0\n 20\n0.0\n 30\n0.0\n 11\n1.0\n 21\n1.0\n"
        " 31\n0.0\n"
        "  0\nPOLYLINE\n  8\n0\n 66\n     1\n 70\n     0\n"
        "  0\nVERTEX\n  8\n0\n 10\n0.0\n 20\n0.0\n 30\n0.0\n"
        "  0\nVERTEX\n  8\n0\n 10\n1.0\n 20\n2.0\n 30\n0.0\n"
        "  0\nSEQEND\n  8\n0\n"
        "  0\nPOINT\n  8\n0\n 10\n2.0\n 20\n2.0\n 30\n0.0\n"
        "  0\nENDBLK\n  8\n0\n  0\nENDSEC\n"
        "  0\nSECTION\n  2\nENTITIES\n"
        "  0\nINSERT\n  8\n0\n  2\nBLK\n 10\n5.0\n 20\n5.0\n 30\n0.0\n"
        "  0\nENDSEC\n  0\nEOF\n";
  const char *dxffile = "preR13_blocks.dxf";
  const char *dwgfile = "preR13_blocks.dwg";
  Dwg_Data dwg = { 0 };
  Dwg_Data dwg2 = { 0 };
  FILE *fp = fopen (dxffile, "wb");
  int error, lines = 0, polylines = 0, vertices = 0, inserts = 0;
  int points = 0, block_walk = 0;
  BITCODE_BL i;

  failed = 0;
  if (!fp)
    {
      fail ("preR13_blocks: cannot create input");
      return 1;
    }
  fwrite (dxf, 1, sizeof dxf - 1, fp);
  fclose (fp);
  dwg.header.version = R_2000;
  error = dxf_read_file (dxffile, &dwg);
  unlink (dxffile);
  if (error >= DWG_ERR_CRITICAL)
    {
      fail ("preR13_blocks: dxf_read_file 0x%x", error);
      dwg_free (&dwg);
      return 1;
    }
  dwg.header.version = R_2000;
  error = dwg_write_file (dwgfile, &dwg);
  dwg_free (&dwg);
  if (error >= DWG_ERR_CRITICAL)
    {
      fail ("preR13_blocks: dwg_write_file 0x%x", error);
      unlink (dwgfile);
      return 1;
    }
  error = dwg_read_file (dwgfile, &dwg2);
  unlink (dwgfile);
  if (error >= DWG_ERR_CRITICAL)
    {
      fail ("preR13_blocks: dwg_read_file 0x%x", error);
      dwg_free (&dwg2);
      return 1;
    }
  for (i = 0; i < dwg2.num_objects; i++)
    {
      Dwg_Object *obj = &dwg2.object[i];
      if (obj->fixedtype == DWG_TYPE_BLOCK_HEADER && obj->tio.object
          && obj->tio.object->tio.BLOCK_HEADER
          && bit_eq_T (obj->tio.object->tio.BLOCK_HEADER->name, "BLK"))
        {
          Dwg_Object *o;
          for (o = get_first_owned_entity (obj); o;
               o = get_next_owned_entity (obj, o))
            {
              if (o->fixedtype == DWG_TYPE_LINE)
                lines++;
              else if (o->fixedtype == DWG_TYPE_POINT)
                points++;
              else if (o->fixedtype == DWG_TYPE_POLYLINE_2D)
                {
                  Dwg_Object *v;
                  polylines++;
                  for (v = get_first_owned_subentity (o); v;
                       v = get_next_owned_subentity (o, v))
                    if (v->fixedtype == DWG_TYPE_VERTEX_2D)
                      vertices++;
                }
            }
          /* the walk used by the DXF writer must not stop at the POLYLINE */
          for (o = get_first_owned_entity (obj); o;
               o = get_next_owned_block_entity (obj, o))
            if (o->fixedtype == DWG_TYPE_POINT)
              block_walk++;
        }
      else if (obj->fixedtype == DWG_TYPE_INSERT)
        inserts++;
    }
  dwg_free (&dwg2);
  if (lines != 1 || polylines != 1)
    fail ("preR13_blocks: block BLK has %d LINEs and %d POLYLINEs, "
          "expected 1 and 1",
          lines, polylines);
  if (vertices != 2)
    fail ("preR13_blocks: POLYLINE has %d vertices, expected 2", vertices);
  if (points != 1 || block_walk != 1)
    fail ("preR13_blocks: block BLK has %d POINTs (%d via the block walk), "
          "expected 1",
          points, block_walk);
  if (inserts != 1)
    fail ("preR13_blocks: %d INSERTs, expected 1", inserts);
  if (!numfailed ())
    ok ("preR13_blocks: R12 DXF blocks written as R2000");
  return numfailed ();
}

/* Import the DXF string, write it as DWG of the version and read that back
   into dwg2. Returns the error. */
static int
dxf_as_dwg (const char *name, const char *dxf, const size_t len,
            const Dwg_Version_Type version, Dwg_Data *dwg2)
{
  char dxffile[80], dwgfile[80];
  Dwg_Data dwg = { 0 };
  FILE *fp;
  int error;

  snprintf (dxffile, sizeof (dxffile), "%s.dxf", name);
  snprintf (dwgfile, sizeof (dwgfile), "%s.dwg", name);
  fp = fopen (dxffile, "wb");
  if (!fp)
    {
      fail ("%s: cannot create input", name);
      return DWG_ERR_IOERROR;
    }
  fwrite (dxf, 1, len, fp);
  fclose (fp);
  dwg.header.version = version;
  error = dxf_read_file (dxffile, &dwg);
  unlink (dxffile);
  if (error >= DWG_ERR_CRITICAL)
    {
      fail ("%s: dxf_read_file 0x%x", name, error);
      dwg_free (&dwg);
      return error;
    }
  dwg.header.version = version;
  error = dwg_write_file (dwgfile, &dwg);
  dwg_free (&dwg);
  if (error >= DWG_ERR_CRITICAL)
    {
      fail ("%s: dwg_write_file 0x%x", name, error);
      unlink (dwgfile);
      return error;
    }
  error = dwg_read_file (dwgfile, dwg2);
  unlink (dwgfile);
  if (error >= DWG_ERR_CRITICAL)
    {
      fail ("%s: dwg_read_file 0x%x", name, error);
      dwg_free (dwg2);
    }
  return error;
}

#  define PRER13_EXTRUSION_DXF(ext)                                             \
  "  0\nSECTION\n  2\nHEADER\n  9\n$ACADVER\n  1\nAC1009\n  0\nENDSEC\n"      \
  "  0\nSECTION\n  2\nBLOCKS\n"                                              \
  "  0\nBLOCK\n  8\n0\n  2\nBLK\n 70\n     0\n 10\n0.0\n 20\n0.0\n"           \
  " 30\n0.0\n  3\nBLK\n"                                                     \
  "  0\nLINE\n  8\n0\n 10\n0.0\n 20\n0.0\n 30\n0.0\n 11\n1.0\n 21\n1.0\n"    \
  " 31\n0.0\n"                                                               \
  "  0\nENDBLK\n  8\n0\n  0\nENDSEC\n"                                       \
  "  0\nSECTION\n  2\nENTITIES\n"                                            \
  "  0\nARC\n  8\n0\n 10\n-50.0\n 20\n0.0\n 30\n2.0\n 40\n5.0\n 50\n0.0\n"   \
  " 51\n90.0\n" ext                                                          \
  "  0\nCIRCLE\n  8\n0\n 10\n-50.0\n 20\n0.0\n 30\n0.0\n 40\n5.0\n" ext      \
  "  0\nTEXT\n  8\n0\n 10\n-50.0\n 20\n0.0\n 30\n0.0\n 40\n1.0\n  1\nO\n"    \
  ext                                                                        \
  "  0\nLINE\n  8\n0\n 10\n0.0\n 20\n0.0\n 30\n0.0\n 11\n1.0\n 21\n1.0\n"    \
  " 31\n0.0\n" ext                                                           \
  "  0\nPOINT\n  8\n0\n 10\n2.0\n 20\n2.0\n 30\n0.0\n" ext                   \
  "  0\nSOLID\n  8\n0\n 10\n0.0\n 20\n0.0\n 30\n0.0\n 11\n1.0\n 21\n0.0\n"   \
  " 31\n0.0\n 12\n0.0\n 22\n1.0\n 32\n0.0\n 13\n1.0\n 23\n1.0\n 33\n0.0\n"   \
  ext                                                                        \
  "  0\nTRACE\n  8\n0\n 10\n0.0\n 20\n0.0\n 30\n0.0\n 11\n1.0\n 21\n0.0\n"   \
  " 31\n0.0\n 12\n0.0\n 22\n1.0\n 32\n0.0\n 13\n1.0\n 23\n1.0\n 33\n0.0\n"   \
  ext                                                                        \
  "  0\nINSERT\n  8\n0\n  2\nBLK\n 10\n5.0\n 20\n5.0\n 30\n0.0\n" ext        \
  "  0\nPOLYLINE\n  8\n0\n 66\n     1\n 10\n0.0\n 20\n0.0\n 30\n0.0\n"       \
  " 70\n     0\n" ext                                                        \
  "  0\nVERTEX\n  8\n0\n 10\n0.0\n 20\n0.0\n 30\n0.0\n"                      \
  "  0\nVERTEX\n  8\n0\n 10\n1.0\n 20\n2.0\n 30\n0.0\n"                      \
  "  0\nSEQEND\n  8\n0\n"                                                    \
  "  0\nENDSEC\n  0\nEOF\n"

/* Check the extrusion of the 9 entities of PRER13_EXTRUSION_DXF. The LINE
   in the block has the default. */
static void
check_preR13_extrusions (const char *name, Dwg_Data *dwg, const double z)
{
  const int expected = z == 1.0 ? 10 : 9;
  int found = 0;
  BITCODE_BL i;

  for (i = 0; i < dwg->num_objects; i++)
    {
      Dwg_Object *obj = &dwg->object[i];
      BITCODE_3BD ext = { 9.0, 9.0, 9.0 };
      if (obj->supertype != DWG_SUPERTYPE_ENTITY
          || !dwg_dynapi_entity_value (obj->tio.entity->tio.LINE, obj->name,
                                       "extrusion", &ext, NULL))
        continue;
      if (ext.x != 0.0 || ext.y != 0.0 || (ext.z != z && ext.z != 1.0))
        fail ("%s: %s.extrusion (%g, %g, %g), expected (0, 0, %g)", name,
              obj->name, ext.x, ext.y, ext.z, z);
      else if (ext.z == z)
        found++;
    }
  if (found != expected)
    fail ("%s: %d entities with the extrusion z %g, expected %d", name, found,
          z, expected);
}

/* GH #1639: the extrusion of a preR13 entity is optional. Without it the
   entity is read with the default normal 0,0,1, not the invalid 0,0,0. */
static int
test_preR13_default_extrusion (void)
{
  static const char dxf[] = PRER13_EXTRUSION_DXF ("");
  Dwg_Data dwg2 = { 0 };

  failed = 0;
  if (dxf_as_dwg ("preR13_default_extrusion", dxf, sizeof dxf - 1, R_12, &dwg2)
      >= DWG_ERR_CRITICAL)
    return 1;
  check_preR13_extrusions ("preR13_default_extrusion", &dwg2, 1.0);
  dwg_free (&dwg2);
  if (!numfailed ())
    ok ("preR13_default_extrusion: the default normal is 0,0,1");
  return numfailed ();
}

/* GH #1638: writing a preR13 DWG sets the extrusion option bit of each
   entity with another normal than the default, and the elevation of an ARC.
   Without the bit the normal was lost, and the entity mirrored. */
static int
test_preR13_extrusion_opts (void)
{
  static const char dxf[]
      = PRER13_EXTRUSION_DXF ("210\n0.0\n220\n0.0\n230\n-1.0\n");
  Dwg_Data dwg2 = { 0 };
  BITCODE_BL i;

  failed = 0;
  if (dxf_as_dwg ("preR13_extrusion_opts", dxf, sizeof dxf - 1, R_12, &dwg2)
      >= DWG_ERR_CRITICAL)
    return 1;
  check_preR13_extrusions ("preR13_extrusion_opts", &dwg2, -1.0);
  for (i = 0; i < dwg2.num_objects; i++)
    {
      Dwg_Object *obj = &dwg2.object[i];
      if (obj->fixedtype == DWG_TYPE_ARC
          && obj->tio.entity->elevation_r11 != 2.0)
        fail ("preR13_extrusion_opts: ARC elevation %g, expected 2",
              obj->tio.entity->elevation_r11);
    }
  dwg_free (&dwg2);
  if (!numfailed ())
    ok ("preR13_extrusion_opts: the normals are kept");
  return numfailed ();
}

/* GH #1637: a preR13 DXF has no AcDbMInsertBlock subclass marker. The rows
   and columns of its INSERT make it a MINSERT. A preR13 DWG has them in
   the INSERT. */
static int
test_dxf_preR13_minsert (void)
{
  static const char dxf[]
      = "  0\nSECTION\n  2\nHEADER\n  9\n$ACADVER\n  1\nAC1009\n  0\nENDSEC\n"
        "  0\nSECTION\n  2\nBLOCKS\n"
        "  0\nBLOCK\n  8\n0\n  2\nBLK\n 70\n     0\n 10\n0.0\n 20\n0.0\n"
        " 30\n0.0\n  3\nBLK\n"
        "  0\nLINE\n  8\n0\n 10\n0.0\n 20\n0.0\n 30\n0.0\n 11\n10.0\n "
        "21\n0.0\n"
        " 31\n0.0\n"
        "  0\nENDBLK\n  8\n0\n  0\nENDSEC\n"
        "  0\nSECTION\n  2\nENTITIES\n"
        "  0\nINSERT\n  8\n0\n  2\nBLK\n 10\n0.0\n 20\n0.0\n 30\n0.0\n"
        " 70\n     2\n 71\n     3\n 44\n100.0\n 45\n50.0\n"
        "  0\nINSERT\n  8\n0\n  2\nBLK\n 10\n5.0\n 20\n5.0\n 30\n0.0\n"
        "  0\nENDSEC\n  0\nEOF\n";
  Dwg_Data dwg2 = { 0 };
  int inserts = 0, minserts = 0;
  BITCODE_BL i;

  failed = 0;
  if (dxf_as_dwg ("preR13_minsert_2000", dxf, sizeof dxf - 1, R_2000, &dwg2)
      >= DWG_ERR_CRITICAL)
    return 1;
  for (i = 0; i < dwg2.num_objects; i++)
    {
      Dwg_Object *obj = &dwg2.object[i];
      if (obj->fixedtype == DWG_TYPE_INSERT)
        inserts++;
      else if (obj->fixedtype == DWG_TYPE_MINSERT)
        {
          Dwg_Entity_MINSERT *o = obj->tio.entity->tio.MINSERT;
          minserts++;
          if (o->num_cols != 2 || o->num_rows != 3 || o->col_spacing != 100.0
              || o->row_spacing != 50.0)
            fail ("preR13_minsert: r2000 MINSERT %u x %u, %g, %g",
                  (unsigned)o->num_cols, (unsigned)o->num_rows, o->col_spacing,
                  o->row_spacing);
        }
    }
  dwg_free (&dwg2);
  if (inserts != 1 || minserts != 1)
    fail ("preR13_minsert: r2000 with %d INSERT and %d MINSERT, expected 1 "
          "and 1",
          inserts, minserts);

  memset (&dwg2, 0, sizeof (dwg2));
  inserts = minserts = 0;
  if (dxf_as_dwg ("preR13_minsert_12", dxf, sizeof dxf - 1, R_12, &dwg2)
      >= DWG_ERR_CRITICAL)
    return 1;
  for (i = 0; i < dwg2.num_objects; i++)
    {
      Dwg_Object *obj = &dwg2.object[i];
      if (obj->fixedtype == DWG_TYPE_INSERT)
        {
          Dwg_Entity_INSERT *o = obj->tio.entity->tio.INSERT;
          inserts++;
          if (o->num_cols > 1)
            {
              minserts++;
              if (o->num_cols != 2 || o->num_rows != 3
                  || o->col_spacing != 100.0 || o->row_spacing != 50.0)
                fail ("preR13_minsert: r12 INSERT %u x %u, %g, %g",
                      (unsigned)o->num_cols, (unsigned)o->num_rows,
                      o->col_spacing, o->row_spacing);
            }
        }
    }
  dwg_free (&dwg2);
  if (inserts != 2 || minserts != 1)
    fail ("preR13_minsert: r12 with %d INSERT, %d with columns, expected 2 "
          "and 1",
          inserts, minserts);
  if (!numfailed ())
    ok ("preR13_minsert: the rows and columns are kept");
  return numfailed ();
}

/* Pre-R13 has no LWPOLYLINE. It is written as POLYLINE with VERTEXes, at
   its position. */
static int
test_lwpolyline_to_preR13 (void)
{
  const char *dwgfile = "lwpolyline_r12.dwg";
  const dwg_point_2d pts[] = { { 0.0, 0.0 }, { 1.0, 2.0 }, { 3.0, 1.0 } };
  const dwg_point_3d a = { 5.0, 5.0, 0.0 }, b = { 6.0, 6.0, 0.0 };
  Dwg_Data *dwg = dwg_new_Document (R_2000, 0, 0);
  Dwg_Data dwg2 = { 0 };
  Dwg_Object *mspace;
  int error, lwpolylines = 0, polylines = 0, vertices = 0, lines = 0;
  BITCODE_BL i;

  failed = 0;
  if (!dwg)
    {
      fail ("lwpolyline_preR13: cannot create drawing");
      return 1;
    }
  mspace = dwg_model_space_object (dwg);
  dwg_add_LWPOLYLINE (mspace->tio.object->tio.BLOCK_HEADER, 3, pts);
  dwg_add_LINE (mspace->tio.object->tio.BLOCK_HEADER, &a, &b);
  dwg->header.from_version = R_2000;
  dwg->header.version = R_12;
  error = dwg_write_file (dwgfile, dwg);
  dwg->header.version = R_2000;
  dwg_free (dwg);
  free (dwg);
  if (error >= DWG_ERR_CRITICAL)
    {
      fail ("lwpolyline_preR13: dwg_write_file 0x%x", error);
      unlink (dwgfile);
      return 1;
    }
  error = dwg_read_file (dwgfile, &dwg2);
  unlink (dwgfile);
  if (error >= DWG_ERR_CRITICAL)
    {
      fail ("lwpolyline_preR13: dwg_read_file 0x%x", error);
      dwg_free (&dwg2);
      return 1;
    }
  for (i = 0; i < dwg2.num_objects; i++)
    {
      switch (dwg2.object[i].fixedtype)
        {
        case DWG_TYPE_LWPOLYLINE:
          lwpolylines++;
          break;
        case DWG_TYPE_POLYLINE_2D:
          polylines++;
          break;
        case DWG_TYPE_VERTEX_2D:
          vertices++;
          break;
        case DWG_TYPE_LINE:
          lines++;
          break;
        default:
          break;
        }
    }
  dwg_free (&dwg2);
  if (lwpolylines || polylines != 1 || vertices != 3 || lines != 1)
    fail ("lwpolyline_preR13: %d LWPOLYLINE, %d POLYLINE, %d VERTEX, %d LINE, "
          "expected 0, 1, 3, 1",
          lwpolylines, polylines, vertices, lines);
  if (!numfailed ())
    ok ("lwpolyline_preR13: LWPOLYLINE written as POLYLINE");
  return numfailed ();
}

/* A R11 drawing written as an older version: the header variables and the
   table records of the target version, and only its entities. r2.10 has
   no 3DFACE. The re-read failed with DWG_ERR_INVALIDDWG. */
static int
test_r11_to_old_versions (void)
{
  const Dwg_Version_Type versions[] = { R_2_6, R_2_10, R_9 };
  const dwg_point_3d a = { 1.0, 2.0, 0.0 }, b = { 3.0, 4.0, 0.0 };
  const dwg_point_3d c = { 5.0, 1.0, 0.0 }, d = { 5.0, 5.0, 1.0 };
  failed = 0;
  for (unsigned v = 0; v < sizeof (versions) / sizeof (versions[0]); v++)
    {
      const char *dwgfile = "r11_to_old.dwg";
      Dwg_Data *dwg = dwg_new_Document (R_11, 0, 0);
      Dwg_Data dwg2 = { 0 };
      Dwg_Object *mspace;
      int error, lines = 0, faces = 0;
      const int want_faces = versions[v] >= R_2_4 ? 1 : 0;
      if (!dwg)
        {
          fail ("r11_to_old: cannot create drawing");
          return 1;
        }
      mspace = dwg_model_space_object (dwg);
      dwg_add_LINE (mspace->tio.object->tio.BLOCK_HEADER, &a, &b);
      dwg_add_3DFACE (mspace->tio.object->tio.BLOCK_HEADER, &a, &b, &c, &d);
      dwg->header.from_version = R_11;
      dwg->header.version = versions[v];
      error = dwg_write_file (dwgfile, dwg);
      dwg->header.version = R_11;
      dwg_free (dwg);
      free (dwg);
      if (error >= DWG_ERR_CRITICAL)
        {
          fail ("r11_to_old %s: dwg_write_file 0x%x",
                dwg_version_type (versions[v]), error);
          unlink (dwgfile);
          continue;
        }
      error = dwg_read_file (dwgfile, &dwg2);
      unlink (dwgfile);
      if (error >= DWG_ERR_CRITICAL)
        {
          fail ("r11_to_old %s: dwg_read_file 0x%x",
                dwg_version_type (versions[v]), error);
          dwg_free (&dwg2);
          continue;
        }
      for (BITCODE_BL i = 0; i < dwg2.num_objects; i++)
        {
          if (dwg2.object[i].fixedtype == DWG_TYPE_LINE)
            lines++;
          else if (dwg2.object[i].fixedtype == DWG_TYPE__3DFACE)
            faces++;
        }
      dwg_free (&dwg2);
      if (lines != 1 || faces != want_faces)
        fail ("r11_to_old %s: %d LINE, %d 3DFACE, expected 1, %d",
              dwg_version_type (versions[v]), lines, faces, want_faces);
    }
  if (!numfailed ())
    ok ("r11_to_old: R11 written as r2.6, r2.10 and r9");
  return numfailed ();
}

/* GH #1636: the optional fields of the pre-R13 entities are only stored
   with their option bits, and the table records are referred to by index.
   A r13+ drawing written as pre-R13 DWG lost the style of the TEXT, the
   widths and bulges of the POLYLINE and its VERTEXes, the angle of the POINT
   and the color, and all entities were on the first layer. */
static int
test_preR13_dwg_optional_fields (void)
{
  const char *dwgfile = "preR13_optional.dwg";
  const dwg_point_2d pts[] = { { 0.0, 0.0 }, { 1.0, 2.0 }, { 3.0, 1.0 } };
  const dwg_point_3d pt = { 1.0, 2.0, 0.0 }, pt2 = { 3.0, 4.0, 0.0 };
  Dwg_Data *dwg = dwg_new_Document (R_2000, 0, 0);
  Dwg_Data dwg2 = { 0 };
  Dwg_Object *mspace = dwg ? dwg_model_space_object (dwg) : NULL;
  Dwg_Object_BLOCK_HEADER *hdr
      = mspace ? mspace->tio.object->tio.BLOCK_HEADER : NULL;
  Dwg_Object_STYLE *style;
  Dwg_Object_LAYER *layer;
  Dwg_Entity_TEXT *text;
  Dwg_Entity_POLYLINE_2D *pline;
  Dwg_Entity_POINT *point;
  int error, texts = 0, plines = 0, vertices = 0, bulges = 0, points = 0;
  BITCODE_BL i;

  failed = 0;
  if (!hdr)
    {
      fail ("preR13_dwg_optional: cannot create drawing");
      return 1;
    }
  layer = dwg_add_LAYER (dwg, "L1");
  style = dwg_add_STYLE (dwg, "NARROW");
  text = dwg_add_TEXT (hdr, "text", &pt, 2.5);
  pline = dwg_add_POLYLINE_2D (hdr, 3, pts);
  point = dwg_add_POINT (hdr, &pt2);
  if (layer && style && text && pline && point)
    {
      Dwg_Object *obj = dwg_obj_generic_to_object (point, &error);
      text->style = dwg_add_handleref (
          dwg, 5, dwg_obj_generic_handlevalue (style), NULL);
      pline->start_width = 0.5;
      pline->end_width = 0.25;
      point->x_ang = deg2rad (30.0);
      obj->tio.entity->layer = dwg_add_handleref (
          dwg, 5, dwg_obj_generic_handlevalue (layer), NULL);
      obj->tio.entity->color.index = 3;
      for (i = 0; i < dwg->num_objects; i++)
        {
          /* the 2nd vertex */
          if (dwg->object[i].fixedtype == DWG_TYPE_VERTEX_2D
              && dwg->object[i].tio.entity->tio.VERTEX_2D->point.x == 1.0)
            {
              Dwg_Entity_VERTEX_2D *v
                  = dwg->object[i].tio.entity->tio.VERTEX_2D;
              v->bulge = 1.0;
              v->start_width = 0.5;
              v->end_width = 0.125;
            }
        }
    }
  else
    fail ("preR13_dwg_optional: cannot add the entities");
  dwg->header.from_version = R_2000;
  dwg->header.version = R_12;
  error = dwg_write_file (dwgfile, dwg);
  dwg->header.version = R_2000;
  dwg_free (dwg);
  free (dwg);
  if (error >= DWG_ERR_CRITICAL)
    {
      fail ("preR13_dwg_optional: dwg_write_file 0x%x", error);
      unlink (dwgfile);
      return 1;
    }
  error = dwg_read_file (dwgfile, &dwg2);
  unlink (dwgfile);
  if (error >= DWG_ERR_CRITICAL)
    {
      fail ("preR13_dwg_optional: dwg_read_file 0x%x", error);
      dwg_free (&dwg2);
      return 1;
    }
#  define NEAR(a, b) (fabs ((a) - (b)) < 1e-6)
  for (i = 0; i < dwg2.num_objects; i++)
    {
      const Dwg_Object *obj = &dwg2.object[i];
      const Dwg_Object_Entity *ent = obj->tio.entity;
      if (obj->supertype != DWG_SUPERTYPE_ENTITY || !ent)
        continue;
      if (obj->fixedtype == DWG_TYPE_TEXT)
        {
          char *name
              = ent->tio.TEXT->style
                    ? dwg_handle_name (&dwg2, "STYLE", ent->tio.TEXT->style)
                    : NULL;
          texts++;
          if (!name || strcmp (name, "NARROW"))
            fail ("preR13_dwg_optional: TEXT style %s, expected NARROW",
                  name ? name : "(none)");
          free (name);
        }
      else if (obj->fixedtype == DWG_TYPE_POLYLINE_2D)
        {
          const Dwg_Entity_POLYLINE_2D *_o = ent->tio.POLYLINE_2D;
          plines++;
          if (!NEAR (_o->start_width, 0.5) || !NEAR (_o->end_width, 0.25))
            fail ("preR13_dwg_optional: POLYLINE widths %f %f, expected 0.5 "
                  "0.25",
                  _o->start_width, _o->end_width);
        }
      else if (obj->fixedtype == DWG_TYPE_VERTEX_2D)
        {
          const Dwg_Entity_VERTEX_2D *_o = ent->tio.VERTEX_2D;
          vertices++;
          if (_o->point.x == 1.0)
            {
              if (NEAR (_o->bulge, 1.0))
                bulges++;
              if (!NEAR (_o->start_width, 0.5) || !NEAR (_o->end_width, 0.125))
                fail ("preR13_dwg_optional: VERTEX widths %f %f, expected "
                      "0.5 0.125",
                      _o->start_width, _o->end_width);
            }
          else if (_o->bulge != 0.0 || _o->start_width != 0.0)
            fail ("preR13_dwg_optional: VERTEX bulge %f, width %f, expected "
                  "none",
                  _o->bulge, _o->start_width);
        }
      else if (obj->fixedtype == DWG_TYPE_POINT)
        {
          char *name = ent->layer
                           ? dwg_handle_name (&dwg2, "LAYER", ent->layer)
                           : NULL;
          points++;
          if (!NEAR (ent->tio.POINT->x_ang, deg2rad (30.0)))
            fail ("preR13_dwg_optional: POINT x_ang %f, expected %f",
                  ent->tio.POINT->x_ang, deg2rad (30.0));
          if (!name || strcmp (name, "L1"))
            fail ("preR13_dwg_optional: POINT layer %s, expected L1",
                  name ? name : "(none)");
          if (!(ent->flag_r11 & FLAG_R11_HAS_COLOR) || ent->color_r11 != 3)
            fail ("preR13_dwg_optional: POINT color %d, flag 0x%x, expected 3",
                  (int)ent->color_r11, (unsigned)ent->flag_r11);
          free (name);
        }
    }
#  undef NEAR
  dwg_free (&dwg2);
  if (texts != 1 || plines != 1 || vertices != 3 || bulges != 1 || points != 1)
    fail ("preR13_dwg_optional: %d TEXT, %d POLYLINE, %d VERTEX, %d with "
          "bulge, %d POINT, expected 1, 1, 3, 1, 1",
          texts, plines, vertices, bulges, points);
  if (!numfailed ())
    ok ("preR13_dwg_optional: style, widths, bulge, angle, layer and color "
        "kept");
  return numfailed ();
}

/* GH #1636: the groups left out of the pre-R13 DXF of a r13+ drawing must
   stay in the pre-R13 DWG: the flag of a 3D POLYLINE was not encoded, with
   its option bit set, and the DWG could not be decoded again. */
static int
test_polyline_3d_to_preR13 (void)
{
  const char *dwgfile = "polyline_3d_r11.dwg";
  const dwg_point_3d pts[]
      = { { 0.0, 0.0, 1.0 }, { 1.0, 2.0, 2.0 }, { 3.0, 1.0, 3.0 } };
  const dwg_point_3d a = { 5.0, 5.0, 0.0 }, b = { 6.0, 7.0, 0.0 };
  Dwg_Data *dwg = dwg_new_Document (R_2000, 0, 0);
  Dwg_Data dwg1 = { 0 }, dwg2 = { 0 };
  Dwg_Object *mspace;
  int error, polylines = 0, vertices = 0, lines = 0, others = 0;
  BITCODE_BL i;

  failed = 0;
  if (!dwg)
    {
      fail ("polyline_3d_preR13: cannot create drawing");
      return 1;
    }
  mspace = dwg_model_space_object (dwg);
  dwg_add_POLYLINE_3D (mspace->tio.object->tio.BLOCK_HEADER, 3, pts);
  dwg_add_LINE (mspace->tio.object->tio.BLOCK_HEADER, &a, &b);
  /* via a r2000 DWG: the add API marks the drawing as imported, which is
     encoded as from the same version */
  error = dwg_write_file (dwgfile, dwg);
  dwg_free (dwg);
  free (dwg);
  if (error < DWG_ERR_CRITICAL)
    error = dwg_read_file (dwgfile, &dwg1);
  unlink (dwgfile);
  if (error >= DWG_ERR_CRITICAL)
    {
      fail ("polyline_3d_preR13: r2000 DWG 0x%x", error);
      dwg_free (&dwg1);
      return 1;
    }
  dwg1.header.version = R_11;
  error = dwg_write_file (dwgfile, &dwg1);
  dwg1.header.version = R_2000;
  dwg_free (&dwg1);
  if (error >= DWG_ERR_CRITICAL)
    {
      fail ("polyline_3d_preR13: dwg_write_file 0x%x", error);
      unlink (dwgfile);
      return 1;
    }
  error = dwg_read_file (dwgfile, &dwg2);
  unlink (dwgfile);
  if (error >= DWG_ERR_CRITICAL)
    {
      fail ("polyline_3d_preR13: dwg_read_file 0x%x", error);
      dwg_free (&dwg2);
      return 1;
    }
  for (i = 0; i < dwg2.num_objects; i++)
    {
      const Dwg_Object *obj = &dwg2.object[i];
      switch (obj->fixedtype)
        {
        case DWG_TYPE_POLYLINE_3D:
          polylines++;
          break;
        case DWG_TYPE_VERTEX_3D:
          vertices++;
          break;
        case DWG_TYPE_LINE:
          if (obj->tio.entity->tio.LINE->end.x == 6.0
              && obj->tio.entity->tio.LINE->end.y == 7.0)
            lines++;
          break;
        case DWG_TYPE_POLYLINE_2D:
        case DWG_TYPE_VERTEX_2D:
          others++;
          break;
        default:
          break;
        }
    }
  dwg_free (&dwg2);
  if (polylines != 1 || vertices != 3 || lines != 1 || others)
    fail ("polyline_3d_preR13: %d 3D POLYLINE, %d 3D VERTEX, %d LINE, %d 2D, "
          "expected 1, 3, 1, 0",
          polylines, vertices, lines, others);
  if (!numfailed ())
    ok ("polyline_3d_preR13: 3D POLYLINE written with its flag");
  return numfailed ();
}

/* The same for the R12 DXF output: a POLYLINE with VERTEXes and SEQEND at the
   position of the LWPOLYLINE, followed by the LINE. */
/* Whether the binary DXF FILE has group CODE with the value D. */
static int
dxfb_has_real (const char *file, const int code, const double d)
{
  FILE *fp = fopen (file, "rb");
  unsigned char *buf = NULL;
  long size = 0, i;
  int j, found = 0;

  if (fp && !fseek (fp, 0, SEEK_END) && (size = ftell (fp)) > 0)
    buf = (unsigned char *)malloc (size);
  if (buf && !fseek (fp, 0, SEEK_SET)
      && fread (buf, 1, size, fp) == (size_t)size)
    for (i = 0; !found && i + 10 <= size; i++)
      if (buf[i] == (code & 0xff) && buf[i + 1] == (code >> 8))
        {
          union
          {
            double d;
            BITCODE_RLL u;
          } v;
          v.u = 0;
          for (j = 7; j >= 0; j--)
            v.u = (v.u << 8) | buf[i + 2 + j];
          found = fabs (v.d - d) < 1e-9;
        }
  free (buf);
  if (fp)
    fclose (fp);
  return found;
}

/* Whether FILE has the N bytes S between its first VERTEX and the SEQEND. */
static int
dxf_vertex_has (const char *file, const char *s, const size_t n)
{
  static char buf[65536];
  FILE *fp = fopen (file, "rb");
  size_t size = fp ? fread (buf, 1, sizeof (buf), fp) : 0, i = 0;

  if (fp)
    fclose (fp);
  while (i + 6 <= size && memcmp (&buf[i], "VERTEX", 6))
    i++;
  for (; i + n <= size && memcmp (&buf[i], "SEQEND", 6); i++)
    if (!memcmp (&buf[i], s, n))
      return 1;
  return 0;
}

static int
test_write_solid_trace_elevation (void)
{
  const dwg_point_3d a = { 1, 2, 2.5 }, b = { 5, 6, -3 };
  const dwg_point_2d pts[] = { { 3, 2 }, { 1, 4 }, { 3, 4 } };
  const char file[] = "write_solid_trace_elevation.dxf";
  Dwg_Data *dwg = dwg_new_Document (R_2013, 0, 0);
  Dwg_Object *ms = dwg ? dwg_model_space_object (dwg) : NULL;
  Dwg_Object_BLOCK_HEADER *block
      = ms ? ms->tio.object->tio.BLOCK_HEADER : NULL;

  failed = 0;
  unlink (file);
  if (!block || !dwg_add_SOLID (block, &a, &pts[0], &pts[1], &pts[2])
      || !dwg_add_TRACE (block, &b, &pts[0], &pts[1], &pts[2])
      || dxf_write_file (file, dwg, 1) >= DWG_ERR_CRITICAL)
    fail ("write_solid_trace_elevation: cannot write binary DXF");
  else
    for (int code = 30; code <= 33; code++)
      if (!dxfb_has_real (file, code, 2.5) || !dxfb_has_real (file, code, -3))
        fail ("write_solid_trace_elevation: missing elevation at %d", code);
  unlink (file);
  if (dwg)
    {
      dwg_free (dwg);
      free (dwg);
    }
  if (!numfailed ())
    ok ("write_solid_trace_elevation");
  return numfailed ();
}

/* GH #992: public dxf_write_file(), ASCII and binary, roundtrips.
   The binary DXF angles are in degrees, as in ASCII DXF. The VERTEX
   widths 0 are written, as a reader takes the POLYLINE widths. */
static int
test_dxf_write_file (void)
{
  const dwg_point_3d a = { 1.0, 2.0, 0.0 }, b = { 3.0, 4.0, 0.0 };
  const dwg_point_2d pts[] = { { 1.0, 2.0 }, { 3.0, 4.0 } };
  /* 40 0.0 and 41 0.0, 20 bytes in binary and in ASCII DXF */
  static const char zero[2][21] = { { 40, 0, 0, 0, 0, 0, 0, 0, 0, 0, 41 },
                                    " 40\r\n0.0\r\n 41\r\n0.0\r\n" };
  char file[] = "add_test_992.dxf";
  int binary, ret = 0;

  for (binary = 0; binary <= 1; binary++)
    {
      Dwg_Data *dwg = dwg_new_Document (R_2000, 0, 0);
      Dwg_Data in = { 0 };
      Dwg_Object *mspace;
      Dwg_Object *obj;
      Dwg_Entity_TEXT *text;
      Dwg_Entity_POLYLINE_2D *pline;
      int error, lines = 0;
      unsigned i;

      failed = 0;
      if (!dwg)
        {
          fail ("dxf_write_file: cannot create drawing");
          return 1;
        }
      mspace = dwg_model_space_object (dwg);
      dwg_add_LINE (mspace->tio.object->tio.BLOCK_HEADER, &a, &b);
      text = dwg_add_TEXT (mspace->tio.object->tio.BLOCK_HEADER, "angle", &a,
                           1.0);
      text->rotation = deg2rad (37.5);
      dwg->header_vars.ANGBASE = deg2rad (11.75);
      pline
          = dwg_add_POLYLINE_2D (mspace->tio.object->tio.BLOCK_HEADER, 2, pts);
      pline->start_width = pline->end_width = 2.5;
      unlink (file);
      error = dxf_write_file (file, dwg, binary);
      if (error >= DWG_ERR_CRITICAL)
        fail ("dxf_write_file binary=%d: 0x%x", binary, error);
      if (binary && !dxfb_has_real (file, 50, 37.5))
        fail ("dxf_write_file binary=1: TEXT 50 is not 37.5 degrees");
      if (binary && !dxfb_has_real (file, 50, 11.75))
        fail ("dxf_write_file binary=1: $ANGBASE 50 is not 11.75 degrees");
      if (!dxf_vertex_has (file, zero[!binary], 20))
        fail ("dxf_write_file binary=%d: no VERTEX widths 0", binary);
      /* never overwrite */
      error = dxf_write_file (file, dwg, binary);
      if (!(error & DWG_ERR_IOERROR))
        fail ("dxf_write_file binary=%d overwrote an existing file", binary);
      dwg_free (dwg);
      free (dwg);

      error = dxf_read_file (file, &in);
      unlink (file);
      if (error >= DWG_ERR_CRITICAL)
        fail ("dxf_write_file binary=%d: dxf_read_file 0x%x", binary, error);
      for (i = 0; i < in.num_objects; i++)
        {
          obj = &in.object[i];
          if (obj->fixedtype == DWG_TYPE_LINE)
            lines++;
        }
      if (lines != 1)
        fail ("dxf_write_file binary=%d: %d LINEs, expected 1", binary, lines);
      dwg_free (&in);
      if (failed)
        ret = 1;
      else
        ok ("dxf_write_file binary=%d", binary);
    }
  return ret;
}

/* The DXF writers find the VERTEX and SEQEND of the polylines added by
   the API. */
static int
test_add_polyline_dxf_sequence (void)
{
  const dwg_point_2d p2[] = { { 1, 2 }, { 3, 4 } };
  const dwg_point_3d p3[]
      = { { 1, 2, 0 }, { 3, 4, 1 }, { 5, 6, 2 }, { 7, 8, 3 } };
  const dwg_face faces[] = { { 1, 2, 3, 0 } };
  const char file[] = "add_polyline_dxf_sequence.dxf";

  failed = 0;
  for (int k = 0; k < 4; k++)
    {
      Dwg_Data *dwg = dwg_new_Document (R_2000, 0, 0);
      Dwg_Object_BLOCK_HEADER *ms
          = dwg_model_space_object (dwg)->tio.object->tio.BLOCK_HEADER;
      Dwg_Data in = { 0 };
      unsigned vertices = 0, seqends = 0;

      if (k == 0)
        dwg_add_POLYLINE_2D (ms, 2, p2);
      else if (k == 1)
        dwg_add_POLYLINE_3D (ms, 2, p3);
      else if (k == 2)
        dwg_add_POLYLINE_PFACE (ms, 4, 1, p3, faces);
      else
        dwg_add_POLYLINE_MESH (ms, 2, 2, p3);
      unlink (file);
      dxf_write_file (file, dwg, 0);
      dwg_free (dwg);
      free (dwg);
      dxf_read_file (file, &in);
      unlink (file);
      for (BITCODE_BL i = 0; i < in.num_objects; i++)
        {
          vertices += !strncmp (in.object[i].name, "VERTEX", 6);
          seqends += in.object[i].fixedtype == DWG_TYPE_SEQEND;
        }
      dwg_free (&in);
      if (!vertices || seqends != 1)
        fail ("add_polyline_dxf_sequence %d: %u VERTEX, %u SEQEND", k,
              vertices, seqends);
    }
  if (!numfailed ())
    ok ("add_polyline_dxf_sequence");
  return numfailed ();
}

/* GHSA-vj62-wp5x-vw7v: a BLOCK_HEADER reconstructed from JSON or DXF may lack
   its parent or its object data. The block and entity walkers must return
   NULL for it, and the DXF writers skip it, instead of dereferencing it. */
static int
test_incomplete_block_header (void)
{
  Dwg_Data *dwg = dwg_new_Document (R_2000, 0, 0);
  Dwg_Object_BLOCK_HEADER *blk;
  Dwg_Object *hobj;
  Dwg_Object_Object *saved;
  Dwg_Object bad;
  char file[] = "add_test_vj62.dxf";
  int error = 0, binary;

  failed = 0;
  if (!dwg)
    {
      fail ("incomplete_block_header: cannot create drawing");
      return 1;
    }
  blk = dwg_add_BLOCK_HEADER (dwg, "incomplete");
  hobj = blk ? dwg_obj_generic_to_object (blk, &error) : NULL;
  if (!hobj)
    {
      fail ("incomplete_block_header: no BLOCK_HEADER added");
      dwg_free (dwg);
      free (dwg);
      return 1;
    }

#  define CHECK_NULL(expr)                                                      \
  if ((expr) != NULL)                                                         \
  fail ("incomplete_block_header: " #expr " is not NULL")
  // without a parent
  memset (&bad, 0, sizeof (bad));
  bad.fixedtype = DWG_TYPE_BLOCK_HEADER;
  bad.tio.object = hobj->tio.object;
  CHECK_NULL (dwg_next_object (&bad));
  CHECK_NULL (get_first_owned_block (&bad));
  CHECK_NULL (get_next_owned_block (&bad, hobj));
  CHECK_NULL (get_last_owned_block (&bad));
  CHECK_NULL (get_first_owned_entity (&bad));
  CHECK_NULL (get_next_owned_entity (&bad, hobj));
  CHECK_NULL (get_next_owned_block_entity (&bad, hobj));
  CHECK_NULL (get_first_owned_subentity (&bad));
  CHECK_NULL (get_next_owned_subentity (&bad, hobj));
  // with a parent, but without the object data
  bad.parent = dwg;
  bad.tio.object = NULL;
  CHECK_NULL (get_first_owned_block (&bad));
  CHECK_NULL (get_next_owned_block (&bad, hobj));
  CHECK_NULL (get_last_owned_block (&bad));
  CHECK_NULL (get_first_owned_entity (&bad));
  CHECK_NULL (get_next_owned_entity (&bad, hobj));
  CHECK_NULL (get_next_owned_block_entity (&bad, hobj));
  CHECK_NULL (get_first_owned_subentity (&bad));
  CHECK_NULL (get_next_owned_subentity (&bad, hobj));
#  undef CHECK_NULL

  // the writers skip the incomplete BLOCK_HEADER of the drawing
  saved = hobj->tio.object;
  hobj->tio.object = NULL;
  for (binary = 0; binary <= 1; binary++)
    {
      unlink (file);
      error = dxf_write_file (file, dwg, binary);
      if (error >= DWG_ERR_CRITICAL)
        fail ("incomplete_block_header: dxf_write_file binary=%d: 0x%x",
              binary, error);
      unlink (file);
    }
  hobj->tio.object = saved;
  dwg_free (dwg);
  free (dwg);
  if (failed)
    return 1;
  ok ("incomplete_block_header: walkers and DXF writers skip it");
  return 0;
}

#  ifndef DISABLE_JSON
/* GH #992: public dwg_write_json() and dwg_write_geojson(). */
static int
test_json_write_file (void)
{
  // written as 1.5e-10: trimming trailing zeros must not cut the exponent
  const dwg_point_3d a = { 1.5e-10, 2.0, 0.0 }, b = { 3.0, 4.0, 0.0 };
  const char *file = "add_test_992.json";
  int geo, ret = 0;

  for (geo = 0; geo <= 1; geo++)
    {
      Dwg_Data *dwg = dwg_new_Document (R_2000, 0, 0);
      Dwg_Object *mspace;
      FILE *fh;
      static char buf[32768];
      size_t n = 0;
      int error;

      failed = 0;
      if (!dwg)
        {
          fail ("dwg_write_json: cannot create drawing");
          return 1;
        }
      mspace = dwg_model_space_object (dwg);
      dwg_add_LINE (mspace->tio.object->tio.BLOCK_HEADER, &a, &b);
      unlink (file);
      error = geo ? dwg_write_geojson (file, dwg) : dwg_write_json (file, dwg);
      if (error >= DWG_ERR_CRITICAL)
        fail ("dwg_write_json geo=%d: 0x%x", geo, error);
      /* never overwrite */
      error = geo ? dwg_write_geojson (file, dwg) : dwg_write_json (file, dwg);
      if (!(error & DWG_ERR_IOERROR))
        fail ("dwg_write_json geo=%d overwrote an existing file", geo);
      dwg_free (dwg);
      free (dwg);

      fh = fopen (file, "rb");
      if (fh)
        {
          n = fread (buf, 1, sizeof (buf) - 1, fh);
          fclose (fh);
        }
      buf[n] = '\0';
      unlink (file);
      if (!n || buf[0] != '{')
        fail ("dwg_write_json geo=%d: no JSON object written", geo);
      else if (geo && !strstr (buf, "FeatureCollection"))
        fail ("dwg_write_geojson: no FeatureCollection");
      else if (!geo && !strstr (buf, "\"created_by\""))
        fail ("dwg_write_json: no created_by");
      else if (!geo && !strstr (buf, "e-10"))
        fail ("dwg_write_json: exponent of 1.5e-10 cut");
      if (failed)
        ret = 1;
      else
        ok ("dwg_write_json geo=%d", geo);
    }
  return ret;
}

#  endif

static int
test_lwpolyline_to_preR13_dxf (void)
{
  const dwg_point_2d pts[] = { { 0.0, 0.0 }, { 1.0, 2.0 }, { 3.0, 1.0 } };
  const dwg_point_3d a = { 5.0, 5.0, 0.0 }, b = { 6.0, 6.0, 0.0 };
  Dwg_Data *dwg = dwg_new_Document (R_2000, 0, 0);
  Bit_Chain dat = { 0 };
  Dwg_Object *mspace;
  char code[128], line[128], order[64] = "";
  const char *entity = line;
  int error, polylines = 0, vertices = 0, seqends = 0, lw = 0;
  FILE *fh = tmpfile ();

  failed = 0;
  if (!dwg || !fh)
    {
      fail ("lwpolyline_preR13_dxf: cannot create drawing or file");
      return 1;
    }
  mspace = dwg_model_space_object (dwg);
  dwg_add_LWPOLYLINE (mspace->tio.object->tio.BLOCK_HEADER, 3, pts);
  dwg_add_LINE (mspace->tio.object->tio.BLOCK_HEADER, &a, &b);
  dwg->header.from_version = R_2000;
  dwg->header.version = R_12;
  dat.fh = fh;
  dat.from_version = R_2000;
  dat.version = R_12;
  dat.opts = dwg->opts;
  error = dwg_write_dxf (&dat, dwg);
  dwg->header.version = R_2000;
  dwg_free (dwg);
  free (dwg);
  if (error >= DWG_ERR_CRITICAL)
    fail ("lwpolyline_preR13_dxf: dwg_write_dxf 0x%x", error);
  rewind (fh);
  while (fgets (code, sizeof (code), fh) && fgets (line, sizeof (line), fh))
    {
      /* pairs of the group code line and the value line */
      if (atoi (code) == 0)
        {
          line[strcspn (line, "\r\n")] = '\0';
          /* entity is the value line */
          if (!strcmp (entity, "LWPOLYLINE"))
            lw++;
          else if (!strcmp (entity, "POLYLINE"))
            polylines++;
          else if (!strcmp (entity, "VERTEX"))
            vertices++;
          else if (!strcmp (entity, "SEQEND"))
            seqends++;
          if (strlen (order) < sizeof (order) - 2
              && (!strcmp (entity, "POLYLINE") || !strcmp (entity, "LINE")))
            strcat (order, !strcmp (entity, "LINE") ? "L" : "P");
        }
    }
  fclose (fh);
  if (lw || polylines != 1 || vertices != 3 || seqends != 1
      || strcmp (order, "PL"))
    fail ("lwpolyline_preR13_dxf: %d LWPOLYLINE, %d POLYLINE, %d VERTEX, "
          "%d SEQEND, order %s, expected 0, 1, 3, 1, PL",
          lw, polylines, vertices, seqends, order);
  if (!numfailed ())
    ok ("lwpolyline_preR13_dxf: LWPOLYLINE written as POLYLINE");
  return numfailed ();
}

/* GH #1636: a binary DXF before r13 has group codes of one byte, with 255
   before a code of two bytes, and the value by the range of the code. It
   was written with the BLOCK_RECORD table and the handles of r13+, with a
   67 of one byte, and without the VERTEXes and the SEQEND of a POLYLINE. */
static int
test_preR13_dxfb (void)
{
  const char *dxbfile = "preR13.dxb";
  const int lvl = loglevel;
  const dwg_point_2d pts[] = { { 0.0, 0.0 }, { 1.0, 2.0 }, { 3.0, 1.0 } };
  const dwg_point_3d pt = { 1.0, 2.0, 0.0 }, pt2 = { 3.0, 4.0, 0.0 };
  Dwg_Data *dwg = dwg_new_Document (R_2000, 0, 0);
  Dwg_Data dwg2 = { 0 };
  Dwg_Object *mspace = dwg ? dwg_model_space_object (dwg) : NULL;
  Dwg_Object_BLOCK_HEADER *hdr
      = mspace ? mspace->tio.object->tio.BLOCK_HEADER : NULL;
  Dwg_Object_BLOCK_HEADER *blk;
  Bit_Chain dat = { 0 };
  unsigned char *buf = NULL;
  char section[16] = "";
  long size = 0, pos;
  int error, polylines = 0, vertices = 0, seqends = 0, inserts = 0;
  int blocks = 0, records = 0, at_eof = 0, last_section = 0;
  BITCODE_BL i;

  failed = 0;
  dat.fh = hdr ? fopen (dxbfile, "wb") : NULL;
  if (!dat.fh)
    {
      fail ("preR13_dxfb: cannot create drawing or file");
      if (dwg)
        {
          dwg_free (dwg);
          free (dwg);
        }
      return 1;
    }
  blk = dwg_add_BLOCK_HEADER (dwg, "BLK");
  dwg_add_BLOCK (blk, "BLK");
  dwg_add_LINE (blk, &pt, &pt2);
  dwg_add_ENDBLK (blk);
  dwg_add_INSERT (hdr, &pt, "BLK", 2.0, 3.0, 1.0, 0.0);
  dwg_add_POLYLINE_2D (hdr, 3, pts);
  dwg_add_TEXT (hdr, "text", &pt2, 2.5);
  dwg->header.from_version = R_2000;
  dwg->header.version = R_12;
  dat.from_version = R_2000;
  dat.version = R_12;
  dat.opts = dwg->opts;
  error = dwg_write_dxfb (&dat, dwg);
  fclose (dat.fh);
  dwg->header.version = R_2000;
  dwg_free (dwg);
  free (dwg);
  loglevel = lvl;
  if (error >= DWG_ERR_CRITICAL)
    fail ("preR13_dxfb: dwg_write_dxfb 0x%x", error);
  dat.fh = fopen (dxbfile, "rb");
  if (dat.fh && !fseek (dat.fh, 0, SEEK_END) && (size = ftell (dat.fh)) > 22
      && !fseek (dat.fh, 0, SEEK_SET)
      && (buf = (unsigned char *)malloc ((size_t)size + 1)))
    {
      if (fread (buf, 1, (size_t)size, dat.fh) != (size_t)size)
        size = 0;
      buf[size] = '\0';
    }
  if (dat.fh)
    fclose (dat.fh);
  if (!buf || size <= 22 || memcmp (buf, "AutoCAD Binary DXF\r\n\x1a", 22))
    {
      fail ("preR13_dxfb: no binary DXF of %ld bytes", size);
      free (buf);
      unlink (dxbfile);
      return numfailed ();
    }
  /* all the groups, by the pre-R13 layout */
  pos = 22;
  while (pos < size && !at_eof)
    {
      unsigned code = buf[pos++];
      const char *str = NULL;
      if (code == 255 && pos + 2 <= size)
        {
          code = buf[pos] | (buf[pos + 1] << 8);
          pos += 2;
        }
      if (code <= 9 || code == 999 || (code >= 1000 && code <= 1009))
        {
          if (code == 1004) /* a chunk with its length */
            pos += 1 + buf[pos];
          else
            {
              str = (const char *)&buf[pos];
              pos += (long)strlen (str) + 1;
            }
        }
      else if ((code >= 10 && code <= 59) || (code >= 140 && code <= 147)
               || (code >= 210 && code <= 239)
               || (code >= 1010 && code <= 1059))
        pos += 8;
      else if ((code >= 60 && code <= 79) || (code >= 170 && code <= 178)
               || (code >= 1060 && code <= 1070))
        pos += 2;
      else if (code == 1071)
        pos += 4;
      else
        {
          fail ("preR13_dxfb: group %u at %ld is no pre-R13 group", code,
                pos - 1);
          break;
        }
      if (code == 2 && last_section)
        {
          strncpy (section, str, sizeof (section) - 1);
          section[sizeof (section) - 1] = '\0';
        }
      else if (code == 2 && !strcmp (section, "TABLES")
               && !strcmp (str, "BLOCK_RECORD"))
        records++;
      last_section = code == 0 && !strcmp (str, "SECTION");
      if (code != 0)
        continue;
      if (!strcmp (str, "EOF"))
        at_eof = 1;
      else if (!strcmp (str, "POLYLINE"))
        polylines++;
      else if (!strcmp (str, "VERTEX"))
        vertices++;
      else if (!strcmp (str, "SEQEND"))
        seqends++;
      else if (!strcmp (str, "INSERT"))
        inserts++;
      else if (!strcmp (str, "BLOCK") && !strcmp (section, "BLOCKS"))
        blocks++;
    }
  free (buf);
  if (!at_eof || pos != size)
    fail ("preR13_dxfb: no EOF at the end, at %ld of %ld", pos, size);
  if (polylines != 1 || vertices != 3 || seqends != 1 || inserts != 1
      || blocks < 1 || records)
    fail ("preR13_dxfb: %d POLYLINE, %d VERTEX, %d SEQEND, %d INSERT, %d "
          "BLOCK, %d BLOCK_RECORD tables, expected 1, 3, 1, 1, >= 1, 0",
          polylines, vertices, seqends, inserts, blocks, records);
  /* and our importer reads it */
  polylines = vertices = inserts = 0;
  error = dxf_read_file (dxbfile, &dwg2);
  loglevel = lvl;
  unlink (dxbfile);
  if (error >= DWG_ERR_CRITICAL)
    fail ("preR13_dxfb: dxf_read_file 0x%x", error);
  for (i = 0; i < dwg2.num_objects; i++)
    {
      if (dwg2.object[i].fixedtype == DWG_TYPE_POLYLINE_2D)
        polylines++;
      else if (dwg2.object[i].fixedtype == DWG_TYPE_VERTEX_2D)
        vertices++;
      else if (dwg2.object[i].fixedtype == DWG_TYPE_INSERT)
        inserts++;
    }
  dwg_free (&dwg2);
  if (polylines != 1 || vertices != 3 || inserts != 1)
    fail ("preR13_dxfb: read %d POLYLINE, %d VERTEX, %d INSERT, expected 1, "
          "3, 1",
          polylines, vertices, inserts);
  if (!numfailed ())
    ok ("preR13_dxfb: only pre-R13 groups, read back");
  return numfailed ();
}

/* GH #1632: a DICTIONARY entry without name and without object is not
   written to DXF. Readers pair the 3 and 350 groups: an empty name shifts
   the names of all entries after it. */
static int
test_dxf_dictionary_empty_item (void)
{
  const int lvl = loglevel;
  Dwg_Data *dwg = dwg_new_Document (R_2000, 0, 0);
  Dwg_Object *mspace = dwg ? dwg_model_space_object (dwg) : NULL;
  Dwg_Object_DICTIONARY *dict;
  Bit_Chain dat = { 0 };
  char code[128], line[128], name[128] = "?";
  int error, last = -1, empty = 0, first = 0, second = 0;
  BITCODE_RLL href;
  FILE *fh = tmpfile ();

  failed = 0;
  if (!mspace || !fh)
    {
      fail ("dxf_dictionary_empty_item: cannot create drawing or file");
      return 1;
    }
  href = mspace->handle.value;
  dict = dwg_add_DICTIONARY (dwg, "TEST_DICT", "FIRST", href);
  if (!dict || !dwg_add_DICTIONARY_item (dict, "", 0)
      || !dwg_add_DICTIONARY_item (dict, "SECOND", href)
      || dict->numitems != 3)
    fail ("dxf_dictionary_empty_item: cannot add the items");
  dat.fh = fh;
  dat.from_version = dat.version = R_2000;
  dat.opts = dwg->opts;
  error = dwg_write_dxf (&dat, dwg);
  loglevel = lvl;
  if (error >= DWG_ERR_CRITICAL)
    fail ("dxf_dictionary_empty_item: dwg_write_dxf 0x%x", error);
  dwg_free (dwg);
  free (dwg);
  rewind (fh);
  while (fgets (code, sizeof (code), fh) && fgets (line, sizeof (line), fh))
    {
      const int c = atoi (code);
      line[strcspn (line, "\r\n")] = '\0';
      /* the object of the name before it */
      if (last == 3 && (c == 350 || c == 360))
        {
          const BITCODE_RLL h = (BITCODE_RLL)strtoul (line, NULL, 16);
          if (!*name)
            empty++;
          else if (!strcmp (name, "FIRST") && h == href)
            first++;
          else if (!strcmp (name, "SECOND") && h == href)
            second++;
        }
      if (c == 3)
        strcpy (name, line);
      last = c;
    }
  fclose (fh);
  if (empty || first != 1 || second != 1)
    fail ("dxf_dictionary_empty_item: %d empty, %d FIRST, %d SECOND items, "
          "expected 0, 1, 1",
          empty, first, second);
  if (!numfailed ())
    ok ("dxf_dictionary_empty_item: empty item skipped");
  return numfailed ();
}

/* GH #1636: a pre-R13 DXF has no MTEXT, ELLIPSE, ... and no CLASSES and
   OBJECTS. The lines of a MTEXT are written as TEXT, the other entities are
   skipped. */
static int
test_preR13_dxf_entities (void)
{
  const int lvl = loglevel;
  const dwg_point_3d a = { 5.0, 5.0, 0.0 }, b = { 6.0, 6.0, 0.0 };
  Dwg_Data *dwg = dwg_new_Document (R_2000, 0, 0);
  Dwg_Object *mspace = dwg ? dwg_model_space_object (dwg) : NULL;
  Dwg_Object_BLOCK_HEADER *hdr
      = mspace ? mspace->tio.object->tio.BLOCK_HEADER : NULL;
  Bit_Chain dat = { 0 };
  char code[128], line[128], section[128] = "";
  int error, last = -1, in_text = 0, texts = 0, lines = 0, others = 0;
  int one = 0, two = 0, sections = 0;
  FILE *fh = tmpfile ();

  failed = 0;
  if (!hdr || !fh)
    {
      loglevel = lvl;
      fail ("preR13_dxf_entities: cannot create drawing or file");
      return 1;
    }
  dwg_add_MTEXT (hdr, &a, 10.0, "{\\fArial|b0;line \\Lone\\l}\\Pline two");
  dwg_add_ELLIPSE (hdr, &a, 2.0, 0.5);
  dwg_add_LINE (hdr, &a, &b);
  dwg->header.from_version = R_2000;
  dwg->header.version = R_12;
  dat.fh = fh;
  dat.from_version = R_2000;
  dat.version = R_12;
  dat.opts = dwg->opts;
  error = dwg_write_dxf (&dat, dwg);
  dwg->header.version = R_2000;
  dwg_free (dwg);
  free (dwg);
  loglevel = lvl;
  if (error >= DWG_ERR_CRITICAL)
    fail ("preR13_dxf_entities: dwg_write_dxf 0x%x", error);
  rewind (fh);
  while (fgets (code, sizeof (code), fh) && fgets (line, sizeof (line), fh))
    {
      const int c = atoi (code);
      line[strcspn (line, "\r\n")] = '\0';
      if (c == 2 && last == 0)
        {
          /* the name of the SECTION */
          strcpy (section, line);
          if (!strcmp (line, "CLASSES") || !strcmp (line, "OBJECTS"))
            sections++;
        }
      else if (c == 0 && !strcmp (section, "ENTITIES"))
        {
          in_text = !strcmp (line, "TEXT");
          if (in_text)
            texts++;
          else if (!strcmp (line, "LINE"))
            lines++;
          else if (strcmp (line, "ENDSEC") && strcmp (line, "EOF"))
            others++;
        }
      else if (c == 1 && in_text && !strcmp (line, "line one"))
        one++;
      else if (c == 1 && in_text && !strcmp (line, "line two"))
        two++;
      last = c == 0 && !strcmp (line, "SECTION") ? 0 : -1;
    }
  fclose (fh);
  if (texts != 2 || one != 1 || two != 1 || lines != 1 || others || sections)
    fail ("preR13_dxf_entities: %d TEXT (%d, %d as expected), %d LINE, %d "
          "other entities, %d CLASSES or OBJECTS, expected 2 (1, 1), 1, 0, 0",
          texts, one, two, lines, others, sections);
  if (!numfailed ())
    ok ("preR13_dxf_entities: MTEXT as TEXT, ELLIPSE skipped");
  return numfailed ();
}

/* GH #1636: the optional fields of the pre-R13 entities are only written
   with their option bits, which the entities of a r13+ drawing do not have:
   the scale and rotation of the INSERT, the rotation, style, width factor
   and oblique angle of the TEXT and the extrusion of the ARC were missing
   in the pre-R13 DXF. */
static int
test_preR13_dxf_optional_fields (void)
{
  const char *dxffile = "preR13_optional.dxf";
  const int lvl = loglevel;
  const dwg_point_3d pt = { 1.0, 2.0, 0.0 }, pt2 = { 3.0, 4.0, 0.0 };
  Dwg_Data *dwg = dwg_new_Document (R_2000, 0, 0);
  Dwg_Data dwg2 = { 0 };
  Dwg_Object *mspace = dwg ? dwg_model_space_object (dwg) : NULL;
  Dwg_Object_BLOCK_HEADER *hdr
      = mspace ? mspace->tio.object->tio.BLOCK_HEADER : NULL;
  Dwg_Object_BLOCK_HEADER *blk;
  Dwg_Object_STYLE *style;
  Dwg_Entity_TEXT *text;
  Dwg_Entity_ARC *arc;
  Bit_Chain dat = { 0 };
  int error, inserts = 0, texts = 0, arcs = 0;
  BITCODE_BL i;

  failed = 0;
  dat.fh = hdr ? fopen (dxffile, "wb") : NULL;
  if (!dat.fh)
    {
      fail ("preR13_dxf_optional: cannot create drawing or file");
      if (dwg)
        {
          dwg_free (dwg);
          free (dwg);
        }
      return 1;
    }
  blk = dwg_add_BLOCK_HEADER (dwg, "BLK");
  dwg_add_BLOCK (blk, "BLK");
  dwg_add_LINE (blk, &pt, &pt2);
  dwg_add_ENDBLK (blk);
  dwg_add_INSERT (hdr, &pt, "BLK", 2.0, 3.0, 1.0, deg2rad (30.0));
  style = dwg_add_STYLE (dwg, "NARROW");
  text = dwg_add_TEXT (hdr, "text", &pt, 2.5);
  arc = dwg_add_ARC (hdr, &pt2, 2.0, 0.0, M_PI_2);
  if (style && text && arc)
    {
      text->rotation = deg2rad (45.0);
      text->width_factor = 0.8;
      text->oblique_angle = deg2rad (15.0);
      text->style = dwg_add_handleref (
          dwg, 5, dwg_obj_generic_handlevalue (style), NULL);
      arc->extrusion.x = arc->extrusion.y = 0.0;
      arc->extrusion.z = -1.0;
    }
  else
    fail ("preR13_dxf_optional: cannot add the entities");
  dwg->header.from_version = R_2000;
  dwg->header.version = R_12;
  dat.from_version = R_2000;
  dat.version = R_12;
  dat.opts = dwg->opts;
  error = dwg_write_dxf (&dat, dwg);
  fclose (dat.fh);
  dwg->header.version = R_2000;
  dwg_free (dwg);
  free (dwg);
  loglevel = lvl;
  if (error >= DWG_ERR_CRITICAL)
    fail ("preR13_dxf_optional: dwg_write_dxf 0x%x", error);
  error = dxf_read_file (dxffile, &dwg2);
  unlink (dxffile);
  loglevel = lvl;
  if (error >= DWG_ERR_CRITICAL)
    {
      fail ("preR13_dxf_optional: dxf_read_file 0x%x", error);
      dwg_free (&dwg2);
      return numfailed ();
    }
#  define NEAR(a, b) (fabs ((a) - (b)) < 1e-6)
  for (i = 0; i < dwg2.num_objects; i++)
    {
      const Dwg_Object *obj = &dwg2.object[i];
      if (obj->fixedtype == DWG_TYPE_INSERT)
        {
          const Dwg_Entity_INSERT *_o = obj->tio.entity->tio.INSERT;
          inserts++;
          if (!NEAR (_o->scale.x, 2.0) || !NEAR (_o->scale.y, 3.0)
              || !NEAR (_o->scale.z, 1.0)
              || !NEAR (_o->rotation, deg2rad (30.0)))
            fail ("preR13_dxf_optional: INSERT scale (%g, %g, %g) rotation "
                  "%g, expected (2, 3, 1) %g",
                  _o->scale.x, _o->scale.y, _o->scale.z, _o->rotation,
                  deg2rad (30.0));
        }
      else if (obj->fixedtype == DWG_TYPE_TEXT)
        {
          const Dwg_Entity_TEXT *_o = obj->tio.entity->tio.TEXT;
          const Dwg_Object *sty = dwg_ref_object (&dwg2, _o->style);
          texts++;
          if (!NEAR (_o->rotation, deg2rad (45.0))
              || !NEAR (_o->width_factor, 0.8)
              || !NEAR (_o->oblique_angle, deg2rad (15.0)))
            fail ("preR13_dxf_optional: TEXT rotation %g width_factor %g "
                  "oblique_angle %g, expected %g 0.8 %g",
                  _o->rotation, _o->width_factor, _o->oblique_angle,
                  deg2rad (45.0), deg2rad (15.0));
          if (!sty || sty->fixedtype != DWG_TYPE_STYLE
              || !bit_eq_T (sty->tio.object->tio.STYLE->name, "NARROW"))
            fail ("preR13_dxf_optional: TEXT without its style NARROW");
        }
      else if (obj->fixedtype == DWG_TYPE_ARC)
        {
          const Dwg_Entity_ARC *_o = obj->tio.entity->tio.ARC;
          arcs++;
          if (!NEAR (_o->extrusion.x, 0.0) || !NEAR (_o->extrusion.y, 0.0)
              || !NEAR (_o->extrusion.z, -1.0))
            fail ("preR13_dxf_optional: ARC extrusion (%g, %g, %g), expected "
                  "(0, 0, -1)",
                  _o->extrusion.x, _o->extrusion.y, _o->extrusion.z);
        }
    }
#  undef NEAR
  dwg_free (&dwg2);
  if (inserts != 1 || texts != 1 || arcs != 1)
    fail ("preR13_dxf_optional: %d INSERT, %d TEXT, %d ARC, expected 1 each",
          inserts, texts, arcs);
  if (!numfailed ())
    ok ("preR13_dxf_optional: INSERT, TEXT and ARC keep their fields");
  return numfailed ();
}

/* GH #1636: a pre-R13 DXF has no extended data at its table records, which
   were rejected by other readers, no BLOCK_RECORD table, and the tag and
   flags of an ATTDEF only once, without the group 280 of the later
   versions. */
static int
test_preR13_dxf_tables (void)
{
  const int lvl = loglevel;
  const dwg_point_3d pt = { 1.0, 2.0, 0.0 };
  Dwg_Data *dwg = dwg_new_Document (R_2000, 0, 0);
  Dwg_Object *mspace = dwg ? dwg_model_space_object (dwg) : NULL;
  Dwg_Object_BLOCK_HEADER *hdr
      = mspace ? mspace->tio.object->tio.BLOCK_HEADER : NULL;
  Dwg_Object_LAYER *layer;
  Dwg_Object *obj;
  Bit_Chain dat = { 0 };
  char code[128], line[128], section[128] = "";
  int error, last = -1, in_attdef = 0;
  int xdata = 0, block_records = 0, tags = 0, flags = 0, later = 0;
  FILE *fh = tmpfile ();

  failed = 0;
  if (!hdr || !fh)
    {
      loglevel = lvl;
      fail ("preR13_dxf_tables: cannot create drawing or file");
      return 1;
    }
  /* a layer with the extended data 1001 ACAD, 1070 3 */
  layer = dwg_add_LAYER (dwg, "XDATA");
  obj = layer ? dwg_obj_generic_to_object (layer, &error) : NULL;
  if (obj)
    {
      Dwg_Eed *eed = (Dwg_Eed *)calloc (1, sizeof (Dwg_Eed));
      Dwg_Eed_Data *data = (Dwg_Eed_Data *)calloc (1, sizeof (Dwg_Eed_Data));
      if (eed && data)
        {
          data->code = 70;
          data->u.eed_70.rs = 3;
          eed->size = 3;
          eed->data = data;
          obj->tio.object->eed = eed;
          obj->tio.object->num_eed = 1;
        }
      else
        {
          free (eed);
          free (data);
        }
    }
  if (!obj || !obj->tio.object->num_eed)
    fail ("preR13_dxf_tables: cannot add the layer with extended data");
  dwg_add_ATTDEF (hdr, 2.5, 0, "prompt", &pt, "TAG", "default");
  dwg->header.from_version = R_2000;
  dwg->header.version = R_12;
  dat.fh = fh;
  dat.from_version = R_2000;
  dat.version = R_12;
  dat.opts = dwg->opts;
  error = dwg_write_dxf (&dat, dwg);
  dwg->header.version = R_2000;
  dwg_free (dwg);
  free (dwg);
  loglevel = lvl;
  if (error >= DWG_ERR_CRITICAL)
    fail ("preR13_dxf_tables: dwg_write_dxf 0x%x", error);
  rewind (fh);
  while (fgets (code, sizeof (code), fh) && fgets (line, sizeof (line), fh))
    {
      const int c = atoi (code);
      line[strcspn (line, "\r\n")] = '\0';
      if (c == 2 && last == 0)
        strcpy (section, line); /* the name of the SECTION */
      else if (c == 0)
        {
          in_attdef = !strcmp (line, "ATTDEF");
          if (!strcmp (line, "BLOCK_RECORD"))
            block_records++;
        }
      else if (c >= 1000 && !strcmp (section, "TABLES"))
        xdata++;
      else if (in_attdef && c == 2)
        tags++;
      else if (in_attdef && c == 70)
        flags++;
      else if (in_attdef && c >= 100 && c < 1000)
        later++;
      last = c == 0 && !strcmp (line, "SECTION") ? 0 : -1;
    }
  fclose (fh);
  if (xdata || block_records)
    fail ("preR13_dxf_tables: %d extended data groups in TABLES, %d "
          "BLOCK_RECORD, expected none",
          xdata, block_records);
  if (tags != 1 || flags != 1 || later)
    fail ("preR13_dxf_tables: ATTDEF with %d tags, %d flags and %d later "
          "groups, expected 1, 1, 0",
          tags, flags, later);
  if (!numfailed ())
    ok ("preR13_dxf_tables: no extended data in TABLES, ATTDEF as pre-R13");
  return numfailed ();
}

/* A R2007+ layer name is UTF-16. With the first code unit U+0100 the low
   byte is 0, and the name was written as the layer 0 in the group 8 of the
   entity and in $CLAYER (GH #1613). */
static int
test_utf16_layer_ref (void)
{
  const int lvl = loglevel;
  const dwg_point_3d p1 = { 0.0, 0.0, 0.0 }, p2 = { 1.0, 1.0, 0.0 };
  const char *lname = "\xc4\x80X"; /* U+0100 X */
  Dwg_Data *dwg = dwg_new_Document (R_2007, 0, 0);
  Dwg_Object *mspace = dwg ? dwg_model_space_object (dwg) : NULL;
  Dwg_Object_BLOCK_HEADER *hdr
      = mspace ? mspace->tio.object->tio.BLOCK_HEADER : NULL;
  Dwg_Object_LAYER *layer;
  Dwg_Entity_LINE *ln;
  Bit_Chain dat = { 0 };
  char code[128], line[128], last[128] = "";
  int error, in_line = 0, ent8 = 0, clayer = 0;
  FILE *fh = tmpfile ();

  failed = 0;
  if (!hdr || !fh)
    {
      fail ("utf16_layer_ref: cannot create drawing or file");
      return 1;
    }
  layer = dwg_add_LAYER (dwg, lname);
  ln = dwg_add_LINE (hdr, &p1, &p2);
  if (!layer || !ln)
    {
      fail ("utf16_layer_ref: cannot add the layer or line");
      dwg_free (dwg);
      free (dwg);
      fclose (fh);
      return 1;
    }
  {
    /* as decoded from a R2007+ DWG: the name as UTF-16 */
    const BITCODE_RS wname[] = { 0x100, 'X', 0 };
    Dwg_Object *obj = dwg_obj_generic_to_object (ln, &error);
    const BITCODE_RLL h = dwg_obj_generic_handlevalue (layer);
    BITCODE_T name = bit_TU_to_T ((BITCODE_TU)wname);
    if (name)
      {
        free (layer->name);
        layer->name = name;
      }
    if (!name || name->width != 2)
      fail ("utf16_layer_ref: no UTF-16 layer name");
    obj->tio.entity->layer = dwg_add_handleref (dwg, 5, h, NULL);
    dwg->header_vars.CLAYER = dwg_add_handleref (dwg, 5, h, NULL);
  }
  dat.fh = fh;
  dat.from_version = dwg->header.from_version;
  dat.version = dwg->header.version;
  dat.codepage = dwg->header.codepage;
  dat.opts = dwg->opts;
  error = dwg_write_dxf (&dat, dwg);
  dwg_free (dwg);
  free (dwg);
  loglevel = lvl;
  if (error >= DWG_ERR_CRITICAL)
    fail ("utf16_layer_ref: dwg_write_dxf 0x%x", error);
  rewind (fh);
  while (fgets (code, sizeof (code), fh) && fgets (line, sizeof (line), fh))
    {
      const int c = atoi (code);
      line[strcspn (line, "\r\n")] = '\0';
      if (c == 0)
        in_line = !strcmp (line, "LINE");
      else if (c == 8 && in_line)
        {
          if (strcmp (line, lname))
            fail ("utf16_layer_ref: LINE layer %s", line);
          else
            ent8++;
        }
      else if (c == 8 && !strcmp (last, "$CLAYER"))
        {
          if (strcmp (line, lname))
            fail ("utf16_layer_ref: $CLAYER %s", line);
          else
            clayer++;
        }
      strcpy (last, c == 9 ? line : "");
    }
  fclose (fh);
  if (ent8 != 1 || clayer != 1)
    fail ("utf16_layer_ref: %d LINE layers, %d $CLAYER, expected 1, 1", ent8,
          clayer);
  if (!numfailed ())
    ok ("utf16_layer_ref: UTF-16 layer name starting with U+0100");
  return numfailed ();
}

/* The object_ref vector is reserved from HANDSEED, and grows by whole
   REFS_PER_REALLOC chunks. A HANDSEED which is no multiple of it left no room
   for the refs after it (GH #1526, found with ASAN). */
static int
test_object_ref_chunks (void)
{
  Dwg_Data dwg = { 0 };
  Dwg_Object_Ref seed = { 0 };
  BITCODE_BL i;
  const BITCODE_BL n = 40000; // more than 2x16384, HANDSEED is 20480

  failed = 0;
  seed.absolute_ref = 20480;
  dwg.header_vars.HANDSEED = &seed;
  for (i = 0; i < n; i++)
    {
      Dwg_Object_Ref *ref = dwg_new_ref (&dwg);
      if (!ref)
        {
          fail ("object_ref_chunks: dwg_new_ref %u failed", (unsigned)i);
          break;
        }
      ref->absolute_ref = i + 1;
    }
  if (dwg.num_object_refs != i)
    fail ("object_ref_chunks: %u refs, expected %u",
          (unsigned)dwg.num_object_refs, (unsigned)i);
  for (i = 0; i < dwg.num_object_refs; i++)
    {
      if (!dwg.object_ref[i] || dwg.object_ref[i]->absolute_ref != i + 1)
        {
          fail ("object_ref_chunks: wrong ref %u", (unsigned)i);
          break;
        }
      free (dwg.object_ref[i]);
    }
  free (dwg.object_ref);
  if (!numfailed ())
    ok ("object_ref_chunks: HANDSEED is no multiple of the chunk size");
  return numfailed ();
}

/* ODA's DXF omits the MATERIAL fields with their default value, and has only
   a name for ByLayer and ByBlock. The defaults must be those of ODA's DWG,
   and writing it to r2000 must write a matrix for every map, as the decoder
   always reads one. */
static int
test_material_dxf (void)
{
  static const char dxf[]
      = "  0\nSECTION\n  2\nHEADER\n  9\n$ACADVER\n  1\nAC1024\n  0\nENDSEC\n"
        "  0\nSECTION\n  2\nCLASSES\n  0\nCLASS\n  1\nMATERIAL\n  2\n"
        "AcDbMaterial\n  3\nObjectDBX Classes\n 90\n  1153\n 91\n  1\n280\n"
        "     0\n281\n     0\n  0\nENDSEC\n"
        "  0\nSECTION\n  2\nOBJECTS\n"
        "  0\nMATERIAL\n  5\nA0\n330\n0\n100\nAcDbMaterial\n  1\nByBlock\n"
        " 72\n     0\n 94\n     0\n"
        "  0\nMATERIAL\n  5\nA1\n330\n0\n100\nAcDbMaterial\n  1\nGlobal\n"
        "  0\nENDSEC\n  0\nEOF\n";
  const char *dxffile = "material.dxf";
  const char *dwgfile = "material.dwg";
  Dwg_Data dwg = { 0 };
  Dwg_Data dwg2 = { 0 };
  FILE *fp = fopen (dxffile, "wb");
  int error, found = 0;
  BITCODE_BL i;

  failed = 0;
  if (!fp)
    {
      fail ("material_dxf: cannot create input");
      return 1;
    }
  fwrite (dxf, 1, sizeof dxf - 1, fp);
  fclose (fp);
  dwg.header.version = R_2010;
  error = dxf_read_file (dxffile, &dwg);
  unlink (dxffile);
  if (error >= DWG_ERR_CRITICAL)
    {
      fail ("material_dxf: dxf_read_file 0x%x", error);
      dwg_free (&dwg);
      return 1;
    }
  for (i = 0; i < dwg.num_objects; i++)
    {
      const Dwg_Object *obj = &dwg.object[i];
      const Dwg_Object_MATERIAL *m;
      if (obj->fixedtype != DWG_TYPE_MATERIAL || !obj->tio.object)
        continue;
      m = obj->tio.object->tio.MATERIAL;
      found++;
      // 94 is 0 for the first, not the default 127
      if (m->refraction_index != 1.0
          || m->channel_flags != (found == 1 ? 0 : 127)
          || m->specular_gloss_factor != 0.5 || m->opacity_percent != 1.0
          || m->diffusemap.blendfactor != 1.0 || m->diffusemap.projection != 2
          || m->bumpmap.tiling != 1)
        fail ("material_dxf: MATERIAL %d has no ODA defaults", (int)i);
#  ifndef DEBUG_CLASSES
      // procedural textures are written as no map
      ((Dwg_Object_MATERIAL *)m)->diffusemap.source = 2;
#  endif
    }
  if (found != 2)
    fail ("material_dxf: %d MATERIAL objects, expected 2", found);
  dwg.header.version = R_2000;
  error = dwg_write_file (dwgfile, &dwg);
  dwg_free (&dwg);
  if (error >= DWG_ERR_CRITICAL)
    {
      fail ("material_dxf: dwg_write_file 0x%x", error);
      unlink (dwgfile);
      return numfailed ();
    }
  error = dwg_read_file (dwgfile, &dwg2);
  unlink (dwgfile);
  if (error >= DWG_ERR_CRITICAL)
    {
      fail ("material_dxf: dwg_read_file 0x%x", error);
      dwg_free (&dwg2);
      return numfailed ();
    }
  found = 0;
  for (i = 0; i < dwg2.num_objects; i++)
    {
      const Dwg_Object *obj = &dwg2.object[i];
      const Dwg_Object_MATERIAL *m;
      if (obj->fixedtype != DWG_TYPE_MATERIAL || !obj->tio.object)
        continue;
      m = obj->tio.object->tio.MATERIAL;
      found++;
      if (!m->diffusemap.transmatrix || m->diffusemap.transmatrix[0] != 1.0
          || m->diffusemap.transmatrix[5] != 1.0
          || m->diffusemap.transmatrix[1] != 0.0 || !m->bumpmap.transmatrix
          || m->bumpmap.transmatrix[15] != 1.0)
        fail ("material_dxf: MATERIAL %d has no identity matrix after r2000",
              (int)i);
      if (m->refraction_index != 1.0)
        fail ("material_dxf: MATERIAL %d refraction_index %f after r2000",
              (int)i, m->refraction_index);
#  ifndef DEBUG_CLASSES
      if (m->diffusemap.source != 1)
        fail ("material_dxf: MATERIAL %d procedural map %d after r2000",
              (int)i, (int)m->diffusemap.source);
#  endif
    }
  if (found != 2)
    fail ("material_dxf: %d MATERIAL objects after r2000, expected 2", found);
  dwg_free (&dwg2);
  if (!numfailed ())
    ok ("material_dxf: ODA defaults and r2000 matrices");
  return numfailed ();
}
#endif

#if !defined(_WIN32) && !defined(DISABLE_DXF)
/* The last value may end on either side of a mapping page boundary. */
static int
test_dxf_file_termination (void)
{
  static const char prefix[]
      = "  0\nSECTION\n  2\nHEADER\n  9\n$ACADVER\n  1\nAC1018\n999\n";
  static const char suffix[]
      = "\n  0\nENDSEC\n  0\nSECTION\n  2\nENTITIES\n"
        "  0\nPOINT\n  5\n100\n100\nAcDbEntity\n  8\n0\n"
        "100\nAcDbPoint\n 10\n1\n 20\n2\n 30\n3\n"
        "  0\nENDSEC\n  0\nEOF";
  long pagesize = sysconf (_SC_PAGESIZE);
  int failures = 0, offset, ending;

  if (pagesize < 512)
    return 0;
  for (offset = -1; offset <= 1; offset++)
    for (ending = 0; ending < 4; ending++)
      {
        char filename[] = "dxf_tail_XXXXXX";
        size_t target = (size_t)(pagesize + offset);
        size_t pad = target - (sizeof prefix - 1) - (sizeof suffix - 1)
                     - (size_t)(ending == 2 ? 2 : ending != 0);
        Dwg_Data dwg = { 0 };
        struct stat st;
        FILE *fp;
        int fd = mkstemp (filename), error, found = 0;
        BITCODE_BL i;

        if (fd < 0 || !(fp = fdopen (fd, "wb")))
          {
            if (fd >= 0)
              {
                close (fd);
                unlink (filename);
              }
            fail ("dxf_file_termination: cannot create input");
            return 1;
          }
        fwrite (prefix, 1, sizeof prefix - 1, fp);
        /* The DXF reader truncates values at 4096 chars, and the page size
           can be 16K or more: pad with several short 999 comments. */
        while (pad > 2000)
          {
            for (i = 0; i < 1000; i++)
              fputc ('x', fp);
            fputs ("\n999\n", fp);
            pad -= 1005;
          }
        while (pad--)
          fputc ('x', fp);
        fwrite (suffix, 1, sizeof suffix - 1, fp);
        if (ending == 1 || ending == 2)
          fputc ('\n', fp);
        if (ending == 2 || ending == 3)
          fputc ('\0', fp);
        if (fclose (fp))
          {
            unlink (filename);
            fail ("dxf_file_termination: cannot write input");
            return 1;
          }
        error = dxf_read_file (filename, &dwg);
        for (i = 0; i < dwg.num_objects; i++)
          if (dwg.object[i].fixedtype == DWG_TYPE_POINT)
            found = 1;
        if (error >= DWG_ERR_CRITICAL || !found || stat (filename, &st)
            || (size_t)st.st_size != target)
          failures++;
        dwg_free (&dwg);
        unlink (filename);
      }
  loglevel = is_make_silent () ? 0 : 2;
  if (failures)
    fail ("dxf_file_termination: %d page-boundary inputs failed", failures);
  else
    ok ("dxf_file_termination: page-boundary ASCII DXF inputs");
  return failures;
}

static sigjmp_buf mlinestyle_angle_timeout_jmp;

ATTRIBUTE_NORETURN static void
mlinestyle_angle_timeout_handler (int sig)
{
  (void)sig;
  siglongjmp (mlinestyle_angle_timeout_jmp, 1);
}

/* GHSA-46mp-4x39-p444: converting a crafted DWG with a non-finite
 * MLINESTYLE start_angle/end_angle hung dwg2dxf. The DXF writer
 * normalized the angle with an unbounded "while (angle > 91.0) angle -=
 * 90.0;" loop; for +-Infinity the subtraction never changes the value,
 * so the loop condition never flips and the process hangs forever. Force
 * start_angle=INFINITY, end_angle=NAN on a real MLINESTYLE object and
 * confirm dwg_write_dxf() returns within a bounded wall-clock time
 * instead of hanging, via a SIGALRM + siglongjmp escape hatch so a
 * regression fails the test instead of hanging the whole suite. */
static int
test_mlinestyle_nonfinite_angle (void)
{
  Dwg_Data *dwg;
  Dwg_Object_MLINESTYLE *mlstyle;
  Bit_Chain dat = { 0 };
  int error;
  struct sigaction sa, old_sa;

  failed = 0;
  dwg = dwg_new_Document (R_2000, 0, tracelevel);
  mlstyle = dwg_add_MLINESTYLE (dwg, "nonfinite-angle");
  if (!mlstyle)
    {
      fail ("mlinestyle_nonfinite_angle: dwg_add_MLINESTYLE failed");
      dwg_free (dwg);
      free (dwg);
      return numfailed ();
    }
  mlstyle->start_angle = (double)INFINITY;
  mlstyle->end_angle = (double)NAN;

  dat.version = dwg->header.version;
  dat.from_version = dwg->header.from_version;
  dat.opts = dwg->opts;
  dat.fh = fopen ("/dev/null", "wb");
  if (!dat.fh)
    {
      fail ("mlinestyle_nonfinite_angle: fopen /dev/null failed");
      dwg_free (dwg);
      free (dwg);
      return numfailed ();
    }

  memset (&sa, 0, sizeof (sa));
  sa.sa_handler = mlinestyle_angle_timeout_handler;
  sigaction (SIGALRM, &sa, &old_sa);

  if (sigsetjmp (mlinestyle_angle_timeout_jmp, 1) != 0)
    {
      fail ("mlinestyle_nonfinite_angle: dwg_write_dxf hung with "
            "non-finite angles (infinite-loop regression)");
    }
  else
    {
      alarm (5);
      error = dwg_write_dxf (&dat, dwg);
      alarm (0);
      if (error >= DWG_ERR_CRITICAL)
        fail ("mlinestyle_nonfinite_angle: dwg_write_dxf failed: 0x%x", error);
      else
        ok ("mlinestyle_nonfinite_angle: DXF writer terminates with "
            "non-finite MLINESTYLE angles");
    }
  sigaction (SIGALRM, &old_sa, NULL);

  fclose (dat.fh);
  dwg_free (dwg);
  free (dwg);
  return numfailed ();
}
#endif

/* Two objects with the same handle have a handle delta of 0 in the object
   map of the DWG. The r2004+ reader took the 0 for a failed read, and
   resynced one byte later, at the offset of this object: the objects after
   it were read from wrong offsets, as garbage. GH #1642 */
static int
test_duplicate_handle_r2018 (void)
{
  const char *dwgfile = "duplicate_handle_2018.dwg";
  const dwg_point_3d pt1 = { 1.5, 2.5, 0.2 };
  const dwg_point_3d pt2 = { 2.5, 1.5, 0.0 };
  const int lvl = is_make_silent () ? 0 : 2; // the readers reset it
  Dwg_Data *dwg = dwg_new_Document (R_2018, 0, 0);
  Dwg_Data dwg2 = { 0 };
  Dwg_Object *mspace = dwg_model_space_object (dwg);
  Dwg_Object_BLOCK_HEADER *hdr;
  Dwg_Entity_LINE *line;
  Dwg_Object *obj;
  BITCODE_BL num_objects;
  int error, lines = 0;

  failed = 0;
  loglevel = lvl;
  if (!mspace)
    {
      fail ("duplicate_handle: empty mspace");
      dwg_free (dwg);
      free (dwg);
      return numfailed ();
    }
  hdr = mspace->tio.object->tio.BLOCK_HEADER;
  dwg_add_LINE (hdr, &pt1, &pt2);
  line = dwg_add_LINE (hdr, &pt2, &pt1);
  dwg_add_LINE (hdr, &pt1, &pt2);
  // the second LINE with the handle of the first
  obj = dwg_obj_generic_to_object (line, &error);
  obj->handle.value--;
  num_objects = dwg->num_objects;
  unlink (dwgfile);
  error = dwg_write_file (dwgfile, dwg);
  dwg_free (dwg);
  free (dwg);
  if (error < DWG_ERR_CRITICAL)
    error = dwg_read_file (dwgfile, &dwg2);
  loglevel = lvl;
  unlink (dwgfile);
  for (BITCODE_BL i = 0; i < dwg2.num_objects; i++)
    if (dwg2.object[i].fixedtype == DWG_TYPE_LINE)
      lines++;
  if (error >= DWG_ERR_CRITICAL || dwg2.num_objects != num_objects
      || lines != 3)
    fail ("duplicate_handle: error 0x%x, %u of %u objects, %d of 3 LINEs",
          error, (unsigned)dwg2.num_objects, (unsigned)num_objects, lines);
  else
    ok ("duplicate_handle: all objects read after a handle delta of 0");
  dwg_free (&dwg2);
  return numfailed ();
}

/* A r2018 TABLE needs the r2010+ table content and table style cell
   styles, which a pre-r2010 TABLE does not have. */
static int
test_add_table_r2018 (void)
{
  const char *dwgfile = "add_table_2018.dwg";
  const dwg_point_3d pt = { 1.5, 2.5, 0.0 };
  const int lvl = is_make_silent () ? 0 : 2; // the readers reset it
  Dwg_Data *dwg = dwg_new_Document (R_2018, 0, 0);
  Dwg_Data dwg2 = { 0 };
  Dwg_Object *mspace = dwg_model_space_object (dwg);
  Dwg_Entity_TABLE **tables;
  Dwg_Object_TABLESTYLE **styles;
  Dwg_Entity_TABLE *table;
  int error;

  failed = 0;
  loglevel = lvl;
  table = mspace ? dwg_add_TABLE (mspace->tio.object->tio.BLOCK_HEADER, &pt, 4,
                                  2, 10.0, 30.0)
                 : NULL;
  if (!table)
    {
      fail ("add_table_r2018: no TABLE");
      dwg_free (dwg);
      free (dwg);
      return numfailed ();
    }
  {
    Dwg_Color green;
    memset (&green, 0, sizeof (green));
    green.index = 3;
    if (dwg_ent_table_set_text (table, 0, 0, "Title")
        || dwg_ent_table_set_cell_value_double (table, 2, 1, 2.25)
        || dwg_ent_table_set_cell_text_height (table, 2, 1, 6.0)
        || dwg_ent_table_merge_cells (table, 2, 3, 0, 0)
        || dwg_ent_table_insert_rows (table, 4, 10.0, 1)
        || dwg_ent_table_set_cell_background_color (table, 1, 1, &green)
        || dwg_ent_table_set_cell_grid_visibility (table, 4, 1, 2 | 4, 0)
        || dwg_ent_table_set_cell_alignment (table, 1, 0, 9)
        || dwg_ent_table_set_cell_state (table, 1, 0, 1))
      fail ("add_table_r2018: TABLE setters");
  }
  unlink (dwgfile);
  error = dwg_write_file (dwgfile, dwg);
  dwg_free (dwg);
  free (dwg);
  if (error < DWG_ERR_CRITICAL)
    error = dwg_read_file (dwgfile, &dwg2);
  loglevel = lvl;
  unlink (dwgfile);
  if (error >= DWG_ERR_CRITICAL)
    {
      fail ("add_table_r2018: error 0x%x", error);
      dwg_free (&dwg2);
      return numfailed ();
    }
  tables = dwg_getall_TABLE (dwg_model_space_ref (&dwg2));
  styles = dwg_getall_TABLESTYLE (&dwg2);
  if (tables && tables[0] && tables[0]->tdata.num_rows == 5
      && tables[0]->tdata.num_cols == 2 && tables[0]->tdata.rows
      && tables[0]->tdata.rows[4].num_cells == 2
      && tables[0]->tdata.rows[0].style_id == 1
      && tables[0]->tdata.rows[3].height == 10.0 && tables[0]->tdata.cols
      && tables[0]->tdata.cols[1].width == 30.0
      && tables[0]->fdata.num_merged_cells == 2)
    ok ("add_table_r2018: TABLE content with 5 rows, 2 columns");
  else
    fail ("add_table_r2018: TABLE content");
  if (tables && tables[0])
    {
      char *text = NULL;
      double value = 0.0, height = 0.0;
      BITCODE_BL data_type = 0, r0, r1, c0, c1;
      int merged = 0, lines, mtexts;
      table = tables[0];
      if (!dwg_ent_table_get_text (table, 0, 0, &text) && text
          && strEQc (text, "Title"))
        ok ("add_table_r2018: text Title");
      else
        fail ("add_table_r2018: text %s", text ? text : "");
      free (text);
      if (!dwg_ent_table_get_cell_value (table, 2, 1, &data_type, &value, NULL)
          && data_type == 2 && value == 2.25
          && !dwg_ent_table_get_cell_text_height (table, 2, 1, &height)
          && height == 6.0)
        ok ("add_table_r2018: value 2.25 with text height 6");
      else
        fail ("add_table_r2018: value %g type %u, text height %g", value,
              (unsigned)data_type, height);
      if (!dwg_ent_table_is_merged_cell (table, 3, 0, &r0, &r1, &c0, &c1,
                                         &merged)
          && merged && r0 == 2 && r1 == 3 && c0 == 0 && c1 == 0)
        ok ("add_table_r2018: merged cells 2-3, 0");
      else
        fail ("add_table_r2018: merged %d", merged);
      {
        Dwg_Color color;
        BITCODE_BS alignment = 0;
        BITCODE_BL state = 0;
        int visible = 1;
        if (!dwg_ent_table_get_cell_background_color (table, 1, 1, &color)
            && color.index == 3
            && !dwg_ent_table_get_cell_grid_visibility (table, 4, 1, 4,
                                                        &visible)
            && !visible
            && !dwg_ent_table_get_cell_alignment (table, 1, 0, &alignment)
            && alignment == 9
            && !dwg_ent_table_get_cell_state (table, 1, 0, &state)
            && state == 1)
          ok ("add_table_r2018: cell format overrides and state");
        else
          fail ("add_table_r2018: cell background %d, bottom grid %d, "
                "alignment %u, state %u",
                color.index, visible, (unsigned)alignment, (unsigned)state);
      }
      if (table_block_entities (&dwg2, table, &lines, &mtexts, "Title")
          && mtexts == 2 && lines > 0)
        ok ("add_table_r2018: block with %d grid lines and 2 texts", lines);
      else
        fail ("add_table_r2018: block with %d grid lines and %d texts", lines,
              mtexts);
    }
  if (styles && styles[0] && styles[0]->num_cellstyles == 3
      && styles[0]->sty.id == 4)
    ok ("add_table_r2018: TABLESTYLE with 3 cell styles");
  else
    fail ("add_table_r2018: TABLESTYLE cell styles");
  free (tables);
  free (styles);
  dwg_free (&dwg2);
  return numfailed ();
}

static int
test_names (void)
{
  Dwg_Data *dwg;
  // more common add API tests
  if (dwg_is_valid_tag (""))
    fail ("!dwg_is_valid_tag(\"\")");
  if (dwg_is_valid_tag ("A!"))
    fail ("!dwg_is_valid_tag(\"A!\")");
  if (dwg_is_valid_tag ("A B"))
    fail ("!dwg_is_valid_tag(\"A B\")");
  if (!dwg_is_valid_tag ("a"))
    fail ("dwg_is_valid_tag(\"a\")"); // any char but space and !
  if (!dwg_is_valid_tag ("ABC"))
    fail ("dwg_is_valid_tag(\"ABC\")");

  dwg = dwg_new_Document (R_2000, 0, tracelevel);
  dwg->header.codepage = CP_CP869; // DOS Greek
  if (dwg_is_valid_name (dwg, ""))
    fail ("!dwg_is_valid_name (\"\")");
  if (!dwg_is_valid_name (dwg, "0"))
    fail ("dwg_is_valid_name (\"0\")");
  if (!dwg_is_valid_name (dwg, "*U"))
    fail ("dwg_is_valid_name (\"U*\")");
  if (!dwg_is_valid_name (dwg, "SAB_X"))
    fail ("dwg_is_valid_name (\"SAB_X\")");
  if (!dwg_is_valid_name (dwg, "SAB-X"))
    fail ("dwg_is_valid_name (\"SAB-X\")");
  if (!dwg_is_valid_name (dwg, "$SAB"))
    fail ("dwg_is_valid_name (\"$SAB\")");
  if (dwg_is_valid_name (dwg, "#SAB"))
    fail ("!dwg_is_valid_name (\"#SAB\")");
  if (dwg_is_valid_name (dwg, "%SAB"))
    fail ("!dwg_is_valid_name (\"%%SAB\")");

  if (!dwg_is_valid_name_u8 (dwg, "0"))
    fail ("dwg_is_valid_name_u8 (\"0\") CP869/r2000");
  if (dwg_is_valid_name_u8 (dwg,
                            "█")) // valid greek but no letter. \xe2\x96\x88
    fail ("!dwg_is_valid_name_u8(█) U+2588 FULL BLOCK CP869/r2000");
#ifndef HAVE_WCTYPE_H                   // locale specific
  if (!dwg_is_valid_name_u8 (dwg, "δ")) // SMALL DELTA
    fail ("dwg_is_valid_name_u8(δ) U+03B4 SMALL DELTA CP869/r2000");
#endif
  // asis as in the CP869 codepage
  if (dwg_is_valid_name (dwg, "\xdb")) // FULL BLOCK, valid greek at DB
    fail ("!dwg_is_valid_name(DB) FULL BLOCK CP869/r2000");
  if (!dwg_is_valid_name (dwg, "\xdd")) // SMALL LETTER DELTA at DD
    fail ("dwg_is_valid_name(DD) SMALL LETTER DELTA CP869/r2000");

  dwg->header.codepage = CP_CP949; // multibyte korean
  if (!dwg_is_valid_name_u8 (dwg, "0"))
    fail ("dwg_is_valid_name_u8 (\"0\")");
  if (dwg_is_valid_name_u8 (dwg, "갂")) // HANGUL SYLLABLE KIYEOK A SSANGKIYEOK
    fail ("!dwg_is_valid_name_u8(갂) U+AC02 SYLLABLE");
  if (!dwg_is_valid_name_u8 (dwg, "Ａ"))
    fail ("dwg_is_valid_name_u8(Ａ) U+FF21 LETTER CP949/r2000");
  // asis as in the CP949 codepage
  if (!dwg_is_valid_name (dwg, "0"))
    fail ("dwg_is_valid_name (\"0\")");
  if (!dwg_is_valid_name (dwg, "A")) // LATIN CAPITAL LETTER A
    fail ("dwg_is_valid_name(41) LETTER A single-byte");
  if (dwg_is_valid_name (dwg,
                         "\x81\x41")) // HANGUL SYLLABLE KIYEOK A SSANGKIYEOK
    fail ("!dwg_is_valid_name(8141) U+AC02 SYLLABLE");
  if (!dwg_is_valid_name (dwg, "\xa3\xc1"))
    fail ("dwg_is_valid_name(A3C1) U+FF21 LETTER CP949/r2000");
  dwg_free (dwg);
  free (dwg);

  dwg = dwg_new_Document (R_2007, 0, tracelevel);
  dwg->header.codepage = CP_ANSI_1253; // ANSI Greek
  if (!dwg_is_valid_name_u8 (dwg, "0"))
    fail ("dwg_is_valid_name_u8 (\"0\")");
  if (dwg_is_valid_name_u8 (dwg, "»")) // 0xbb
    fail ("!dwg_is_valid_name_u8(») U+00BB RIGHT-POINTING DOUBLE ANGLE "
          "QUOTATION MARK");
  if (!dwg_is_valid_name_u8 (dwg, "δ")) // 0xe4
    fail ("dwg_is_valid_name_u8(δ) U+03B4 SMALL DELTA ANSI_1253/r2007");
  /* The TU strings are UTF-16 in the byte order of the host. */
#ifdef WORDS_BIGENDIAN
#  define TU_BB "\x00\xbb\x00\x00"
#  define TU_DD "\x00\xdd\x00\x00"
#  define TU_0 "\x00" "0\x00\x00"
#  define TU_B "\x00" "B\x00\x00"
#  define TU_8141 "\x81\x41\x00\x00"
#  define TU_A3C1 "\xa3\xc1\x00\x00"
#else
#  define TU_BB "\xbb\x00\x00"
#  define TU_DD "\xdd\x00\x00"
#  define TU_0 "0\x00\x00"
#  define TU_B "B\x00\x00"
#  define TU_8141 "\x41\x81\x00"
#  define TU_A3C1 "\xc1\xa3\x00"
#endif
  // asis as in the CP949 codepage
  if (dwg_is_valid_name (dwg, TU_BB))
    fail ("!dwg_is_valid_name(BB) U+00BB RIGHT-POINTING DOUBLE ANGLE "
          "QUOTATION MARK");
  if (!dwg_is_valid_name (dwg, TU_DD))
    fail ("dwg_is_valid_name(E4) U+03B4 SMALL LETTER DELTA ANSI_1253/r2007");
  if (!dwg_is_valid_name (dwg, TU_0))
    fail ("dwg_is_valid_name (L\"0\") ANSI_1253/r2007");

  dwg->header.codepage = CP_ANSI_949; // multibyte korean
  if (!dwg_is_valid_name_u8 (dwg, "0"))
    fail ("dwg_is_valid_name_u8 (\"0\")");
  if (dwg_is_valid_name_u8 (dwg, "갂")) // HANGUL SYLLABLE KIYEOK A SSANGKIYEOK
    fail ("!dwg_is_valid_name_u8(갂) U+AC02 SYLLABLE");
  if (!dwg_is_valid_name_u8 (dwg, "Ａ"))
    fail ("dwg_is_valid_name_u8(Ａ) U+FF21 LETTER at A3C1");
  // asis as in the CP949 codepage
  if (!dwg_is_valid_name (dwg, TU_B)) // LATIN CAPITAL LETTER A
    fail ("dwg_is_valid_name(42) LETTER B ANSI_949/r2007");
  if (dwg_is_valid_name (dwg, TU_8141)) // HANGUL SYLLABLE KIYEOK A SSANGKIYEOK
    fail ("!dwg_is_valid_name(8141) U+AC02 SYLLABLE");
  if (!dwg_is_valid_name (dwg, TU_A3C1))
    fail ("dwg_is_valid_name(A3C1) U+FF21 LETTER ANSI_949/r2007");
  if (!dwg_is_valid_name (dwg, TU_0))
    fail ("dwg_is_valid_name (\"0\") ANSI_949/r2007");

  dwg_free (dwg);
  free (dwg);
  if (!numfailed ())
    ok ("names");
  return numfailed ();
}

// smoke/rel* branches bump VERSION ahead of the next release tag, so the
// configure-time PACKAGE_VERSION (derived from `git describe`) still refers
// to the previous tag until the branch itself is tagged. Detect this so we
// can skip the major/minor vs tag consistency checks below.
static int
on_smoke_rel_branch (void)
{
  static const char prefix[] = "smoke/rel";
  const char *branch = getenv ("GITHUB_REF_NAME");
  if (!branch)
    branch = getenv ("GITHUB_HEAD_REF");
  if (!branch)
    branch = getenv ("CI_COMMIT_REF_NAME");
  if (!branch)
    branch = getenv ("CI_COMMIT_BRANCH");
  if (branch)
    return !strncmp (branch, prefix, sizeof (prefix) - 1);

  {
#ifdef _WIN32
    FILE *fp = _popen ("git rev-parse --abbrev-ref HEAD 2>/dev/null", "r");
#else
    FILE *fp = popen ("git rev-parse --abbrev-ref HEAD 2>/dev/null", "r");
#endif
    char buf[128];
    int found = 0;
    if (fp)
      {
        if (fgets (buf, sizeof (buf), fp))
          found = !strncmp (buf, prefix, sizeof (prefix) - 1);
#ifdef _WIN32
        _pclose (fp);
#else
        pclose (fp);
#endif
      }
    return found;
  }
}

static int
test_api_version (void)
{
  const char *version = dwg_api_version_string ();
  long i0, i1, i2;
  const char *d0, *d1, *d2;
  const int major = dwg_api_version_major ();
  const int minor = dwg_api_version_minor ();

  assert (version);
  assert (major == LIBREDWG_VERSION_MAJOR);
  assert (minor == LIBREDWG_VERSION_MINOR);

  d0 = strchr (version, '.');
  if (d0) // or git hash only. no tags fetched
    {
      assert (d0);
      // FIXME: detected "0.14" (single dot only) and skip this test then
      // d1 = strchr (&d0[1], '.');
      // assert (d1);

      // check that major and minor match the tag
      i0 = atoi (version);
      i1 = atoi (&d0[1]);
      if ((major != i0 || minor != i1) && on_smoke_rel_branch ())
        todo ("smoke/rel branch: VERSION %d.%d bumped ahead of tag %ld.%ld",
              major, minor, i0, i1);
      else
        {
          if (major != (int)i0)
            fail ("major %d != %ld", major, i0);
          assert (major == (int)i0);
          if (minor != (int)i1)
            fail ("minor %d != %ld", minor, i1);
          assert (minor == (int)i1);
        }
    }
  else
    {
#ifdef IS_RELEASE
      fail ("no tags in version_string %s", version);
#else
      ok ("TODO no tags in version_string %s. Need to git fetch --depth 50 "
          "and re-configure",
          version);
#endif
    }

  // check libtool versioning
  version = dwg_api_so_version ();
  d0 = strchr (version, ':');
  d1 = strchr (&d0[1], ':');
  assert (d0);
  assert (d1);
  i0 = atoi (version); // current
  i2 = atoi (&d1[1]);  // age
  // the soname is current - age, independent of the release version
  if (i0 - i2 >= 1)
    ok ("so_version %s: soname %ld", version, i0 - i2);
  else
    fail ("so_version %s: soname %ld", version, i0 - i2);

#ifndef IS_RELEASE
  assert (!dwg_api_version_is_release ());
#endif
  ok ("api_version %s", dwg_api_version_string ());
  return numfailed ();
}

// GHSA-q4c2-xfww-pp93: dwg_add_MLINESTYLE() kept a stale Dwg_Object *obj
// pointer across the nested dwg_add_DICTIONARY() call it makes when
// ACAD_MLINESTYLE is missing. dwg_add_DICTIONARY() may grow and realloc
// dwg->object[], so obj must be re-fetched by index afterwards. Reproduce
// the exact object-pool growth boundary from the advisory's PoC on a bare
// (dictionary-less) Dwg_Data, so ASan/valgrind catch any regression.
static int
test_mlinestyle_obj_realloc (void)
{
  Dwg_Data dwg;
  Dwg_Object_MLINESTYLE *mlstyle;
  int i;

  failed = 0;
  memset (&dwg, 0, sizeof (dwg));
  dwg.header.version = R_2000;
  dwg.header.from_version = R_2000;

  for (i = 0; i < 1023; i++)
    {
      if (dwg_add_object (&dwg) < 0)
        {
          fail ("mlinestyle_obj_realloc: unexpected realloc filling slot %d",
                i);
          dwg_free (&dwg);
          return numfailed ();
        }
    }
  if (dwg.num_objects != 1023 || dwg.num_alloced_objects != 1024)
    {
      fail ("mlinestyle_obj_realloc: unexpected pool state num_objects=%u "
            "num_alloced_objects=%u",
            (unsigned)dwg.num_objects, (unsigned)dwg.num_alloced_objects);
      dwg_free (&dwg);
      return numfailed ();
    }

  // ACAD_MLINESTYLE is absent, so dwg_add_MLINESTYLE() creates it via
  // dwg_add_DICTIONARY(), crossing the 1024-object growth boundary.
  mlstyle = dwg_add_MLINESTYLE (&dwg, "asan-mlstyle");
  if (!mlstyle)
    fail ("mlinestyle_obj_realloc: dwg_add_MLINESTYLE failed at the "
          "growth boundary");
  else
    {
      int error;
      Dwg_Object *obj = dwg_obj_generic_to_object (mlstyle, &error);
      if (error || !obj || !obj->tio.object->ownerhandle)
        fail ("mlinestyle_obj_realloc: MLINESTYLE has no ownerhandle after "
              "dwg->object[] growth");
      else
        ok ("mlinestyle_obj_realloc: MLINESTYLE survives dwg->object[] "
            "growth at the dictionary-creation boundary");
    }
  dwg_free (&dwg);
  return numfailed ();
}

#ifndef DISABLE_DXF
// GHSA-qcxp-m6vj-h5h8: importing a pre-R2004 DXF VIEWPORT entity makes
// new_object() call dwg_add_VX() to create its VX_TABLE_RECORD. That may
// grow and realloc dwg->object[], but new_object() kept dereferencing (and
// writing through) its local, now-stale Dwg_Object *obj afterwards -- a
// heap-use-after-free. Reproduce the advisory's exact boundary: 1022
// preceding POINT entities fill the 1024-slot initial object pool exactly,
// so the VIEWPORT's dwg_add_VX() call crosses the growth boundary.
static int
test_viewport_vx_realloc (void)
{
  Dwg_Data dwg;
  Bit_Chain dat;
  char *buf, *p;
  const size_t cap = 4096 + ((size_t)1022 * 48);
  int i, error;

  failed = 0;
  buf = (char *)malloc (cap);
  if (!buf)
    {
      fail ("viewport_vx_realloc: out of memory");
      return numfailed ();
    }
  p = buf;
  p += sprintf (p, "  0\nSECTION\n  2\nHEADER\n  9\n$ACADVER\n  1\nAC1014\n"
                   "  0\nENDSEC\n  0\nSECTION\n  2\nENTITIES\n");
  for (i = 1; i <= 1022; i++)
    p += sprintf (
        p, "  0\nPOINT\n  5\n%X\n  8\n0\n 10\n0.0\n 20\n0.0\n 30\n0.0\n",
        0x100 + i);
  p += sprintf (p, "  0\nVIEWPORT\n  5\n5000\n  8\n0\n 10\n0.0\n 20\n0.0\n"
                   "  30\n0.0\n 40\n1.0\n 41\n1.0\n 68\n1\n 69\n1\n"
                   "  0\nENDSEC\n  0\nEOF\n");

  memset (&dwg, 0, sizeof (dwg));
  memset (&dat, 0, sizeof (dat));
  dat.chain = (unsigned char *)buf;
  dat.size = (size_t)(p - buf);

  error = dwg_read_dxf (&dat, &dwg);
  if (error >= DWG_ERR_CRITICAL)
    fail ("viewport_vx_realloc: dwg_read_dxf failed with 0x%x", error);
  else
    ok ("viewport_vx_realloc: DXF VIEWPORT survives dwg->object[] growth "
        "at the VX_TABLE_RECORD-creation boundary");
  dwg_free (&dwg);
  free (buf);
  return numfailed ();
}
#endif

#if !defined(DISABLE_DXF) || !defined(DISABLE_JSON)
static Dwg_Object *
first_object (Dwg_Data *dwg, const Dwg_Object_Type type)
{
  for (BITCODE_BL i = 0; i < dwg->num_objects; i++)
    if (dwg->object[i].fixedtype == type)
      return &dwg->object[i];
  return NULL;
}
#endif

#ifndef DISABLE_DXF
// The importers set a union member only when the struct's own selector
// picks it, as the spec reads, writes and frees it: MULTILEADER.ctx.content
// by has_content_txt/has_content_blk, EvalExpr.value by value_code. A DXF
// code for another member is ignored.
static int
test_dxf_union_selectors (void)
{
  Dwg_Data dwg;
  Bit_Chain dat;
  Dwg_Object *obj;
  int error;
  static const char dxf[]
      = "  0\nSECTION\n  2\nHEADER\n  9\n$ACADVER\n  1\nAC1018\n"
        "  0\nENDSEC\n  0\nSECTION\n  2\nENTITIES\n"
        // the 73 after the deflines has no loop
        "  0\nMPOLYGON\n  5\n102\n  8\n0\n100\nAcDbEntity\n"
        "100\nAcDbMPolygon\n 91\n1\n 92\n7\n 78\n0\n 73\n1\n"
        "  0\nMULTILEADER\n  5\n100\n  8\n0\n100\nAcDbEntity\n"
        "100\nAcDbMLeader\n270\n2\n300\nCONTEXT_DATA{\n 40\n1.0\n"
        "290\n1\n296\n1\n301\n}\n"
        "  0\nENDSEC\n  0\nSECTION\n  2\nOBJECTS\n"
        "  0\nACSH_BOX_CLASS\n  5\n101\n100\nAcDbEvalExpr\n 90\n1\n"
        " 98\n33\n 99\n29\n  1\n\n 70\n40\n 40\n3.0\n 10\n1.0\n 20\n2.0\n"
        "100\nAcDbShHistoryNode\n"
        "  0\nENDSEC\n  0\nEOF\n";

  failed = 0;
  memset (&dwg, 0, sizeof (dwg));
  memset (&dat, 0, sizeof (dat));
  dat.chain = (unsigned char *)strdup (dxf);
  dat.size = sizeof (dxf) - 1;
  error = dwg_read_dxf (&dat, &dwg);
  if (error >= DWG_ERR_CRITICAL)
    fail ("dxf_union_selectors: dwg_read_dxf failed with 0x%x", error);

  obj = first_object (&dwg, DWG_TYPE_MULTILEADER);
  if (!obj)
    fail ("dxf_union_selectors: no MULTILEADER");
  else
    {
      Dwg_MLEADER_AnnotContext *ctx = &obj->tio.entity->tio.MULTILEADER->ctx;
      if (ctx->has_content_txt != 1 || ctx->has_content_blk != 0)
        fail ("dxf_union_selectors: MULTILEADER.ctx 296 accepted with txt "
              "content (has_content_txt %d, has_content_blk %d)",
              ctx->has_content_txt, ctx->has_content_blk);
      else
        ok ("dxf_union_selectors: MULTILEADER.ctx keeps txt content only");
    }

  obj = first_object (&dwg, DWG_TYPE_ACSH_BOX_CLASS);
  if (!obj)
    fail ("dxf_union_selectors: no ACSH_BOX_CLASS");
  else
    {
      Dwg_EvalExpr *ee = &obj->tio.object->tio.ACSH_BOX_CLASS->evalexpr;
      if (ee->value_code != 40 || ee->value.num40 != 3.0)
        fail ("dxf_union_selectors: EvalExpr.value set by DXF 10 with "
              "value_code %d (num40 %f)",
              (int)ee->value_code, ee->value.num40);
      else
        ok ("dxf_union_selectors: EvalExpr.value keeps value_code 40 member");
    }
  dwg_free (&dwg);
  free (dat.chain);
  return numfailed ();
}

// AutoCAD omits the DIMSTYLE variables with their default value.
static int
test_dxf_dimstyle_defaults (void)
{
  static const char dxf[]
      = "  0\nSECTION\n  2\nHEADER\n  9\n$ACADVER\n  1\nAC1015\n  0\nENDSEC\n"
        "  0\nSECTION\n  2\nTABLES\n  0\nTABLE\n  2\nDIMSTYLE\n  5\nA\n"
        "100\nAcDbSymbolTable\n 70\n1\n  0\nDIMSTYLE\n105\n27\n"
        "100\nAcDbSymbolTableRecord\n100\nAcDbDimStyleTableRecord\n"
        "  2\nStandard\n 70\n0\n 41\n2.5\n  0\nENDTAB\n  0\nENDSEC\n"
        "  0\nEOF\n";
  Dwg_Data dwg = { 0 };
  Dwg_Object *obj;

  failed = 0;
  if (dxf_as_dwg ("dxf_dimstyle_defaults", dxf, sizeof (dxf) - 1, R_2000, &dwg)
      >= DWG_ERR_CRITICAL)
    return 1;
  obj = first_object (&dwg, DWG_TYPE_DIMSTYLE);
  if (!obj)
    fail ("dxf_dimstyle_defaults: no DIMSTYLE");
  else
    {
      Dwg_Object_DIMSTYLE *o = obj->tio.object->tio.DIMSTYLE;
      if (o->DIMASZ != 2.5 || o->DIMTXT != 0.18 || o->DIMDEC != 4
          || o->DIMDSEP != '.' || !o->DIMTIH)
        fail ("dxf_dimstyle_defaults: DIMASZ %g, DIMTXT %g, DIMDEC %u, "
              "DIMDSEP %u, DIMTIH %u",
              o->DIMASZ, o->DIMTXT, (unsigned)o->DIMDEC, (unsigned)o->DIMDSEP,
              (unsigned)o->DIMTIH);
      else
        ok ("dxf_dimstyle_defaults");
    }
  dwg_free (&dwg);
  return numfailed ();
}

// GH #1640: a DXF without HEADER, with an empty TABLES section. The BLOCK has
// no BLOCK_RECORD, and the layer WALLS no LAYER record. The generated
// BLOCK_HEADER took the handle of the following LINE, and the written DWG
// lost all entities.
static int
test_dxf_no_header (void)
{
  Dwg_Data dwg;
  Dwg_Data dwg2;
  Bit_Chain dat;
  const char *dwgfile = "dxf_no_header.dwg";
  int error, lines = 0, inserts = 0, walls = 0;
  BITCODE_BL i;
  static const char dxf[]
      = "  0\nSECTION\n  2\nTABLES\n  0\nENDSEC\n"
        "  0\nSECTION\n  2\nBLOCKS\n"
        "  0\nBLOCK\n  5\n44\n100\nAcDbEntity\n  8\n0\n100\nAcDbBlockBegin\n"
        "  2\nSTAR\n 70\n0\n 10\n0.0\n 20\n0.0\n 30\n0.0\n  3\nSTAR\n  1\n\n"
        "  0\nLINE\n  5\n45\n100\nAcDbEntity\n  8\n0\n100\nAcDbLine\n"
        " 10\n0.0\n 20\n1.0\n 30\n0.0\n 11\n0.5\n 21\n-1.0\n 31\n0.0\n"
        "  0\nLINE\n  5\n46\n100\nAcDbEntity\n  8\n0\n100\nAcDbLine\n"
        " 10\n0.5\n 20\n-1.0\n 30\n0.0\n 11\n-1.0\n 21\n0.5\n 31\n0.0\n"
        "  0\nENDBLK\n  5\n47\n100\nAcDbEntity\n  8\n0\n100\nAcDbBlockEnd\n"
        "  0\nENDSEC\n"
        "  0\nSECTION\n  2\nENTITIES\n"
        "  0\nINSERT\n  5\n55\n100\nAcDbEntity\n  8\n0\n"
        "100\nAcDbBlockReference\n  2\nSTAR\n 10\n79.0\n 20\n119.0\n 30\n0.0\n"
        "  0\nCIRCLE\n  5\n56\n100\nAcDbEntity\n  8\nWALLS\n100\nAcDbCircle\n"
        " 10\n1.0\n 20\n2.0\n 30\n0.0\n 40\n3.0\n"
        "  0\nENDSEC\n  0\nEOF\n";

  failed = 0;
  memset (&dwg, 0, sizeof (dwg));
  memset (&dwg2, 0, sizeof (dwg2));
  memset (&dat, 0, sizeof (dat));
  dat.chain = (unsigned char *)strdup (dxf);
  dat.size = sizeof (dxf) - 1;
  dwg.header.version = R_2000;
  error = dwg_read_dxf (&dat, &dwg);
  free (dat.chain);
  if (error >= DWG_ERR_CRITICAL)
    {
      fail ("dxf_no_header: dwg_read_dxf 0x%x", error);
      dwg_free (&dwg);
      return 1;
    }
  if (!first_object (&dwg, DWG_TYPE_LAYER_CONTROL)
      || !first_object (&dwg, DWG_TYPE_DICTIONARY))
    fail ("dxf_no_header: no LAYER_CONTROL or DICTIONARY added");
  dwg.header.version = R_2000;
  error = dwg_write_file (dwgfile, &dwg);
  dwg_free (&dwg);
  if (error >= DWG_ERR_CRITICAL)
    {
      fail ("dxf_no_header: dwg_write_file 0x%x", error);
      unlink (dwgfile);
      return 1;
    }
  error = dwg_read_file (dwgfile, &dwg2);
  unlink (dwgfile);
  if (error >= DWG_ERR_CRITICAL)
    {
      fail ("dxf_no_header: dwg_read_file 0x%x", error);
      dwg_free (&dwg2);
      return 1;
    }
  for (i = 0; i < dwg2.num_objects; i++)
    {
      Dwg_Object *obj = &dwg2.object[i];
      if (obj->fixedtype == DWG_TYPE_BLOCK_HEADER && obj->tio.object
          && obj->tio.object->tio.BLOCK_HEADER
          && bit_eq_T (obj->tio.object->tio.BLOCK_HEADER->name, "STAR"))
        {
          Dwg_Object *o;
          for (o = get_first_owned_entity (obj); o;
               o = get_next_owned_entity (obj, o))
            if (o->fixedtype == DWG_TYPE_LINE)
              lines++;
        }
      else if (obj->fixedtype == DWG_TYPE_INSERT)
        {
          Dwg_Object *hdr = dwg_ref_object (
              &dwg2, obj->tio.entity->tio.INSERT->block_header);
          if (hdr && hdr->fixedtype == DWG_TYPE_BLOCK_HEADER
              && bit_eq_T (hdr->tio.object->tio.BLOCK_HEADER->name, "STAR"))
            inserts++;
        }
      else if (obj->fixedtype == DWG_TYPE_CIRCLE)
        {
          Dwg_Object *layer = dwg_ref_object (&dwg2, obj->tio.entity->layer);
          if (layer && layer->fixedtype == DWG_TYPE_LAYER
              && bit_eq_T (layer->tio.object->tio.LAYER->name, "WALLS"))
            walls++;
        }
    }
  dwg_free (&dwg2);
  if (lines != 2)
    fail ("dxf_no_header: block STAR has %d LINEs, expected 2", lines);
  if (inserts != 1)
    fail ("dxf_no_header: %d INSERTs of the block STAR, expected 1", inserts);
  if (walls != 1)
    fail ("dxf_no_header: %d CIRCLEs on the layer WALLS, expected 1", walls);
  if (!numfailed ())
    ok ("dxf_no_header: DXF without HEADER written as R2000");
  return numfailed ();
}

// GH #1641, GH #1640: a pre-r13 DXF with HEADER written as r2000 had no
// named object dictionary, table records without owner, no model and paper
// space BLOCK, its paper space entities in the model space, the DIMENSION
// as ANG2LN without its block flag, and the r10 3DLINE as an invalid
// object. Other readers rejected the DWG.
static int
test_dxf_preR13_upconvert (void)
{
  static const char dxf[]
      = "  0\nSECTION\n  2\nHEADER\n  9\n$ACADVER\n  1\nAC1009\n"
        "  9\n$DWGCODEPAGE\n  3\nundefined\n  0\nENDSEC\n"
        "  0\nSECTION\n  2\nTABLES\n"
        "  0\nTABLE\n  2\nLTYPE\n 70\n     1\n"
        "  0\nLTYPE\n  2\nCONTINUOUS\n 70\n    64\n  3\nSolid line\n"
        " 72\n    65\n 73\n     0\n 40\n0.0\n  0\nENDTAB\n"
        "  0\nTABLE\n  2\nLAYER\n 70\n     1\n"
        "  0\nLAYER\n  2\n0\n 70\n    64\n 62\n     7\n  6\nCONTINUOUS\n"
        "  0\nENDTAB\n"
        "  0\nTABLE\n  2\nSTYLE\n 70\n     1\n"
        "  0\nSTYLE\n  2\nSTANDARD\n 70\n     0\n 40\n0.0\n 41\n1.0\n"
        " 50\n0.0\n 71\n     0\n 42\n0.2\n  3\ntxt\n  4\n\n  0\nENDTAB\n"
        "  0\nENDSEC\n"
        "  0\nSECTION\n  2\nBLOCKS\n"
        "  0\nBLOCK\n  8\n0\n  2\n$MODEL_SPACE\n 70\n     0\n 10\n0.0\n"
        " 20\n0.0\n 30\n0.0\n  3\n$MODEL_SPACE\n  1\n\n  0\nENDBLK\n  8\n0\n"
        "  0\nBLOCK\n 67\n     1\n  8\n0\n  2\n$PAPER_SPACE\n 70\n     0\n"
        " 10\n0.0\n 20\n0.0\n 30\n0.0\n  3\n$PAPER_SPACE\n  1\n\n"
        "  0\nENDBLK\n 67\n     1\n  8\n0\n"
        "  0\nBLOCK\n  8\n0\n  2\nBLK\n 70\n     0\n 10\n0.0\n 20\n0.0\n"
        " 30\n0.0\n  3\nBLK\n  1\n\n"
        "  0\nLINE\n  8\n0\n 10\n0.0\n 20\n0.0\n 30\n0.0\n 11\n1.0\n"
        " 21\n0.0\n 31\n0.0\n  0\nENDBLK\n  8\n0\n"
        "  0\nBLOCK\n  8\n0\n  2\n*D1\n 70\n     1\n 10\n0.0\n 20\n0.0\n"
        " 30\n0.0\n  3\n*D1\n  1\n\n"
        "  0\nLINE\n  8\n0\n 10\n6.0\n 20\n8.0\n 30\n0.0\n 11\n7.0\n"
        " 21\n7.0\n 31\n0.0\n  0\nENDBLK\n  8\n0\n"
        "  0\nENDSEC\n"
        "  0\nSECTION\n  2\nENTITIES\n"
        "  0\nLINE\n  8\n0\n 10\n0.0\n 20\n0.0\n 30\n0.0\n 11\n5.0\n"
        " 21\n5.0\n 31\n0.0\n"
        "  0\nLINE\n 67\n     1\n  8\n0\n 10\n1.0\n 20\n1.0\n 30\n0.0\n"
        " 11\n2.0\n 21\n2.0\n 31\n0.0\n"
        "  0\nINSERT\n  8\n0\n  2\nBLK\n 10\n3.0\n 20\n3.0\n 30\n0.0\n"
        "  0\nDIMENSION\n  8\n0\n  2\n*D1\n 10\n8.0\n 20\n8.0\n 30\n0.0\n"
        " 11\n7.5\n 21\n8.5\n 31\n0.0\n 70\n     1\n 13\n6.0\n 23\n8.0\n"
        " 33\n0.0\n 14\n7.0\n 24\n7.0\n 34\n0.0\n"
        "  0\nENDSEC\n  0\nEOF\n";
  // r10, with the model space of a single entity
  static const char dxf10[]
      = "  0\nSECTION\n  2\nHEADER\n  9\n$ACADVER\n  1\nAC1006\n"
        "  0\nENDSEC\n"
        "  0\nSECTION\n  2\nTABLES\n"
        "  0\nTABLE\n  2\nLTYPE\n 70\n     1\n"
        "  0\nLTYPE\n  2\nCONTINUOUS\n 70\n    64\n  3\nSolid line\n"
        " 72\n    65\n 73\n     0\n 40\n0.0\n  0\nENDTAB\n"
        "  0\nTABLE\n  2\nLAYER\n 70\n     1\n"
        "  0\nLAYER\n  2\n0\n 70\n    64\n 62\n     7\n  6\nCONTINUOUS\n"
        "  0\nENDTAB\n  0\nENDSEC\n"
        "  0\nSECTION\n  2\nENTITIES\n"
        "  0\n3DLINE\n  8\n0\n 10\n5.0\n 20\n9.0\n 30\n1.0\n 11\n6.0\n"
        " 21\n9.0\n 31\n2.0\n"
        "  0\nENDSEC\n  0\nEOF\n";
  Dwg_Data dwg2 = { 0 };
  Dwg_Object *obj;
  int records = 0, mspace = 0, pspace = 0, pslines = 0, mslines = 0;
  int dims = 0, lines = 0;
  BITCODE_BL i;

  failed = 0;
  if (dxf_as_dwg ("preR13_upconvert", dxf, sizeof dxf - 1, R_2000, &dwg2)
      >= DWG_ERR_CRITICAL)
    return 1;
  obj = dwg2.header_vars.DICTIONARY_NAMED_OBJECT
            ? dwg_ref_object (&dwg2, dwg2.header_vars.DICTIONARY_NAMED_OBJECT)
            : NULL;
  if (!obj || obj->fixedtype != DWG_TYPE_DICTIONARY)
    fail ("preR13_upconvert: no named object dictionary");
  if (dwg2.header.codepage != 30)
    fail ("preR13_upconvert: codepage %u, expected ANSI_1252",
          (unsigned)dwg2.header.codepage);
  if (dwg2.header_vars.DIMDEC != 4 || dwg2.header_vars.DIMATFIT != 3)
    fail ("preR13_upconvert: DIMDEC %u, DIMATFIT %u, expected 4 and 3",
          (unsigned)dwg2.header_vars.DIMDEC,
          (unsigned)dwg2.header_vars.DIMATFIT);
  for (i = 0; i < dwg2.num_objects; i++)
    {
      Dwg_Object *o = &dwg2.object[i];
      if (dwg_obj_is_table (o))
        {
          Dwg_Object *ctrl
              = dwg_ref_object (&dwg2, o->tio.object->ownerhandle);
          records++;
          if (!ctrl || !dwg_obj_is_control (ctrl))
            fail ("preR13_upconvert: %s " FORMAT_HV " not owned by its "
                  "control",
                  o->name, o->handle.value);
        }
      if (o->fixedtype == DWG_TYPE_BLOCK_HEADER)
        {
          Dwg_Object_BLOCK_HEADER *hdr = o->tio.object->tio.BLOCK_HEADER;
          const int is_ms = bit_eq_T (hdr->name, "*Model_Space");
          const int is_ps = bit_eq_T (hdr->name, "*Paper_Space");
          Dwg_Object *blk = dwg_ref_object (&dwg2, hdr->block_entity);
          Dwg_Object *endblk = dwg_ref_object (&dwg2, hdr->endblk_entity);
          if (!is_ms && !is_ps)
            continue;
          mspace += is_ms;
          pspace += is_ps;
          if (!blk || blk->fixedtype != DWG_TYPE_BLOCK || !endblk
              || endblk->fixedtype != DWG_TYPE_ENDBLK)
            fail ("preR13_upconvert: %s without BLOCK or ENDBLK",
                  is_ms ? "*Model_Space" : "*Paper_Space");
          for (obj = get_first_owned_entity (o); obj;
               obj = get_next_owned_entity (o, obj))
            if (obj->fixedtype == DWG_TYPE_LINE)
              {
                if (is_ms)
                  mslines++;
                else
                  pslines++;
              }
        }
      else if (o->fixedtype == DWG_TYPE_DIMENSION_ALIGNED)
        {
          Dwg_Entity_DIMENSION_ALIGNED *dim
              = o->tio.entity->tio.DIMENSION_ALIGNED;
          Dwg_Object *blk = dwg_ref_object (&dwg2, dim->block);
          Dwg_Object *style = dwg_ref_object (&dwg2, dim->dimstyle);
          dims++;
          if (!(dim->flag1 & 2) || !blk
              || blk->fixedtype != DWG_TYPE_BLOCK_HEADER)
            fail ("preR13_upconvert: DIMENSION flag1 0x%x without its block",
                  (unsigned)dim->flag1);
          if (!style || style->fixedtype != DWG_TYPE_DIMSTYLE)
            fail ("preR13_upconvert: DIMENSION without dimstyle");
        }
    }
  dwg_free (&dwg2);
  if (!records)
    fail ("preR13_upconvert: no table records");
  if (mspace != 1 || pspace != 1)
    fail ("preR13_upconvert: %d *Model_Space, %d *Paper_Space, expected 1 "
          "and 1",
          mspace, pspace);
  if (mslines != 1 || pslines != 1)
    fail ("preR13_upconvert: %d LINE in the model space, %d in the paper "
          "space, expected 1 and 1",
          mslines, pslines);
  if (dims != 1)
    fail ("preR13_upconvert: %d aligned DIMENSION, expected 1", dims);

  memset (&dwg2, 0, sizeof (dwg2));
  if (dxf_as_dwg ("preR13_upconvert_r10", dxf10, sizeof dxf10 - 1, R_2000,
                  &dwg2)
      >= DWG_ERR_CRITICAL)
    return 1;
  for (i = 0; i < dwg2.num_objects; i++)
    {
      Dwg_Object *o = &dwg2.object[i];
      if (o->fixedtype == DWG_TYPE__3DLINE)
        fail ("preR13_upconvert: 3DLINE kept in r2000");
      else if (o->fixedtype == DWG_TYPE_LINE)
        {
          Dwg_Entity_LINE *line = o->tio.entity->tio.LINE;
          lines++;
          if (line->start.z != 1.0 || line->end.z != 2.0 || line->end.x != 6.0)
            fail ("preR13_upconvert: LINE from 3DLINE to (%g, %g, %g)",
                  line->end.x, line->end.y, line->end.z);
          // the only entity: no neighbour handles as links
          if (o->tio.entity->nolinks)
            fail ("preR13_upconvert: the only LINE with nolinks");
        }
    }
  dwg_free (&dwg2);
  if (lines != 1)
    fail ("preR13_upconvert: %d LINE from the 3DLINE, expected 1", lines);
  if (!numfailed ())
    ok ("preR13_upconvert: pre-r13 DXF completed as r2000");
  return numfailed ();
}

// GH #1641: a pre-r13 DXF has no subclass markers, the flag tells the kind
// of a POLYLINE and of its VERTEX. All were taken as 2D, and the faces of a
// polyface mesh were lost.
static int
test_dxf_preR13_polylines (void)
{
  static const char dxf[]
      = "  0\nSECTION\n  2\nHEADER\n  9\n$ACADVER\n  1\nAC1009\n"
        "  0\nENDSEC\n"
        "  0\nSECTION\n  2\nENTITIES\n"
        "  0\nPOLYLINE\n  8\n0\n 66\n     1\n 10\n0.0\n 20\n0.0\n 30\n0.0\n"
        " 70\n    64\n 71\n     4\n 72\n     1\n"
        "  0\nVERTEX\n  8\n0\n 10\n0.0\n 20\n0.0\n 30\n1.0\n 70\n   192\n"
        "  0\nVERTEX\n  8\n0\n 10\n4.0\n 20\n0.0\n 30\n1.0\n 70\n   192\n"
        "  0\nVERTEX\n  8\n0\n 10\n4.0\n 20\n3.0\n 30\n1.0\n 70\n   192\n"
        "  0\nVERTEX\n  8\n0\n 10\n0.0\n 20\n3.0\n 30\n1.0\n 70\n   192\n"
        "  0\nVERTEX\n  8\n0\n 10\n0.0\n 20\n0.0\n 30\n0.0\n 70\n   128\n"
        " 71\n     1\n 72\n     2\n 73\n     3\n 74\n     4\n"
        "  0\nSEQEND\n  8\n0\n"
        "  0\nPOLYLINE\n  8\n0\n 66\n     1\n 10\n0.0\n 20\n0.0\n 30\n0.0\n"
        " 70\n     8\n"
        "  0\nVERTEX\n  8\n0\n 10\n1.0\n 20\n1.0\n 30\n5.0\n 70\n    32\n"
        "  0\nVERTEX\n  8\n0\n 10\n2.0\n 20\n2.0\n 30\n6.0\n 70\n    32\n"
        "  0\nSEQEND\n  8\n0\n"
        "  0\nENDSEC\n  0\nEOF\n";
  static const Dwg_Version_Type versions[] = { R_2000, R_12 };
  static const char *const names[]
      = { "preR13_polylines_2000", "preR13_polylines_12" };

  failed = 0;
  for (int v = 0; v < 2; v++)
    {
      Dwg_Data dwg2 = { 0 };
      int pfaces = 0, pverts = 0, faces = 0, pl3d = 0, v3d = 0;
      if (dxf_as_dwg (names[v], dxf, sizeof dxf - 1, versions[v], &dwg2)
          >= DWG_ERR_CRITICAL)
        return 1;
      for (BITCODE_BL i = 0; i < dwg2.num_objects; i++)
        {
          Dwg_Object *o = &dwg2.object[i];
          if (o->fixedtype == DWG_TYPE_POLYLINE_PFACE)
            pfaces++;
          else if (o->fixedtype == DWG_TYPE_VERTEX_PFACE)
            pverts++;
          else if (o->fixedtype == DWG_TYPE_POLYLINE_3D)
            pl3d++;
          else if (o->fixedtype == DWG_TYPE_VERTEX_3D)
            v3d++;
          else if (o->fixedtype == DWG_TYPE_VERTEX_PFACE_FACE)
            {
              Dwg_Entity_VERTEX_PFACE_FACE *f
                  = o->tio.entity->tio.VERTEX_PFACE_FACE;
              faces++;
              if (f->vertind[0] != 1 || f->vertind[1] != 2
                  || f->vertind[2] != 3 || f->vertind[3] != 4)
                fail ("%s: face of vertices %d, %d, %d, %d", names[v],
                      (int)f->vertind[0], (int)f->vertind[1],
                      (int)f->vertind[2], (int)f->vertind[3]);
            }
        }
      dwg_free (&dwg2);
      if (pfaces != 1 || pverts != 4 || faces != 1)
        fail ("%s: %d polyface mesh with %d vertices and %d faces, "
              "expected 1, 4 and 1",
              names[v], pfaces, pverts, faces);
      if (pl3d != 1 || v3d != 2)
        fail ("%s: %d 3D polyline with %d vertices, expected 1 and 2",
              names[v], pl3d, v3d);
    }
  if (!numfailed ())
    ok ("preR13_polylines: the kinds of POLYLINE and VERTEX by its flag");
  return numfailed ();
}

static int
test_dxf_empty_xdata_string (void)
{
  unsigned char dxf[]
      = "0\nSECTION\n2\nHEADER\n9\n$ACADVER\n1\nAC1027\n0\nENDSEC\n"
        "999\nTest an empty Unicode XDATA string between two nonempty "
        "values.\n"
        "0\nSECTION\n2\nENTITIES\n0\nLINE\n5\n40\n100\nAcDbEntity\n8\n0\n"
        "100\nAcDbLine\n10\n1\n20\n2\n30\n0\n11\n3\n21\n4\n31\n0\n"
        "1001\nACAD\n1000\nbefore\n1000\n\n1000\nafter\n0\nENDSEC\n0\nEOF\n";
  Dwg_Data dwg = { 0 };
  Bit_Chain dat = { 0 };
  int level = loglevel;
  bool found = false;
  failed = 0;
  dwg.header.version = R_2013;
  dat.chain = dxf;
  dat.size = sizeof (dxf) - 1;
  if (dwg_read_dxf (&dat, &dwg) < DWG_ERR_CRITICAL)
    for (BITCODE_BL i = 0; i < dwg.num_objects; i++)
      if (dwg.object[i].fixedtype == DWG_TYPE_LINE)
        {
          const Dwg_Object_Entity *e = dwg.object[i].tio.entity;
          found = e->num_eed == 3 && e->eed[0].data && e->eed[1].data
                  && e->eed[2].data && e->eed[1].data->code == 0
                  && e->eed[1].data->u.eed_0.is_tu
                  && e->eed[1].data->u.eed_0_r2007.length == 0
                  && e->eed[0].data->u.eed_0_r2007.length == 6
                  && e->eed[2].data->u.eed_0_r2007.length == 5;
        }
  dwg_free (&dwg);
  loglevel = level;
  if (found)
    ok ("dxf_empty_xdata_string: kept the empty Unicode value");
  else
    fail ("dxf_empty_xdata_string: missing the empty Unicode value");
  return numfailed ();
}

// The 330 and 331 of the AcDbXrecord payload stay in the payload, apart
// from the owner and the reactor.
static int
test_dxf_xrecord_refs (void)
{
  static const char dxf[]
      = "  0\nSECTION\n  2\nHEADER\n  9\n$ACADVER\n  1\nAC1027\n"
        "  0\nENDSEC\n  0\nSECTION\n  2\nOBJECTS\n"
        "  0\nDICTIONARY\n  5\nC\n330\n0\n100\nAcDbDictionary\n281\n1\n"
        "  3\nREFS\n350\n40\n"
        "  0\nXRECORD\n  5\n40\n102\n{ACAD_REACTORS\n330\nC\n102\n}\n330\nC\n"
        "100\nAcDbXrecord\n280\n1\n  1\nrefs\n330\n41\n331\n42\n"
        "  0\nENDSEC\n  0\nEOF\n";
  Bit_Chain dat = { 0 };
  Dwg_Data dwg = { 0 };
  Dwg_Object *obj;
  Dwg_Object_Object *o;
  const Dwg_Resbuf *rb;

  failed = 0;
  dat.chain = (unsigned char *)strdup (dxf);
  dat.size = sizeof (dxf) - 1;
  dwg_read_dxf (&dat, &dwg);
  obj = first_object (&dwg, DWG_TYPE_XRECORD);
  o = obj ? obj->tio.object : NULL;
  rb = o ? o->tio.XRECORD->xdata : NULL;
  if (!o || !o->ownerhandle || o->ownerhandle->absolute_ref != 0xC
      || o->num_reactors != 1 || o->reactors[0]->absolute_ref != 0xC || !rb
      || rb->type != 1 || !(rb = rb->nextrb) || rb->type != 330
      || rb->value.absref != 0x41 || !(rb = rb->nextrb) || rb->type != 331
      || rb->value.absref != 0x42 || rb->nextrb)
    fail ("dxf_xrecord_refs: not owner C, reactor C, payload 1 330 41 331 42");
  else
    ok ("dxf_xrecord_refs");
  dwg_free (&dwg);
  free (dat.chain);
  return numfailed ();
}
static int
test_dxf_xrecord_payload_groups (void)
{
  static unsigned char dxf[]
      = "0\nSECTION\n2\nHEADER\n9\n$ACADVER\n1\nAC1027\n"
        "999\nSynthetic fixture for XRECORD payload groups.\n"
        "0\nENDSEC\n0\nSECTION\n2\nOBJECTS\n"
        "0\nDICTIONARY\n5\nC\n330\n0\n100\nAcDbDictionary\n281\n1\n"
        "3\nPROBE\n350\n40\n0\nXRECORD\n5\n40\n330\nC\n"
        "100\nAcDbXrecord\n280\n1\n1\nbefore\n8\nPAYLOAD\n90\n123\n"
        "280\n4\n330\nC\n1\nafter\n0\nXRECORD\n5\n41\n330\nC\n"
        "100\nAcDbXrecord\n1\nnoflag\n280\n5\n0\nENDSEC\n0\nEOF\n";
  const int groups[] = { 1, 8, 90, 280, 330, 1 };
  Bit_Chain dat = { 0 };
  Dwg_Data dwg = { 0 };
  Dwg_Object *obj;
  Dwg_Object_XRECORD *xrecord;
  const Dwg_Resbuf *rb;

  failed = 0;
  dat.chain = dxf;
  dat.size = sizeof (dxf) - 1;
  dwg_read_dxf (&dat, &dwg);
  loglevel = 2;
  obj = first_object (&dwg, DWG_TYPE_XRECORD);
  xrecord = obj ? obj->tio.object->tio.XRECORD : NULL;
  if (!xrecord || xrecord->cloning != 1)
    fail ("dxf_xrecord_payload_groups: incorrect cloning flag");
  rb = xrecord ? xrecord->xdata : NULL;
  for (unsigned i = 0; i < ARRAY_SIZE (groups); i++)
    {
      if (!rb || rb->type != groups[i])
        {
          fail ("dxf_xrecord_payload_groups: expected group %d", groups[i]);
          break;
        }
      if ((rb->type == 8 && rb->value.str.size != 7)
          || (rb->type == 280 && rb->value.i8 != 4))
        fail ("dxf_xrecord_payload_groups: wrong value for %d", rb->type);
      rb = rb->nextrb;
    }
  if (!numfailed () && rb)
    fail ("dxf_xrecord_payload_groups: extra payload groups");
  xrecord = NULL;
  for (BITCODE_BL i = 0; i < dwg.num_objects; i++)
    if (dwg.object[i].fixedtype == DWG_TYPE_XRECORD
        && dwg.object[i].handle.value == 0x41)
      xrecord = dwg.object[i].tio.object->tio.XRECORD;
  if (!xrecord || xrecord->cloning != 1 || !(rb = xrecord->xdata)
      || !(rb = rb->nextrb) || rb->type != 280 || rb->value.i8 != 5)
    fail ("dxf_xrecord_payload_groups: a 280 after the payload is payload");
  if (!numfailed ())
    ok ("dxf_xrecord_payload_groups");
  dwg_free (&dwg);
  return !!numfailed ();
}

// The DXF encrypts the SAT v1 text differently ("^ " for 'A', lines <= 255)
// than the DWG. The importer must produce the DWG form: ACIS 4.0 header,
// the text encrypted by 159 - c in blocks of 4096.
static int
test_dxf_sat_v1 (void)
{
  Dwg_Data dwg;
  Bit_Chain dat;
  Dwg_Object *obj;
  const char *sat[] = { "20800 0 2 0 ", "1 1e-06 1e-10 ", "Autodesk AutoCAD #",
                        "End-of-ACIS-data " };
  char buf[1024];
  char *p = buf;
  int error;

  failed = 0;
  // the DXF reader wants at least 256 bytes
  p += sprintf (p, "999\n%0200d\n", 0);
  p += sprintf (p, "  0\nSECTION\n  2\nHEADER\n  9\n$ACADVER\n  1\nAC1014\n"
                   "  0\nENDSEC\n  0\nSECTION\n  2\nENTITIES\n"
                   "  0\nREGION\n  5\n1A\n  8\n0\n100\nAcDbModelerGeometry\n"
                   " 70\n     1\n");
  for (unsigned l = 0; l < sizeof (sat) / sizeof (sat[0]); l++)
    {
      p += sprintf (p, "  1\n");
      for (const char *s = sat[l]; *s; s++)
        {
          if (*s <= 32)
            *p++ = *s;
          else if (*s == 'A') // 159 - 'A' is '^'
            {
              *p++ = '^';
              *p++ = ' ';
            }
          else
            *p++ = (char)(159 - *s);
        }
      *p++ = '\n';
    }
  p += sprintf (p, "  0\nENDSEC\n  0\nEOF\n");

  memset (&dwg, 0, sizeof (dwg));
  memset (&dat, 0, sizeof (dat));
  dat.chain = (unsigned char *)buf;
  dat.size = (size_t)(p - buf);
  error = dwg_read_dxf (&dat, &dwg);
  if (error >= DWG_ERR_CRITICAL)
    {
      fail ("dxf_sat_v1: dwg_read_dxf failed with 0x%x", error);
      dwg_free (&dwg);
      return numfailed ();
    }
  obj = first_object (&dwg, DWG_TYPE_REGION);
  if (!obj)
    fail ("dxf_sat_v1: no REGION");
  else
    {
      Dwg_Entity_REGION *r = obj->tio.entity->tio.REGION;
      if (!r->acis_data || strncmp ((char *)r->acis_data, "400 0 2 0 ", 10))
        fail ("dxf_sat_v1: SAT version not 400: %.12s",
              r->acis_data ? (char *)r->acis_data : "(null)");
      else if (!strstr ((char *)r->acis_data, "Autodesk AutoCAD #"))
        fail ("dxf_sat_v1: 'A' not decoded from \"^ \"");
      else if (r->num_blocks != 1 || !r->encr_sat_data || !r->block_size
               || r->block_size[0] != strlen ((char *)r->acis_data)
               || r->block_size[1] != 0)
        fail ("dxf_sat_v1: blocks %u size %u", (unsigned)r->num_blocks,
              r->block_size ? (unsigned)r->block_size[0] : 0);
      else
        {
          int idx = 0;
          char *enc = dwg_encrypt_SAT1 (r->block_size[0], r->acis_data, &idx);
          if (memcmp (enc, r->encr_sat_data[0], r->block_size[0]))
            fail ("dxf_sat_v1: encr_sat_data is not the DWG encryption");
          else
            ok ("dxf_sat_v1: SAT v1 in the DWG form, ACIS 4.0");
          free (enc);
        }
    }
  dwg_free (&dwg);
  return numfailed ();
}
/* DXF 1004 is decoded once, including embedded zero bytes. */
static int
test_dxf_eed_binary (void)
{
  static const char dxf[]
      = "  0\nSECTION\n  2\nHEADER\n  9\n$ACADVER\n  1\nAC1032\n"
        "999\nPadding to satisfy the minimum DXF input size for this binary"
        " extended-data regression fixture.\n"
        "  0\nENDSEC\n  0\nSECTION\n  2\nENTITIES\n"
        "  0\nPOINT\n  5\n100\n100\nAcDbEntity\n  8\n0\n"
        "100\nAcDbPoint\n 10\n0\n 20\n0\n 30\n0\n"
        "1001\nTEST_APP\n1004\n00010280FF\n"
        "  0\nENDSEC\n  0\nEOF\n";
  static const unsigned char expected[] = { 0, 1, 2, 0x80, 0xff };
  Dwg_Data dwg = { 0 };
  Bit_Chain dat = { 0 };
  Dwg_Object *obj;
  unsigned i;
  int error, found = 0;

  failed = 0;
  dat.chain = (unsigned char *)strdup (dxf);
  if (!dat.chain)
    {
      fail ("dxf_eed_binary: allocation failed");
      return numfailed ();
    }
  dat.size = sizeof (dxf) - 1;
  error = dwg_read_dxf (&dat, &dwg);
  obj = first_object (&dwg, DWG_TYPE_POINT);
  if (error < DWG_ERR_CRITICAL && obj)
    for (i = 0; i < obj->tio.entity->num_eed; i++)
      {
        Dwg_Eed_Data *eed = obj->tio.entity->eed[i].data;
        if (eed && eed->code == 4 && eed->u.eed_4.length == sizeof expected
            && !memcmp (eed->u.eed_4.data, expected, sizeof expected))
          found = 1;
      }
  if (found)
    ok ("dxf_eed_binary: decoded bytes preserved");
  else
    fail ("dxf_eed_binary: binary bytes lost (error 0x%x)", error);
  dwg_free (&dwg);
  free (dat.chain);
  return numfailed ();
}

/* Spaces and tabs after an ASCII DXF integer are padding before the line
   end, in group codes and in integer values. String values keep their
   spaces, and another token after the integer is still an error. */
static size_t
integer_padding_dxf (char *buf, const unsigned pad, const int crlf,
                     const char *first, const size_t first_len)
{
  static const char *const lines[]
      = { "0",   "SECTION",
          "2",   "HEADER",
          "9",   "$ACADVER",
          "1",   "AC1018",
          "999", "Padding to satisfy the minimum DXF input size.",
          "0",   "ENDSEC",
          "0",   "SECTION",
          "2",   "ENTITIES",
          "0",   "LINE",
          "5",   "10",
          "100", "AcDbEntity",
          "8",   "0",
          "62",  "3",
          "100", "AcDbLine",
          "10",  "1.25",
          "20",  "2.5",
          "30",  "0",
          "11",  "4.0",
          "21",  "5.5",
          "31",  "0",
          "0",   "TEXT",
          "5",   "11",
          "100", "AcDbEntity",
          "8",   "0",
          "100", "AcDbText",
          "10",  "0",
          "20",  "0",
          "30",  "0",
          "40",  "1.0",
          "1",   "  keep text spaces  ",
          "0",   "ENDSEC",
          "0",   "EOF",
          NULL };
  size_t used = 0;
  unsigned i;
  for (i = 0; lines[i]; i++)
    {
      const int is_code = !(i & 1);
      if (i == 0 && first)
        {
          memcpy (buf, first, first_len);
          used = first_len;
        }
      else
        {
          memcpy (buf + used, lines[i], strlen (lines[i]));
          used += strlen (lines[i]);
        }
      if ((is_code && (pad & 1))
          || (!is_code && (pad & 2) && !strcmp (lines[i - 1], "62")))
        {
          memcpy (buf + used, " \t ", 3);
          used += 3;
        }
      if (crlf)
        buf[used++] = '\r';
      buf[used++] = '\n';
    }
  buf[used] = '\0';
  return used;
}

static int
test_dxf_integer_padding (void)
{
  static const struct
  {
    const char *code;
    size_t len;
  } bad[] = { { "0x", 2 }, { "0 x", 3 }, { "0 2", 3 }, { "0\0", 2 } };
  const int lvl = loglevel;
  char buf[2048];
  unsigned pad, i;
  int crlf;

  failed = 0;
  // pad 1: group codes, 2: the color value, 3: both
  for (pad = 0; pad < 4; pad++)
    for (crlf = 0; crlf <= 1; crlf++)
      {
        Dwg_Data dwg = { 0 };
        Bit_Chain dat = { 0 };
        Dwg_Object *line, *text;
        int error;

        dat.size = integer_padding_dxf (buf, pad, crlf, NULL, 0);
        dat.chain = (unsigned char *)buf;
        dwg.header.version = R_2004;
        error = dwg_read_dxf (&dat, &dwg);
        loglevel = lvl;
        line = first_object (&dwg, DWG_TYPE_LINE);
        text = first_object (&dwg, DWG_TYPE_TEXT);
        if (error >= DWG_ERR_CRITICAL || !line || !text)
          fail ("dxf_integer_padding %u %s: error 0x%x, LINE %d, TEXT %d", pad,
                crlf ? "CRLF" : "LF", error, line != NULL, text != NULL);
        else
          {
            const Dwg_Entity_LINE *l = line->tio.entity->tio.LINE;
            const BITCODE_T s = text->tio.entity->tio.TEXT->text_value;
            if (l->start.x != 1.25 || l->start.y != 2.5 || l->end.x != 4.0
                || l->end.y != 5.5 || line->tio.entity->color.index != 3)
              fail ("dxf_integer_padding %u %s: LINE changed", pad,
                    crlf ? "CRLF" : "LF");
            else if (!bit_eq_T (s, "  keep text spaces  "))
              fail ("dxf_integer_padding %u %s: TEXT value \"%s\"", pad,
                    crlf ? "CRLF" : "LF", s ? s->str : "");
            else
              ok ("dxf_integer_padding %u %s", pad, crlf ? "CRLF" : "LF");
          }
        dwg_free (&dwg);
        loglevel = lvl;
      }
  for (i = 0; i < sizeof (bad) / sizeof (bad[0]); i++)
    {
      Dwg_Data dwg = { 0 };
      Bit_Chain dat = { 0 };
      int error;

      dat.size = integer_padding_dxf (buf, 0, 0, bad[i].code, bad[i].len);
      dat.chain = (unsigned char *)buf;
      dwg.header.version = R_2004;
      error = dwg_read_dxf (&dat, &dwg);
      loglevel = lvl;
      if (error >= DWG_ERR_CRITICAL)
        ok ("dxf_integer_padding: rejects group code %u", i);
      else
        fail ("dxf_integer_padding: accepted group code %u", i);
      dwg_free (&dwg);
      loglevel = lvl;
    }
  return numfailed ();
}

/* Repeated vertices in one leader line must not create new lines. */
static int
test_multileader_vertices (void)
{
  static const char dxf[]
      = "  0\nSECTION\n  2\nHEADER\n  9\n$ACADVER\n  1\nAC1032\n"
        "  0\nENDSEC\n  0\nSECTION\n  2\nENTITIES\n"
        "  0\nMULTILEADER\n  5\n100\n100\nAcDbEntity\n  8\n0\n"
        "100\nAcDbMLeader\n270\n2\n300\nCONTEXT_DATA{\n"
        "302\nLEADER{\n290\n1\n291\n0\n"
        "304\nLEADER_LINE{\n"
        " 10\n1\n 20\n2\n 30\n3\n 10\n4\n 20\n5\n 30\n6\n"
        " 91\n7\n305\n}\n303\n}\n301\n}\n"
        "  0\nENDSEC\n  0\nEOF\n";
  Dwg_Data dwg = { 0 };
  Bit_Chain dat = { 0 };
  Dwg_Object *obj;
  int error;

  failed = 0;
  dat.chain = (unsigned char *)strdup (dxf);
  if (!dat.chain)
    {
      fail ("multileader_vertices: allocation failed");
      return numfailed ();
    }
  dat.size = sizeof (dxf) - 1;
  error = dwg_read_dxf (&dat, &dwg);
  obj = first_object (&dwg, DWG_TYPE_MULTILEADER);
  if (error >= DWG_ERR_CRITICAL || !obj)
    fail ("multileader_vertices: DXF read failed 0x%x", error);
  else
    {
      Dwg_MLEADER_AnnotContext *ctx = &obj->tio.entity->tio.MULTILEADER->ctx;
      if (ctx->num_leaders != 1 || !ctx->leaders
          || ctx->leaders[0].num_lines != 1 || !ctx->leaders[0].lines
          || ctx->leaders[0].lines[0].num_points != 2
          || !ctx->leaders[0].lines[0].points
          || ctx->leaders[0].lines[0].points[1].z != 6.0
          || ctx->leaders[0].lines[0].line_index != 7)
        fail ("multileader_vertices: line vertices were not preserved");
      else
        ok ("multileader_vertices: two vertices in one line");
    }
  dwg_free (&dwg);
  free (dat.chain);
  return numfailed ();
}

static int
test_dxf_spline_tolerances (void)
{
  static const char *const groups[]
      = { "", "42\n0\n43\n0\n44\n0\n", "42\n0.125\n43\n0.25\n44\n0.5\n" };
  static const double expected[][3]
      = { { 1e-7, 1e-7, 1e-10 }, { 0, 0, 0 }, { 0.125, 0.25, 0.5 } };
  const int level = loglevel;
  failed = 0;
  for (unsigned j = 0; j < 3; j++)
    {
      Dwg_Data dwg = { 0 };
      Bit_Chain dat = { 0 };
      unsigned char dxf[512];
      bool found = false;
      int size = snprintf (
          (char *)dxf, sizeof (dxf),
          "0\nSECTION\n2\nHEADER\n9\n$ACADVER\n1\nAC1027\n0\nENDSEC\n"
          "999\nTest omitted, zero and nonzero DXF SPLINE tolerances.\n"
          "0\nSECTION\n2\nENTITIES\n0\nSPLINE\n5\n40\n100\nAcDbEntity\n8\n0\n"
          "100\nAcDbSpline\n70\n8\n71\n2\n72\n6\n73\n3\n74\n0\n%s"
          "40\n0\n40\n0\n40\n0\n40\n1\n40\n1\n40\n1\n"
          "10\n0\n20\n0\n30\n0\n10\n1\n20\n2\n30\n0\n10\n2\n20\n0\n30\n0\n"
          "0\nENDSEC\n0\nEOF\n",
          groups[j]);
      if (size > 0 && (size_t)size < sizeof (dxf))
        {
          dat.chain = dxf;
          dat.size = (size_t)size;
          if (dwg_read_dxf (&dat, &dwg) < DWG_ERR_CRITICAL)
            for (BITCODE_BL i = 0; i < dwg.num_objects; i++)
              if (dwg.object[i].fixedtype == DWG_TYPE_SPLINE)
                {
                  const Dwg_Entity_SPLINE *s
                      = dwg.object[i].tio.entity->tio.SPLINE;
                  found = s->knot_tol == expected[j][0]
                          && s->ctrl_tol == expected[j][1]
                          && s->fit_tol == expected[j][2];
                }
        }
      dwg_free (&dwg);
      loglevel = level;
      if (found)
        ok ("dxf_spline_tolerances: case %u", j);
      else
        fail ("dxf_spline_tolerances: case %u", j);
    }
  return numfailed ();
}

/* Both codes belong to AcDbAttribute, on opposite sides of the tag. */
static int
test_attrib_lock_flags (void)
{
  static const char dxf[]
      = "  0\nSECTION\n  2\nHEADER\n  9\n$ACADVER\n  1\nAC1032\n"
        "  0\nENDSEC\n  0\nSECTION\n  2\nENTITIES\n"
        "  0\nATTRIB\n  5\n100\n100\nAcDbEntity\n  8\n0\n"
        "100\nAcDbText\n 10\n0.0\n 20\n0.0\n 40\n1.0\n  1\nA\n"
        "100\nAcDbAttribute\n280\n0\n  2\nTAG1\n 70\n0\n280\n1\n"
        "  0\nATTRIB\n  5\n101\n100\nAcDbEntity\n  8\n0\n"
        "100\nAcDbText\n 10\n0.0\n 20\n0.0\n 40\n1.0\n  1\nB\n"
        "100\nAcDbAttribute\n280\n1\n  2\nTAG2\n 70\n0\n280\n0\n"
        "  0\nENDSEC\n  0\nEOF\n";
  Dwg_Data dwg = { 0 };
  Bit_Chain dat = { 0 };
  BITCODE_BL i;
  unsigned found = 0;
  int error;

  failed = 0;
  dat.chain = (unsigned char *)strdup (dxf);
  if (!dat.chain)
    {
      fail ("attrib_lock_flags: allocation failed");
      return numfailed ();
    }
  dat.size = sizeof (dxf) - 1;
  error = dwg_read_dxf (&dat, &dwg);
  if (error >= DWG_ERR_CRITICAL)
    fail ("attrib_lock_flags: DXF read failed 0x%x", error);
  for (i = 0; i < dwg.num_objects; i++)
    if (dwg.object[i].fixedtype == DWG_TYPE_ATTRIB)
      {
        Dwg_Entity_ATTRIB *attrib = dwg.object[i].tio.entity->tio.ATTRIB;
        if (dwg.object[i].handle.value == 0x100)
          {
            found++;
            if (attrib->is_locked_in_block != 0
                || attrib->lock_position_flag != 1)
              fail ("attrib_lock_flags: TAG1 flags were not preserved");
          }
        else if (dwg.object[i].handle.value == 0x101)
          {
            found++;
            if (attrib->is_locked_in_block != 1
                || attrib->lock_position_flag != 0)
              fail ("attrib_lock_flags: TAG2 flags were not preserved");
          }
      }
  if (found != 2)
    fail ("attrib_lock_flags: expected two attributes, got %u", found);
  else if (!numfailed ())
    ok ("attrib_lock_flags: version and lock flags remain independent");
  dwg_free (&dwg);
  free (dat.chain);
  return numfailed ();
}
static int
test_dxf_inherit_polyline_widths (void)
{
  static unsigned char dxf[]
      = "0\nSECTION\n2\nHEADER\n9\n$ACADVER\n1\nAC1027\n"
        "0\nENDSEC\n0\nSECTION\n2\nENTITIES\n"
        "0\nPOLYLINE\n5\n40\n100\nAcDbEntity\n8\n0\n100\nAcDb2dPolyline\n"
        "66\n1\n10\n0\n20\n0\n30\n0\n40\n2.5\n41\n3.5\n"
        "0\nVERTEX\n5\n41\n330\n40\n100\nAcDbEntity\n8\n0\n"
        "100\nAcDbVertex\n100\nAcDb2dVertex\n10\n0\n20\n2\n30\n0\n"
        "0\nVERTEX\n5\n42\n330\n40\n100\nAcDbEntity\n8\n0\n"
        "100\nAcDbVertex\n100\nAcDb2dVertex\n10\n2\n20\n2\n30\n0\n40\n0\n"
        "0\nSEQEND\n5\n45\n330\n40\n100\nAcDbEntity\n8\n0\n0\nENDSEC\n0\nEOF"
        "\n";
  const double start[2] = { 2.5, 0.0 };
  Bit_Chain dat = { 0 };
  Dwg_Data dwg = { 0 };
  unsigned n = 0;

  failed = 0;
  dat.chain = dxf;
  dat.size = sizeof (dxf) - 1;
  dwg_read_dxf (&dat, &dwg);
  loglevel = 2;
  for (BITCODE_BL i = 0; i < dwg.num_objects; i++)
    if (dwg.object[i].fixedtype == DWG_TYPE_VERTEX_2D)
      {
        const Dwg_Entity_VERTEX_2D *v
            = dwg.object[i].tio.entity->tio.VERTEX_2D;
        if (n >= ARRAY_SIZE (start) || v->start_width != start[n]
            || v->end_width != 3.5)
          fail ("dxf_inherit_polyline_widths: vertex %u got %f, %f", n,
                v->start_width, v->end_width);
        n++;
      }
  if (n != ARRAY_SIZE (start))
    fail ("dxf_inherit_polyline_widths: got %u vertices", n);
  if (!numfailed ())
    ok ("dxf_inherit_polyline_widths");
  dwg_free (&dwg);
  return !!numfailed ();
}

// The z (30) of the first corner of a SOLID or TRACE is its elevation.
static int
test_dxf_solid_elevation (void)
{
  static const char dxf[]
      = "0\nSECTION\n2\nHEADER\n9\n$ACADVER\n1\nAC1027\n0\nENDSEC\n"
        "0\nSECTION\n2\nENTITIES\n"
        "0\nSOLID\n5\n40\n330\n1F\n100\nAcDbEntity\n8\n0\n"
        "410\nModel\n100\nAcDbTrace\n"
        "10\n0\n20\n0\n30\n2.5\n11\n2\n21\n0\n31\n2.5\n"
        "12\n0\n22\n1\n32\n2.5\n13\n2\n23\n1\n33\n2.5\n"
        "0\nTRACE\n5\n41\n100\nAcDbEntity\n8\n0\n100\nAcDbTrace\n"
        "10\n0\n20\n0\n30\n-3\n11\n2\n21\n0\n31\n-3\n"
        "12\n0\n22\n1\n32\n-3\n13\n2\n23\n1\n33\n-3\n"
        "0\nENDSEC\n0\nEOF\n";
  Bit_Chain dat = { 0 };
  Dwg_Data dwg = { 0 };
  Dwg_Object *solid, *trace;

  failed = 0;
  dat.chain = (unsigned char *)strdup (dxf);
  dat.size = sizeof (dxf) - 1;
  dwg_read_dxf (&dat, &dwg);
  solid = first_object (&dwg, DWG_TYPE_SOLID);
  trace = first_object (&dwg, DWG_TYPE_TRACE);
  if (!solid || solid->tio.entity->tio.SOLID->elevation != 2.5)
    fail ("dxf_solid_elevation: the SOLID elevation is not 2.5");
  if (!trace || trace->tio.entity->tio.TRACE->elevation != -3.0)
    fail ("dxf_solid_elevation: the TRACE elevation is not -3");
  if (!numfailed ())
    ok ("dxf_solid_elevation");
  dwg_free (&dwg);
  free (dat.chain);
  return numfailed ();
}

/* GHSA-67c2-h2w2-32g4: rejecting a reused BLOCK_RECORD must not free
   the model-space object which remains owned by the drawing. */
static int
test_dxf_reused_modelspace_error (void)
{
  static const char dxf[]
      = "0\nSECTION\n2\nHEADER\n9\n$ACADVER\n1\nAC1015\n"
        "999\nPadding for a valid minimal DXF security regression fixture.\n"
        "0\nENDSEC\n"
        "0\nSECTION\n2\nTABLES\n0\nTABLE\n2\nBLOCK_RECORD\n"
        "5\n1\n330\n0\n100\nAcDbSymbolTable\n70\n1\n"
        "0\nBLOCK_RECORD\n5\n1F\n330\n1\n100\nAcDbSymbolTableRecord\n"
        "100\nAcDbBlockTableRecord\n140\n1.0\n2\nBBPOC\n"
        "0\nENDTAB\n0\nENDSEC\n0\nEOF\n";
  Dwg_Data dwg = { 0 };
  Bit_Chain dat = { 0 };
  const int lvl = loglevel;

  failed = 0;
  dat.chain = (unsigned char *)strdup (dxf);
  if (!dat.chain)
    {
      fail ("dxf_reused_modelspace_error: allocation failed");
      return numfailed ();
    }
  dat.size = sizeof (dxf) - 1;
  dwg_read_dxf (&dat, &dwg);
  loglevel = lvl;
  if (!dwg.num_objects || !dwg.object
      || dwg.object[0].fixedtype != DWG_TYPE_BLOCK_HEADER
      || !dwg.object[0].tio.object
      || !dwg.object[0].tio.object->tio.BLOCK_HEADER
      || dwg.object[0].handle.value != 0x1f)
    fail ("dxf_reused_modelspace_error: model space lost (%u objects, "
          "type %u, handle %lu)",
          (unsigned)dwg.num_objects,
          dwg.num_objects && dwg.object ? dwg.object[0].fixedtype : 0,
          dwg.num_objects && dwg.object
              ? (unsigned long)dwg.object[0].handle.value
              : 0ul);
  else
    ok ("dxf_reused_modelspace_error: model space remains owned");
  dwg_free (&dwg);
  free (dat.chain);
  return numfailed ();
}

/* GHSA-mqv8-h4fm-qv53: omitted node handles remain NULL after growth. */
static int
test_dxf_eval_node_missing_handle (void)
{
  static const char dxf[]
      = "0\nSECTION\n2\nHEADER\n9\n$ACADVER\n1\nAC1018\n0\nENDSEC\n"
        "0\nSECTION\n2\nCLASSES\n0\nCLASS\n1\nACAD_EVALUATION_GRAPH\n"
        "2\nAcDbEvalGraph\n3\nObjectDBX Classes\n90\n1152\n91\n1\n"
        "280\n0\n281\n0\n0\nENDSEC\n0\nSECTION\n2\nOBJECTS\n"
        "0\nACAD_EVALUATION_GRAPH\n5\n1\n100\nAcDbEvalGraph\n"
        "91\n0\n93\n32\n95\n1\n91\n1\n93\n32\n95\n1\n"
        "0\nENDSEC\n0\nEOF\n";
  Dwg_Data dwg = { 0 };
  Bit_Chain dat = { 0 };
  Dwg_Object *obj;
  int error;
  const int lvl = loglevel;

  failed = 0;
  dat.chain = (unsigned char *)strdup (dxf);
  if (!dat.chain)
    {
      fail ("dxf_eval_node_missing_handle: allocation failed");
      return numfailed ();
    }
  dat.size = sizeof (dxf) - 1;
  error = dwg_read_dxf (&dat, &dwg);
  loglevel = lvl;
  obj = first_object (&dwg, DWG_TYPE_EVALUATION_GRAPH);
  if (error >= DWG_ERR_CRITICAL || !obj || !obj->tio.object
      || !obj->tio.object->tio.EVALUATION_GRAPH)
    fail ("dxf_eval_node_missing_handle: graph import failed 0x%x", error);
  else
    {
      Dwg_Object_EVALUATION_GRAPH *graph
          = obj->tio.object->tio.EVALUATION_GRAPH;
      if (graph->num_nodes != 2 || !graph->nodes || graph->nodes[0].evalexpr
          || graph->nodes[1].evalexpr)
        fail ("dxf_eval_node_missing_handle: missing handles not NULL");
      else
        ok ("dxf_eval_node_missing_handle: missing handles remain NULL");
    }
  dwg_free (&dwg);
  free (dat.chain);
  return numfailed ();
}

/* GHSA-c6r9-crw2-jcq3: group 3 belongs to the imported OLE2FRAME, not
   the temporary pair which is freed while parsing. */
static int
test_dxf_oleclient_ownership (void)
{
  static const char dxf[]
      = "0\nSECTION\n2\nHEADER\n9\n$ACADVER\n1\nAC1015\n"
        "999\nPadding for a valid minimal DXF security regression fixture.\n"
        "0\nENDSEC\n"
        "0\nSECTION\n2\nENTITIES\n0\nOLE2FRAME\n5\n255\n"
        "100\nAcDbEntity\n8\n0\n100\nAcDbOle2Frame\n70\n2\n"
        "3\nFIRST\n3\nFINAL\n10\n0\n20\n0\n30\n0\n"
        "11\n1\n21\n1\n31\n0\n71\n2\n72\n0\n73\n1\n90\n0\n"
        "0\nENDSEC\n0\nEOF\n";
  Dwg_Data dwg = { 0 };
  Bit_Chain dat = { 0 };
  Dwg_Object *obj;
  int error;
  const int lvl = loglevel;

  failed = 0;
  dat.chain = (unsigned char *)strdup (dxf);
  if (!dat.chain)
    {
      fail ("dxf_oleclient_ownership: allocation failed");
      return numfailed ();
    }
  dat.size = sizeof (dxf) - 1;
  error = dwg_read_dxf (&dat, &dwg);
  loglevel = lvl;
  obj = first_object (&dwg, DWG_TYPE_OLE2FRAME);
  if (error >= DWG_ERR_CRITICAL || !obj || !obj->tio.entity
      || !obj->tio.entity->tio.OLE2FRAME
      || !bit_eq_T (obj->tio.entity->tio.OLE2FRAME->oleclient, "FINAL"))
    fail ("dxf_oleclient_ownership: client not retained (error 0x%x, "
          "object %p)",
          error, (void *)obj);
  else
    ok ("dxf_oleclient_ownership: final client string remains valid");
  dwg_free (&dwg);
  free (dat.chain);
  return numfailed ();
}

static int
test_dxf_spline_grouped_weights (void)
{
  static unsigned char dxf[]
      = "0\nSECTION\n2\nHEADER\n9\n$ACADVER\n1\nAC1027\n"
        "999\nSynthetic fixture for grouped SPLINE weights.\n"
        "0\nENDSEC\n0\nSECTION\n2\nENTITIES\n"
        "0\nSPLINE\n5\n40\n100\nAcDbEntity\n8\n0\n100\nAcDbSpline\n"
        "70\n4\n71\n2\n72\n6\n73\n3\n74\n0\n"
        "40\n0\n40\n0\n40\n0\n40\n1\n40\n1\n40\n1\n"
        "41\n1\n41\n0.5\n41\n1\n"
        "10\n0\n20\n0\n30\n0\n10\n1\n20\n2\n30\n0\n10\n3\n20\n4\n30\n0\n"
        "0\nENDSEC\n0\nEOF\n";
  Bit_Chain dat = { 0 };
  Dwg_Data dwg = { 0 }, dwg2 = { 0 };
  Dwg_Object *obj;
  Dwg_Entity_SPLINE *s;

  failed = 0;
  dat.chain = dxf;
  dat.size = sizeof (dxf) - 1;
  dwg_read_dxf (&dat, &dwg);
  loglevel = 2;
  obj = first_object (&dwg, DWG_TYPE_SPLINE);
  s = obj ? obj->tio.entity->tio.SPLINE : NULL;
  if (!s || !s->rational || !s->weighted || s->num_ctrl_pts != 3
      || !s->ctrl_pts || s->ctrl_pts[0].w != 1.0 || s->ctrl_pts[1].w != 0.5
      || s->ctrl_pts[2].w != 1.0 || s->ctrl_pts[1].y != 2.0)
    fail ("dxf_spline_grouped_weights: expected weights 1, 0.5, 1");
  else
    ok ("dxf_spline_grouped_weights");
  // weighted is not the linear flag 16
  dwg.header.version = R_2000;
  unlink ("spline_weights.dwg");
  if (dwg_write_file ("spline_weights.dwg", &dwg) >= DWG_ERR_CRITICAL
      || dwg_read_file ("spline_weights.dwg", &dwg2) >= DWG_ERR_CRITICAL
      || !(obj = first_object (&dwg2, DWG_TYPE_SPLINE))
      || obj->tio.entity->tio.SPLINE->flag != 12)
    fail ("dxf_spline_grouped_weights: flag is not 12");
  unlink ("spline_weights.dwg");
  dwg_free (&dwg2);
  dwg_free (&dwg);
  return !!numfailed ();
}

/* PROXY_ENTITY: the DXF 92/310 (or 160/310) graphics and the 93/310 (or
   161/310) entity data, with the last 9th bit MSB-first, are imported as
   proxy_graphics, preview and data. Also with empty graphics. */
static int
test_dxf_proxy_entity_1 (const char *name, const char *groups, int has_gfx)
{
  static const char head[]
      = "0\nSECTION\n2\nHEADER\n9\n$ACADVER\n1\nAC1015\n"
        "999\nPadding for a valid minimal DXF fixture.\n"
        "999\nMore padding, as the fixture without graphics is shorter.\n"
        "0\nENDSEC\n"
        "0\nSECTION\n2\nENTITIES\n0\nACAD_PROXY_ENTITY\n5\n255\n"
        "100\nAcDbEntity\n8\n0\n100\nAcDbProxyEntity\n90\n498\n91\n500\n";
  static const char tail[] = "0\nENDSEC\n0\nEOF\n";
  Dwg_Data dwg = { 0 };
  Bit_Chain dat = { 0 };
  Dwg_Object *obj;
  Dwg_Entity_PROXY_ENTITY *o;
  Dwg_Proxy_Graphic *g = NULL;
  BITCODE_BL ngfx = 0;
  const BITCODE_BL gsize = has_gfx ? 16 : 0;
  size_t len = strlen (head) + strlen (groups) + strlen (tail);
  int error;
  const int lvl = loglevel;

  failed = 0;
  dat.chain = (unsigned char *)malloc (len + 1);
  if (!dat.chain)
    {
      fail ("%s: allocation failed", name);
      return numfailed ();
    }
  strcpy ((char *)dat.chain, head);
  strcat ((char *)dat.chain, groups);
  strcat ((char *)dat.chain, tail);
  dat.size = len;
  error = dwg_read_dxf (&dat, &dwg);
  loglevel = lvl;
  obj = first_object (&dwg, DWG_TYPE_PROXY_ENTITY);
  o = obj && obj->tio.entity ? obj->tio.entity->tio.PROXY_ENTITY : NULL;
  if (error >= DWG_ERR_CRITICAL || !o)
    fail ("%s: not imported (error 0x%x)", name, error);
  else if (o->proxy_graphics_size != gsize
           || obj->tio.entity->preview_size != gsize
           || (has_gfx
               && (!o->proxy_graphics || !obj->tio.entity->preview_exists
                   || !obj->tio.entity->preview
                   || memcmp (o->proxy_graphics, obj->tio.entity->preview,
                              16))))
    fail ("%s: graphics size %u, preview %u", name,
          (unsigned)o->proxy_graphics_size,
          (unsigned)obj->tio.entity->preview_size);
  else if (o->data_numbits != 9 || o->data_size != 2 || !o->data
           || o->data[0] != 0xAB || o->data[1] != 0x80)
    fail ("%s: data_numbits %u, size %u", name, o->data_numbits, o->data_size);
  else if (has_gfx
           && (dwg_proxy_graphics (obj->tio.entity, &g, &ngfx) || ngfx != 1
               || g[0].type != DWG_PROXY_GFX_POP_CLIP))
    fail ("%s: graphics not decoded", name);
  else
    ok ("%s: graphics and data imported", name);
  dwg_free_proxy_graphics (g, ngfx);
  dwg_free (&dwg);
  free (dat.chain);
  return numfailed ();
}

static int
test_dxf_proxy_entity (void)
{
  int error = 0;
  error += test_dxf_proxy_entity_1 (
      "dxf_proxy_entity 92/93",
      "92\n16\n310\n1000000001000000080000001C000000\n93\n9\n310\nAB80\n", 1);
  error += test_dxf_proxy_entity_1 (
      "dxf_proxy_entity 160/161",
      "160\n16\n310\n1000000001000000080000001C000000\n161\n9\n310\nAB80\n",
      1);
  error += test_dxf_proxy_entity_1 ("dxf_proxy_entity 92/93 no graphics",
                                    "92\n0\n93\n9\n310\nAB80\n", 0);
  error += test_dxf_proxy_entity_1 ("dxf_proxy_entity 160/161 no graphics",
                                    "160\n0\n161\n9\n310\nAB80\n", 0);
  return error;
}

/* The same DXF groups? */
static int
proxy_dxf_eq (const Dwg_Resbuf *a, const Dwg_Resbuf *b)
{
  for (; a && b; a = a->nextrb, b = b->nextrb)
    {
      if (a->type != b->type)
        return 0;
      switch (dwg_proxy_dxf_value_type (a->type))
        {
        case DWG_VT_STRING:
          {
            char *sa = a->value.str.is_tu
                           ? bit_TU_to_utf8 (a->value.str.u.wdata)
                           : strdup (a->value.str.u.data ? a->value.str.u.data
                                                         : "");
            char *sb = b->value.str.is_tu
                           ? bit_TU_to_utf8 (b->value.str.u.wdata)
                           : strdup (b->value.str.u.data ? b->value.str.u.data
                                                         : "");
            const int eq = sa && sb && !strcmp (sa, sb);
            free (sa);
            free (sb);
            if (!eq)
              return 0;
          }
          break;
        case DWG_VT_POINT3D:
          if (memcmp (a->value.pt, b->value.pt, sizeof (a->value.pt)))
            return 0;
          break;
        case DWG_VT_REAL:
          if (fabs (a->value.dbl - b->value.dbl) > 1e-9)
            return 0;
          break;
        case DWG_VT_INT16:
          if (a->value.i16 != b->value.i16)
            return 0;
          break;
        case DWG_VT_INT8:
        case DWG_VT_BOOL:
          if (a->value.i8 != b->value.i8)
            return 0;
          break;
        case DWG_VT_INT32:
          if (a->value.i32 != b->value.i32)
            return 0;
          break;
        case DWG_VT_INT64:
          if (a->value.i64 != b->value.i64)
            return 0;
          break;
        case DWG_VT_BINARY:
          if (a->value.str.size != b->value.str.size
              || (a->value.str.size
                  && memcmp (a->value.str.u.data, b->value.str.u.data,
                             a->value.str.size)))
            return 0;
          break;
        default:
          if (a->value.absref != b->value.absref)
            return 0;
        }
    }
  return !a && !b;
}

/* The fields of a class which repeats a DXF code are set in the order of
   the groups, with the y and z of the points and a counted vector of
   handles. A 330 after the owner is a field. */
static int
test_dxf_fields_in_order (void)
{
  static const char dxf[]
      = "0\nSECTION\n2\nHEADER\n9\n$ACADVER\n1\nAC1032\n"
        "999\nPadding for a valid minimal DXF fixture.\n"
        "0\nENDSEC\n"
        "0\nSECTION\n2\nOBJECTS\n"
        "0\nACDBVIEWREPSTANDARD\n5\n2A\n330\nC\n"
        "100\nAcDbViewRepStandard\n90\n1001\n90\n1002\n90\n1003\n90\n1004\n"
        "90\n1005\n90\n2\n"
        "0\nACDBSYMODELSPACEVIEWSELSET\n5\n2B\n330\nC\n"
        "100\nAcDbViewRepModelSpaceViewSelSet\n90\n0\n90\n2\n330\n2A\n"
        "330\n2C\n"
        "0\nACDBVIEWREPORIENTATION\n5\n2C\n330\nC\n"
        "100\nAcDbViewRepOrientation\n10\n1.1\n20\n1.2\n30\n1.3\n10\n2.1\n"
        "20\n2.2\n30\n2.3\n210\n3.1\n220\n3.2\n230\n3.3\n"
        "0\nENDSEC\n0\nEOF\n";
  Dwg_Data dwg = { 0 };
  Bit_Chain dat = { 0 };
  Dwg_Object *obj;
  int error;
  const int lvl = loglevel;

  failed = 0;
  dat.chain = (unsigned char *)strdup (dxf);
  if (!dat.chain)
    {
      fail ("dxf_fields_in_order: allocation failed");
      return numfailed ();
    }
  dat.size = strlen (dxf);
  error = dwg_read_dxf (&dat, &dwg);
  loglevel = lvl;
  if (error >= DWG_ERR_CRITICAL)
    {
      fail ("dxf_fields_in_order: not imported (error 0x%x)", error);
      goto done;
    }
  obj = first_object (&dwg, DWG_TYPE_VIEWREPSTANDARD);
  if (!obj || !obj->tio.object)
    fail ("dxf_fields_in_order: no VIEWREPSTANDARD");
  else
    {
      const Dwg_Object_VIEWREPSTANDARD *o
          = obj->tio.object->tio.VIEWREPSTANDARD;
      if (o->dpi_resolution_type != 1001 || o->projection_type != 1002
          || o->section_thread_end_display_type != 1003
          || o->circular_thread_edge_display_type != 1004
          || o->preview_display_type != 1005 || o->synergy_version != 2)
        fail ("dxf_fields_in_order: VIEWREPSTANDARD %u %u %u %u %u %u",
              (unsigned)o->dpi_resolution_type, (unsigned)o->projection_type,
              (unsigned)o->section_thread_end_display_type,
              (unsigned)o->circular_thread_edge_display_type,
              (unsigned)o->preview_display_type, (unsigned)o->synergy_version);
    }
  obj = first_object (&dwg, DWG_TYPE_SYMODELSPACEVIEWSELSET);
  if (!obj || !obj->tio.object)
    fail ("dxf_fields_in_order: no SYMODELSPACEVIEWSELSET");
  else
    {
      const Dwg_Object_SYMODELSPACEVIEWSELSET *o
          = obj->tio.object->tio.SYMODELSPACEVIEWSELSET;
      const BITCODE_H owner = obj->tio.object->ownerhandle;
      if (o->class_version != 0 || o->num_selected_obj_ids != 2
          || !o->selected_obj_ids || !o->selected_obj_ids[0]
          || !o->selected_obj_ids[1]
          || o->selected_obj_ids[0]->absolute_ref != 0x2A
          || o->selected_obj_ids[1]->absolute_ref != 0x2C || !owner
          || owner->absolute_ref != 0xC)
        fail ("dxf_fields_in_order: SYMODELSPACEVIEWSELSET version %u, %u "
              "ids, owner " FORMAT_RLLx,
              (unsigned)o->class_version, (unsigned)o->num_selected_obj_ids,
              owner ? owner->absolute_ref : 0);
    }
  obj = first_object (&dwg, DWG_TYPE_VIEWREPORIENTATION);
  if (!obj || !obj->tio.object)
    fail ("dxf_fields_in_order: no VIEWREPORIENTATION");
  else
    {
      const Dwg_Object_VIEWREPORIENTATION *o
          = obj->tio.object->tio.VIEWREPORIENTATION;
      if (o->eye.x != 1.1 || o->eye.y != 1.2 || o->eye.z != 1.3
          || o->target.x != 2.1 || o->target.y != 2.2 || o->target.z != 2.3
          || o->up_vector.x != 3.1 || o->up_vector.y != 3.2
          || o->up_vector.z != 3.3)
        fail ("dxf_fields_in_order: VIEWREPORIENTATION eye (%f, %f, %f), "
              "target (%f, %f, %f)",
              o->eye.x, o->eye.y, o->eye.z, o->target.x, o->target.y,
              o->target.z);
    }
  if (!numfailed ())
    ok ("dxf_fields_in_order: repeated DXF codes set the next field");
done:
  dwg_free (&dwg);
  free (dat.chain);
  return numfailed ();
}

/* An entity of a class we do not have is imported as proxy entity with its
   DXF groups after the AcDbEntity ones, and the next entity is read. */
static int
test_dxf_proxy_entity_from_dxf (void)
{
  static const char dxf[]
      = "0\nSECTION\n2\nHEADER\n9\n$ACADVER\n1\nAC1032\n"
        "999\nPadding for a valid minimal DXF fixture.\n"
        "0\nENDSEC\n"
        "0\nSECTION\n2\nCLASSES\n0\nCLASS\n1\nACDBFOOENT\n2\nAcDbFooEnt\n"
        "3\nTestApp\n90\n1025\n91\n1\n280\n0\n281\n1\n0\nENDSEC\n"
        "0\nSECTION\n2\nENTITIES\n"
        "0\nACDBFOOENT\n5\n2A\n330\n1F\n100\nAcDbEntity\n370\n25\n"
        "100\nAcDbFooEnt\n10\n1.5\n20\n2.5\n30\n3.5\n40\n6.5\n"
        "0\nLINE\n5\n2B\n330\n1F\n100\nAcDbEntity\n100\nAcDbLine\n"
        "10\n0.0\n20\n0.0\n30\n0.0\n11\n1.0\n21\n1.0\n31\n0.0\n"
        "0\nENDSEC\n0\nEOF\n";
  Dwg_Data dwg = { 0 };
  Bit_Chain dat = { 0 };
  Dwg_Object *obj;
  Dwg_Entity_PROXY_ENTITY *o;
  Dwg_Resbuf *rbuf = NULL, *rb;
  int error, n = 0;
  const int lvl = loglevel;

  failed = 0;
  dat.chain = (unsigned char *)strdup (dxf);
  if (!dat.chain)
    {
      fail ("dxf_proxy_entity_from_dxf: allocation failed");
      return numfailed ();
    }
  dat.size = strlen (dxf);
  error = dwg_read_dxf (&dat, &dwg);
  loglevel = lvl;
  obj = first_object (&dwg, DWG_TYPE_PROXY_ENTITY);
  o = obj && obj->tio.entity ? obj->tio.entity->tio.PROXY_ENTITY : NULL;
  if (error >= DWG_ERR_CRITICAL || !o)
    {
      fail ("dxf_proxy_entity_from_dxf: not imported (error 0x%x)", error);
      goto done;
    }
  rbuf = dwg_decode_proxy_dxf (obj, &error);
  for (rb = rbuf; rb; rb = rb->nextrb)
    n++;
  // 100 10 40. The lineweight 370 is the one of the entity.
  if (!o->from_dxf || o->class_id != 500 || obj->handle.value != 0x2A || error
      || n != 3 || rbuf->type != 100 || rbuf->nextrb->type != 10
      || rbuf->nextrb->value.pt[1] != 2.5
      || rbuf->nextrb->nextrb->value.dbl != 6.5
      || obj->tio.entity->linewt != dxf_revcvt_lweight (25))
    fail ("dxf_proxy_entity_from_dxf: from_dxf %d, class_id %u, %d groups, "
          "linewt %d, error 0x%x",
          o->from_dxf, (unsigned)o->class_id, n, obj->tio.entity->linewt,
          error);
  else if (!first_object (&dwg, DWG_TYPE_LINE))
    fail ("dxf_proxy_entity_from_dxf: the next entity is lost");
  else
    ok ("dxf_proxy_entity_from_dxf: the DXF groups are kept");
done:
  dwg_free_proxy_dxf (rbuf);
  dwg_free (&dwg);
  free (dat.chain);
  return numfailed ();
}

/* An object of a class we do not have is imported as proxy with its DXF
   groups as data (from_dxf), in the format of the DWG version: the texts in
   the data until r2004, in a string stream since r2007. */
static int
test_dxf_proxy_from_dxf (const char *acadver)
{
  static const char fmt[]
      = "0\nSECTION\n2\nHEADER\n9\n$ACADVER\n1\n%s\n"
        "999\nPadding for a valid minimal DXF fixture.\n"
        "0\nENDSEC\n"
        "0\nSECTION\n2\nCLASSES\n0\nCLASS\n1\nACDBFOOBAR\n2\nAcDbFooBar\n"
        "3\nTestApp\n90\n1153\n91\n1\n280\n0\n281\n0\n0\nENDSEC\n"
        "0\nSECTION\n2\nOBJECTS\n0\nACDBFOOBAR\n5\n2A\n330\n0\n"
        "100\nAcDbFooBar\n1\nfirst text\n10\n1.5\n20\n2.5\n30\n3.5\n"
        "11\n4.5\n21\n5.5\n40\n6.5\n50\n90.0\n70\n-3\n90\n70000\n"
        "160\n5000000000\n280\n-56\n290\n1\n310\n0102AB\n330\n1F\n340\n2B\n"
        "350\n2C\n360\n2D\n370\n-1\n100\nAcDbFooBar2\n3\n\n1\nlast\n"
        "0\nENDSEC\n0\nEOF\n";
  static const Dwg_Version_Type versions[]
      = { R_2000, R_2004, R_2007, R_2018 };
  char dxf[1024];
  Dwg_Data dwg = { 0 };
  Bit_Chain dat = { 0 };
  Dwg_Object *obj;
  Dwg_Object_PROXY_OBJECT *o;
  Dwg_Resbuf *rbuf = NULL, *rb;
  int error, n = 0;
  const int lvl = loglevel;

  failed = 0;
  snprintf (dxf, sizeof (dxf), fmt, acadver);
  dat.chain = (unsigned char *)strdup (dxf);
  if (!dat.chain)
    {
      fail ("dxf_proxy_from_dxf: allocation failed");
      return numfailed ();
    }
  dat.size = strlen (dxf);
  error = dwg_read_dxf (&dat, &dwg);
  loglevel = lvl;
  obj = first_object (&dwg, DWG_TYPE_PROXY_OBJECT);
  o = obj && obj->tio.object ? obj->tio.object->tio.PROXY_OBJECT : NULL;
  if (error >= DWG_ERR_CRITICAL || !o)
    {
      fail ("dxf_proxy_from_dxf %s: not imported (error 0x%x)", acadver,
            error);
      goto done;
    }
  rbuf = dwg_decode_proxy_dxf (obj, &error);
  for (rb = rbuf; rb; rb = rb->nextrb)
    n++;
  // rbuf: 100 1 10 11 40 50 70 90 160 280 290 310 330 340 350 360 370 100 3 1
  if (!o->from_dxf || o->class_id != 500 || obj->handle.value != 0x2A || error
      || n != 20 || o->num_objids != 4)
    fail ("dxf_proxy_from_dxf %s: from_dxf %d, class_id %u, %d groups, %u "
          "objids, error 0x%x",
          acadver, o->from_dxf, o->class_id, n, o->num_objids, error);
  else
    {
      const Dwg_Resbuf *r[20];
      n = 0;
      for (rb = rbuf; rb; rb = rb->nextrb)
        r[n++] = rb;
      if (r[0]->type != 100 || r[2]->type != 10 || r[2]->value.pt[0] != 1.5
          || r[2]->value.pt[1] != 2.5 || r[2]->value.pt[2] != 3.5
          || r[3]->type != 11 || r[3]->value.pt[1] != 5.5
          || r[3]->value.pt[2] != 0.0 || r[4]->value.dbl != 6.5
          || r[5]->type != 50 || fabs (r[5]->value.dbl - 90.0) > 1e-9
          || r[6]->value.i16 != -3 || r[7]->value.i32 != 70000
          || r[8]->value.i64 != 5000000000ULL
          || (signed char)r[9]->value.i8 != -56 || r[10]->value.i8 != 1
          || r[11]->type != 310 || r[11]->value.str.size != 3
          || memcmp (r[11]->value.str.u.data, "\x01\x02\xAB", 3)
          || r[12]->value.absref != 0x1F || r[13]->value.absref != 0x2B
          || r[14]->value.absref != 0x2C || r[15]->value.absref != 0x2D
          || o->objids[0]->handleref.code != 4
          || o->objids[1]->handleref.code != 5
          || o->objids[2]->handleref.code != 2
          || o->objids[3]->handleref.code != 3 || r[16]->type != 370
          || r[16]->value.i16 != -1 || r[18]->type != 3 || r[19]->type != 1)
        fail ("dxf_proxy_from_dxf %s: wrong DXF groups", acadver);
      else
        {
          // every data format keeps the groups
          for (unsigned i = 0; i < 4; i++)
            {
              Dwg_Resbuf *rbuf2;
              BITCODE_RC *data = NULL;
              BITCODE_BL numbits = 0;
              if (dwg_proxy_dxf_data (obj, versions[i], &data, &numbits)
                  || !data || !numbits)
                fail ("dxf_proxy_from_dxf %s: no data as %s", acadver,
                      dwg_version_type (versions[i]));
              free (data);
              dwg.header.from_version = versions[i];
              error = dwg_encode_proxy_dxf (obj, rbuf);
              rbuf2 = dwg_decode_proxy_dxf (obj, NULL);
              if (error || !proxy_dxf_eq (rbuf, rbuf2))
                fail ("dxf_proxy_from_dxf %s: other groups as %s", acadver,
                      dwg_version_type (versions[i]));
              dwg_free_proxy_dxf (rbuf2);
            }
          if (!failed)
            ok ("dxf_proxy_from_dxf %s: the DXF groups are kept", acadver);
        }
    }
done:
  dwg_free_proxy_dxf (rbuf);
  dwg_free (&dwg);
  free (dat.chain);
  return numfailed ();
}

/* The text DXF of a new drawing of VERSION, with room for EXTRA more bytes.
   To be freed. */
static unsigned char *
dxf_new_document (const Dwg_Version_Type version, const size_t extra,
                  size_t *sizep)
{
  Dwg_Data *dwg = dwg_new_Document (version, 0, 0);
  Bit_Chain dat = { 0 };
  FILE *fh = tmpfile ();
  unsigned char *buf = NULL;
  long size = 0;

  if (dwg && fh)
    {
      dat.fh = fh;
      dat.from_version = dat.version = version;
      dat.opts = dwg->opts;
      if (dwg_write_dxf (&dat, dwg) < DWG_ERR_CRITICAL)
        size = ftell (fh);
    }
  if (dwg)
    {
      dwg_free (dwg);
      free (dwg);
    }
  if (size > 0)
    buf = (unsigned char *)calloc (1, (size_t)size + extra + 1);
  if (buf)
    {
      rewind (fh);
      if (fread (buf, 1, (size_t)size, fh) != (size_t)size)
        {
          free (buf);
          buf = NULL;
        }
      *sizep = (size_t)size;
    }
  if (fh)
    fclose (fh);
  return buf;
}

/* Append TEXT to the SECTION of the text DXF in BUF, which has room for it.
 */
static int
dxf_section_append (unsigned char *buf, size_t *sizep, const char *section,
                    const char *text)
{
  const size_t len = strlen (text);
  char *p = strstr ((char *)buf, section);

  p = p ? strstr (p, "  0\r\nENDSEC") : NULL;
  if (!p)
    return 0;
  memmove (p + len, p, *sizep - (size_t)(p - (char *)buf) + 1);
  memcpy (p, text, len);
  *sizep += len;
  return 1;
}

/* GH #1635: a DXF until r2007 has the GEODATA in the layout of class version
   1: the mesh points at 12 and 13, and the civil data after the faces, whose
   14 is no mesh point. It needs the class version 1 at 90 then, and is read
   back with the same mesh. */
static int
test_dxf_geodata_class_version (void)
{
  static const char klass[]
      = "  0\r\nCLASS\r\n  1\r\nGEODATA\r\n  2\r\nAcDbGeoData\r\n  3\r\n"
        "ObjectDBX Classes\r\n 90\r\n4095\r\n "
        "91\r\n1\r\n280\r\n0\r\n281\r\n0\r\n";
  static const char geodata[]
      = "  0\r\nGEODATA\r\n  5\r\n2A0\r\n330\r\n0\r\n100\r\nAcDbGeoData\r\n"
        " 90\r\n2\r\n330\r\n1F\r\n 70\r\n1\r\n 10\r\n1.0\r\n 20\r\n2.0\r\n"
        " 30\r\n0.0\r\n 11\r\n100.0\r\n 21\r\n200.0\r\n 31\r\n0.0\r\n"
        " 40\r\n1.0\r\n 91\r\n6\r\n 41\r\n1.0\r\n 92\r\n6\r\n"
        "210\r\n0.0\r\n220\r\n0.0\r\n230\r\n1.0\r\n 12\r\n-0.6\r\n "
        "22\r\n0.8\r\n"
        " 95\r\n1\r\n141\r\n1.0\r\n294\r\n0\r\n142\r\n0.0\r\n143\r\n0.0\r\n"
        "301\r\nCS\r\n302\r\nRSS\r\n305\r\n\r\n306\r\n\r\n307\r\n\r\n"
        " 93\r\n2\r\n 13\r\n1.0\r\n 23\r\n2.0\r\n 14\r\n3.0\r\n 24\r\n4.0\r\n"
        " 13\r\n5.0\r\n 23\r\n6.0\r\n 14\r\n7.0\r\n 24\r\n8.0\r\n"
        " 96\r\n1\r\n 97\r\n0\r\n 98\r\n1\r\n 99\r\n0\r\n";
  const int lvl = loglevel;
  Dwg_Data dwg = { 0 }, dwg2 = { 0 };
  Bit_Chain dat = { 0 }, out = { 0 };
  Dwg_Object *obj;
  Dwg_Object_GEODATA *o;
  char code[128], line[128];
  int error, in_geo = 0, civil = 0, version = 0, n[3] = { 0, 0, 0 };
  long size = 0;
  FILE *fh = tmpfile ();

  failed = 0;
  dat.chain = dxf_new_document (R_2010, sizeof (klass) + sizeof (geodata),
                                &dat.size);
  loglevel = lvl;
  if (!dat.chain || !fh
      || !dxf_section_append (dat.chain, &dat.size, "\nCLASSES\r\n", klass)
      || !dxf_section_append (dat.chain, &dat.size, "\nOBJECTS\r\n", geodata))
    {
      fail ("dxf_geodata: cannot create drawing or file");
      free (dat.chain);
      return numfailed ();
    }
  error = dwg_read_dxf (&dat, &dwg);
  loglevel = lvl;
  free (dat.chain);
  obj = first_object (&dwg, DWG_TYPE_GEODATA);
  o = obj && obj->tio.object ? obj->tio.object->tio.GEODATA : NULL;
  if (error >= DWG_ERR_CRITICAL || !o)
    fail ("dxf_geodata: not imported (error 0x%x)", error);
  else if (o->ref_pt.x != 100.0 || o->ref_pt.y != 200.0
           || o->north_dir.x != -0.6 || o->north_dir.y != 0.8
           || o->num_geomesh_pts != 2)
    fail ("dxf_geodata: ref_pt (%g, %g), north_dir (%g, %g), %u mesh points",
          o->ref_pt.x, o->ref_pt.y, o->north_dir.x, o->north_dir.y,
          (unsigned)o->num_geomesh_pts);
  else
    {
      out.fh = fh;
      out.from_version = dwg.header.from_version;
      out.version = dwg.header.version = R_2000;
      out.opts = dwg.opts;
      error = dwg_write_dxf (&out, &dwg);
      loglevel = lvl;
      if (error >= DWG_ERR_CRITICAL)
        fail ("dxf_geodata: dwg_write_dxf 0x%x", error);
    }
  dwg_free (&dwg);
  loglevel = lvl;
  size = ftell (fh);
  rewind (fh);
  while (fgets (code, sizeof (code), fh) && fgets (line, sizeof (line), fh))
    {
      const int c = atoi (code);
      line[strcspn (line, "\r\n")] = '\0';
      if (c == 0)
        in_geo = !strcmp (line, "GEODATA");
      else if (!in_geo)
        continue;
      else if (c == 90)
        version = atoi (line);
      else if (c == 3 && !strcmp (line, "CIVIL3D_DATA_BEGIN"))
        civil = 1;
      else if (!civil && c >= 12 && c <= 14)
        n[c - 12]++;
    }
  if (!numfailed () && (version != 1 || n[0] != 2 || n[1] != 2 || n[2]))
    fail ("dxf_geodata: class version %d with %d, %d, %d mesh points at 12, "
          "13, 14, expected 1 with 2, 2, 0",
          version, n[0], n[1], n[2]);
  // and back
  rewind (fh);
  memset (&dat, 0, sizeof (dat));
  dat.chain = size > 0 ? (unsigned char *)calloc (1, (size_t)size + 1) : NULL;
  if (!numfailed () && dat.chain
      && fread (dat.chain, 1, (size_t)size, fh) == (size_t)size)
    {
      dat.size = (size_t)size;
      error = dwg_read_dxf (&dat, &dwg2);
      loglevel = lvl;
      obj = first_object (&dwg2, DWG_TYPE_GEODATA);
      o = obj && obj->tio.object ? obj->tio.object->tio.GEODATA : NULL;
      if (error >= DWG_ERR_CRITICAL || !o)
        fail ("dxf_geodata: class version 1 not imported (error 0x%x)", error);
      else if (o->class_version != 1 || o->num_geomesh_pts != 2
               || !o->geomesh_pts || o->geomesh_pts[1].source_pt.x != 5.0
               || o->geomesh_pts[1].dest_pt.y != 8.0
               || o->num_geomesh_faces != 1)
        fail ("dxf_geodata: class version %u with %u mesh points, %u faces",
              (unsigned)o->class_version, (unsigned)o->num_geomesh_pts,
              (unsigned)o->num_geomesh_faces);
      else if (o->ref_pt.x != 100.0 || o->ref_pt2d.x != 200.0
               || fabs (o->north_dir_angle_rad - atan2 (-0.6, 0.8)) > 1e-9)
        fail ("dxf_geodata: ref_pt (%g, %g), ref_pt2d.x %g, north angle %g",
              o->ref_pt.x, o->ref_pt.y, o->ref_pt2d.x, o->north_dir_angle_rad);
      dwg_free (&dwg2);
      loglevel = lvl;
    }
  else if (!numfailed ())
    fail ("dxf_geodata: no DXF written");
  free (dat.chain);
  fclose (fh);
  if (!numfailed ())
    ok ("dxf_geodata: class version 1 until r2007");
  return numfailed ();
}

/* $ANGBASE is in degrees in the DXF HEADER, in radians in the DWG header.
   ASCII and binary DXF share the header reader. */
#  define ANGBASE_COMMENT                                                     \
    "This synthetic HEADER holds $ANGBASE with the controls $LTSCALE and "    \
    "$ANGDIR, which must keep their values. The comment pads the input "      \
    "above the 256 byte minimum of the DXF reader."

static size_t
angbase_dxfb (unsigned char *buf, const double angle)
{
  static const unsigned char prefix[]
      = "AutoCAD Binary DXF\r\n\x1a\0"
        "\0\0SECTION\0\2\0HEADER\0\11\0$ACADVER\0\1\0AC1027\0"
        "\347\3" ANGBASE_COMMENT "\0"
        "\11\0$ANGBASE\0\62\0";
  static const unsigned char scale[] = "\11\0$LTSCALE\0\50\0";
  static const unsigned char suffix[]
      = "\11\0$ANGDIR\0\106\0\1\0\0\0ENDSEC\0\0\0EOF\0";
  const unsigned char *const parts[2] = { prefix, scale };
  const size_t sizes[2] = { sizeof (prefix) - 1, sizeof (scale) - 1 };
  const double reals[2] = { angle, 2.5 };
  unsigned char *p = buf;
  unsigned i, j;

  for (i = 0; i < 2; i++)
    {
      uint64_t bits;
      memcpy (p, parts[i], sizes[i]);
      p += sizes[i];
      memcpy (&bits, &reals[i], sizeof (bits));
      for (j = 0; j < 8; j++)
        *p++ = (unsigned char)(bits >> (8 * j)); // little-endian
    }
  memcpy (p, suffix, sizeof (suffix));
  return (size_t)(p - buf) + sizeof (suffix) - 1;
}

static int
test_dxf_header_angbase (void)
{
  static const double angles[] = { 0.0, 11.75, -25.5, 359.125 };
  const int lvl = loglevel;
  unsigned i, k;

  failed = 0;
  for (i = 0; i < sizeof (angles) / sizeof (angles[0]); i++)
    for (k = 0; k < 3; k++)
      {
        // R2000 and R2013 ASCII, R2013 binary
        const char *version = k ? "AC1027" : "AC1015";
        const char *format = k == 2 ? "binary" : "ASCII";
        const double expected = angles[i] * (acos (-1.0) / 180.0);
        unsigned char buf[512];
        Dwg_Data dwg = { 0 };
        Bit_Chain dat = { 0 };
        int error;

        dat.chain = buf;
        if (k == 2)
          dat.size = angbase_dxfb (buf, angles[i]);
        else
          dat.size = (size_t)snprintf (
              (char *)buf, sizeof (buf),
              "0\nSECTION\n2\nHEADER\n9\n$ACADVER\n1\n%s\n"
              "999\n" ANGBASE_COMMENT "\n"
              "9\n$ANGBASE\n50\n%.17g\n9\n$LTSCALE\n40\n2.5\n"
              "9\n$ANGDIR\n70\n1\n0\nENDSEC\n0\nEOF\n",
              version, angles[i]);
        dwg.header.version = dat.version = R_2013;
        error
            = k == 2 ? dwg_read_dxfb (&dat, &dwg) : dwg_read_dxf (&dat, &dwg);
        loglevel = lvl;
        if (error >= DWG_ERR_CRITICAL
            || dwg.header.from_version != dwg_version_hdr_type (version))
          fail ("dxf_header_angbase %s %s %g: error 0x%x", format, version,
                angles[i], error);
        else if (fabs (dwg.header_vars.ANGBASE - expected) > 1e-12)
          fail ("dxf_header_angbase %s %s %g: ANGBASE %.17g, expected %.17g",
                format, version, angles[i], dwg.header_vars.ANGBASE, expected);
        else if (dwg.header_vars.LTSCALE != 2.5 || dwg.header_vars.ANGDIR != 1)
          fail ("dxf_header_angbase %s %s %g: LTSCALE %g, ANGDIR %d", format,
                version, angles[i], dwg.header_vars.LTSCALE,
                (int)dwg.header_vars.ANGDIR);
        else
          ok ("dxf_header_angbase %s %s %g", format, version, angles[i]);
        dwg_free (&dwg);
        loglevel = lvl;
      }
  return numfailed ();
}

/* The number of objects which share their handle with an earlier object. */
static int
duplicate_handles (const Dwg_Data *dwg)
{
  int dups = 0;
  for (BITCODE_BL i = 1; i < dwg->num_objects; i++)
    for (BITCODE_BL j = 0; j < i; j++)
      if (dwg->object[i].handle.value == dwg->object[j].handle.value)
        {
          dups++;
          break;
        }
  return dups;
}

/* The importer adds objects which the DXF does not have: the *Model_Space
   BLOCK_HEADER, the BLOCK_CONTROL and the table controls of a r12 DXF, the
   VX_TABLE_RECORD of a VIEWPORT. They took 1, 1F and the handles after the
   $HANDSEED or after the last object, also when an object of the DXF has
   such a handle. With two objects for a handle the object map of the
   written DWG was not readable, and all entities were lost. GH #1641 */
static int
test_dxf_low_handles (void)
{
#  define LOW_HANDLES_LINE(hdl)                                               \
    "  0\nLINE\n  5\n" hdl "\n  8\n0\n 10\n0.0\n 20\n0.0\n 30\n0.0\n"         \
    " 11\n1.0\n 21\n1.0\n 31\n0.0\n"
  // a VPORT with 1, a LAYER with 1F and a $HANDSEED below the LINEs
  static const char r12[]
      = "  0\nSECTION\n  2\nHEADER\n  9\n$ACADVER\n  1\nAC1009\n"
        "  9\n$HANDLING\n 70\n     1\n  9\n$HANDSEED\n  5\n2\n  0\nENDSEC\n"
        "  0\nSECTION\n  2\nTABLES\n"
        "  0\nTABLE\n  2\nVPORT\n 70\n     1\n"
        "  0\nVPORT\n  5\n1\n  2\n*ACTIVE\n 70\n     0\n  0\nENDTAB\n"
        "  0\nTABLE\n  2\nLTYPE\n 70\n     1\n"
        "  0\nLTYPE\n  5\n2\n  2\nCONTINUOUS\n 70\n     0\n  3\nSolid line\n"
        " 72\n    65\n 73\n     0\n 40\n0.0\n  0\nENDTAB\n"
        "  0\nTABLE\n  2\nLAYER\n 70\n     1\n"
        "  0\nLAYER\n  5\n1F\n  2\n0\n 70\n     0\n 62\n     7\n"
        "  6\nCONTINUOUS\n  0\nENDTAB\n  0\nENDSEC\n"
        "  0\nSECTION\n  2\nENTITIES\n" LOW_HANDLES_LINE ("20")
            LOW_HANDLES_LINE ("21") "  0\nENDSEC\n  0\nEOF\n";
  // no $HANDSEED: the VX of the VIEWPORT is added before the LINEs are read
  static const char r14[]
      = "  0\nSECTION\n  2\nHEADER\n  9\n$ACADVER\n  1\nAC1014\n  0\nENDSEC\n"
        "  0\nSECTION\n  2\nENTITIES\n"
        "  0\nVIEWPORT\n  5\n100\n  8\n0\n 10\n0.0\n 20\n0.0\n 30\n0.0\n"
        " 40\n1.0\n 41\n1.0\n 68\n     1\n 69\n     1\n" LOW_HANDLES_LINE ("1")
            LOW_HANDLES_LINE ("2") "  0\nENDSEC\n  0\nEOF\n";
#  undef LOW_HANDLES_LINE
  static const struct
  {
    const char *name;
    const char *dxf;
    size_t size;
    Dwg_Version_Type version;
    // the DXF objects keep their handles
    Dwg_Object_Type types[4];
    BITCODE_RLL handles[4];
  } tests[] = {
    { "r12 as r2000",
      r12,
      sizeof (r12) - 1,
      R_2000,
      { DWG_TYPE_VPORT, DWG_TYPE_LAYER, DWG_TYPE_LINE, DWG_TYPE_LINE },
      { 1, 0x1F, 0x20, 0x21 } },
    { "r12 as r2018",
      r12,
      sizeof (r12) - 1,
      R_2018,
      { DWG_TYPE_VPORT, DWG_TYPE_LAYER, DWG_TYPE_LINE, DWG_TYPE_LINE },
      { 1, 0x1F, 0x20, 0x21 } },
    { "r14 VIEWPORT as r2000",
      r14,
      sizeof (r14) - 1,
      R_2000,
      { DWG_TYPE_VIEWPORT, DWG_TYPE_LINE, DWG_TYPE_LINE, DWG_TYPE_LINE },
      { 0x100, 1, 2, 2 } },
  };
  const char *dwgfile = "dxf_low_handles.dwg";
  const int lvl = is_make_silent () ? 0 : 2; // the readers reset it

  failed = 0;
  loglevel = lvl;
  for (unsigned t = 0; t < sizeof (tests) / sizeof (tests[0]); t++)
    {
      Dwg_Data dwg = { 0 };
      Dwg_Data dwg2 = { 0 };
      Bit_Chain dat = { 0 };
      int error, dups, kept = 0, lines = 0;

      dat.chain = (unsigned char *)strdup (tests[t].dxf);
      dat.size = tests[t].size;
      dwg.header.version = tests[t].version;
      error = dwg_read_dxf (&dat, &dwg);
      loglevel = lvl;
      free (dat.chain);
      if (error >= DWG_ERR_CRITICAL)
        {
          fail ("dxf_low_handles %s: dwg_read_dxf 0x%x", tests[t].name, error);
          dwg_free (&dwg);
          continue;
        }
      dups = duplicate_handles (&dwg);
      for (unsigned k = 0; k < 4; k++)
        for (BITCODE_BL i = 0; i < dwg.num_objects; i++)
          if (dwg.object[i].handle.value == tests[t].handles[k]
              && dwg.object[i].fixedtype == tests[t].types[k])
            {
              kept++;
              break;
            }
      if (dups || kept != 4)
        fail ("dxf_low_handles %s: %d objects with the handle of another "
              "object, %d of 4 DXF handles kept",
              tests[t].name, dups, kept);
      else
        ok ("dxf_low_handles %s: unique handles", tests[t].name);

      dwg.header.version = tests[t].version;
      unlink (dwgfile);
      error = dwg_write_file (dwgfile, &dwg);
      dwg_free (&dwg);
      if (error < DWG_ERR_CRITICAL)
        error = dwg_read_file (dwgfile, &dwg2);
      loglevel = lvl;
      unlink (dwgfile);
      for (BITCODE_BL i = 0; i < dwg2.num_objects; i++)
        if (dwg2.object[i].fixedtype == DWG_TYPE_LINE)
          lines++;
      dups = duplicate_handles (&dwg2);
      if (error >= DWG_ERR_CRITICAL || dups || lines != 2)
        fail ("dxf_low_handles %s: DWG error 0x%x, %d objects with the "
              "handle of another object, %d of 2 LINEs",
              tests[t].name, error, dups, lines);
      else
        ok ("dxf_low_handles %s: DWG with unique handles", tests[t].name);
      dwg_free (&dwg2);
    }
  return numfailed ();
}

/* Handles are up to 8 bytes wide. The DXF importer read them as 32bit, so
   6771000000000026 became the 26 of another entity: two objects for one
   handle. GH #1641 */
static int
test_dxf_wide_handles (void)
{
#  define WIDE_HANDLES_LINE(hdl)                                              \
    "  0\nLINE\n  5\n" hdl "\n  8\n0\n 10\n0.0\n 20\n0.0\n 30\n0.0\n"         \
    " 11\n1.0\n 21\n1.0\n 31\n0.0\n"
  static const char dxf[]
      = "  0\nSECTION\n  2\nHEADER\n  9\n$ACADVER\n  1\nAC1009\n"
        "  9\n$HANDLING\n 70\n     1\n  9\n$HANDSEED\n  5\n6771000000000063\n"
        "  0\nENDSEC\n  0\nSECTION\n  2\nENTITIES\n" WIDE_HANDLES_LINE ("26")
            WIDE_HANDLES_LINE ("28") WIDE_HANDLES_LINE ("6771000000000026")
                WIDE_HANDLES_LINE (
                    "6771000000000028") "  0\nENDSEC\n  0\nEOF\n";
#  undef WIDE_HANDLES_LINE
  static const BITCODE_RLL handles[4]
      = { UINT64_C (0x26), UINT64_C (0x28), UINT64_C (0x6771000000000026),
          UINT64_C (0x6771000000000028) };
  const char *dwgfile = "dxf_wide_handles.dwg";
  const int lvl = is_make_silent () ? 0 : 2; // the readers reset it
  Dwg_Data dwg = { 0 };
  Dwg_Data dwg2 = { 0 };
  Bit_Chain dat = { 0 };
  int error, dups;

  failed = 0;
  loglevel = lvl;
  dat.chain = (unsigned char *)strdup (dxf);
  dat.size = sizeof (dxf) - 1;
  dwg.header.version = R_2000;
  error = dwg_read_dxf (&dat, &dwg);
  loglevel = lvl;
  free (dat.chain);
  for (int pass = 0; pass < 2; pass++)
    {
      const Dwg_Data *d = pass ? &dwg2 : &dwg;
      const char *what = pass ? "DWG" : "DXF";
      int kept = 0, lines = 0;
      if (pass)
        {
          dwg.header.version = R_2000;
          unlink (dwgfile);
          error = dwg_write_file (dwgfile, &dwg);
          if (error < DWG_ERR_CRITICAL)
            error = dwg_read_file (dwgfile, &dwg2);
          loglevel = lvl;
          unlink (dwgfile);
        }
      for (BITCODE_BL i = 0; i < d->num_objects; i++)
        if (d->object[i].fixedtype == DWG_TYPE_LINE)
          {
            lines++;
            for (unsigned k = 0; k < 4; k++)
              if (d->object[i].handle.value == handles[k])
                kept++;
          }
      dups = duplicate_handles (d);
      if (error >= DWG_ERR_CRITICAL || dups || lines != 4 || kept != 4)
        fail ("dxf_wide_handles %s: error 0x%x, %d objects with the handle "
              "of another object, %d of 4 LINEs with %d of 4 handles",
              what, error, dups, lines, kept);
      else
        ok ("dxf_wide_handles %s: 64bit handles kept", what);
    }
  dwg_free (&dwg);
  dwg_free (&dwg2);
  return numfailed ();
}

/* The name (430) and rgb (420) of a color field come with the DXF code of
   the field plus 368 and 358. The name was taken as the index, which was then
   the address of the string: every import gave another color. */
static int
test_dxf_color_name (void)
{
  static const char dxf[]
      = "  0\nSECTION\n  2\nHEADER\n  9\n$ACADVER\n  1\nAC1018\n  0\nENDSEC\n"
        "  0\nSECTION\n  2\nENTITIES\n  0\nMTEXT\n  5\n2A\n100\nAcDbEntity\n"
        "  8\n0\n100\nAcDbMText\n 10\n0.0\n 20\n0.0\n 30\n0.0\n 40\n2.5\n"
        " 41\n10.0\n 71\n     1\n 72\n     1\n  1\nabc\n 90\n        1\n"
        " 63\n     5\n421\n 16744512\n431\nBOOK$X\n 45\n1.5\n"
        "  0\nENDSEC\n  0\nEOF\n";
  Dwg_Data dwg = { 0 };
  Bit_Chain dat = { 0 };
  Dwg_Object *obj;
  const int lvl = loglevel;

  failed = 0;
  dat.chain = (unsigned char *)strdup (dxf);
  if (!dat.chain)
    {
      fail ("dxf_color_name: allocation failed");
      return numfailed ();
    }
  dat.size = strlen (dxf);
  dwg.header.version = R_2004;
  dwg_read_dxf (&dat, &dwg);
  loglevel = lvl;
  free (dat.chain);
  obj = first_object (&dwg, DWG_TYPE_MTEXT);
  if (!obj || !obj->tio.entity || !obj->tio.entity->tio.MTEXT)
    fail ("dxf_color_name: no MTEXT");
  else
    {
      const BITCODE_CMC *c = &obj->tio.entity->tio.MTEXT->bg_fill_color;
      if (c->index != 5 || (c->rgb & 0xffffff) != 0xff8040 || !c->name
          || strcmp (c->name->str, "X") || !c->book_name
          || strcmp (c->book_name->str, "BOOK") || (c->flag & 3) != 3)
        fail ("dxf_color_name: index %d, rgb 0x%x, name %s, book %s",
              (int)c->index, (unsigned)c->rgb,
              c->name ? c->name->str : "(null)",
              c->book_name ? c->book_name->str : "(null)");
      else
        ok ("dxf_color_name: index 5, the rgb, the book and the name");
    }
  dwg_free (&dwg);
  return numfailed ();
}

/* True colors and color book names survive DXF -> r2004 DWG -> DXF: the
   entity color (via a DBCOLOR), a layer, and an object color (MTEXT
   background). A color book name is "BOOK$NAME" in the DXF, and book_name and
   name in the DWG. */
static int
test_dxf_color_roundtrip (void)
{
  static const char dxf[]
      = /* without HEADER: the missing tables and blocks are added */
      "  0\nSECTION\n  2\nTABLES\n  0\nTABLE\n  2\nLAYER\n 70\n     1\n"
      "  0\nLAYER\n  5\n10\n100\nAcDbSymbolTableRecord\n"
      "100\nAcDbLayerTableRecord\n  2\nCOL\n 70\n     0\n 62\n    31\n"
      "420\n 16756873\n430\nBOOK$LNAME\n  0\nENDTAB\n  0\nENDSEC\n"
      "  0\nSECTION\n  2\nENTITIES\n"
      "  0\nLINE\n  5\n2A\n100\nAcDbEntity\n  8\nCOL\n 62\n    31\n"
      "420\n 16756873\n430\nBOOK$NAME\n100\nAcDbLine\n 10\n0.0\n 20\n0.0\n"
      " 30\n0.0\n 11\n1.0\n 21\n1.0\n 31\n0.0\n"
      "  0\nMTEXT\n  5\n2B\n100\nAcDbEntity\n  8\nCOL\n100\nAcDbMText\n"
      " 10\n0.0\n 20\n0.0\n 30\n0.0\n 40\n2.5\n 41\n10.0\n 71\n     1\n"
      " 72\n     1\n  1\nabc\n 90\n        1\n 63\n     5\n421\n 16744512\n"
      "431\nBOOK$MNAME\n 45\n1.5\n  0\nENDSEC\n  0\nEOF\n";
  static const char *const want[]
      = { "420\n16756873", "430\nBOOK$LNAME", "430\nBOOK$NAME",
          "421\n16744512", "431\nBOOK$MNAME" };
  const char *dwgfile = "add_color_roundtrip.dwg";
  Dwg_Data dwg = { 0 };
  Dwg_Data dwg2 = { 0 };
  Bit_Chain dat = { 0 };
  char out[65536] = "", code[128], val[256];
  FILE *fh;
  int error;
  unsigned i;
  const int lvl = loglevel;

  failed = 0;
  dat.chain = (unsigned char *)strdup (dxf);
  if (!dat.chain)
    {
      fail ("dxf_color_roundtrip: allocation failed");
      return numfailed ();
    }
  dat.size = strlen (dxf);
  dwg.header.version = R_2004;
  dwg_read_dxf (&dat, &dwg);
  loglevel = lvl;
  dwg.header.from_version = R_2004; // no HEADER, free follows from_version
  free (dat.chain);
  error = dwg_write_file (dwgfile, &dwg);
  dwg_free (&dwg);
  if (error >= DWG_ERR_CRITICAL)
    {
      fail ("dxf_color_roundtrip: dwg_write_file 0x%x", error);
      return numfailed ();
    }
  error = dwg_read_file (dwgfile, &dwg2);
  if (error >= DWG_ERR_CRITICAL)
    {
      fail ("dxf_color_roundtrip: dwg_read_file 0x%x", error);
      unlink (dwgfile);
      return numfailed ();
    }
  fh = tmpfile ();
  if (!fh)
    {
      dwg_free (&dwg2);
      unlink (dwgfile);
      fail ("dxf_color_roundtrip: no tmpfile");
      return numfailed ();
    }
  memset (&dat, 0, sizeof (dat));
  dat.fh = fh;
  dat.from_version = dwg2.header.from_version;
  dat.version = dwg2.header.version;
  dat.opts = dwg2.opts;
  error = dwg_write_dxf (&dat, &dwg2);
  dwg_free (&dwg2);
  unlink (dwgfile);
  if (error >= DWG_ERR_CRITICAL)
    fail ("dxf_color_roundtrip: dwg_write_dxf 0x%x", error);
  rewind (fh);
  while (fgets (code, sizeof (code), fh) && fgets (val, sizeof (val), fh))
    {
      char *p;
      code[strcspn (code, "\r\n")] = '\0';
      val[strcspn (val, "\r\n")] = '\0';
      for (p = code; *p == ' '; p++)
        ;
      for (error = 0; val[error] == ' '; error++)
        ;
      if (strlen (out) + strlen (p) + strlen (&val[error]) + 3 < sizeof (out))
        {
          strcat (out, p);
          strcat (out, "\n");
          strcat (out, &val[error]);
          strcat (out, "\n");
        }
    }
  fclose (fh);
  for (i = 0; i < sizeof (want) / sizeof (want[0]); i++)
    {
      char pat[64];
      snprintf (pat, sizeof (pat), "\n%s\n", want[i]);
      if (!strstr (out, pat) && strncmp (out, want[i], strlen (want[i])))
        fail ("dxf_color_roundtrip: missing group %s", want[i]);
    }
  if (!failed)
    ok ("dxf_color_roundtrip: 420, 421, 430 and 431 groups");
  return numfailed ();
}

/* The STYLE flag 70: 1 is a shape file, 4 is vertical. */
static int
test_dxf_style_flags (void)
{
  static const char dxf[]
      = "  0\nSECTION\n  2\nHEADER\n  9\n$ACADVER\n  1\nAC1018\n  0\nENDSEC\n"
        "  0\nSECTION\n  2\nTABLES\n  0\nTABLE\n  2\nSTYLE\n 70\n     2\n"
        "  0\nSTYLE\n  5\n2F\n100\nAcDbSymbolTableRecord\n"
        "100\nAcDbTextStyleTableRecord\n  2\nSHP\n 70\n     1\n 40\n0.0\n"
        " 41\n1.0\n 50\n0.0\n 71\n     0\n 42\n2.5\n  3\nltypeshp.shx\n"
        "  4\n\n  0\nSTYLE\n  5\n30\n100\nAcDbSymbolTableRecord\n"
        "100\nAcDbTextStyleTableRecord\n  2\nVRT\n 70\n     4\n 40\n0.0\n"
        " 41\n1.0\n 50\n0.0\n 71\n     0\n 42\n2.5\n  3\ntxt\n  4\n\n"
        "  0\nENDTAB\n  0\nENDSEC\n  0\nEOF\n";
  Dwg_Data dwg = { 0 };
  Bit_Chain dat = { 0 };
  BITCODE_BL i;
  int shape = 0, vert = 0;
  const int lvl = loglevel;

  failed = 0;
  dat.chain = (unsigned char *)strdup (dxf);
  if (!dat.chain)
    {
      fail ("dxf_style_flags: allocation failed");
      return numfailed ();
    }
  dat.size = strlen (dxf);
  dwg.header.version = R_2004;
  dwg_read_dxf (&dat, &dwg);
  loglevel = lvl;
  free (dat.chain);
  for (i = 0; i < dwg.num_objects; i++)
    {
      const Dwg_Object *obj = &dwg.object[i];
      if (obj->fixedtype == DWG_TYPE_STYLE && obj->tio.object)
        {
          const Dwg_Object_STYLE *s = obj->tio.object->tio.STYLE;
          if (s->is_shape && !s->is_vertical)
            shape++;
          else if (s->is_vertical && !s->is_shape)
            vert++;
        }
    }
  if (shape != 1 || vert != 1)
    fail ("dxf_style_flags: %d shape, %d vertical styles, expected 1 and 1",
          shape, vert);
  else
    ok ("dxf_style_flags: is_shape and is_vertical");
  dwg_free (&dwg);
  return numfailed ();
}

/* Imports a DXF text, padded to the minimal DXF size. */
static int
dxf_import_text (Dwg_Data *restrict dwg, const char *restrict dxf,
                 const Dwg_Version_Type version)
{
  Bit_Chain dat = { 0 };
  const size_t len = strlen (dxf);
  const size_t size = len < 300 ? 300 : len;
  const int lvl = loglevel;
  int error;

  dat.chain = (unsigned char *)calloc (1, size + 1);
  if (!dat.chain)
    return DWG_ERR_OUTOFMEM;
  memcpy (dat.chain, dxf, len);
  memset (dat.chain + len, '\n', size - len);
  dat.size = size;
  dwg->header.version = version;
  error = dwg_read_dxf (&dat, dwg);
  loglevel = lvl;
  free (dat.chain);
  return error;
}

/* A 999 comment between the properties of a r2013 VISUALSTYLE is skipped,
   not an unexpected DXF code which drops the whole object. */
static int
test_dxf_visualstyle_comment (void)
{
  /* the DXF codes of the 58 properties, the type of each by its code */
  static const char *const codes[58]
      = { "90",  "90",  "90",  "90",  "40",  "40",  "62",  "90", "90",  "62",
          "62",  "90",  "90",  "40",  "90",  "62",  "40",  "90", "90",  "90",
          "62",  "90",  "90",  "90",  "290", "90",  "40",  "90", "290", "290",
          "290", "290", "290", "290", "290", "290", "290", "90", "40",  "40",
          "90",  "62",  "90",  "90",  "62",  "290", "90",  "90", "90",  "290",
          "90",  "62",  "40",  "90",  "1",   "290", "40",  "40" };
  char dxf[4096];
  int i, n;
  Dwg_Data dwg = { 0 };
  Dwg_Object *obj;

  failed = 0;
  n = snprintf (dxf, sizeof (dxf),
                "  0\nSECTION\n  2\nHEADER\n  9\n$ACADVER\n  1\nAC1027\n"
                "  0\nENDSEC\n  0\nSECTION\n  2\nOBJECTS\n  0\nVISUALSTYLE\n"
                "  5\n2A\n100\nAcDbVisualStyle\n  2\nFlat\n 70\n     0\n"
                "177\n     3\n291\n     1\n 70\n    58\n");
  for (i = 0; i < 58; i++)
    {
      const int code = atoi (codes[i]);
      if (i == 20)
        n += snprintf (dxf + n, sizeof (dxf) - n, "999\n     start proc\n");
      n += snprintf (dxf + n, sizeof (dxf) - n, "%3d\n%s\n", code,
                     code == 1    ? "strokes.tif"
                     : code == 40 ? "2.5"
                     : code == 62 ? "7"
                                  : "1");
    }
  snprintf (dxf + n, sizeof (dxf) - n, "  0\nENDSEC\n  0\nEOF\n");
  dxf_import_text (&dwg, dxf, R_2013);
  obj = first_object (&dwg, DWG_TYPE_VISUALSTYLE);
  if (!obj || !obj->tio.object)
    fail ("dxf_visualstyle_comment: no VISUALSTYLE");
  else
    {
      const Dwg_Object_VISUALSTYLE *o = obj->tio.object->tio.VISUALSTYLE;
      if (o->bd_prop39 != 2.5 || o->edge_wiggle != 1)
        fail ("dxf_visualstyle_comment: the properties after the comment are "
              "not read, bd_prop39 %g",
              o->bd_prop39);
      else
        ok ("dxf_visualstyle_comment: the comment is skipped");
    }
  dwg_free (&dwg);
  return numfailed ();
}

/* The importer sets the color name also for a drawing before r2004, which has
   no color names in its spec: dwg_free must free it. */
static int
test_dxf_color_name_r2000 (void)
{
  static const char dxf[]
      = "  0\nSECTION\n  2\nHEADER\n  9\n$ACADVER\n  1\nAC1015\n  0\nENDSEC\n"
        "  0\nSECTION\n  2\nENTITIES\n  0\nMTEXT\n  5\n2A\n100\nAcDbEntity\n"
        "  8\n0\n100\nAcDbMText\n 10\n0.0\n 20\n0.0\n 30\n0.0\n 40\n2.5\n"
        " 41\n10.0\n 71\n     1\n 72\n     1\n  1\nabc\n 90\n        1\n"
        " 63\n     5\n421\n 16744512\n431\nBOOK$X\n 45\n1.5\n"
        "  0\nENDSEC\n  0\nEOF\n";
  Dwg_Data dwg = { 0 };
  Dwg_Object *obj;

  failed = 0;
  dxf_import_text (&dwg, dxf, R_2000);
  obj = first_object (&dwg, DWG_TYPE_MTEXT);
  if (!obj || !obj->tio.entity || !obj->tio.entity->tio.MTEXT)
    fail ("dxf_color_name_r2000: no MTEXT");
  else
    {
      const BITCODE_CMC *c = &obj->tio.entity->tio.MTEXT->bg_fill_color;
      if (!c->name || strcmp (c->name->str, "X") || !c->book_name)
        fail ("dxf_color_name_r2000: name %s",
              c->name ? c->name->str : "(null)");
      else
        ok ("dxf_color_name_r2000: the name and book");
    }
  dwg_free (&dwg);
  return numfailed ();
}

/* An invalid CLASSES section ends the import, and the postponed names of the
   HEADER with it. The second import would overwrite them. */
static int
test_dxf_classes_error (void)
{
  static const char dxf[]
      = "  0\nSECTION\n  2\nHEADER\n  9\n$ACADVER\n  1\nAC1015\n"
        "  9\n$CLAYER\n  8\nL1\n  0\nENDSEC\n"
        "  0\nSECTION\n  2\nCLASSES\n  0\nXYZ\n  1\nfoo\n  0\nENDSEC\n"
        "  0\nEOF\n";
  Dwg_Data dwg1 = { 0 };
  Dwg_Data dwg2 = { 0 };
  int error1, error2;

  failed = 0;
  error1 = dxf_import_text (&dwg1, dxf, R_2000);
  error2 = dxf_import_text (&dwg2, dxf, R_2000);
  if (!(error1 & DWG_ERR_INVALIDDWG) || !(error2 & DWG_ERR_INVALIDDWG))
    fail ("dxf_classes_error: errors 0x%x, 0x%x", error1, error2);
  else
    ok ("dxf_classes_error: invalid CLASSES");
  dwg_free (&dwg1);
  dwg_free (&dwg2);
  return numfailed ();
}

/* A CLASSES section without a complete class has an allocated, not counted
   class. dwg_add_class, called for the missing classes at the end of a DXF
   without a HEADER, must not forget that array. */
static int
test_dxf_classes_incomplete (void)
{
  static const char dxf[]
      = "  0\nSECTION\n  2\nCLASSES\n  0\nCLASS\n  1\nACDBFOO\n  2\nAcDbFoo\n"
        "  0\nENDSEC\n  0\nEOF\n";
  Dwg_Data dwg = { 0 };
  BITCODE_BL i;

  failed = 0;
  dxf_import_text (&dwg, dxf, R_2000);
  for (i = 0; i < dwg.num_classes; i++)
    {
      const Dwg_Class *klass = &dwg.dwg_class[i];
      if (!klass->dxfname || !klass->cppname || !klass->appname
          || !strcmp (klass->dxfname, "ACDBFOO"))
        {
          fail ("dxf_classes_incomplete: class %u is not complete", i);
          break;
        }
    }
  if (!dwg.num_classes)
    fail ("dxf_classes_incomplete: no missing class added");
  else if (i == dwg.num_classes)
    ok ("dxf_classes_incomplete: %u complete classes", dwg.num_classes);
  dwg_free (&dwg);
  return numfailed ();
}

/* The color schemes of the ramps are read for a class_version < 4. A
   misplaced 70 changes the class_version of the object afterwards, but the
   schemes are still there to be freed. */
static int
test_dxf_pointcloudcolormap_version (void)
{
  static const char dxf[]
      = "  0\nSECTION\n  2\nHEADER\n  9\n$ACADVER\n  1\nAC1032\n  0\nENDSEC\n"
        "  0\nSECTION\n  2\nCLASSES\n  0\nCLASS\n  1\nPOINTCLOUDCOLORMAP\n"
        "  2\nAcDbPointCloudColorMap\n  3\nObjectDBX Classes\n 90\n0\n 91\n1\n"
        "280\n0\n281\n0\n  0\nENDSEC\n"
        "  0\nSECTION\n  2\nOBJECTS\n  0\nPOINTCLOUDCOLORMAP\n  5\n30003\n"
        "330\n0\n100\nAcDbPointCloudColorMap\n 70\n3\n  1\nS1\n  1\nS2\n"
        "  1\nS3\n 90\n2\n 70\n5\n 90\n2\n  1\nS4\n 70\n6\n 90\n1\n  1\nS6\n"
        "  0\nENDSEC\n  0\nEOF\n";
  Dwg_Data dwg = { 0 };
  Dwg_Object *obj;

  failed = 0;
  dxf_import_text (&dwg, dxf, R_2000);
  obj = first_object (&dwg, DWG_TYPE_POINTCLOUDCOLORMAP);
  if (!obj || !obj->tio.object || !obj->tio.object->tio.POINTCLOUDCOLORMAP)
    fail ("dxf_pointcloudcolormap_version: no POINTCLOUDCOLORMAP");
  else
    {
      const Dwg_Object_POINTCLOUDCOLORMAP *o
          = obj->tio.object->tio.POINTCLOUDCOLORMAP;
      if (o->num_colorramps != 2 || !o->colorramps || !o->colorramps[0].ramps
          || !o->colorramps[0].ramps[0].colorscheme
          || strcmp (o->colorramps[0].ramps[0].colorscheme->str, "S4"))
        fail ("dxf_pointcloudcolormap_version: ramps not as read");
      else
        ok ("dxf_pointcloudcolormap_version: the colorscheme");
    }
  dwg_free (&dwg);
  return numfailed ();
}

/* A failed VIEWPORT before r2004 has added its VX_CONTROL and
   VX_TABLE_RECORD behind it. The VX_TABLE_RECORD refers to the dropped
   VIEWPORT: it is dropped also, with its entry in the VX_CONTROL. */
static int
test_dxf_dropped_viewport (void)
{
  static const char dxf[]
      = "  0\nSECTION\n  2\nHEADER\n  9\n$ACADVER\n  1\nAC1014\n  0\nENDSEC\n"
        "  0\nSECTION\n  2\nENTITIES\n  0\nVIEWPORT\n  5\n100\n  8\n0\n"
        " 10\n0.0\n 20\n0.0\n 30\n0.0\n 40\n1.0\n410\nModel\n 41\n1.0\n"
        "  0\nENDSEC\n  0\nEOF\n";
  Dwg_Data dwg = { 0 };
  Dwg_Object *ctrl;
  BITCODE_BL i, num_vx = 0, num_vxctrl = 0, num_entries = 0;

  failed = 0;
  dxf_import_text (&dwg, dxf, R_14);
  for (i = 0; i < dwg.num_objects; i++)
    {
      if (dwg.object[i].fixedtype == DWG_TYPE_VX_TABLE_RECORD)
        num_vx++;
      else if (dwg.object[i].fixedtype == DWG_TYPE_VX_CONTROL)
        num_vxctrl++;
    }
  ctrl = first_object (&dwg, DWG_TYPE_VX_CONTROL);
  if (ctrl)
    num_entries = ctrl->tio.object->tio.VX_CONTROL->num_entries;
  if (first_object (&dwg, DWG_TYPE_VIEWPORT) || num_vx || num_vxctrl != 1
      || num_entries)
    fail ("dxf_dropped_viewport: %s, %u VX_TABLE_RECORD, %u VX_CONTROL, %u "
          "entries",
          first_object (&dwg, DWG_TYPE_VIEWPORT) ? "VIEWPORT kept" : "dropped",
          num_vx, num_vxctrl, num_entries);
  else
    ok ("dxf_dropped_viewport: the VX_TABLE_RECORD is dropped");
  dwg_free (&dwg);
  return numfailed ();
}

/* A DXF file which cannot be opened leaves the Dwg_Data cleared, as
   dwg_read_file does: the programs free it after a failed read. */
static int
test_dxf_read_file_missing (void)
{
  Dwg_Data dwg;
  int error;

  failed = 0;
  memset (&dwg, 0xaa, sizeof (dwg));
  dwg.opts = 0;
  error = dxf_read_file ("no-such-dir/no-such-file.dxf", &dwg);
  if (error < DWG_ERR_CRITICAL || dwg.num_objects || dwg.object
      || dwg.object_map || dwg.num_classes || dwg.dwg_class)
    fail ("dxf_read_file_missing: error 0x%x, %u objects", error,
          (unsigned)dwg.num_objects);
  else
    ok ("dxf_read_file_missing: cleared");
  dwg_free (&dwg);
  return numfailed ();
}

/* A DXF without model space block by name, ended by a read error: the
   completion of the document sets the model space, but did not resolve it,
   and dwg_insert_entity asserted for it. */
static int
test_dxf_no_modelspace (void)
{
  static const char dxf[]
      = "  0\nSECTION\n  2\nTABLES\n  0\nTABLE\n  2\nLAYER\n  5\n2\n 70\n1\n"
        "  0\nLAYER\n  5\n1F\n  2\n0\n 70\n0\n 62\n7\n  6\nCONTINUOUS\n"
        "  0\nENDTAB\n  0\nTABLE\n  2\nBLOCK_RECORD\n  5\n1\n 70\n2\n"
        "  1\nBLOCK_RECORD\n  5\n1F\n  2\n*U1\n  0\nBLOCK_RECORD\n  5\n3\n"
        "  2\n*Paper_xSpace\n  0\nENDTAB\n  0\nENDSEC\n  0\nSECTION\n"
        "  2\nBLOCKS\n  0  0\n\n";
  Dwg_Data dwg = { 0 };

  failed = 0;
  dxf_import_text (&dwg, dxf, R_2018);
  if (!dwg_model_space_ref (&dwg))
    fail ("dxf_no_modelspace: no model space");
  else
    ok ("dxf_no_modelspace: no abort");
  dwg_free (&dwg);
  return numfailed ();
}

/* The filename of a MATERIAL map is set by the importer for any source,
   but only a source 1 has a filename in the spec. */
static int
test_dxf_material_filename (const char *restrict acadver,
                            const Dwg_Version_Type version)
{
  char dxf[1024];
  Dwg_Data dwg = { 0 };
  Dwg_Object *obj;

  failed = 0;
  snprintf (dxf, sizeof (dxf),
            "  0\nSECTION\n  2\nHEADER\n  9\n$ACADVER\n  1\n%s\n  0\nENDSEC\n"
            "  0\nSECTION\n  2\nOBJECTS\n  0\nMATERIAL\n  5\n100\n330\n0\n"
            "100\nAcDbMaterial\n  1\nM1\n  2\ndesc\n 70\n0\n 40\n1.0\n"
            " 72\n0\n  3\ntex1.png\n 77\n0\n  4\ntex2.png\n171\n2\n"
            "  6\ntex3.png\n175\n0\n  7\ntex4.png\n179\n0\n  8\ntex5.png\n"
            "273\n0\n  9\ntex6.png\n  0\nENDSEC\n  0\nEOF\n",
            acadver);
  dxf_import_text (&dwg, dxf, version);
  obj = first_object (&dwg, DWG_TYPE_MATERIAL);
  if (!obj || !obj->tio.object || !obj->tio.object->tio.MATERIAL)
    fail ("dxf_material_filename %s: no MATERIAL", acadver);
  else
    {
      const Dwg_Object_MATERIAL *o = obj->tio.object->tio.MATERIAL;
      if (!o->diffusemap.filename
          || strcmp (o->diffusemap.filename->str, "tex1.png")
          || !o->refractionmap.filename
          || strcmp (o->refractionmap.filename->str, "tex6.png"))
        fail ("dxf_material_filename %s: filenames not as read", acadver);
      else
        ok ("dxf_material_filename %s: the filenames", acadver);
    }
  dwg_free (&dwg);
  return numfailed ();
}

/* More LEADEROBJECTCONTEXTDATA points than its num_points are dropped. They
   were taken by the generic search, which allocated the points again. */
static int
test_dxf_leader_context_points (void)
{
  static const char dxf[]
      = "  0\nSECTION\n  2\nHEADER\n  9\n$ACADVER\n  1\nAC1027\n  0\nENDSEC\n"
        "  0\nSECTION\n  2\nOBJECTS\n  0\nLEADEROBJECTCONTEXTDATA\n  5\n100\n"
        "330\n0\n100\nAcDbObjectContextData\n 70\n3\n290\n1\n"
        "100\nAcDbAnnotScaleObjectContextData\n340\n0\n"
        " 70\n2\n 10\n1.0\n 20\n2.0\n 30\n0.0\n 10\n3.0\n 20\n4.0\n 30\n0.0\n"
        " 11\n1.0\n 21\n0.0\n 31\n0.0\n290\n1\n 12\n0.0\n 22\n0.0\n 32\n0.0\n"
        " 13\n0.0\n 23\n0.0\n 33\n0.0\n"
        " 10\n7.0\n 20\n8.0\n 30\n0.0\n  0\nENDSEC\n  0\nEOF\n";
  Dwg_Data dwg = { 0 };
  Dwg_Object *obj;

  failed = 0;
  dxf_import_text (&dwg, dxf, R_2000);
  obj = first_object (&dwg, DWG_TYPE_LEADEROBJECTCONTEXTDATA);
  if (!obj || !obj->tio.object
      || !obj->tio.object->tio.LEADEROBJECTCONTEXTDATA)
    fail ("dxf_leader_context_points: no LEADEROBJECTCONTEXTDATA");
  else
    {
      const Dwg_Object_LEADEROBJECTCONTEXTDATA *o
          = obj->tio.object->tio.LEADEROBJECTCONTEXTDATA;
      if (o->num_points != 2 || !o->points || o->points[0].x != 1.0
          || o->points[1].y != 4.0)
        fail ("dxf_leader_context_points: %u points, points[1].y %g",
              (unsigned)o->num_points, o->points ? o->points[1].y : 0.0);
      else
        ok ("dxf_leader_context_points: the 2 points");
    }
  dwg_free (&dwg);
  return numfailed ();
}

/* A failed entity is dropped, and the import goes on. Its layer name, which
   is resolved at the end, must be dropped with it: the index of the entity
   is the one of the next object, or of none. */
static int
test_dxf_dropped_entity_names (void)
{
  static const char dxf[]
      = "  0\nSECTION\n  2\nHEADER\n  9\n$ACADVER\n  1\nAC1009\n  0\nENDSEC\n"
        "  0\nSECTION\n  2\nBLOCKS\n  0\nBLOCK\n  2\nB1\n 20\n0\n"
        "  0\nLINE\n  8\n0\n 10\n0\n"
        "  0\nINSERT\n  8\nNOLAYER\n 66\n1\n  2\nB1\n 10\n1\n 20\n1\n 70\n3\n"
        " 71\n4\n \n  1\nAcParallelConstrainthello\n 50\n30\n210\n0\n220\n0\n"
        "230\n-1\n  0\nENDSEC\n  0\nEOF\n";
  Dwg_Data dwg = { 0 };
  Bit_Chain dat = { 0 };
  Dwg_Object *line;
  const int lvl = loglevel;

  failed = 0;
  dat.chain = (unsigned char *)strdup (dxf);
  if (!dat.chain)
    {
      fail ("dxf_dropped_entity_names: allocation failed");
      return numfailed ();
    }
  dat.size = strlen (dxf);
  dwg_read_dxf (&dat, &dwg);
  loglevel = lvl;
  line = first_object (&dwg, DWG_TYPE_LINE);
  if (first_object (&dwg, DWG_TYPE_INSERT)
      || first_object (&dwg, DWG_TYPE_MINSERT) || !line
      || dwg_find_tablehandle (&dwg, "NOLAYER", "LAYER"))
    fail ("dxf_dropped_entity_names: %s",
          line ? "the failed INSERT or its layer is kept"
               : "the LINE before the failed INSERT is lost");
  else
    ok ("dxf_dropped_entity_names: no names of a dropped entity");
  dwg_free (&dwg);
  free (dat.chain);
  return numfailed ();
}

/* The BLOCK of a DXF without handles takes its BLOCK_HEADER by name. A
   corrupt BLOCK_CONTROL entry with the handle of the BLOCK itself is no
   BLOCK_HEADER: the smaller BLOCK must not be written as one. */
static int
test_dxf_block_no_block_header (void)
{
  static const char dxf[]
      = "0\nSECTION\n2\nTABLES\n2\nBLOCK_RECORD\n5\n1\n0\nBLOCK_"
        "RECORD\n5\n1E\n"
        "100\nAcDbBlockTableRecordfffffffffffffffffffffffffffffffffffffffffff"
        "fffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
        "ffffffff\n0\nENDSEC\n0\nSECTION\n2\nBLOCKS\n0\nBLOCK\n2\n"
        "*Paper_Space\n0\n5\n1D\n";
  Dwg_Data dwg = { 0 };
  Bit_Chain dat = { 0 };
  Dwg_Object *obj, *owner;
  const int lvl = loglevel;

  failed = 0;
  dat.chain = (unsigned char *)strdup (dxf);
  if (!dat.chain)
    {
      fail ("dxf_block_no_block_header: allocation failed");
      return numfailed ();
    }
  dat.size = strlen (dxf);
  dwg_read_dxf (&dat, &dwg);
  loglevel = lvl;
  obj = first_object (&dwg, DWG_TYPE_BLOCK);
  owner = obj && obj->tio.entity->ownerhandle
              ? dwg_ref_object (&dwg, obj->tio.entity->ownerhandle)
              : NULL;
  if (owner && owner->fixedtype != DWG_TYPE_BLOCK_HEADER)
    fail ("dxf_block_no_block_header: the BLOCK is owned by a %s",
          owner->name);
  else
    ok ("dxf_block_no_block_header: no other object as BLOCK_HEADER");
  dwg_free (&dwg);
  free (dat.chain);
  return numfailed ();
}

/* The POLYLINE of the last VERTEX of one DXF is not the one of the first
   VERTEX of the next DXF: there is no object with its index, or another. */
static int
test_dxf_polyline_of_previous_dxf (void)
{
#  define DXF_R12_HEAD                                                          \
  "  0\nSECTION\n  2\nHEADER\n  9\n$ACADVER\n  1\nAC1009\n"                   \
  "999\nPadding for a valid minimal DXF fixture, which needs 256 bytes.\n"    \
  "999\nPadding for a valid minimal DXF fixture, which needs 256 bytes.\n"    \
  "  0\nENDSEC\n  0\nSECTION\n  2\nENTITIES\n"
#  define DXF_LINE "  0\nLINE\n  8\n0\n 10\n0\n 20\n0\n 11\n1\n 21\n1\n"
  static const char *const dxf[] = {
    // ends with a VERTEX
    DXF_R12_HEAD DXF_LINE DXF_LINE DXF_LINE DXF_LINE DXF_LINE DXF_LINE
        DXF_LINE DXF_LINE "  0\nPOLYLINE\n  8\n0\n 66\n1\n 40\n2.0\n 41\n3.0\n"
                          "  0\nVERTEX\n  8\n0\n 10\n0\n 20\n0\n"
                          "  0\nENDSEC\n  0\nEOF\n",
    // starts with a VERTEX
    DXF_R12_HEAD
    "  0\nVERTEX\n  8\n0\n 10\n0\n 20\n0\n  0\nENDSEC\n  0\nEOF\n",
    // a VERTEX after a SEQEND which is dropped for its group 10
    DXF_R12_HEAD "  0\nPOLYLINE\n  8\n0\n 66\n1\n 40\n2.0\n 41\n3.0\n"
                 "  0\nVERTEX\n  8\n0\n 10\n0\n 20\n0\n"
                 "  0\nSEQEND\n  8\n0\n 10\n1.0\n"
                 "  0\nVERTEX\n  8\n0\n 10\n5\n 20\n5\n"
                 "  0\nENDSEC\n  0\nEOF\n"
  };
#  undef DXF_LINE
#  undef DXF_R12_HEAD
  const int lvl = loglevel;
  double width[3] = { -1.0, -1.0, -1.0 };

  failed = 0;
  for (int i = 0; i < 3; i++)
    {
      Dwg_Data dwg = { 0 };
      Bit_Chain dat = { 0 };
      Dwg_Object *obj;
      dat.chain = (unsigned char *)strdup (dxf[i]);
      if (!dat.chain)
        {
          fail ("dxf_polyline_of_previous_dxf: allocation failed");
          return numfailed ();
        }
      dat.size = strlen (dxf[i]);
      dwg_read_dxf (&dat, &dwg);
      loglevel = lvl;
      obj = first_object (&dwg, DWG_TYPE_VERTEX_2D);
      // the last VERTEX of the third
      for (BITCODE_BL j = dwg.num_objects; i == 2 && j-- > 0;)
        if (dwg.object[j].fixedtype == DWG_TYPE_VERTEX_2D)
          {
            obj = &dwg.object[j];
            break;
          }
      if (obj)
        width[i] = obj->tio.entity->tio.VERTEX_2D->start_width;
      dwg_free (&dwg);
      free (dat.chain);
    }
  if (width[0] != 2.0 || width[1] != 0.0 || width[2] != 0.0)
    fail ("dxf_polyline_of_previous_dxf: VERTEX start_width %f, %f in "
          "the next DXF, and %f after a dropped SEQEND",
          width[0], width[1], width[2]);
  else
    ok ("dxf_polyline_of_previous_dxf: no width of a previous POLYLINE");
  return numfailed ();
}

#endif

/* A pre-r13 DWG written as r13 or later: the entities had no layer, no
   owner and no links, the blocks no entities, the POLYLINE no vertices and
   the INSERT no block. With the layer 0 and others twice, and the deleted
   entities. Other readers rejected it. The same for its JSON, where the
   entities have no handle neither. GH #1641 */
static int
test_preR13_dwg_as_r2000 (void)
{
  static const char *const dirs[] = { NULL, "../..", "../../..", "." };
  static const char *const from[] = { "DWG", "JSON" };
  const char *dwgfile = "preR13_dwg_as_r2000.dwg";
  const char *jsonfile = "preR13_dwg_as_r2000.json";
  const int lvl = is_make_silent () ? 0 : 2; // the readers reset it
  char path[1024];
  FILE *fp = NULL;

  failed = 0;
  for (unsigned i = 0; !fp && i < sizeof (dirs) / sizeof (dirs[0]); i++)
    {
      const char *dir = i ? dirs[i] : getenv ("top_srcdir");
      if (dir
          && snprintf (path, sizeof (path),
                       "%s/test/test-data/r11/entities-2d.dwg", dir)
                 < (int)sizeof (path))
        fp = fopen (path, "rb");
    }
  if (!fp)
    {
      ok ("preR13_dwg_as_r2000: skipped, no r11/entities-2d.dwg");
      return 0;
    }
  fclose (fp);

  for (int via_json = 0; via_json < 2; via_json++)
    {
      Dwg_Data dwg = { 0 };
      Dwg_Data dwg2 = { 0 };
      Dwg_Object *mspace, *obj;
      int error, dups = 0, unowned = 0, nolayer = 0, lines = 0, num_ms = 0;
      int verts = 0, inserts = 0, attribs = 0, layers0 = 0;

      error = dwg_read_file (path, &dwg);
      loglevel = lvl;
      if (via_json)
        {
#ifndef DISABLE_JSON
          Bit_Chain dat = { 0 };
          long size = 0;
          unlink (jsonfile);
          if (error < DWG_ERR_CRITICAL)
            error = dwg_write_json (jsonfile, &dwg);
          dwg_free (&dwg);
          memset (&dwg, 0, sizeof (dwg));
          fp = fopen (jsonfile, "rb");
          if (fp && !fseek (fp, 0, SEEK_END) && (size = ftell (fp)) > 0
              && !fseek (fp, 0, SEEK_SET))
            dat.chain = (unsigned char *)calloc (1, (size_t)size + 1);
          if (!dat.chain
              || fread (dat.chain, 1, (size_t)size, fp) != (size_t)size)
            error |= DWG_ERR_IOERROR;
          if (fp)
            fclose (fp);
          unlink (jsonfile);
          dat.size = (size_t)size;
          if (error < DWG_ERR_CRITICAL)
            error = dwg_read_json (&dat, &dwg);
          loglevel = lvl;
          free (dat.chain);
#else
          dwg_free (&dwg);
          break;
#endif
        }
      if (error < DWG_ERR_CRITICAL)
        {
          dwg.header.version = R_2000;
          unlink (dwgfile);
          error = dwg_write_file (dwgfile, &dwg);
          loglevel = lvl;
        }
      dwg_free (&dwg);
      if (error < DWG_ERR_CRITICAL)
        error = dwg_read_file (dwgfile, &dwg2);
      loglevel = lvl;
      unlink (dwgfile);
      if (error >= DWG_ERR_CRITICAL)
        {
          fail ("preR13_dwg_as_r2000 %s: error 0x%x", from[via_json], error);
          dwg_free (&dwg2);
          continue;
        }

      for (BITCODE_BL i = 0; i < dwg2.num_objects; i++)
        {
          const Dwg_Object_Entity *ent;
          const Dwg_Object *o;
          obj = &dwg2.object[i];
          for (BITCODE_BL j = 0; j < i; j++)
            if (dwg2.object[j].handle.value == obj->handle.value)
              {
                dups++;
                break;
              }
          if (obj->fixedtype == DWG_TYPE_LAYER
              && bit_eq_T (obj->tio.object->tio.LAYER->name, "0"))
            layers0++;
          if (obj->supertype != DWG_SUPERTYPE_ENTITY)
            continue;
          ent = obj->tio.entity;
          if (obj->fixedtype == DWG_TYPE_LINE)
            lines++;
          o = ent->layer ? dwg_ref_object (&dwg2, ent->layer) : NULL;
          if (!o || o->fixedtype != DWG_TYPE_LAYER)
            nolayer++;
          // in the model or paper space, or of a block or entity
          o = ent->ownerhandle ? dwg_ref_object (&dwg2, ent->ownerhandle)
                               : NULL;
          if (ent->entmode != 1 && ent->entmode != 2
              && (!o
                  || (o->fixedtype != DWG_TYPE_BLOCK_HEADER
                      && !dwg_obj_has_subentity (o))))
            unowned++;
        }
      if (dups || nolayer || unowned || layers0 != 1 || lines != 5)
        fail ("preR13_dwg_as_r2000 %s: %d objects with the handle of "
              "another object, %d entities without layer, %d without "
              "owner, %d layers 0, %d of 5 LINEs",
              from[via_json], dups, nolayer, unowned, layers0, lines);
      else
        ok ("preR13_dwg_as_r2000 %s: unique handles, layers and owners",
            from[via_json]);

      // the entities of the model space by their links, of the POLYLINE
      // and the INSERTs
      mspace = dwg_model_space_object (&dwg2);
      for (obj = mspace
                     ? dwg_ref_object (
                           &dwg2,
                           mspace->tio.object->tio.BLOCK_HEADER->first_entity)
                     : NULL;
           obj && obj->supertype == DWG_SUPERTYPE_ENTITY && num_ms < 100;
           obj = obj->tio.entity->next_entity
                     ? dwg_ref_object (&dwg2, obj->tio.entity->next_entity)
                     : NULL)
        {
          const Dwg_Object *o;
          num_ms++;
          if (obj->fixedtype == DWG_TYPE_POLYLINE_2D)
            {
              const Dwg_Entity_POLYLINE_2D *pl
                  = obj->tio.entity->tio.POLYLINE_2D;
              o = pl->seqend ? dwg_ref_object (&dwg2, pl->seqend) : NULL;
              if (!o || o->fixedtype != DWG_TYPE_SEQEND)
                verts -= 100;
              for (o = get_first_owned_subentity (obj); o && verts < 100;
                   o = get_next_owned_subentity (obj, o))
                {
                  const Dwg_Object *owner
                      = dwg_ref_object (&dwg2, o->tio.entity->ownerhandle);
                  if (o->fixedtype == DWG_TYPE_VERTEX_2D && owner == obj)
                    verts++;
                }
            }
          else if (obj->fixedtype == DWG_TYPE_INSERT)
            {
              const Dwg_Entity_INSERT *ins = obj->tio.entity->tio.INSERT;
              o = ins->block_header ? dwg_ref_object (&dwg2, ins->block_header)
                                    : NULL;
              if (o && o->fixedtype == DWG_TYPE_BLOCK_HEADER
                  && get_first_owned_entity (o))
                inserts++;
              o = ins->has_attribs && ins->first_attrib
                      ? dwg_ref_object (&dwg2, ins->first_attrib)
                      : NULL;
              if (o && o->fixedtype == DWG_TYPE_ATTRIB)
                attribs++;
            }
        }
      if (num_ms != 13 || verts != 3 || inserts != 2 || attribs != 1)
        fail ("preR13_dwg_as_r2000 %s: %d of 13 entities in the model "
              "space, %d of 3 vertices of the POLYLINE, %d of 2 INSERTs "
              "with a block, %d of 1 with an ATTRIB",
              from[via_json], num_ms, verts, inserts, attribs);
      else
        ok ("preR13_dwg_as_r2000 %s: the entities of the model space, "
            "POLYLINE and INSERTs",
            from[via_json]);
      dwg_free (&dwg2);
    }
  return numfailed ();
}

#ifndef DISABLE_JSON
// Same for in_json, through the dynapi keys.
static int
test_json_union_selectors (void)
{
  Dwg_Data dwg;
  Bit_Chain dat;
  Dwg_Object *obj;
  int error;
  static const char json[]
      = "{\n"
        "  \"created_by\": \"add_test\",\n"
        "  \"FILEHEADER\": { \"version\": \"AC1018\" },\n"
        "  \"OBJECTS\": [\n"
        "    { \"object\": \"ACSH_BOX_CLASS\", \"index\": 0, \"type\": 500,\n"
        "      \"handle\": [0, 1, 1],\n"
        "      \"evalexpr.value_code\": 40, \"evalexpr.value.num40\": 3.0,\n"
        "      \"evalexpr.value.pt2d\": [1.0, 2.0] },\n"
        "    { \"entity\": \"MULTILEADER\", \"index\": 1, \"type\": 501,\n"
        "      \"handle\": [0, 1, 2],\n"
        "      \"ctx.has_content_txt\": 1, \"ctx.has_content_blk\": 1,\n"
        "      \"ctx.content.blk.scale\": [2.0, 2.0, 2.0] }\n"
        "  ]\n"
        "}\n";

  failed = 0;
  memset (&dwg, 0, sizeof (dwg));
  memset (&dat, 0, sizeof (dat));
  dat.chain = (unsigned char *)strdup (json);
  dat.size = sizeof (json) - 1;
  error = dwg_read_json (&dat, &dwg);
  if (error >= DWG_ERR_CRITICAL)
    fail ("json_union_selectors: dwg_read_json failed with 0x%x", error);

  obj = first_object (&dwg, DWG_TYPE_ACSH_BOX_CLASS);
  if (!obj)
    fail ("json_union_selectors: no ACSH_BOX_CLASS");
  else
    {
      Dwg_EvalExpr *ee = &obj->tio.object->tio.ACSH_BOX_CLASS->evalexpr;
      if (ee->value_code != 40 || ee->value.num40 != 3.0)
        fail ("json_union_selectors: evalexpr.value.pt2d set with value_code "
              "%d (num40 %f)",
              (int)ee->value_code, ee->value.num40);
      else
        ok ("json_union_selectors: evalexpr.value keeps value_code 40 member");
    }

  obj = first_object (&dwg, DWG_TYPE_MULTILEADER);
  if (!obj)
    fail ("json_union_selectors: no MULTILEADER");
  else
    {
      Dwg_MLEADER_AnnotContext *ctx = &obj->tio.entity->tio.MULTILEADER->ctx;
      if (ctx->has_content_txt != 1 || ctx->has_content_blk != 0
          || ctx->content.txt.direction.x != 0.0)
        fail ("json_union_selectors: ctx.content.blk set with txt content "
              "(has_content_blk %d, txt.direction.x %f)",
              ctx->has_content_blk, ctx->content.txt.direction.x);
      else
        ok ("json_union_selectors: ctx.content keeps txt content only");
    }
  dwg_free (&dwg);
  free (dat.chain);
  return numfailed ();
}

// A dotted key "a.b" in an embedded struct or in an array element sets b of
// the struct embedded at a. When a is a pointer field, its struct is not
// there: the key is ignored, rather than written over the pointer and past
// it. First in an embedded struct (MULTILEADER.ctx.leaders).
static int
test_json_dotted_pointer_keys_struct (void)
{
  Dwg_Data dwg;
  Bit_Chain dat;
  Dwg_Object *obj;
  int error;
  static const char json[]
      = "{\n"
        "  \"created_by\": \"add_test\",\n"
        "  \"FILEHEADER\": { \"version\": \"AC1018\" },\n"
        "  \"OBJECTS\": [\n"
        "    { \"entity\": \"MULTILEADER\", \"index\": 0, \"type\": 501,\n"
        "      \"handle\": [0, 1, 1],\n"
        "      \"ctx\": {\n"
        "        \"leaders.lastleaderlinepoint\": [1.0, 2.0, 3.0] } }\n"
        "  ]\n"
        "}\n";

  failed = 0;
  memset (&dwg, 0, sizeof (dwg));
  memset (&dat, 0, sizeof (dat));
  dat.chain = (unsigned char *)strdup (json);
  dat.size = sizeof (json) - 1;
  error = dwg_read_json (&dat, &dwg);
  if (error >= DWG_ERR_CRITICAL)
    fail ("json_dotted_pointer_keys_struct: dwg_read_json failed with 0x%x",
          error);
  obj = first_object (&dwg, DWG_TYPE_MULTILEADER);
  if (!obj)
    fail ("json_dotted_pointer_keys_struct: no MULTILEADER");
  else
    {
      Dwg_MLEADER_AnnotContext *ctx = &obj->tio.entity->tio.MULTILEADER->ctx;
      if (ctx->leaders || ctx->scale_factor != 0.0
          || ctx->content_base.x != 0.0)
        fail ("json_dotted_pointer_keys_struct: "
              "ctx.leaders.lastleaderlinepoint written into ctx "
              "(scale_factor %f, content_base.x %f)",
              ctx->scale_factor, ctx->content_base.x);
      else
        ok ("json_dotted_pointer_keys_struct: ctx.leaders.* ignored");
    }
  dwg_free (&dwg);
  free (dat.chain);
  return numfailed ();
}

// Then in an array element (MLINE.verts[].lines).
static int
test_json_dotted_pointer_keys_array (void)
{
  Dwg_Data dwg;
  Bit_Chain dat;
  Dwg_Object *obj;
  int error;
  static const char json[]
      = "{\n"
        "  \"created_by\": \"add_test\",\n"
        "  \"FILEHEADER\": { \"version\": \"AC1018\" },\n"
        "  \"OBJECTS\": [\n"
        "    { \"entity\": \"MLINE\", \"index\": 0, \"type\": 47,\n"
        "      \"handle\": [0, 1, 1],\n"
        "      \"verts\": [ { \"vertex\": [1.0, 2.0, 0.0],\n"
        "                   \"lines.segparms\": [1.5, 2.5] },\n"
        "                 { \"vertex_direction\": [1.0, 0.0, 0.0] } ] }\n"
        "  ]\n"
        "}\n";

  failed = 0;
  memset (&dwg, 0, sizeof (dwg));
  memset (&dat, 0, sizeof (dat));
  dat.chain = (unsigned char *)strdup (json);
  dat.size = sizeof (json) - 1;
  error = dwg_read_json (&dat, &dwg);
  if (error >= DWG_ERR_CRITICAL)
    fail ("json_dotted_pointer_keys_array: dwg_read_json failed with 0x%x",
          error);
  obj = first_object (&dwg, DWG_TYPE_MLINE);
  if (!obj)
    fail ("json_dotted_pointer_keys_array: no MLINE");
  else
    {
      Dwg_Entity_MLINE *mline = obj->tio.entity->tio.MLINE;
      // unchecked, verts[0].lines.segparms went into verts[1]
      if (mline->num_verts != 2 || !mline->verts)
        fail ("json_dotted_pointer_keys_array: MLINE.verts not imported");
      else if (mline->verts[0].lines || mline->verts[0].num_lines
               || mline->verts[1].parent || mline->verts[1].vertex.x != 0.0)
        fail ("json_dotted_pointer_keys_array: verts[0].lines.segparms "
              "written into verts[1] (parent %p)",
              (void *)mline->verts[1].parent);
      else
        ok ("json_dotted_pointer_keys_array: verts[].lines.* ignored");
    }
  dwg_free (&dwg);
  free (dat.chain);
  return numfailed ();
}
#endif

#ifndef DISABLE_JSON
static Dwg_Object *
object_named (Dwg_Data *dwg, const char *name)
{
  for (BITCODE_BL i = 0; i < dwg->num_objects; i++)
    if (dwg->object[i].name && !strcmp (dwg->object[i].name, name))
      return &dwg->object[i];
  return NULL;
}

static int
read_json_string (Dwg_Data *dwg, const char *json, const size_t size)
{
  Bit_Chain dat;
  int error;
  const int lvl = loglevel; // dwg_read_json sets it from dwg->opts
  memset (dwg, 0, sizeof (Dwg_Data));
  memset (&dat, 0, sizeof (dat));
  dat.chain = (unsigned char *)malloc (size + 1);
  if (!dat.chain)
    return DWG_ERR_OUTOFMEM;
  memcpy (dat.chain, json, size + 1);
  dat.size = size;
  error = dwg_read_json (&dat, dwg);
  loglevel = lvl;
  free (dat.chain);
  return error;
}

/* GHSA-qg3h-pm38-w4rr: JSON size fields cannot exceed the SAB buffer,
   regardless of key order or a repeated data array. */
static int
test_json_sab_size (void)
{
  static const char *fields[] = {
    "\"version\":2,\"acis_data\":[\"ACIS BinaryFile\",\"4142434445464748\"],"
    "\"sab_size\":4096",
    "\"sab_size\":4096,\"version\":2,"
    "\"acis_data\":[\"ACIS BinaryFile\",\"4142434445464748\"]",
    "\"version\":2,\"acis_data\":[\"ACIS BinaryFile\",\"41\"],"
    "\"acis_data\":[\"ACIS BinaryFile\",\"4142434445464748\"],"
    "\"sab_size\":4096",
    "\"version\":2,\"sab_size\":4096",
    "\"version\":2,\"acis_data\":[\"ACIS BinaryFile\",\"4142434445464748\"],"
    "\"sab_size\":23",
    "\"sab_size\":4096,\"acis_data\":[\"ACIS BinaryFile\","
    "\"4142434445464748\"],\"version\":2"
  };
  unsigned i;

  failed = 0;
  for (i = 0; i < sizeof (fields) / sizeof (fields[0]); i++)
    {
      char json[512];
      Dwg_Data dwg;
      Dwg_Object *obj;
      int error;
      snprintf (json, sizeof (json),
                "{\"FILEHEADER\":{\"version\":\"AC1018\"},\"OBJECTS\":["
                "{\"entity\":\"3DSOLID\",\"type\":38,"
                "\"handle\":[0,1,42],%s}]}",
                fields[i]);
      error = read_json_string (&dwg, json, strlen (json));
      obj = first_object (&dwg, DWG_TYPE__3DSOLID);
      if (error >= DWG_ERR_CRITICAL || !obj || !obj->tio.entity
          || !obj->tio.entity->tio._3DSOLID)
        fail ("json_sab_size: case %u import failed 0x%x", i, error);
      else
        {
          Dwg_Entity__3DSOLID *solid = obj->tio.entity->tio._3DSOLID;
          if (i == 3 ? (solid->sab_size != 0 || solid->acis_data)
                     : (solid->sab_size != 23 || !solid->acis_data
                        || memcmp (solid->acis_data, "ACIS BinaryFileABCDEFGH",
                                   23)))
            fail ("json_sab_size: case %u has inconsistent data", i);
        }
      dwg_free (&dwg);
    }
  if (!numfailed ())
    ok ("json_sab_size: data length wins over supplied size");
  return numfailed ();
}

static void
check_json_class_types_classes (const Dwg_Data *dwg)
{
  if (dwg->num_classes != 2 || strcmp (dwg->dwg_class[0].dxfname, "MATERIAL")
      || strcmp (dwg->dwg_class[1].dxfname, "SCALE")
      || dwg->dwg_class[0].number != 500 || dwg->dwg_class[1].number != 501)
    fail ("json_class_types: %u classes, the first %s %u: a skipped class "
          "left its fields or its index",
          (unsigned)dwg->num_classes,
          dwg->num_classes ? dwg->dwg_class[0].dxfname : "",
          dwg->num_classes ? dwg->dwg_class[0].number : 0);
  else
    ok ("json_class_types: skipped classes leave no fields nor index gap");
}

static void
check_json_class_types_objects (Dwg_Data *dwg)
{
  Dwg_Object *obj = object_named (dwg, "SCALE");
  if (!obj)
    fail ("json_class_types: no SCALE");
  else if (obj->type != 501 || strcmp (obj->dxfname, "SCALE"))
    fail ("json_class_types: SCALE type %u dxfname %s, not its class 501",
          (unsigned)obj->type, obj->dxfname);
  else if (dwg->num_classes == 2 && dwg->dwg_class[1].item_class_id != 0x1f3)
    fail ("json_class_types: SCALE class item_class_id 0x%x, not object",
          (unsigned)dwg->dwg_class[1].item_class_id);
  else
    ok ("json_class_types: SCALE typed by its class, as an object");

  obj = object_named (dwg, "MATERIAL");
  if (!obj)
    fail ("json_class_types: no MATERIAL");
  else if (obj->type != 500)
    fail ("json_class_types: MATERIAL type %u, not its class 500",
          (unsigned)obj->type);
  else
    ok ("json_class_types: MATERIAL typed by its class");
}

// in_json allocates an object by its name, but the writers read a
// variable-type object by its class, dwg_class[type - 500]. The CLASSES may
// follow the OBJECTS, and a CLASSES entry missing a mandatory field is
// skipped, which moved the later classes down one index and left its fields
// to the next entry. Each object is now typed by the class of its name,
// a skipped class leaves nothing behind, the classes are numbered by their
// index, a class gets its object's supertype, and a dxfname after the type
// cannot name another object.
static int
test_json_class_types (void)
{
  Dwg_Data dwg;
  int error;
  static const char json[]
      = "{\n"
        "  \"created_by\": \"add_test\",\n"
        "  \"FILEHEADER\": { \"version\": \"AC1018\" },\n"
        "  \"OBJECTS\": [\n"
        "    { \"object\": \"SCALE\", \"index\": 0, \"type\": 503,\n"
        "      \"handle\": [0, 1, 1], \"dxfname\": \"MATERIAL\" },\n"
        "    { \"object\": \"MATERIAL\", \"index\": 1, \"type\": 502,\n"
        "      \"handle\": [0, 1, 2] }\n"
        "  ],\n"
        "  \"CLASSES\": [\n"
        "    { \"number\": 500, \"dxfname\": \"MLEADERSTYLE\",\n"
        "      \"cppname\": \"AcDbMLeaderStyle\", \"item_class_id\": 499 },\n"
        "    { \"number\": 501, \"cppname\": \"AcDbDictionaryVar\",\n"
        "      \"appname\": \"ObjectDBX Classes\", \"item_class_id\": 499 },\n"
        "    { \"number\": 502, \"dxfname\": \"MATERIAL\",\n"
        "      \"cppname\": \"AcDbMaterial\",\n"
        "      \"appname\": \"ObjectDBX Classes\", \"item_class_id\": 499 },\n"
        "    { \"number\": 503, \"dxfname\": \"SCALE\",\n"
        "      \"cppname\": \"AcDbScale\",\n"
        "      \"appname\": \"ObjectDBX Classes\", \"item_class_id\": 498 }\n"
        "  ]\n"
        "}\n";

  failed = 0;
  error = read_json_string (&dwg, json, sizeof (json) - 1);
  if (error >= DWG_ERR_CRITICAL)
    fail ("json_class_types: dwg_read_json failed with 0x%x", error);
  check_json_class_types_classes (&dwg);
  check_json_class_types_objects (&dwg);
  dwg_free (&dwg);
  return numfailed ();
}

// dwg_write_json_dat to file, read back as a string (NULL when nothing was
// written)
static char *
write_json_string (Dwg_Data *dwg, const char *file)
{
  Bit_Chain dat;
  char *out = NULL;
  long size;

  memset (&dat, 0, sizeof (dat));
  dat.version = dat.from_version = dwg->header.from_version;
  dat.codepage = dwg->header.codepage;
  dat.fh = fopen (file, "w+b");
  if (!dat.fh)
    return NULL;
  dwg_write_json_dat (&dat, dwg);
  size = ftell (dat.fh);
  if (size > 0 && (out = (char *)calloc (size + 1, 1)))
    {
      rewind (dat.fh);
      if (fread (out, 1, size, dat.fh) != (size_t)size)
        out[0] = '\0';
    }
  fclose (dat.fh);
  unlink (file);
  return out;
}

// The writers and dwg_free dispatch a variable-type object by the name of
// its class (classes.inc), which must be the object's own type: else they
// read its struct as another one. The JSON importer rejects a SCALE whose
// type selects the class of another object, a MATERIAL (GHSA-v28x-qfr4-w4vm).
// A fixed type number of another object, as PROXY_OBJECT's, is replaced by
// the object's own type.
static int
test_class_object_type (void)
{
  Dwg_Data dwg;
  const char *file = "class_object_type.json";
  char *out;
  int error;
  // the class 500 is a MATERIAL, not a SCALE
  static const char json_mismatch[]
      = "{\n"
        "  \"created_by\": \"add_test\",\n"
        "  \"FILEHEADER\": { \"version\": \"AC1018\" },\n"
        "  \"CLASSES\": [\n"
        "    { \"number\": 500, \"dxfname\": \"MATERIAL\",\n"
        "      \"cppname\": \"AcDbMaterial\",\n"
        "      \"appname\": \"ObjectDBX Classes\", \"item_class_id\": 499 }\n"
        "  ],\n"
        "  \"OBJECTS\": [\n"
        "    { \"object\": \"SCALE\", \"index\": 0, \"type\": 500,\n"
        "      \"handle\": [0, 1, 1], \"name\": \"1:1\" }\n"
        "  ]\n"
        "}\n";
  static const char json[]
      = "{\n"
        "  \"created_by\": \"add_test\",\n"
        "  \"FILEHEADER\": { \"version\": \"AC1018\" },\n"
        "  \"CLASSES\": [\n"
        "    { \"number\": 500, \"dxfname\": \"MATERIAL\",\n"
        "      \"cppname\": \"AcDbMaterial\",\n"
        "      \"appname\": \"ObjectDBX Classes\", \"item_class_id\": 499 }\n"
        "  ],\n"
        "  \"OBJECTS\": [\n"
        "    { \"object\": \"SCALE\", \"index\": 0, \"type\": 499,\n"
        "      \"handle\": [0, 1, 2], \"name\": \"1:2\" }\n"
        "  ]\n"
        "}\n";

  failed = 0;
  error = read_json_string (&dwg, json_mismatch, sizeof (json_mismatch) - 1);
  if (error < DWG_ERR_CRITICAL)
    {
      out = write_json_string (&dwg, file);
      if (out
          && (strstr (out, "\"object\": \"MATERIAL\"")
              || strstr (out, "\"object\":\"MATERIAL\"")))
        fail ("class_object_type: SCALE written by its MATERIAL class");
      else
        ok ("class_object_type: SCALE with a MATERIAL class not written as "
            "MATERIAL");
      free (out);
    }
  else
    ok ("class_object_type: SCALE of a MATERIAL class rejected");
  dwg_free (&dwg);

  error = read_json_string (&dwg, json, sizeof (json) - 1);
  if (error >= DWG_ERR_CRITICAL)
    {
      fail ("class_object_type: dwg_read_json failed with 0x%x", error);
      dwg_free (&dwg);
      return numfailed ();
    }
  if (dwg.num_objects != 1 || dwg.object[0].type != DWG_TYPE_SCALE)
    fail ("class_object_type: SCALE type %u, not its own",
          dwg.num_objects > 0 ? (unsigned)dwg.object[0].type : 0);
  else
    ok ("class_object_type: SCALE of type PROXY_OBJECT typed as SCALE");
  out = write_json_string (&dwg, file);
  if (!out)
    fail ("class_object_type: no JSON written to %s", file);
  else if (strstr (out, "\"PROXY_OBJECT\""))
    fail ("class_object_type: SCALE written as a PROXY_OBJECT");
  else
    ok ("class_object_type: SCALE not written as a PROXY_OBJECT");
  free (out);
  dwg_free (&dwg);
  return numfailed ();
}

// GH #1487: keep each imported count within its array (in_dxf):
// LTYPE 73 is ignored, with an error, once the dashes are allocated;
// MLINE allocates no lines for a num_lines of 0, and refuses a 73 once
// the lines are allocated; an entity's 160 goes to add_ent_preview in
// every version, is ignored once the entity has a preview, and
// add_ent_preview resets a size it rejects. The ASSOCACTION and
// ASSOCNETWORK counts are set with their lists, to the elements
// actually read. LEADEROBJECTCONTEXTDATA.num_points (70) is ignored
// once the points are allocated.
static int
test_dxf_count_resets (void)
{
  Dwg_Data dwg;
  Bit_Chain dat;
  char *buf, *p;
  const size_t cap = 8192;
  int error;

  failed = 0;
  buf = (char *)malloc (cap);
  if (!buf)
    {
      fail ("dxf_count_resets: out of memory");
      return numfailed ();
    }
  p = buf;
  // LTYPE with 2 dashes, then a second 73 after the dashes allocated;
  // the table entries follow the structure of
  // test/test-data/sample_2010.dxf
  p += sprintf (p, "  0\nSECTION\n  2\nHEADER\n  9\n$ACADVER\n  1\nAC1014\n"
                   "  0\nENDSEC\n");
  p += sprintf (p,
                "  0\nSECTION\n  2\nTABLES\n  0\nTABLE\n  2\nLTYPE\n  5\n5\n"
                "330\n0\n100\nAcDbSymbolTable\n 70\n1\n"
                "  0\nLTYPE\n  5\n14\n330\n5\n100\nAcDbSymbolTableRecord\n"
                "100\nAcDbLinetypeTableRecord\n  2\nDASHED\n 70\n0\n 72\n65\n"
                " 73\n2\n 40\n10.0\n"
                " 49\n5.0\n 49\n-5.0\n 73\n200\n"
                "  0\nENDTAB\n  0\nENDSEC\n"
                "  0\nSECTION\n  2\nENTITIES\n");
  // MLINE: no lines for a num_lines of 0, then a 73 with the real
  // count, which must not reuse the missing lines
  p += sprintf (p, "  0\nMLINE\n  5\n200\n  8\n0\n 100\nAcDbEntity\n"
                   " 100\nAcDbMline\n 72\n1\n 73\n0\n"
                   " 11\n0.0\n 21\n0.0\n 31\n0.0\n 12\n0.0\n 22\n1.0\n"
                   " 32\n0.0\n 73\n2\n");
  // entity preview: a 160 in every version, ignored once set, and a
  // size it rejects is reset
  p += sprintf (p, "  0\nPOINT\n  5\n300\n  8\n0\n 100\nAcDbEntity\n"
                   " 160\n2\n 310\n4142\n 160\n2\n 310\n4546\n"
                   " 100\nAcDbPoint\n");
  p += sprintf (p, "  0\nPOINT\n  5\n301\n  8\n0\n 100\nAcDbEntity\n"
                   " 160\n268435456\n 100\nAcDbPoint\n");
  p += sprintf (p, "  0\nENDSEC\n");
  // ACDBASSOCNETWORK with one dep, then a second AcDbAssocAction
  // announcing 100 deps and none following; the counts must follow
  // the lists actually read
  p += sprintf (
      p, "  0\nSECTION\n  2\nOBJECTS\n  0\nACDBASSOCNETWORK\n  5\n400\n"
         "330\n0\n100\nAcDbAssocAction\n 90\n2\n 90\n0\n330\n0\n360\n0\n"
         " 90\n0\n 90\n0\n 90\n1\n360\n401\n 90\n0\n 90\n0\n 90\n0\n"
         " 90\n0\n100\nAcDbAssocAction\n 90\n2\n 90\n0\n330\n0\n360\n0\n"
         " 90\n0\n 90\n0\n 90\n100\n100\nAcDbAssocNetwork\n 90\n0\n"
         " 90\n0\n 90\n1\n360\n401\n 90\n0\n");
  // LEADEROBJECTCONTEXTDATA with 3 points, then a second 70 announcing
  // 200; the 70 must be ignored once the points are allocated
  p += sprintf (p,
                "  0\nACDB_LEADEROBJECTCONTEXTDATA_CLASS\n  5\n500\n330\n0\n"
                "100\nAcDbObjectContextData\n 70\n1\n290\n0\n"
                "100\nAcDbAnnotScaleObjectContextData\n340\n0\n"
                " 70\n3\n 10\n1.0\n 20\n1.0\n 30\n0.0\n 10\n2.0\n 20\n2.0\n"
                " 30\n0.0\n 10\n3.0\n 20\n3.0\n 30\n0.0\n 70\n200\n 11\n0.0\n"
                " 21\n0.0\n 31\n1.0\n290\n1\n"
                " 12\n0.0\n 22\n0.0\n 32\n0.0\n 13\n0.0\n 23\n0.0\n 33\n0.0\n"
                "  0\nENDSEC\n  0\nEOF\n");

  memset (&dwg, 0, sizeof (dwg));
  memset (&dat, 0, sizeof (dat));
  dat.chain = (unsigned char *)buf;
  dat.size = (size_t)(p - buf);

  dwg.opts = 3; // keep loglevel 3 through the read
  error = dwg_read_dxf (&dat, &dwg);
  loglevel = 2; // dwg_read_dxf reset it to dwg->opts
  if (error >= DWG_ERR_CRITICAL)
    fail ("dxf_count_resets: dwg_read_dxf failed with 0x%x", error);
  else
    {
      BITCODE_BL i;
      for (i = 0; i < dwg.num_objects; i++)
        {
          switch (dwg.object[i].fixedtype)
            {
            case DWG_TYPE_LTYPE:
              {
                Dwg_Object_LTYPE *o = dwg.object[i].tio.object->tio.LTYPE;
                if (bit_eq_T (o->name, "DASHED"))
                  {
                    // the second 73 is ignored, with an error
                    if (o->numdashes != 2)
                      fail ("dxf_count_resets: LTYPE.numdashes %u != 2",
                            (unsigned)o->numdashes);
                    if (o->dashes && o->dashes[1].length != -5.0)
                      fail ("dxf_count_resets: LTYPE.dashes[1] not read");
                  }
                break;
              }
            case DWG_TYPE_MLINE:
              {
                Dwg_Entity_MLINE *o = dwg.object[i].tio.entity->tio.MLINE;
                // the 0 count allocates no lines; the later 73
                // allocates them
                if (o->num_lines != 2 || !o->verts[0].lines)
                  fail ("dxf_count_resets: MLINE.num_lines %u, lines %p",
                        (unsigned)o->num_lines, (void *)o->verts[0].lines);
                break;
              }
            case DWG_TYPE_POINT:
              {
                Dwg_Object_Entity *ent = dwg.object[i].tio.entity;
                if (dwg.object[i].handle.value == 0x300)
                  {
                    // the 160 goes to add_ent_preview in r2000, the
                    // duplicate 160 is ignored
                    if (ent->preview_size != 2 || !ent->preview
                        || ent->preview[0] != 'A' || ent->preview[1] != 'B')
                      fail ("dxf_count_resets: POINT.preview not read, "
                            "size %u",
                            (unsigned)ent->preview_size);
                  }
                else if (dwg.object[i].handle.value == 0x301)
                  {
                    // the rejected size is reset
                    if (ent->preview_size != 0 || ent->preview)
                      fail ("dxf_count_resets: POINT.preview_size %u not "
                            "reset",
                            (unsigned)ent->preview_size);
                  }
                break;
              }
            case DWG_TYPE_ASSOCNETWORK:
              {
                Dwg_Object_ASSOCNETWORK *o
                    = dwg.object[i].tio.object->tio.ASSOCNETWORK;
                // the second 100 AcDbAssocAction announced 100 deps and
                // read none; the count follows the list
                if (o->num_deps != 0)
                  fail ("dxf_count_resets: ASSOCNETWORK.num_deps %u != 0",
                        (unsigned)o->num_deps);
                if (o->num_actions != 1 || !o->actions || !o->actions[0].dep
                    || o->actions[0].dep->handleref.value != 0x401)
                  fail ("dxf_count_resets: ASSOCNETWORK.actions not read, "
                        "num_actions %u",
                        (unsigned)o->num_actions);
                if (o->num_owned_actions != 0)
                  fail ("dxf_count_resets: ASSOCNETWORK.num_owned_actions "
                        "%u != 0",
                        (unsigned)o->num_owned_actions);
                break;
              }
            case DWG_TYPE_LEADEROBJECTCONTEXTDATA:
              {
                Dwg_Object_LEADEROBJECTCONTEXTDATA *o
                    = dwg.object[i].tio.object->tio.LEADEROBJECTCONTEXTDATA;
                // the second 70, after the points, is ignored
                if (o->num_points != 3 || !o->points)
                  fail ("dxf_count_resets: LEADEROBJECTCONTEXTDATA."
                        "num_points %u != 3",
                        (unsigned)o->num_points);
                else if (o->points[0].x != 1.0 || o->points[2].x != 3.0)
                  fail ("dxf_count_resets: LEADEROBJECTCONTEXTDATA."
                        "points overwritten after the second 70");
                if (o->x_direction.z != 1.0 || o->hookline_dir != 1)
                  fail ("dxf_count_resets: LEADEROBJECTCONTEXTDATA body "
                        "misread after the second 70");
                break;
              }
            default:
              break;
            }
        }
    }
  dwg_free (&dwg);
  free (buf);
  if (!numfailed ())
    ok ("dxf_count_resets: the counts stay equal to the arrays");
  return numfailed ();
}

/* Regression test for GH #1487 (IMAGE clip verts): a rect clip
   boundary has exactly 2 verts in the file, and the decoder reads
   them without a count. The encoder and the dxf writer write a rect
   with any other count as a polygon with that count, so the written
   file reads back as imported. On master in_dxf defaulted the count
   to 2 for an IMAGE without a 91, and dwg_encode_IMAGE and
   dwg_dxf_IMAGE walked clip_verts to the forced 2. */
static int
test_clip_verts_rect (void)
{
  Dwg_Data dwg;
  Bit_Chain dat;
  char *buf, *p;
  const size_t cap = 4096;
  int error;
  int img = 0;
  Dwg_Entity_IMAGE *o;
  double x;

  failed = 0;
  buf = (char *)malloc (cap);
  if (!buf)
    {
      fail ("clip_verts_rect: out of memory");
      return numfailed ();
    }
  p = buf;
  p += sprintf (p, "  0\nSECTION\n  2\nHEADER\n  9\n$ACADVER\n  1\nAC1014\n"
                   "  0\nENDSEC\n");
  p += sprintf (p, "  0\nSECTION\n  2\nENTITIES\n");
  // IMAGE with a rect clip boundary of 1 vert (the GH #1487 PoC)
  p += sprintf (p, "  0\nIMAGE\n  5\n600\n  8\n0\n 10\n0.0\n 20\n0.0\n"
                   " 30\n0.0\n 11\n1.0\n 21\n0.0\n 31\n0.0\n 12\n0.0\n"
                   " 22\n1.0\n 32\n0.0\n 13\n2.0\n 23\n1.0\n 33\n2.0\n"
                   "280\n0\n281\n100\n282\n100\n283\n0\n 71\n1\n 91\n1\n"
                   " 14\n-0.5\n 24\n-0.5\n");
  // the same rect without a 91: the count comes from the 14/24 pairs,
  // not from a default of 2
  p += sprintf (p, "  0\nIMAGE\n  5\n601\n  8\n0\n 10\n0.0\n 20\n0.0\n"
                   " 30\n0.0\n 11\n1.0\n 21\n0.0\n 31\n0.0\n 12\n0.0\n"
                   " 22\n1.0\n 32\n0.0\n 13\n2.0\n 23\n1.0\n 33\n2.0\n"
                   "280\n0\n281\n100\n282\n100\n283\n0\n 71\n1\n"
                   " 14\n-0.25\n 24\n-0.25\n");
  p += sprintf (p, "  0\nENDSEC\n  0\nEOF\n");
  memset (&dwg, 0, sizeof (dwg));
  memset (&dat, 0, sizeof (dat));
  dat.chain = (unsigned char *)buf;
  dat.size = (size_t)(p - buf);

  dwg.opts = 3; // keep loglevel 3 through the read
  error = dwg_read_dxf (&dat, &dwg);
  loglevel = 2; // dwg_read_dxf reset it to dwg->opts
  if (error >= DWG_ERR_CRITICAL)
    {
      fail ("clip_verts_rect: dwg_read_dxf failed 0x%x", error);
      free (buf);
      return numfailed ();
    }
  img = 0;
  for (int i = 0; i < (int)dwg.num_objects; i++)
    {
      if (dwg.object[i].fixedtype != DWG_TYPE_IMAGE)
        continue;
      o = dwg.object[i].tio.entity->tio.IMAGE;
      x = img == 0 ? -0.5 : -0.25;
      if (o->clip_boundary_type != 1)
        fail ("clip_verts_rect: %d clip_boundary_type %u != 1", img,
              (unsigned)o->clip_boundary_type);
      if (o->num_clip_verts != 1)
        fail ("clip_verts_rect: %d num_clip_verts %u != 1", img,
              (unsigned)o->num_clip_verts);
      if (!o->clip_verts || o->clip_verts[0].x != x || o->clip_verts[0].y != x)
        fail ("clip_verts_rect: %d clip_verts not read", img);
      img++;
    }
  if (img != 2)
    fail ("clip_verts_rect: %d IMAGE entities != 2", img);
  dwg_free (&dwg);
  free (buf);
  if (!numfailed ())
    ok ("clip_verts_rect: a rect clip boundary counts its own verts");
  return numfailed ();
}

/* dwg_proxy_graphics(): decode the entity graphics, ODA chapter 29. The
   primitives are a truecolor, a circle, a polyline, a TEXT2 with a padded
   string, a MESH (raw only) and a truncated circle. */
static void
gfx_put (unsigned char *buf, size_t *pos, const void *src, const size_t n)
{
  memcpy (&buf[*pos], src, n);
  *pos += n;
}

// The DWG proxy graphics are little-endian
static void
gfx_num (unsigned char *dst, const void *src, const size_t n)
{
  const uint16_t one = 1;
  const int is_be = !*(const unsigned char *)&one;
  for (size_t k = 0; k < n; k++)
    dst[k] = ((const unsigned char *)src)[is_be ? n - 1 - k : k];
}

static int
test_proxy_graphics (void)
{
  unsigned char buf[512];
  size_t pos = 8, i;
  uint32_t u;
  double d;
  Dwg_Object_Entity ent;
  Dwg_Proxy_Graphic *g = NULL;
  BITCODE_BL ngfx = 0;
  int error, nchunks = 0;
  size_t start;

#  define GFX_RL(v)                                                             \
  u = (uint32_t)(v);                                                          \
  gfx_num (&buf[pos], &u, 4);                                                 \
  pos += 4
#  define GFX_RD(v)                                                             \
  d = (v);                                                                    \
  gfx_num (&buf[pos], &d, 8);                                                 \
  pos += 8
#  define GFX_BEGIN(type)                                                       \
  start = pos;                                                                \
  pos += 4;                                                                   \
  GFX_RL (type)
#  define GFX_END                                                               \
  u = (uint32_t)(pos - start);                                                \
  gfx_num (&buf[start], &u, 4);                                               \
  nchunks++

  failed = 0;
  memset (buf, 0, sizeof (buf));
  GFX_BEGIN (22); // truecolor
  GFX_RL (0xc00000ff);
  GFX_END;
  GFX_BEGIN (2); // circle
  GFX_RD (1.0);
  GFX_RD (2.0);
  GFX_RD (0.0);
  GFX_RD (3.5);
  GFX_RD (0.0);
  GFX_RD (0.0);
  GFX_RD (1.0);
  GFX_END;
  GFX_BEGIN (6); // polyline
  GFX_RL (2);
  GFX_RD (0.0);
  GFX_RD (0.0);
  GFX_RD (0.0);
  GFX_RD (5.0);
  GFX_RD (6.0);
  GFX_RD (0.0);
  GFX_END;
  GFX_BEGIN (11); // text2
  GFX_RD (7.0);
  GFX_RD (8.0);
  GFX_RD (0.0);
  GFX_RD (0.0);
  GFX_RD (0.0);
  GFX_RD (1.0);
  GFX_RD (1.0);
  GFX_RD (0.0);
  GFX_RD (0.0);
  gfx_put (buf, &pos, "xyz\0", 4); // padded to 4 bytes
  GFX_RL (3);
  GFX_RL (1);
  GFX_RD (4.0);
  GFX_RD (1.0);
  GFX_RD (0.0);
  GFX_RD (1.0);
  GFX_RL (1);
  GFX_RL (0);
  GFX_RL (0);
  GFX_RL (1);
  GFX_RL (0);
  gfx_put (buf, &pos, "txt.shx\0", 8);
  gfx_put (buf, &pos, "\0\0\0\0", 4);
  GFX_END;
  GFX_BEGIN (8); // mesh, not decoded
  GFX_RL (0x01020304);
  GFX_END;
  GFX_BEGIN (2); // circle, truncated
  GFX_RD (1.0);
  GFX_END;
  u = (uint32_t)pos;
  gfx_num (buf, &u, 4);
  u = (uint32_t)nchunks;
  gfx_num (&buf[4], &u, 4);

  memset (&ent, 0, sizeof (ent));
  ent.preview_exists = 1;
  ent.preview = (BITCODE_TF)buf;
  ent.preview_size = pos;

  error = dwg_proxy_graphics (&ent, &g, &ngfx);
  if (error || ngfx != 6 || !g)
    {
      fail ("proxy_graphics: error 0x%x, ngfx %u", error, (unsigned)ngfx);
      dwg_free_proxy_graphics (g, ngfx);
      return numfailed ();
    }
  if (g[0].type != DWG_PROXY_GFX_SUBENT_TRUECOLOR || g[0].rgb[0] != 0xff
      || g[0].rgb[1] || g[0].rgb[2])
    fail ("proxy_graphics: truecolor %u rgb %x", g[0].type, g[0].rgb[0]);
  if (g[1].type != DWG_PROXY_GFX_CIRCLE || g[1].pt1.x != 1.0
      || g[1].pt1.y != 2.0 || g[1].radius != 3.5 || g[1].normal.z != 1.0)
    fail ("proxy_graphics: circle");
  if (g[2].type != DWG_PROXY_GFX_POLYLINE || g[2].num_points != 2
      || !g[2].points || g[2].points[1].x != 5.0 || g[2].points[1].y != 6.0)
    fail ("proxy_graphics: polyline");
  if (g[3].type != DWG_PROXY_GFX_TEXT2 || !g[3].text
      || strcmp (g[3].text, "xyz") || g[3].pt1.x != 7.0 || g[3].height != 4.0
      || g[3].text_flags != (1U | 8U))
    fail ("proxy_graphics: text2 \"%s\" flags %u",
          g[3].text ? g[3].text : "(null)", g[3].text_flags);
  if (g[4].type != DWG_PROXY_GFX_MESH || g[4].data_size != 4 || !g[4].data
      || g[4].data[0] != 4)
    fail ("proxy_graphics: mesh raw data");
  // a short chunk keeps its raw payload, and does not read past the end
  if (g[5].type != DWG_PROXY_GFX_CIRCLE || g[5].data_size != 8 || !g[5].data)
    fail ("proxy_graphics: truncated circle");
  if (!error && ngfx == 6 && !failed)
    ok ("proxy_graphics: decoded %u primitives", (unsigned)ngfx);
  dwg_free_proxy_graphics (g, ngfx);

  // invalid sizes and counts are rejected, with no allocation
  for (i = 0; i < 4; i++)
    {
      Dwg_Proxy_Graphic *g2 = NULL;
      BITCODE_BL n2 = 0;
      unsigned char bad[16];
      uint32_t v[2] = { i == 0 ? 0 : 16, i == 3 ? 0xffffffffU : 1 };
      memset (bad, 0, sizeof (bad));
      memcpy (bad, v, 8);
      ent.preview = (BITCODE_TF)bad;
      ent.preview_size = i == 1 ? 12 : 16;
      error = dwg_proxy_graphics (&ent, &g2, &n2);
      if (!error || g2 || n2)
        fail ("proxy_graphics: invalid header %u accepted", (unsigned)i);
      dwg_free_proxy_graphics (g2, n2);
    }
  if (!failed)
    ok ("proxy_graphics: invalid headers rejected");
#  undef GFX_RL
#  undef GFX_RD
#  undef GFX_BEGIN
#  undef GFX_END
  return numfailed ();
}

/* Regression test for GH #1487 (POINTCLOUD clippings): a box or rect
   clipping (type != 3) has exactly 2 verts in the file; only the decoder
   sets num_vertices to 2. The JSON importer allocates vertices at the
   array length and takes num_vertices from it. The encoders write a
   non-polygon clipping with any other count as a polygon with that count,
   and out_json / free write and free the clipping vertices as an array.
   A rect clipping with a single vertex:

   { "type": 2, "vertices": [[-0.5, -0.5]] }

   made the r2013+ encoder read vertices[1] past the 1-element array. */
static int
test_pointcloud_clippings (void)
{
  Dwg_Data dwg;
  Bit_Chain dat;
  char *json;
  int error;
  int i;
  Dwg_Entity_POINTCLOUD *o = NULL;

  failed = 0;
  json = strdup (
      "{ \"FILEHEADER\": { \"version\": \"AC1032\" },\n"
      " \"OBJECTS\": [ { \"entity\": \"POINTCLOUD\",\n"
      "   \"type\": 684, \"handle\": [0, 1, 1],\n"
      "   \"class_version\": 3,\n"
      "   \"num_source_files\": 0,\n"
      "   \"numpoints\": 100,\n"
      "   \"show_clipping\": 1,\n"
      "   \"clippings\": [ { \"type\": 2, \"vertices\": [[-0.5, -0.5]] } ]"
      " } ] }");
  if (!json)
    {
      fail ("pointcloud_clippings: malloc failed");
      return numfailed ();
    }
  memset (&dwg, 0, sizeof (dwg));
  memset (&dat, 0, sizeof (dat));
  dat.chain = (unsigned char *)json;
  dat.size = strlen (json);
  dwg.opts = 3;
  error = dwg_read_json (&dat, &dwg);
  if (error >= DWG_ERR_CRITICAL)
    {
      fail ("pointcloud_clippings: dwg_read_json failed 0x%x", error);
      free (json);
      return numfailed ();
    }
  for (i = 0; i < (int)dwg.num_objects; i++)
    {
      if (dwg.object[i].fixedtype != DWG_TYPE_POINTCLOUD)
        continue;
      o = dwg.object[i].tio.entity->tio.POINTCLOUD;
    }
  if (!o)
    fail ("pointcloud_clippings: no POINTCLOUD read");
  else if (o->num_clippings != 1 || !o->clippings)
    fail ("pointcloud_clippings: num_clippings %u != 1",
          (unsigned)o->num_clippings);
  else
    {
      if (o->clippings[0].type != 2)
        fail ("pointcloud_clippings: clipping type %u != 2",
              (unsigned)o->clippings[0].type);
      if (o->clippings[0].num_vertices != 1)
        fail ("pointcloud_clippings: num_vertices %u != 1",
              (unsigned)o->clippings[0].num_vertices);
      if (!o->clippings[0].vertices || o->clippings[0].vertices[0].x != -0.5
          || o->clippings[0].vertices[0].y != -0.5)
        fail ("pointcloud_clippings: clipping vertices not read");
    }
  dwg_free (&dwg);
  free (json);
  if (!numfailed ())
    ok ("pointcloud_clippings: a rect clipping counts its own verts");
  return numfailed ();
}

// Writes dwg with the writer to a temp. file and returns its content
// (malloc'ed, NUL-terminated) and size, or NULL.
static char *
write_to_mem (Dwg_Data *dwg, const char kind, size_t *sizep)
{
  Bit_Chain dat = { 0 };
  char *buf;
  long size;
  const int lvl = loglevel;
  dat.fh = tmpfile ();
  if (!dat.fh)
    return NULL;
  dat.version = dwg->header.version;
  dat.from_version = dwg->header.from_version;
  dat.codepage = dwg->header.codepage;
  dat.opts = dwg->opts;
  if (kind == 'j')
    dwg_write_json_dat (&dat, dwg);
#  ifndef DISABLE_DXF
  else if (kind == 'd')
    dwg_write_dxf (&dat, dwg);
  else if (kind == 'b')
    dwg_write_dxfb (&dat, dwg);
#  endif
  loglevel = lvl;
  fflush (dat.fh);
  size = ftell (dat.fh);
  buf = size >= 0 ? (char *)malloc ((size_t)size + 1) : NULL;
  if (buf)
    {
      rewind (dat.fh);
      size = (long)fread (buf, 1, (size_t)size, dat.fh);
      buf[size] = '\0';
      *sizep = (size_t)size;
    }
  fclose (dat.fh);
  return buf;
}

static int
count_mem (const char *buf, const size_t size, const char *needle,
           const size_t len)
{
  int n = 0;
  size_t i;
  for (i = 0; i + len <= size; i++)
    if (!memcmp (&buf[i], needle, len))
      n++;
  return n;
}

/* The pre-R2010 TABLE writers and free walk the allocated cells, not
   num_rows * num_cols. */
static int
test_json_table_cells (void)
{
  Dwg_Data dwg;
  char json[2048];
  char *out;
  size_t size = 0;
  int error, i, n;
  failed = 0;
  n = snprintf (json, sizeof (json),
                "{\"created_by\":\"add_test\",\"FILEHEADER\":{\"version\":"
                "\"AC1015\"},"
                "\"CLASSES\":[{\"number\":500,\"dxfname\":\"ACAD_TABLE\","
                "\"cppname\":\"AcDbTable\",\"appname\":\"ObjectDBX "
                "Classes\",\"item_class_id\":498}],"
                "\"OBJECTS\":[{\"entity\":\"TABLE\",\"index\":0,"
                "\"type\":500,\"handle\":[0,1,32],\"cells\":[{}],"
                "\"col_widths\":[0.0");
  for (i = 1; i < 40; i++)
    n += snprintf (&json[n], sizeof (json) - n, ",0.0");
  n += snprintf (&json[n], sizeof (json) - n, "],\"row_heights\":[0.0");
  for (i = 1; i < 40; i++)
    n += snprintf (&json[n], sizeof (json) - n, ",0.0");
  n += snprintf (&json[n], sizeof (json) - n, "]}]}");
  error = read_json_string (&dwg, json, (size_t)n);
  if (error >= DWG_ERR_CRITICAL)
    fail ("json_table_cells: dwg_read_json 0x%x", error);
  else
    {
      out = write_to_mem (&dwg, 'j', &size);
      if (!out)
        fail ("json_table_cells: no JSON");
      else if ((n = count_mem (out, size, "\"is_autofit_flag\"",
                               strlen ("\"is_autofit_flag\"")))
               != 1)
        fail ("json_table_cells: %d cells written, 1 allocated", n);
      else
        ok ("json_table_cells: 1 cell written");
      free (out);
#  ifndef DISABLE_DXF
      out = write_to_mem (&dwg, 'd', &size);
      free (out);
#  endif
    }
  dwg_free (&dwg);
  return numfailed ();
}

/* An imported 3DSOLID block_size larger than its encr_sat_data block. */
static int
test_json_3dsolid_block_size (void)
{
  Dwg_Data dwg;
  static const char json[]
      = "{\"created_by\":\"add_test\",\"FILEHEADER\":{\"version\":\"AC1015\"},"
        "\"OBJECTS\":[{\"entity\":\"3DSOLID\",\"index\":0,\"type\":38,"
        "\"handle\":[0,1,32],\"acis_empty\":0,\"version\":1,"
        "\"encr_sat_data\":[\"41\"],\"block_size\":[100000,0]}]}";
  char *out;
  size_t size = 0;
  int error;
  failed = 0;
  error = read_json_string (&dwg, json, sizeof (json) - 1);
  if (error >= DWG_ERR_CRITICAL)
    fail ("json_3dsolid_block_size: dwg_read_json 0x%x", error);
  else
    {
      out = write_to_mem (&dwg, 'j', &size);
      if (!out || size > 20000)
        fail ("json_3dsolid_block_size: JSON of %u bytes", (unsigned)size);
      else
        ok ("json_3dsolid_block_size: JSON of %u bytes", (unsigned)size);
      free (out);
#  ifndef DISABLE_DXF
      out = write_to_mem (&dwg, 'd', &size);
      if (!out || size > 100000)
        fail ("json_3dsolid_block_size: DXF of %u bytes", (unsigned)size);
      else
        ok ("json_3dsolid_block_size: DXF of %u bytes", (unsigned)size);
      free (out);
#  endif
    }
  dwg_free (&dwg);
  return numfailed ();
}

/* A procedural MATERIAL texture list refers to its own MATERIAL. Only the
   decoder may recurse into it. */
static int
test_json_material_gentextures (void)
{
  Dwg_Data dwg;
  static const char json[]
      = "{\"created_by\":\"add_test\",\"FILEHEADER\":{\"version\":\"AC1015\"},"
        "\"CLASSES\":[{\"number\":500,\"dxfname\":\"MATERIAL\",\"cppname\":"
        "\"AcDbMaterial\",\"appname\":\"ObjectDBX "
        "Classes\",\"item_class_id\":499}],"
        "\"OBJECTS\":[{\"object\":\"MATERIAL\",\"index\":0,\"type\":500,"
        "\"handle\":[0,1,32],\"name\":\"m\","
        "\"diffusemap\":{\"source\":2,\"texturemode\":2},"
        "\"genproctype\":6,\"gentextures\":[{\"genprocname\":\"g\"}]}]}";
  char *out;
  size_t size = 0;
  int error, n;
  failed = 0;
  error = read_json_string (&dwg, json, sizeof (json) - 1);
  if (error >= DWG_ERR_CRITICAL)
    fail ("json_material_gentextures: dwg_read_json 0x%x", error);
  else
    {
      out = write_to_mem (&dwg, 'j', &size);
      if (!out)
        fail ("json_material_gentextures: no JSON");
      else if ((n = count_mem (out, size, "\"genprocname\"",
                               strlen ("\"genprocname\"")))
               != 1)
        fail ("json_material_gentextures: %d genprocname", n);
      else
        ok ("json_material_gentextures: 1 genprocname");
      free (out);
    }
  dwg_free (&dwg);
  return numfailed ();
}

#  ifndef DISABLE_DXF
/* DXFB writes the binary proxy_graphics as 310 chunks of its size, not as
   a string. */
static int
test_dxfb_proxy_graphics (void)
{
  // the graphics with a NUL in the 2nd byte
  static const unsigned char gfx[16] = { 0x10, 0, 0, 0, 1, 0, 0, 0, 8 };
  // 310, 16 bytes
  static const char chunk[] = { 0x36, 0x01, 16, 0x10, 0, 0, 0, 1, 0 };
  Dwg_Data *dwg = dwg_new_Document (R_2000, 0, 0);
  Dwg_Entity_PROXY_ENTITY *_obj = NULL;
  char *out;
  size_t size = 0;
  failed = 0;
  if (dwg)
    _obj = dwg_add_PROXY_ENTITY (
        dwg_model_space_object (dwg)->tio.object->tio.BLOCK_HEADER);
  if (!_obj || !(_obj->proxy_graphics = (BITCODE_RC *)malloc (16)))
    fail ("dxfb_proxy_graphics: cannot create PROXY_ENTITY");
  else
    {
      memcpy (_obj->proxy_graphics, gfx, 16);
      _obj->proxy_graphics_size = 16;
      dwg->header.from_version = R_2000;
      out = write_to_mem (dwg, 'b', &size);
      if (!out)
        fail ("dxfb_proxy_graphics: no DXFB");
      else if (count_mem (out, size, chunk, sizeof (chunk)) != 1)
        fail ("dxfb_proxy_graphics: no binary 310 chunk");
      else
        ok ("dxfb_proxy_graphics: binary 310 chunk");
      free (out);
    }
  if (dwg)
    {
      dwg_free (dwg);
      free (dwg);
    }
  return numfailed ();
}
#  endif
#endif

#ifndef DISABLE_DXF
/* REPEAT bodies must remain reachable as arrayed INSERTs in exported DXF. */
static int
test_repeat_dxf (Dwg_Version_Type version, int minimal)
{
  Dwg_Data *dwg;
  Dwg_Object_BLOCK_HEADER *hdr;
  Bit_Chain dat;
  dwg_point_3d a = { 1.0, 1.0, 0.0 }, b = { 2.0, 2.0, 0.0 };
  char codebuf[80], value[256], section[32] = "", entity[32] = "";
  char block[80] = "", blockname[80] = "", insertname[80] = "";
  int code, error, cols = 0, rows = 0, lines = 0, inserts = 0;
  double dx = 0, dy = 0, x1 = 0, y1 = 0, x2 = 0, y2 = 0;
  FILE *fh;

  failed = 0;
  dwg = dwg_new_Document (R_2_10, 0, 0);
  if (!dwg)
    {
      fail ("repeat_dxf: cannot create drawing");
      return numfailed ();
    }
  hdr = dwg_model_space_object (dwg)->tio.object->tio.BLOCK_HEADER;
  dwg_add_REPEAT (hdr);
  dwg_add_LINE (hdr, &a, &b);
  dwg_add_ENDREP (hdr, 2, 3, 2.0, 3.0);
  fh = tmpfile ();
  if (!fh)
    {
      fail ("repeat_dxf: cannot create temporary file");
      dwg_free (dwg);
      free (dwg);
      return numfailed ();
    }
  memset (&dat, 0, sizeof (dat));
  dat.fh = fh;
  dat.from_version = R_2_10;
  dat.version = version;
  dwg->opts |= minimal ? DWG_OPTS_MINIMAL : 0;
  dwg->header.from_version = R_2_10;
  dwg->header.version = version;
  error = dwg_write_dxf (&dat, dwg);
  if (error >= DWG_ERR_CRITICAL)
    fail ("repeat_dxf: write failed: 0x%x", error);
  rewind (fh);
  while (fgets (codebuf, sizeof (codebuf), fh)
         && fgets (value, sizeof (value), fh))
    {
      code = atoi (codebuf);
      value[strcspn (value, "\r\n")] = '\0';
      if (code == 0)
        {
          strncpy (entity, value, sizeof (entity) - 1);
          entity[sizeof (entity) - 1] = '\0';
          if (!strcmp (entity, "LINE") && !strcmp (section, "BLOCKS"))
            lines++;
          if (!strcmp (entity, "INSERT") && !strcmp (section, "ENTITIES"))
            inserts++;
        }
      else if (code == 2 && !strcmp (entity, "SECTION"))
        {
          strncpy (section, value, sizeof (section) - 1);
          section[sizeof (section) - 1] = '\0';
        }
      else if (code == 2 && !strcmp (entity, "BLOCK"))
        {
          strncpy (block, value, sizeof (block) - 1);
          block[sizeof (block) - 1] = '\0';
        }
      else if (!strcmp (entity, "LINE") && !strcmp (section, "BLOCKS"))
        {
          if (code == 10)
            x1 = atof (value);
          if (code == 20)
            y1 = atof (value);
          if (code == 11)
            x2 = atof (value);
          if (code == 21)
            y2 = atof (value);
          strncpy (blockname, block, sizeof (blockname) - 1);
          blockname[sizeof (blockname) - 1] = '\0';
        }
      else if (!strcmp (entity, "INSERT") && !strcmp (section, "ENTITIES"))
        {
          if (code == 2)
            {
              strncpy (insertname, value, sizeof (insertname) - 1);
              insertname[sizeof (insertname) - 1] = '\0';
            }
          if (code == 70)
            cols = atoi (value);
          if (code == 71)
            rows = atoi (value);
          if (code == 44)
            dx = atof (value);
          if (code == 45)
            dy = atof (value);
        }
    }
  if (lines != 1 || inserts != 1 || !*blockname
      || strcmp (blockname, insertname) || x1 != 1.0 || y1 != 1.0 || x2 != 2.0
      || y2 != 2.0 || cols != 2 || rows != 3 || dx != 2.0 || dy != 3.0)
    fail ("repeat_dxf: array geometry or block reference changed");
  fclose (fh);
  dwg_free (dwg);
  free (dwg);
  if (!numfailed ())
    ok ("repeat_dxf: version %d minimal %d preserves the array", version,
        minimal);
  return numfailed ();
}

/* GH #1659: a HATCH is not limited to 10000 boundary paths, nor a checked
   REPEAT to 20000 items. The decoder refuses a count the object cannot
   hold, the DXF importer a count the input cannot hold, and the writers
   only a count no object can hold. A HATCH with 20001 paths must survive
   the DXF import, the DXF export, and the DWG write and read. */
static int
test_hatch_many_paths (void)
{
  static const char corrupt[]
      = "0\nSECTION\n2\nHEADER\n9\n$ACADVER\n1\nAC1015\n0\nENDSEC\n"
        "0\nSECTION\n2\nENTITIES\n"
        "0\nHATCH\n5\n2E\n100\nAcDbEntity\n8\n0\n100\nAcDbHatch\n"
        "10\n0.0\n20\n0.0\n30\n0.0\n210\n0.0\n220\n0.0\n230\n1.0\n"
        "2\nSOLID\n70\n1\n71\n0\n91\n4000000\n"
        "92\n3\n72\n0\n73\n1\n93\n3\n10\n0.0\n20\n0.0\n10\n0.5\n20\n0.0\n"
        "10\n0.0\n20\n0.5\n97\n0\n75\n1\n76\n1\n98\n1\n10\n0.0\n20\n0.0\n"
        "0\nENDSEC\n0\nEOF\n";
  const unsigned npaths = 20001;
  const char *dwgfile = "hatch_many_paths.dwg";
  Dwg_Data dwg = { 0 };
  Dwg_Data dwg2 = { 0 };
  Dwg_Data *doc;
  Bit_Chain dat = { 0 };
  Dwg_Object *obj;
  Dwg_Entity_HATCH *o;
  Dwg_HATCH_Path *paths;
  const Dwg_Object *none[1] = { NULL };
  char codebuf[80], value[256], entity[32] = "";
  char *buf, *p;
  unsigned i, num_91 = 0, num_92 = 0, num_75 = 0;
  int error;
  FILE *fh;

  failed = 0;
  // a count which the input cannot hold is refused, before it is allocated
  dat.chain = (unsigned char *)strdup (corrupt);
  dat.size = sizeof (corrupt) - 1;
  dwg_read_dxf (&dat, &dwg);
  obj = first_object (&dwg, DWG_TYPE_HATCH);
  if (obj && obj->tio.entity->tio.HATCH->num_paths)
    fail ("hatch_many_paths: accepted %u paths in a DXF of %u bytes",
          (unsigned)obj->tio.entity->tio.HATCH->num_paths, (unsigned)dat.size);
  dwg_free (&dwg);
  free (dat.chain);

  buf = (char *)malloc (1024 + (size_t)npaths * 128);
  if (!buf)
    {
      fail ("hatch_many_paths: out of memory");
      return numfailed ();
    }
  p = buf;
  p += sprintf (p,
                "0\nSECTION\n2\nHEADER\n9\n$ACADVER\n1\nAC1015\n0\nENDSEC\n"
                "0\nSECTION\n2\nENTITIES\n"
                "0\nHATCH\n5\n2E\n100\nAcDbEntity\n8\n0\n100\nAcDbHatch\n"
                "10\n0.0\n20\n0.0\n30\n0.0\n210\n0.0\n220\n0.0\n230\n1.0\n"
                "2\nSOLID\n70\n1\n71\n0\n91\n%u\n",
                npaths);
  // small closed triangles
  for (i = 0; i < npaths; i++)
    {
      const unsigned x = i % 200, y = i / 200;
      p += sprintf (p,
                    "92\n3\n72\n0\n73\n1\n93\n3\n10\n%u.0\n20\n%u.0\n"
                    "10\n%u.5\n20\n%u.0\n10\n%u.0\n20\n%u.5\n97\n0\n",
                    x, y, x, y, x, y);
    }
  p += sprintf (p, "75\n1\n76\n1\n98\n1\n10\n0.0\n20\n0.0\n"
                   "0\nENDSEC\n0\nEOF\n");
  memset (&dwg, 0, sizeof (dwg));
  memset (&dat, 0, sizeof (dat));
  dat.chain = (unsigned char *)buf;
  dat.size = (size_t)(p - buf);
  error = dwg_read_dxf (&dat, &dwg);
  free (buf);
  obj = first_object (&dwg, DWG_TYPE_HATCH);
  o = obj ? obj->tio.entity->tio.HATCH : NULL;
  if (error >= DWG_ERR_CRITICAL || !o || o->num_paths != npaths || !o->paths)
    fail ("hatch_many_paths: imported %u of %u paths, error 0x%x",
          o ? (unsigned)o->num_paths : 0, npaths, error);
  dwg_free (&dwg);

  // the writers, with a complete drawing
  doc = dwg_new_Document (R_2000, 0, 0);
  if (!doc)
    {
      fail ("hatch_many_paths: cannot create drawing");
      return numfailed ();
    }
  o = dwg_add_HATCH (
      dwg_model_space_object (doc)->tio.object->tio.BLOCK_HEADER, 1, "SOLID",
      false, 0, none);
  paths = (Dwg_HATCH_Path *)calloc (npaths, sizeof (Dwg_HATCH_Path));
  fh = tmpfile ();
  if (!o || !paths || !fh)
    {
      fail ("hatch_many_paths: cannot create the HATCH");
      if (fh)
        fclose (fh);
      free (paths);
      dwg_free (doc);
      free (doc);
      return numfailed ();
    }
  for (i = 0; i < npaths; i++)
    {
      Dwg_HATCH_PolylinePath *pts = (Dwg_HATCH_PolylinePath *)calloc (
          3, sizeof (Dwg_HATCH_PolylinePath));
      paths[i].parent = o;
      paths[i].flag = 3;
      paths[i].closed = 1;
      paths[i].polyline_paths = pts;
      if (!pts)
        continue;
      paths[i].num_segs_or_paths = 3;
      pts[0].point.x = pts[2].point.x = i % 200;
      pts[0].point.y = pts[1].point.y = i / 200;
      pts[1].point.x = i % 200 + 0.5;
      pts[2].point.y = i / 200 + 0.5;
      pts[0].parent = pts[1].parent = pts[2].parent = &paths[i];
    }
  free (o->paths);
  o->paths = paths;
  o->num_paths = npaths;
  o->style = 1;
  o->pattern_type = 1;

  memset (&dat, 0, sizeof (dat));
  dat.fh = fh;
  dat.from_version = doc->header.from_version;
  dat.version = R_2000;
  error = dwg_write_dxf (&dat, doc);
  if (error >= DWG_ERR_CRITICAL)
    fail ("hatch_many_paths: dwg_write_dxf failed 0x%x", error);
  rewind (fh);
  while (fgets (codebuf, sizeof (codebuf), fh)
         && fgets (value, sizeof (value), fh))
    {
      const int code = atoi (codebuf);
      value[strcspn (value, "\r\n")] = '\0';
      if (code == 0)
        {
          strncpy (entity, value, sizeof (entity) - 1);
          entity[sizeof (entity) - 1] = '\0';
        }
      else if (strcmp (entity, "HATCH"))
        continue;
      else if (code == 91)
        num_91 = (unsigned)atoi (value);
      else if (code == 92)
        num_92++;
      else if (code == 75)
        num_75++;
    }
  fclose (fh);
  if (num_91 != npaths || num_92 != npaths || num_75 != 1)
    fail ("hatch_many_paths: DXF with 91 = %u, %u paths and %u style, "
          "expected %u paths",
          num_91, num_92, num_75, npaths);

  error = dwg_write_file (dwgfile, doc);
  dwg_free (doc);
  free (doc);
  if (error >= DWG_ERR_CRITICAL)
    {
      fail ("hatch_many_paths: dwg_write_file 0x%x", error);
      unlink (dwgfile);
      return numfailed ();
    }
  error = dwg_read_file (dwgfile, &dwg2);
  unlink (dwgfile);
  obj = first_object (&dwg2, DWG_TYPE_HATCH);
  o = obj ? obj->tio.entity->tio.HATCH : NULL;
  if (error >= DWG_ERR_CRITICAL || !o || o->num_paths != npaths || !o->paths)
    fail ("hatch_many_paths: DWG with %u of %u paths, error 0x%x",
          o ? (unsigned)o->num_paths : 0, npaths, error);
  else
    {
      const Dwg_HATCH_Path *path = &o->paths[npaths - 1];
      if (path->num_segs_or_paths != 3 || !path->polyline_paths
          || path->polyline_paths[1].point.x != (npaths - 1) % 200 + 0.5
          || path->polyline_paths[2].point.y != (npaths - 1) / 200 + 0.5)
        fail ("hatch_many_paths: the last path changed");
      if (o->style != 1)
        fail ("hatch_many_paths: style %d != 1", (int)o->style);
    }
  dwg_free (&dwg2);
  if (!numfailed ())
    ok ("hatch_many_paths: %u paths", npaths);
  return numfailed ();
}
#endif

/* The model and paper space blocks are not in the entries of the block
   table, but found by their names: for the block of an INSERT. */
static int
test_find_space_blocks (void)
{
  Dwg_Data *dwg = dwg_new_Document (R_2000, 0, 0);
  Dwg_Object *ctrl;
  BITCODE_H ms, ps;

  failed = 0;
  if (!dwg)
    {
      fail ("find_space_blocks: no document");
      return numfailed ();
    }
  ctrl = first_object (dwg, DWG_TYPE_BLOCK_CONTROL);
  ms = dwg_find_tablehandle (dwg, "*Model_Space", "BLOCK");
  ps = dwg_find_tablehandle (dwg, "*PAPER_SPACE", "BLOCK");
  if (!ctrl || !ctrl->tio.object || !ctrl->tio.object->tio.BLOCK_CONTROL)
    fail ("find_space_blocks: no BLOCK_CONTROL");
  else
    {
      const Dwg_Object_BLOCK_CONTROL *bc = ctrl->tio.object->tio.BLOCK_CONTROL;
      if (!bc->model_space || !bc->paper_space || ms != bc->model_space
          || ps != bc->paper_space)
        fail ("find_space_blocks: *Model_Space " FORMAT_RLLx
              ", *Paper_Space " FORMAT_RLLx,
              ms ? ms->absolute_ref : 0, ps ? ps->absolute_ref : 0);
      else if (dwg_find_tablehandle (dwg, "*Paper_Space0", "BLOCK"))
        fail ("find_space_blocks: found a *Paper_Space0");
      else
        ok ("find_space_blocks: both spaces are found by name");
    }
  dwg_free (dwg);
  free (dwg);
  return numfailed ();
}

/* The model space of the header is replaced by the one of the BLOCK_CONTROL
   when it is not resolved. A decoded NULL handle there is not shared, it
   belongs to the header: it was lost, which only a leak checker sees. */
static int
test_model_space_header_ref (void)
{
  Dwg_Data *dwg = dwg_new_Document (R_2000, 0, 0);
  BITCODE_H null_ref, ms;

  failed = 0;
  null_ref = (BITCODE_H)calloc (1, sizeof (Dwg_Object_Ref));
  if (!dwg || !null_ref)
    {
      fail ("model_space_header_ref: no document");
      free (null_ref);
      return numfailed ();
    }
  null_ref->handleref.code = 5;
  dwg->header_vars.BLOCK_RECORD_MSPACE = null_ref;
  ms = dwg_model_space_ref (dwg);
  if (!ms || !ms->obj || dwg->header_vars.BLOCK_RECORD_MSPACE != ms)
    fail ("model_space_header_ref: no model space");
  else
    ok ("model_space_header_ref: the model space of the BLOCK_CONTROL");
  dwg_free (dwg);
  free (dwg);
  return numfailed ();
}

/* The last entity of a decoded r13-r2000 block has the NULL handle as next
   entity, which is not shared. An entity added right after it sets its
   nolinks: the links were not freed then, which only a leak checker sees. */
static int
test_nolinks_entity_links (void)
{
  Dwg_Data *dwg = dwg_new_Document (R_2000, 0, 0);
  Dwg_Object *ms = dwg ? dwg_model_space_object (dwg) : NULL;
  Dwg_Object_BLOCK_HEADER *hdr = ms ? ms->tio.object->tio.BLOCK_HEADER : NULL;
  const dwg_point_3d pt1 = { 0.0, 0.0, 0.0 }, pt2 = { 1.0, 1.0, 0.0 };
  Dwg_Entity_LINE *first = NULL, *line = NULL;
  BITCODE_H null_ref = (BITCODE_H)calloc (1, sizeof (Dwg_Object_Ref));

  failed = 0;
  if (!hdr || !null_ref || !(first = dwg_add_LINE (hdr, &pt1, &pt2))
      || !(line = dwg_add_LINE (hdr, &pt1, &pt2)))
    {
      fail ("nolinks_entity_links: no document");
      free (null_ref);
    }
  else
    {
      Dwg_Object_Entity *ent = line->parent;
      // as decoded: the last entity with links
      null_ref->handleref.code = 4;
      ent->prev_entity = dwg_add_handleref (
          dwg, 4, dwg_obj_generic_handlevalue (first), NULL);
      ent->next_entity = null_ref;
      ent->nolinks = 0;
      if (!dwg_add_LINE (hdr, &pt1, &pt2) || !ent->nolinks)
        fail ("nolinks_entity_links: nolinks %d of the previous LINE",
              (int)ent->nolinks);
      else
        ok ("nolinks_entity_links: nolinks of the previous LINE");
    }
  if (dwg)
    {
      dwg_free (dwg);
      free (dwg);
    }
  return numfailed ();
}

/* Loads test/test-data/r11/entities-2d.dwg into dat. 0 if not found. */
static int
load_r11_entities_2d (Bit_Chain *dat)
{
  static const char *const dirs[] = { NULL, "../..", "../../..", "." };
  char path[1024];
  FILE *fp = NULL;
  long size;
  for (unsigned i = 0; !fp && i < sizeof (dirs) / sizeof (dirs[0]); i++)
    {
      const char *dir = i ? dirs[i] : getenv ("top_srcdir");
      if (dir
          && snprintf (path, sizeof (path),
                       "%s/test/test-data/r11/entities-2d.dwg", dir)
                 < (int)sizeof (path))
        fp = fopen (path, "rb");
    }
  if (!fp)
    return 0;
  memset (dat, 0, sizeof (*dat));
  if (!fseek (fp, 0, SEEK_END) && (size = ftell (fp)) > 0x40
      && !fseek (fp, 0, SEEK_SET))
    {
      dat->chain = (unsigned char *)calloc (1, (size_t)size);
      if (dat->chain
          && fread (dat->chain, 1, (size_t)size, fp) == (size_t)size)
        dat->size = (size_t)size;
    }
  fclose (fp);
  if (!dat->size)
    {
      free (dat->chain);
      dat->chain = NULL;
    }
  return dat->size ? 1 : 0;
}

/* A negative pre-r13 table count (RS 0x8000) wrapped
   num_alloced_objects to near 4G without a realloc, so later added
   objects were written past dwg->object. */
static int
test_preR13_negative_table_count (void)
{
  Bit_Chain dat;
  Dwg_Data dwg;
  int error;

  failed = 0;
  if (!load_r11_entities_2d (&dat))
    {
      ok ("preR13_negative_table_count: skipped, no r11/entities-2d.dwg");
      return 0;
    }
  // BLOCK_CONTROL.size RS at 0x2c, .number RS at 0x2e
  dat.chain[0x2c] = dat.chain[0x2d] = 0;
  dat.chain[0x2e] = 0;
  dat.chain[0x2f] = 0x80;
  memset (&dwg, 0, sizeof (dwg));
  error = dwg_decode (&dat, &dwg);
  loglevel = is_make_silent () ? 0 : 2; // the decoder resets it
  if (error < DWG_ERR_CRITICAL)
    fail ("preR13_negative_table_count: accepted, error 0x%x", error);
  else if (dwg.num_alloced_objects < dwg.num_objects
           || dwg.num_alloced_objects > dwg.num_objects + 0x10000)
    fail ("preR13_negative_table_count: num_alloced_objects %u, "
          "num_objects %u",
          (unsigned)dwg.num_alloced_objects, (unsigned)dwg.num_objects);
  else
    ok ("preR13_negative_table_count");
  dwg_free (&dwg);
  free (dat.chain);
  return numfailed ();
}

/* A pre-r13 DWG decoded with a preset r13+ target version got the r13+
   sections, too few for the pre-r13 tables, which wrote past
   header.section. */
static int
test_preR13_preset_r2000 (void)
{
  Bit_Chain dat;
  Dwg_Data dwg;
  int error;

  failed = 0;
  if (!load_r11_entities_2d (&dat))
    {
      ok ("preR13_preset_r2000: skipped, no r11/entities-2d.dwg");
      return 0;
    }
  memset (&dwg, 0, sizeof (dwg));
  dwg.header.version = R_2000;
  error = dwg_decode (&dat, &dwg);
  loglevel = is_make_silent () ? 0 : 2; // the decoder resets it
  if (error >= DWG_ERR_CRITICAL)
    fail ("preR13_preset_r2000: error 0x%x", error);
  else if (dwg.header.from_version >= R_13b1 || dwg.header.version >= R_13b1)
    fail ("preR13_preset_r2000: decoded as version %d from %d",
          (int)dwg.header.version, (int)dwg.header.from_version);
  else
    ok ("preR13_preset_r2000");
  dwg_free (&dwg);
  free (dat.chain);
  return numfailed ();
}

#ifndef DISABLE_DXF
/* A repeated AcDbEvalExpr subclass: the value union of the first one must
   not be freed as the text of the second. */
static int
test_dxf_evalexpr_repeated (void)
{
  static const char dxf[]
      = "  0\nSECTION\n  2\nOBJECTS\n  0\nBLOCKMOVEACTION\n  5\n2B\n330\n0\n"
        "100\nAcDbEvalExpr\n 90\n1\n 98\n33\n 99\n4\n 70\n40\n"
        " 40\n2261634.5098039214\n100\nAcDbBlockElement\n"
        "100\nAcDbEvalExpr\n 90\n1\n 70\n1\n  1\nx\n"
        "  0\nENDSEC\n  0\nEOF\n";
  Dwg_Data dwg = { 0 };
  Dwg_Object *obj;

  failed = 0;
  dxf_import_text (&dwg, dxf, R_2000);
  obj = first_object (&dwg, DWG_TYPE_BLOCKMOVEACTION);
  if (!obj)
    ok ("dxf_evalexpr_repeated: no BLOCKMOVEACTION");
  else
    {
      const Dwg_EvalExpr *ee = &obj->tio.object->tio.BLOCKMOVEACTION->evalexpr;
      if (ee->value_code != 1 || !ee->value.text1)
        fail ("dxf_evalexpr_repeated: value_code %d", (int)ee->value_code);
      else
        ok ("dxf_evalexpr_repeated: the text of the last AcDbEvalExpr");
    }
  dwg_free (&dwg);
  return numfailed ();
}

/* A repeated BREAKDATA 90 must not replace the pointrefs array in use. */
static int
test_dxf_breakdata_repeated (void)
{
  static const char dxf[]
      = "  0\nSECTION\n  2\nOBJECTS\n  0\nBREAKDATA\n  5\n2B\n330\n0\n"
        "100\nAcDbBreakData\n 90\n2\n100\nAcDbBreakPointRef\n"
        "100\nAcDbBreakPointRef\n 90\n1\n  0\nENDSEC\n  0\nEOF\n";
  Dwg_Data dwg = { 0 };
  Dwg_Object *obj;

  failed = 0;
  dxf_import_text (&dwg, dxf, R_2000);
  obj = first_object (&dwg, DWG_TYPE_BREAKDATA);
  if (!obj)
    fail ("dxf_breakdata_repeated: no BREAKDATA");
  else
    {
      Dwg_Object_BREAKDATA *o = obj->tio.object->tio.BREAKDATA;
      BITCODE_BL i;
      for (i = 0; i < o->num_pointrefs; i++)
        if (o->pointrefs[i].parent != o)
          break;
      if (i < o->num_pointrefs)
        fail ("dxf_breakdata_repeated: pointrefs[%u] of %u not read", i,
              o->num_pointrefs);
      else
        ok ("dxf_breakdata_repeated: %u pointrefs", o->num_pointrefs);
    }
  dwg_free (&dwg);
  return numfailed ();
}

/* A repeated HATCH 97 after its 330 must not grow num_boundary_handles
   over the stored handles. */
static int
test_dxf_hatch_boundary_repeated (void)
{
  static const char dxf[]
      = "  0\nSECTION\n  2\nENTITIES\n  0\nHATCH\n  5\n2A\n100\nAcDbEntity\n"
        "  8\n0\n100\nAcDbHatch\n 10\n0.0\n 20\n0.0\n 30\n0.0\n210\n0.0\n"
        "220\n0.0\n230\n1.0\n  2\nSOLID\n 70\n1\n 71\n1\n 91\n1\n 92\n1\n"
        " 93\n1\n 72\n1\n 10\n0.0\n 20\n0.0\n 11\n1.0\n 21\n1.0\n"
        " 97\n1\n330\n2B\n 97\n3\n 75\n0\n 76\n1\n 98\n0\n"
        "  0\nLINE\n  5\n2B\n100\nAcDbEntity\n  8\n0\n100\nAcDbLine\n"
        " 10\n0.0\n 20\n0.0\n 30\n0.0\n 11\n1.0\n 21\n1.0\n 31\n0.0\n"
        "  0\nENDSEC\n  0\nEOF\n";
  Dwg_Data dwg = { 0 };
  Dwg_Object *obj;

  failed = 0;
  dxf_import_text (&dwg, dxf, R_2000);
  obj = first_object (&dwg, DWG_TYPE_HATCH);
  if (!obj)
    ok ("dxf_hatch_boundary_repeated: no HATCH");
  else
    {
      Dwg_Entity_HATCH *o = obj->tio.entity->tio.HATCH;
      if (o->num_paths && o->paths && o->paths[0].num_boundary_handles > 1)
        fail ("dxf_hatch_boundary_repeated: %u boundary_handles",
              o->paths[0].num_boundary_handles);
      else
        ok ("dxf_hatch_boundary_repeated");
    }
  dwg_free (&dwg);
  return numfailed ();
}

/* The breaks of the 2nd MULTILEADER leader node start at 0. */
static int
test_dxf_mleader_breaks (void)
{
  static const char dxf[]
      = "  0\nSECTION\n  2\nENTITIES\n"
        "  0\nMULTILEADER\n  5\n2A\n  8\n0\n100\nAcDbEntity\n"
        "100\nAcDbMLeader\n270\n2\n300\nCONTEXT_DATA{\n 40\n1.0\n"
        "290\n0\n296\n0\n302\nLEADER{\n"
        "290\n1\n291\n0\n 10\n1.0\n 20\n1.0\n 30\n0.0\n"
        " 11\n2.0\n 21\n2.0\n 31\n0.0\n 12\n3.0\n 22\n3.0\n 32\n0.0\n"
        "290\n1\n291\n0\n 10\n1.0\n 20\n1.0\n 30\n0.0\n"
        " 11\n4.0\n 21\n4.0\n 31\n0.0\n 12\n5.0\n 22\n5.0\n 32\n0.0\n"
        "303\n}\n301\n}\n  0\nENDSEC\n  0\nEOF\n";
  Dwg_Data dwg = { 0 };
  Dwg_Object *obj;

  failed = 0;
  dxf_import_text (&dwg, dxf, R_2000);
  obj = first_object (&dwg, DWG_TYPE_MULTILEADER);
  if (!obj)
    fail ("dxf_mleader_breaks: no MULTILEADER");
  else
    {
      Dwg_MLEADER_AnnotContext *ctx = &obj->tio.entity->tio.MULTILEADER->ctx;
      if (ctx->num_leaders != 2 || !ctx->leaders)
        fail ("dxf_mleader_breaks: %u leaders", ctx->num_leaders);
      else if (ctx->leaders[1].num_breaks != 1
               || ctx->leaders[1].breaks[0].start.x != 4.0)
        fail ("dxf_mleader_breaks: leaders[1].num_breaks %u",
              ctx->leaders[1].num_breaks);
      else
        ok ("dxf_mleader_breaks: one break per leader");
    }
  dwg_free (&dwg);
  return numfailed ();
}

/* A FIELD and an EVALUATION_GRAPH edge truncated at the end. */
static int
test_dxf_truncated_pairs (void)
{
  // the 999 comment pads the input over the minimal DXF size
#  define PAD999                                                              \
    "999\n"                                                                   \
    "0123456789012345678901234567890123456789012345678901234567890123456789" \
    "0123456789012345678901234567890123456789012345678901234567890123456789" \
    "0123456789012345678901234567890123456789012345678901234567890123456789" \
    "0123456789012345678901234567890123456789012345678901234567890123456789\n"
  static const char field[]
      = PAD999 "  0\nSECTION\n  2\nOBJECTS\n  0\nFIELD\n  5\n2A\n330\n0\n"
               "100\nAcDbField\n  1\nAcVar\n  2\nx\n\n\n\n\n";
  static const char graph[]
      = PAD999 "  0\nSECTION\n  2\nOBJECTS\n  0\nACAD_EVALUATION_GRAPH\n"
               "  5\n2A\n330\n0\n100\nAcDbEvalGraph\n 96\n0\n 97\n0\n"
               " 91\n0\n 93\n0\n 95\n32\n360\n0\n 92\n0\n 92\n0\n 92\n0\n"
               " 92\n0\n 92\n1\n\n\n\n\n";
#  undef PAD999
  Dwg_Data dwg = { 0 };
  Bit_Chain dat = { 0 };
  const char *dxfs[] = { field, graph };
  const int lvl = loglevel;

  failed = 0;
  for (unsigned i = 0; i < 2; i++)
    {
      // exactly the input, no padding: the next pair is NULL
      memset (&dwg, 0, sizeof (dwg));
      memset (&dat, 0, sizeof (dat));
      dat.chain = (unsigned char *)strdup (dxfs[i]);
      dat.size = strlen (dxfs[i]);
      dwg.header.version = R_2000;
      dwg_read_dxf (&dat, &dwg);
      loglevel = lvl;
      free (dat.chain);
      dwg_free (&dwg);
    }
  ok ("dxf_truncated_pairs");
  return numfailed ();
}

/* XRECORD xdata 10 followed by a string, not its 20: no y from the string
   pointer. */
static int
test_dxf_xdata_point_type (void)
{
  static const char dxf[]
      = "  0\nSECTION\n  2\nOBJECTS\n  0\nXRECORD\n  5\n2A\n330\n0\n"
        "100\nAcDbXrecord\n280\n1\n 10\n1.5\n  1\nAAAAAAAA\n"
        "  0\nENDSEC\n  0\nEOF\n";
  Dwg_Data dwg = { 0 };
  Dwg_Object *obj;

  failed = 0;
  dxf_import_text (&dwg, dxf, R_2000);
  obj = first_object (&dwg, DWG_TYPE_XRECORD);
  if (!obj)
    fail ("dxf_xdata_point_type: no XRECORD");
  else
    {
      Dwg_Object_XRECORD *o = obj->tio.object->tio.XRECORD;
      Dwg_Resbuf *rb = o->xdata;
      if (!rb || rb->type != 10 || rb->value.pt[0] != 1.5
          || rb->value.pt[1] != 0.0 || rb->value.pt[2] != 0.0)
        fail ("dxf_xdata_point_type: (%f, %f)", rb ? rb->value.pt[0] : 0.0,
              rb ? rb->value.pt[1] : 0.0);
      else if (!rb->nextrb || rb->nextrb->type != 1)
        fail ("dxf_xdata_point_type: lost the string");
      else
        ok ("dxf_xdata_point_type: (1.5, 0, 0) and the string");
    }
  dwg_free (&dwg);
  return numfailed ();
}

/* Counts larger than the rest of the input are rejected before allocating:
   LWPOLYLINE 90, THUMBNAILIMAGE 90. */
static int
test_dxf_counts_vs_input (void)
{
  static const char dxf[]
      = "  0\nSECTION\n  2\nENTITIES\n  0\nLWPOLYLINE\n  5\n2A\n"
        "100\nAcDbEntity\n  8\n0\n100\nAcDbPolyline\n 90\n100000000\n"
        " 10\n0.0\n 20\n0.0\n"
        "  0\nENDSEC\n  0\nSECTION\n  2\nTHUMBNAILIMAGE\n 90\n2000000000\n"
        "  0\nENDSEC\n  0\nEOF\n";
  Dwg_Data dwg = { 0 };
  Dwg_Object *obj;

  failed = 0;
  dxf_import_text (&dwg, dxf, R_2000);
  obj = first_object (&dwg, DWG_TYPE_LWPOLYLINE);
  if (obj && obj->tio.entity->tio.LWPOLYLINE->num_points > 1)
    fail ("dxf_counts_vs_input: LWPOLYLINE.num_points %u",
          obj->tio.entity->tio.LWPOLYLINE->num_points);
  else if (dwg.thumbnail.size > 1000)
    fail ("dxf_counts_vs_input: thumbnail.size %u",
          (unsigned)dwg.thumbnail.size);
  else
    ok ("dxf_counts_vs_input");
  dwg_free (&dwg);
  return numfailed ();
}

/* OLE2FRAME 90 0 with an empty 310: no 128 byte header from no data. Under
   valgrind. */
static int
test_dxf_ole2frame_empty (void)
{
  static const char dxf[]
      = "  0\nSECTION\n  2\nENTITIES\n"
        "  0\nOLE2FRAME\n  5\n2B\n100\nAcDbEntity\n  8\n0\n"
        "100\nAcDbOle2Frame\n"
        " 70\n2\n  3\nx\n 10\n0.0\n 20\n0.0\n 30\n0.0\n 11\n1.0\n 21\n1.0\n"
        " 31\n0.0\n 71\n2\n 72\n0\n 90\n0\n310\n\n  1\nOLE\n"
        "  0\nENDSEC\n  0\nEOF\n";
  Dwg_Data dwg = { 0 };
  Dwg_Object *obj;

  failed = 0;
  dxf_import_text (&dwg, dxf, R_2000);
  obj = first_object (&dwg, DWG_TYPE_OLE2FRAME);
  if (obj && obj->tio.entity->tio.OLE2FRAME->cfb_size)
    fail ("dxf_ole2frame_empty: cfb_size %u",
          obj->tio.entity->tio.OLE2FRAME->cfb_size);
  else
    ok ("dxf_ole2frame_empty");
  dwg_free (&dwg);
  return numfailed ();
}

/* A DICTIONARY 350 before any 3 name: an empty name, not the uninitialised
   stack. Under valgrind. */
static int
test_dxf_dictionary_no_name (void)
{
  static const char dxf[]
      = "  0\nSECTION\n  2\nOBJECTS\n  0\nDICTIONARY\n  5\nC\n330\n0\n"
        "100\nAcDbDictionary\n281\n1\n350\nD\n"
        "  0\nDICTIONARY\n  5\nD\n330\nC\n100\nAcDbDictionary\n281\n1\n"
        "  0\nENDSEC\n  0\nEOF\n";
  Dwg_Data dwg = { 0 };

  failed = 0;
  dxf_import_text (&dwg, dxf, R_2000);
  ok ("dxf_dictionary_no_name");
  dwg_free (&dwg);
  return numfailed ();
}
#endif

#ifndef DISABLE_JSON
// A pre-R13 JSON drawing written as r2000: the ATTRIB before its owner
// is linked into the owner's fields by upconv_owners.
static int
upconv_json (const char *name, const char *entity)
{
  Dwg_Data dwg;
  Bit_Chain dat;
  char json[1024];
  char dwgfile[64];
  int error;
  int len = snprintf (
      json, sizeof (json),
      "{\"created_by\":\"add_test\",\"FILEHEADER\":{\"version\":\"AC1009\"},"
      "\"OBJECTS\":["
      "{\"object\":\"BLOCK_CONTROL\",\"index\":0,\"type\":48,"
      "\"handle\":[0,1,1],\"entries\":[[2,1,2],[2,1,3]]},"
      "{\"object\":\"BLOCK_HEADER\",\"index\":1,\"type\":49,"
      "\"handle\":[0,1,2],\"name\":\"*MODEL_SPACE\",\"ownerhandle\":[4,1,1]},"
      "{\"object\":\"BLOCK_HEADER\",\"index\":2,\"type\":49,"
      "\"handle\":[0,1,3],\"name\":\"*PAPER_SPACE\",\"ownerhandle\":[4,1,1]},"
      "{\"entity\":\"ATTRIB\",\"index\":3,\"type\":2,\"handle\":[0,1,5],"
      "\"ownerhandle\":[4,1,6],\"entmode\":2,\"tag\":\"A\","
      "\"text_value\":\"v\"},"
      "%s]}",
      entity);

  failed = 0;
  memset (&dwg, 0, sizeof (dwg));
  memset (&dat, 0, sizeof (dat));
  dat.chain = (unsigned char *)malloc (len + 1);
  memcpy (dat.chain, json, len + 1);
  dat.size = len;
  error = dwg_read_json (&dat, &dwg);
  free (dat.chain);
  if (error >= DWG_ERR_CRITICAL)
    {
      fail ("%s: dwg_read_json 0x%x", name, error);
      dwg_free (&dwg);
      return numfailed ();
    }
  snprintf (dwgfile, sizeof (dwgfile), "%s.dwg", name);
  dwg.header.version = R_2000;
  error = dwg_write_file (dwgfile, &dwg);
  unlink (dwgfile);
  if (error >= DWG_ERR_CRITICAL)
    fail ("%s: dwg_write_file 0x%x", name, error);
  else
    ok ("%s: written as r2000", name);
  dwg_free (&dwg);
  return numfailed ();
}

// An ACIDBLOCKREFERENCE has the layout of an INSERT, not of a MINSERT: it
// is no owner of ATTRIBs, its col_spacing was freed as the attribs.
static int
test_json_upconv_acidblockref_owner (void)
{
  char entity[256];
  snprintf (entity, sizeof (entity),
            "{\"entity\":\"ACIDBLOCKREFERENCE\",\"index\":4,\"type\":%d,"
            "\"handle\":[0,1,6],\"entmode\":2,\"col_spacing\":1.5}",
            (int)DWG_TYPE_ACIDBLOCKREFERENCE);
  return upconv_json ("upconv_acidblockref", entity);
}

// The INSERT owning the ATTRIB is dropped (in no block): the ATTRIB too,
// rather than linked into the freed INSERT.
static int
test_json_upconv_dropped_owner (void)
{
  return upconv_json ("upconv_dropped_owner",
                      "{\"entity\":\"INSERT\",\"index\":4,\"type\":7,"
                      "\"handle\":[0,1,6],\"entmode\":3,"
                      "\"ownerhandle\":[4,1,5]}");
}
#endif

// A partially decoded control keeps num_entries with no entries array:
// the getter must not index it.
static int
test_tablectrl_get_entry_no_entries (void)
{
  Dwg_Object obj;
  Dwg_Object_Object oo;
  Dwg_Object_LAYER_CONTROL ctrl;
  dwg_object_ref *ref;
  int error = 0;

  failed = 0;
  memset (&obj, 0, sizeof (obj));
  memset (&oo, 0, sizeof (oo));
  memset (&ctrl, 0, sizeof (ctrl));
  obj.supertype = DWG_SUPERTYPE_OBJECT;
  obj.type = obj.fixedtype = DWG_TYPE_LAYER_CONTROL;
  obj.tio.object = &oo;
  oo.tio.LAYER_CONTROL = &ctrl;
  ctrl.num_entries = 2;
  ref = dwg_object_tablectrl_get_entry (&obj, 1, &error);
  if (ref || !error)
    fail ("tablectrl_get_entry: entry of a NULL entries array");
  else
    ok ("tablectrl_get_entry: no entry without entries");
  return numfailed ();
}

// A block size above the SAT text length: encrypt the text only, never
// read past its end.
static int
test_encrypt_SAT1_short_text (void)
{
  BITCODE_RC *sat = (BITCODE_RC *)strdup ("ab");
  char *encr;
  int idx = 0;

  failed = 0;
  encr = dwg_encrypt_SAT1 (64, sat, &idx);
  if (!encr || encr[0] != (char)(159 - 'a') || encr[1] != (char)(159 - 'b')
      || encr[2] || idx != 2)
    fail ("encrypt_SAT1: short text, idx %d", idx);
  else
    ok ("encrypt_SAT1: stops at the end of the text");
  free (encr);
  free (sat);
  return numfailed ();
}

/* An r2000 VERTEX chain whose next_entity points back via the array
   fallback must not hang get_next_owned_entity. */
static int
test_owned_entity_vertex_cycle (void)
{
  const dwg_point_2d pts[] = { { 1, 2 }, { 3, 4 } };
  const dwg_point_3d p0 = { 0, 0, 0 }, p1 = { 1, 1, 0 };
  Dwg_Data *dwg = dwg_new_Document (R_2000, 0, 0);
  Dwg_Object *hdr = dwg_model_space_object (dwg);
  Dwg_Object_BLOCK_HEADER *ms = hdr->tio.object->tio.BLOCK_HEADER;
  Dwg_Object *l1, *a = NULL, *b, *l2;
  BITCODE_BL i;

  failed = 0;
  dwg_add_LINE (ms, &p0, &p1);
  dwg_add_POLYLINE_2D (ms, 2, pts);
  dwg_add_LINE (ms, &p1, &p0);
  hdr = dwg_model_space_object (dwg);
  ms = hdr->tio.object->tio.BLOCK_HEADER;
  for (i = 0; i < dwg->num_objects; i++)
    if (dwg->object[i].fixedtype == DWG_TYPE_POLYLINE_2D)
      {
        a = &dwg->object[i + 1];
        break;
      }
  if (!a)
    {
      fail ("owned_entity_vertex_cycle: no POLYLINE_2D");
      return numfailed ();
    }
  l1 = a - 2;
  b = a + 1;
  l2 = &dwg->object[dwg->num_objects - 1];
  l1->tio.entity->next_entity
      = dwg_add_handleref (dwg, 4, a->handle.value, NULL);
  a->tio.entity->next_entity = NULL;
  b->tio.entity->next_entity
      = dwg_add_handleref (dwg, 4, a->handle.value, NULL);
  ms->last_entity = dwg_add_handleref (dwg, 4, l2->handle.value, NULL);
  ms->num_owned = 3;
  get_first_owned_entity (hdr);
  if (get_next_owned_entity (hdr, l1) != NULL)
    fail ("owned_entity_vertex_cycle: expected NULL");
  else
    ok ("owned_entity_vertex_cycle");
  dwg_free (dwg);
  free (dwg);
  return numfailed ();
}

/* A LAYER_CONTROL whose decode failed keeps num_entries with no entries
   array: dwg_get_layers must not index it. */
static int
test_get_layers_no_entries (void)
{
  Dwg_Data *dwg = dwg_new_Document (R_2000, 0, 0);
  Dwg_Object *ctrl = dwg_get_first_object (dwg, DWG_TYPE_LAYER_CONTROL);
  Dwg_Object_LAYER_CONTROL *_ctrl = ctrl->tio.object->tio.LAYER_CONTROL;
  BITCODE_H *entries = _ctrl->entries;
  Dwg_Object_LAYER **layers;

  failed = 0;
  _ctrl->entries = NULL;
  layers = dwg_get_layers (dwg);
  if (layers)
    {
      fail ("get_layers_no_entries: expected NULL");
      free (layers);
    }
  else
    ok ("get_layers_no_entries");
  _ctrl->entries = entries;
  dwg_free (dwg);
  free (dwg);
  return numfailed ();
}

/* The XRECORD xdata is one array, which moves when it grows: still linked
   by nextrb afterwards, in order. */
static int
test_xrecord_xdata_array (void)
{
  Dwg_Data *dwg = dwg_new_Document (R_2000, 0, 0);
  Dwg_Object_DICTIONARY *dict = dwg_add_DICTIONARY (dwg, NULL, "XDATA", 0);
  Dwg_Object_XRECORD *xrec = dwg_add_XRECORD (dict, "XDATA");
  const Dwg_Resbuf *rb;
  BITCODE_BL i;

  failed = 0;
  for (i = 0; i < 100; i++)
    {
      if (i % 2)
        dwg_add_XRECORD_int32 (xrec, 90, i);
      else
        dwg_add_XRECORD_string (xrec, 1, 3, "str");
    }
  if (xrec->num_xdata != 100)
    fail ("xrecord_xdata_array: num_xdata %u", (unsigned)xrec->num_xdata);
  for (i = 0, rb = xrec->xdata; rb; rb = rb->nextrb, i++)
    {
      if (i >= 100 || rb != &xrec->xdata[i] || rb->type != (i % 2 ? 90 : 1)
          || (i % 2 && rb->value.i32 != (int)i)
          || (!(i % 2) && memcmp (rb->value.str.u.data, "str", 4)))
        {
          fail ("xrecord_xdata_array: xdata[%u]", (unsigned)i);
          break;
        }
    }
  if (i != 100)
    fail ("xrecord_xdata_array: %u linked of 100", (unsigned)i);
  if (!numfailed ())
    ok ("xrecord_xdata_array");
  dwg_free (dwg);
  free (dwg);
  return numfailed ();
}

/* dwg_find_table_extname on an incomplete EXTNAMES xdictionary: a trailing
   old name without new name, a NULL dict owner, no itemhandles. */
static int
test_find_table_extname_nulls (void)
{
  Dwg_Data *dwg = dwg_new_Document (R_2000, 0, 0);
  Dwg_Object_DICTIONARY *dict
      = dwg_add_DICTIONARY (dwg, NULL, "ACAD_XREC_ROUNDTRIP", 0);
  Dwg_Object_XRECORD *xrec = dwg_add_XRECORD (dict, "ACAD_XREC_ROUNDTRIP");
  Dwg_Object *layer, *dictobj;
  Dwg_Object_Ref *owner;
  BITCODE_H *items;
  char *ext;
  int err;

  failed = 0;
  dwg_add_XRECORD_string (xrec, 102, 8, "EXTNAMES");
  dwg_add_XRECORD_string (xrec, 1, 1, "0");
  layer = dwg_get_first_object (dwg, DWG_TYPE_LAYER);
  dictobj = dwg_obj_generic_to_object (dict, &err);
  layer->tio.object->xdicobjhandle
      = dwg_add_handleref (dwg, 3, dictobj->handle.value, NULL);
  owner = dictobj->tio.object->ownerhandle;
  dictobj->tio.object->ownerhandle
      = dwg_add_handleref (dwg, 4, layer->handle.value, NULL);
  ext = dwg_find_table_extname (dwg, layer);
  if (ext)
    {
      fail ("find_table_extname: no new name, got %s", ext);
      free (ext);
    }
  items = dict->itemhandles;
  dict->itemhandles = NULL;
  if (dwg_find_table_extname (dwg, layer))
    fail ("find_table_extname: no itemhandles");
  dict->itemhandles = items;
  dictobj->tio.object->ownerhandle = NULL;
  if (dwg_find_table_extname (dwg, layer))
    fail ("find_table_extname: no owner");
  dictobj->tio.object->ownerhandle = owner;
  if (!numfailed ())
    ok ("find_table_extname_nulls");
  dwg_free (dwg);
  free (dwg);
  return numfailed ();
}

/* A stale or imported __iterator past num_owned must not index past the
   r2004+ vertex array, and get_first_owned_subentity restarts it. */
static int
test_owned_subentity_iterator (void)
{
  const dwg_point_2d pts[] = { { 1, 2 }, { 3, 4 } };
  Dwg_Data *dwg = dwg_new_Document (R_2000, 0, 0);
  Dwg_Object_BLOCK_HEADER *ms
      = dwg_model_space_object (dwg)->tio.object->tio.BLOCK_HEADER;
  Dwg_Entity_POLYLINE_2D *pl = dwg_add_POLYLINE_2D (ms, 2, pts);
  Dwg_Object *plobj, *first, *next;
  int err;

  failed = 0;
  plobj = dwg_obj_generic_to_object (pl, &err);
  dwg->header.version = R_2004;
  if (!pl->vertex || pl->num_owned != 2)
    fail ("owned_subentity_iterator: no vertex array");
  else
    {
      plobj->tio.entity->__iterator = 5;
      first = get_first_owned_subentity (plobj);
      next = get_next_owned_subentity (plobj, first);
      if (!first || !next || next == first)
        fail ("owned_subentity_iterator: first not reset");
      plobj->tio.entity->__iterator = 5;
      if (get_next_owned_subentity (plobj, first))
        fail ("owned_subentity_iterator: past num_owned");
    }
  if (!numfailed ())
    ok ("owned_subentity_iterator");
  dwg->header.version = R_2000;
  dwg_free (dwg);
  free (dwg);
  return numfailed ();
}

/* Thumbnail header sizes whose 32-bit sum wraps must not move the image
   offset back into the buffer: they exceed it. */
static int
test_bmp_header_size_wrap (void)
{
  unsigned char buf[64] = {
    40, 0, 0, 0,                            // overall size
    3,                                      // num_headers
    1,  0, 0, 0, 0, 0xf0, 0xff, 0xff, 0xff, // header
    1,  0, 0, 0, 0, 0x20, 0,    0,    0,    // header
    6,  0, 0, 0, 0, 4,    0,    0,    0,    // PNG of 4
  };
  Dwg_Data dwg;
  BITCODE_RL size = 0;
  BITCODE_RC type = 0;

  failed = 0;
  memset (&dwg, 0, sizeof (dwg));
  dwg.header.version = dwg.header.from_version = R_2000;
  dwg.thumbnail.chain = buf;
  dwg.thumbnail.size = sizeof (buf);
  if (dwg_bmp (&dwg, &size, &type))
    fail ("bmp_header_size_wrap: accepted header sizes > thumbnail");
  else
    ok ("bmp_header_size_wrap");
  return numfailed ();
}

/* An empty underlay filename: split_filepath must not copy basename's "."
   into the 1-byte copy. Checked by valgrind. */
static int
test_pdfunderlay_empty_filename (void)
{
  const dwg_point_3d pt = { 0, 0, 0 };
  Dwg_Data *dwg = dwg_new_Document (R_2000, 0, 0);
  Dwg_Object_BLOCK_HEADER *ms
      = dwg_model_space_object (dwg)->tio.object->tio.BLOCK_HEADER;

  failed = 0;
  dwg_add_PDFUNDERLAY (ms, "", &pt, 1.0, 0.0);
  ok ("pdfunderlay_empty_filename");
  dwg_free (dwg);
  free (dwg);
  return numfailed ();
}

/* GH #1137: the error API of the add functions. */
static int handler_errors, handler_warnings;
static char handler_msg[256];
static void
count_messages (const int is_warning, const char *restrict msg, void *userdata)
{
  if (is_warning)
    handler_warnings++;
  else
    handler_errors++;
  snprintf (handler_msg, sizeof (handler_msg), "%s", msg);
  *(int *)userdata += 1;
}

static int
test_add_api_errors (void)
{
  const dwg_point_3d pt = { 0, 0, 0 };
  const dwg_point_3d nan_pt = { (double)NAN, 0, 0 };
  Dwg_Data *dwg = dwg_new_Document (R_12, 0, 0);
  Dwg_Object_BLOCK_HEADER *ms;
  int calls = 0;
  const int lvl = loglevel;

  failed = 0;
  if (strcmp (dwg_errstr (DWG_ERR_WRONGCRC | DWG_ERR_IOERROR),
              "WRONGCRC IOERROR")
      || *dwg_errstr (0)
      || strcmp (dwg_errstr (0x3fff),
                 "WRONGCRC NOTYETSUPPORTED UNHANDLEDCLASS INVALIDTYPE "
                 "INVALIDHANDLE INVALIDEED VALUEOUTOFBOUNDS CLASSESNOTFOUND "
                 "SECTIONNOTFOUND PAGENOTFOUND INTERNALERROR INVALIDDWG "
                 "IOERROR OUTOFMEM"))
    fail ("dwg_errstr: \"%s\"",
          dwg_errstr (DWG_ERR_WRONGCRC | DWG_ERR_IOERROR));
  else
    ok ("dwg_errstr");
  if (!dwg)
    {
      fail ("add_api_errors: no document");
      return numfailed ();
    }
  ms = dwg_model_space_object (dwg)->tio.object->tio.BLOCK_HEADER;
  if (dwg_last_error (dwg) || dwg_last_errmsg (dwg))
    fail ("add_api_errors: new document has error %d %s", dwg_last_error (dwg),
          dwg_last_errmsg (dwg));

  // an entity invalid for the version
  if (dwg_add_3DSOLID (ms, ""))
    fail ("add_api_errors: 3DSOLID added to r12");
  else if (dwg_last_error (dwg) != DWG_ERR_INVALIDTYPE
           || !dwg_last_errmsg (dwg)
           || strcmp (dwg_last_errmsg (dwg), "Invalid entity _3DSOLID <r13"))
    fail ("add_api_errors: 3DSOLID error %d \"%s\"", dwg_last_error (dwg),
          dwg_last_errmsg (dwg));
  else
    ok ("add_api_errors: %s \"%s\"", dwg_errstr (dwg_last_error (dwg)),
        dwg_last_errmsg (dwg));

  // a successful add keeps it
  if (!dwg_add_LINE (ms, &pt, &pt) || !dwg_last_error (dwg))
    fail ("add_api_errors: LINE cleared the error");
  dwg_clear_error (dwg);
  if (dwg_last_error (dwg) || dwg_last_errmsg (dwg))
    fail ("add_api_errors: dwg_clear_error");

  // an invalid argument
  if (dwg_add_LINE (ms, &nan_pt, &pt)
      || dwg_last_error (dwg) != DWG_ERR_VALUEOUTOFBOUNDS
      || strcmp (dwg_last_errmsg (dwg), "Invalid start_pt: NaN"))
    fail ("add_api_errors: NaN LINE error %d \"%s\"", dwg_last_error (dwg),
          dwg_last_errmsg (dwg));
  else
    ok ("add_api_errors: %s \"%s\"", dwg_errstr (dwg_last_error (dwg)),
        dwg_last_errmsg (dwg));

  // a wrong owner, and the error handler, regardless of the loglevel
  loglevel = 0;
  handler_errors = handler_warnings = 0;
  dwg_set_error_handler (count_messages, &calls);
  if (dwg_add_LINE (
          (Dwg_Object_BLOCK_HEADER *)dwg_get_first_object (dwg, DWG_TYPE_LAYER)
              ->tio.object->tio.LAYER,
          &pt, &pt)
      || dwg_last_error (dwg) != DWG_ERR_INVALIDTYPE)
    fail ("add_api_errors: LINE to LAYER error %d \"%s\"",
          dwg_last_error (dwg), dwg_last_errmsg (dwg));
  else if (calls != 1 || handler_errors != 1 || handler_warnings
           || strcmp (handler_msg, dwg_last_errmsg (dwg))
           || strcmp (handler_msg, "Entity LINE can not be added to LAYER"))
    fail ("add_api_errors: handler %d %d \"%s\"", handler_errors,
          handler_warnings, handler_msg);
  else
    ok ("add_api_errors: handler \"%s\"", handler_msg);
  dwg_set_error_handler (NULL, NULL);
  loglevel = lvl;

  dwg_free (dwg);
  if (dwg_last_error (dwg) || dwg_last_errmsg (dwg))
    fail ("add_api_errors: dwg_free kept the error");
  free (dwg);
  return numfailed ();
}

#ifndef DISABLE_DXF
/* A LEADER with a num_points but no points, as imported from a DXF with
   76 and without 10/20/30, is written without its points. */
static int
test_dxf_leader_no_points (void)
{
  const dwg_point_3d pts[] = { { 0.0, 0.0, 0.0 }, { 1.0, 1.0, 0.0 } };
  Dwg_Data *dwg = dwg_new_Document (R_2000, 0, 0);
  Dwg_Entity_LEADER *_obj = NULL;
  Bit_Chain dat = { 0 };
  char line[128];
  int error, leaders = 0;
  const int lvl = loglevel;

  failed = 0;
  if (dwg)
    _obj = dwg_add_LEADER (
        dwg_model_space_object (dwg)->tio.object->tio.BLOCK_HEADER, 2, pts,
        NULL, 0);
  dat.fh = tmpfile ();
  if (!_obj || !dat.fh)
    fail ("dxf_leader_no_points: cannot create LEADER");
  else
    {
      free (_obj->points);
      _obj->points = NULL;
      _obj->num_points = 5;
      dat.version = dat.from_version = R_2000;
      dat.opts = dwg->opts;
      error = dwg_write_dxf (&dat, dwg);
      loglevel = lvl;
      rewind (dat.fh);
      while (fgets (line, sizeof (line), dat.fh))
        if (!strcmp (line, "LEADER\n") || !strcmp (line, "LEADER\r\n"))
          leaders++;
      if (error >= DWG_ERR_CRITICAL || leaders != 1)
        fail ("dxf_leader_no_points: error 0x%x, %d LEADER", error, leaders);
      else
        ok ("dxf_leader_no_points: LEADER without points");
    }
  if (dat.fh)
    fclose (dat.fh);
  if (dwg)
    {
      dwg_free (dwg);
      free (dwg);
    }
  return numfailed ();
}

/* The writers select the struct of an object by its fixedtype. The type of
   an imported pre-R13 entity may name another one: a POINT with the type
   of a BLOCK as the block_entity of a BLOCK_HEADER. */
static int
test_dxf_block_entity_fixedtype (void)
{
  const dwg_point_3d pt = { 1.0, 2.0, 0.0 };
  Dwg_Data *dwg = dwg_new_Document (R_2000, 0, 0);
  Dwg_Object_BLOCK_HEADER *hdr = NULL;
  Dwg_Entity_POINT *point = NULL;
  Dwg_Object *obj = NULL;
  int error, k, names = 0;
  const int lvl = loglevel;

  failed = 0;
  if (dwg)
    hdr = dwg_add_BLOCK_HEADER (dwg, "BLK");
  if (hdr)
    {
      dwg_add_BLOCK (hdr, "BLK");
      point = dwg_add_POINT (hdr, &pt);
      dwg_add_ENDBLK (hdr);
    }
  if (point)
    obj = dwg_ent_generic_to_object (point, &error);
  if (!obj)
    fail ("dxf_block_entity_fixedtype: cannot create the block");
  else
    {
      for (k = 0; k < 2; k++)
        {
          Bit_Chain dat = { 0 };
          char line[128];
          obj->type = DWG_TYPE_BLOCK;
          hdr->block_entity
              = dwg_add_handleref (dwg, 3, obj->handle.value, NULL);
          dat.fh = tmpfile ();
          if (!dat.fh)
            {
              fail ("dxf_block_entity_fixedtype: tmpfile");
              break;
            }
          dat.version = dat.from_version = R_2000;
          dat.opts = dwg->opts;
          error = k ? dwg_write_dxfb (&dat, dwg) : dwg_write_dxf (&dat, dwg);
          loglevel = lvl;
          rewind (dat.fh);
          names = 0;
          while (fgets (line, sizeof (line), dat.fh))
            if (!k && !strncmp (line, "BLK", 3))
              names++;
          fclose (dat.fh);
          if (error >= DWG_ERR_CRITICAL || (!k && !names))
            fail ("dxf_block_entity_fixedtype: %s error 0x%x, %d names",
                  k ? "DXFB" : "DXF", error, names);
          else
            ok ("dxf_block_entity_fixedtype: %s", k ? "DXFB" : "DXF");
        }
    }
  if (dwg)
    {
      dwg_free (dwg);
      free (dwg);
    }
  return numfailed ();
}
#endif

#ifndef DISABLE_JSON
// Import an inline JSON text into dwg (zeroed here).
static int
json_import_text (const char *json, Dwg_Data *dwg)
{
  Bit_Chain dat;
  int error;
  memset (dwg, 0, sizeof (Dwg_Data));
  memset (&dat, 0, sizeof (dat));
  dat.chain = (unsigned char *)strdup (json);
  dat.size = strlen (json);
  error = dwg_read_json (&dat, dwg);
  free (dat.chain);
  return error;
}

// "parent", "dwg" and a non-array "eed" are not owned by the object fields:
// they are ignored, not freed (CWE-416, CWE-763).
static int
test_json_back_pointers (void)
{
  Dwg_Data dwg;
  Dwg_Object *obj;
  int error;
  static const char json[]
      = "{\"created_by\":\"add_test\",\"FILEHEADER\":{\"version\":\"AC1015\"},"
        "\"OBJECTS\":[{\"entity\":\"LINE\",\"index\":0,\"type\":19,"
        "\"handle\":[0,1,20],\"parent\":0,\"dwg\":0,"
        "\"eed\":[{\"size\":2,\"handle\":[5,1,18],\"code\":70,\"value\":1}],"
        "\"eed\":0,\"ltype_scale\":2.0}]}";

  failed = 0;
  error = json_import_text (json, &dwg);
  if (error >= DWG_ERR_CRITICAL)
    fail ("json_back_pointers: dwg_read_json failed with 0x%x", error);
  obj = first_object (&dwg, DWG_TYPE_LINE);
  if (!obj)
    fail ("json_back_pointers: no LINE");
  else if (obj->tio.entity->dwg != &dwg
           || obj->tio.entity->tio.LINE->parent != obj->tio.entity
           || obj->tio.entity->ltype_scale != 2.0
           || (obj->tio.entity->num_eed && !obj->tio.entity->eed))
    fail ("json_back_pointers: parent, dwg or eed overwritten");
  else
    ok ("json_back_pointers: parent, dwg and eed kept");
  dwg_free (&dwg);
  return numfailed ();
}

// TABLE cells must cover num_rows * num_cols (CWE-125, CWE-590).
static int
test_json_table_cells_import (void)
{
  Dwg_Data dwg;
  Dwg_Object *obj;
  int error;
  static const char json[]
      = "{\"created_by\":\"add_test\",\"FILEHEADER\":{\"version\":\"AC1015\"},"
        "\"OBJECTS\":[{\"entity\":\"TABLE\",\"index\":0,\"type\":500,"
        "\"handle\":[0,1,32],\"cells\":[{},{},{}],"
        "\"col_widths\":[1.0,1.0],\"row_heights\":[1.0,1.0,1.0,1.0]}]}";

  failed = 0;
  error = json_import_text (json, &dwg);
  if (error >= DWG_ERR_CRITICAL)
    fail ("json_table_cells: dwg_read_json failed with 0x%x", error);
  obj = first_object (&dwg, DWG_TYPE_TABLE);
  if (!obj)
    fail ("json_table_cells: no TABLE");
  else
    {
      Dwg_Entity_TABLE *_obj = obj->tio.entity->tio.TABLE;
      if (_obj->num_cols != 2 || _obj->num_rows != 1 || _obj->num_cells != 3)
        fail ("json_table_cells: %u rows * %u cols for %lu cells",
              (unsigned)_obj->num_rows, (unsigned)_obj->num_cols,
              _obj->num_cells);
      else
        ok ("json_table_cells: rows clamped to the cells");
    }
  dwg_free (&dwg);
  return numfailed ();
}

// An EED item without a value has no data: the writers would read the
// code's payload past it (CWE-125).
static int
test_json_eed_no_value (void)
{
  Dwg_Data dwg;
  Dwg_Object *obj;
  int error;
  static const char json[]
      = "{\"created_by\":\"add_test\",\"FILEHEADER\":{\"version\":\"AC1015\"},"
        "\"OBJECTS\":[{\"entity\":\"LINE\",\"index\":0,\"type\":19,"
        "\"handle\":[0,1,20],"
        "\"eed\":[{\"size\":8,\"handle\":[5,1,18],\"code\":10},"
        "{\"code\":70,\"value\":1,\"code\":10}]}]}";

  failed = 0;
  error = json_import_text (json, &dwg);
  if (error >= DWG_ERR_CRITICAL)
    fail ("json_eed_no_value: dwg_read_json failed with 0x%x", error);
  obj = first_object (&dwg, DWG_TYPE_LINE);
  if (!obj || obj->tio.entity->num_eed != 2)
    fail ("json_eed_no_value: no LINE with 2 eed");
  else if (obj->tio.entity->eed[0].data)
    fail ("json_eed_no_value: eed[0].data without a value");
  else if (!obj->tio.entity->eed[1].data
           || obj->tio.entity->eed[1].data->code != 70)
    fail ("json_eed_no_value: eed[1].code repeated");
  else
    ok ("json_eed_no_value: no data without a value");
  dwg_free (&dwg);
  return numfailed ();
}

// 3DSOLID block_size[] is derived from encr_sat_data[], never read from
// JSON (CWE-126).
static int
test_json_3dsolid_block_size_import (void)
{
  Dwg_Data dwg;
  Dwg_Object *obj;
  int error;
  static const char json[]
      = "{\"created_by\":\"add_test\",\"FILEHEADER\":{\"version\":\"AC1015\"},"
        "\"OBJECTS\":[{\"entity\":\"3DSOLID\",\"index\":0,\"type\":38,"
        "\"handle\":[0,1,32],\"acis_empty\":0,\"version\":1,"
        "\"encr_sat_data\":[\"41\"],\"block_size\":[100000,0]}]}";

  failed = 0;
  error = json_import_text (json, &dwg);
  if (error >= DWG_ERR_CRITICAL)
    fail ("json_3dsolid_block_size: dwg_read_json failed with 0x%x", error);
  obj = first_object (&dwg, DWG_TYPE__3DSOLID);
  if (!obj)
    fail ("json_3dsolid_block_size: no 3DSOLID");
  else
    {
      Dwg_Entity__3DSOLID *_obj = obj->tio.entity->tio._3DSOLID;
      if (_obj->num_blocks != 1 || !_obj->block_size
          || _obj->block_size[0] != 1)
        fail ("json_3dsolid_block_size: block_size[0] %u for 1 byte",
              _obj->block_size ? (unsigned)_obj->block_size[0] : 0U);
      else
        ok ("json_3dsolid_block_size: block_size from encr_sat_data");
    }
  dwg_free (&dwg);
  return numfailed ();
}

// A version 2 acis_data after encr_sat_data [] keeps encr_sat_data[] at
// num_blocks + 1 entries (CWE-125).
static int
test_json_3dsolid_sab_blocks (void)
{
  Dwg_Data dwg;
  Dwg_Object *obj;
  int error;
  static const char json[]
      = "{\"created_by\":\"add_test\",\"FILEHEADER\":{\"version\":\"AC1032\"},"
        "\"OBJECTS\":[{\"entity\":\"3DSOLID\",\"index\":0,\"type\":38,"
        "\"handle\":[0,1,32],\"acis_empty\":0,\"encr_sat_data\":[],"
        "\"version\":2,\"acis_data\":[\"ACIS BinaryFile\",\"41424344\"]}]}";

  failed = 0;
  error = json_import_text (json, &dwg);
  if (error >= DWG_ERR_CRITICAL)
    fail ("json_3dsolid_sab_blocks: dwg_read_json failed with 0x%x", error);
  obj = first_object (&dwg, DWG_TYPE__3DSOLID);
  if (!obj)
    fail ("json_3dsolid_sab_blocks: no 3DSOLID");
  else
    {
      Dwg_Entity__3DSOLID *_obj = obj->tio.entity->tio._3DSOLID;
      if (_obj->num_blocks != 1 || !_obj->encr_sat_data
          || _obj->encr_sat_data[1] || !_obj->block_size
          || _obj->block_size[1])
        fail ("json_3dsolid_sab_blocks: encr_sat_data[] and block_size[] "
              "not num_blocks + 1");
      else
        ok ("json_3dsolid_sab_blocks: num_blocks + 1 entries");
    }
  dwg_free (&dwg);
  return numfailed ();
}

// Fixed 4x4 matrices are allocated with 16 elements, as the specs walk
// them, also from a shorter JSON array (CWE-125).
static int
test_json_fixed_matrix (void)
{
  Dwg_Data dwg;
  Dwg_Object *obj;
  int error;
  static const char json[]
      = "{\"created_by\":\"add_test\",\"FILEHEADER\":{\"version\":\"AC1018\"},"
        "\"OBJECTS\":[{\"object\":\"ACSH_BOX_CLASS\",\"index\":0,"
        "\"type\":500,\"handle\":[0,1,1],"
        "\"history_node\":{\"trans\":[1.0]}}]}";

  failed = 0;
  error = json_import_text (json, &dwg);
  if (error >= DWG_ERR_CRITICAL)
    fail ("json_fixed_matrix: dwg_read_json failed with 0x%x", error);
  obj = first_object (&dwg, DWG_TYPE_ACSH_BOX_CLASS);
  if (!obj)
    fail ("json_fixed_matrix: no ACSH_BOX_CLASS");
  else
    {
      Dwg_Object_ACSH_BOX_CLASS *_obj = obj->tio.object->tio.ACSH_BOX_CLASS;
      BITCODE_BD *trans = _obj->history_node.trans;
      if (!trans || trans[0] != 1.0 || trans[15] != 0.0)
        fail ("json_fixed_matrix: history_node.trans");
      else
        ok ("json_fixed_matrix: history_node.trans has 16 elements");
    }
  dwg_free (&dwg);
  return numfailed ();
}

// Invalid hex stops the decoding: the rest of the buffer is zero-filled,
// not uninitialized heap (CWE-908).
static int
test_json_invalid_hex (void)
{
  Dwg_Data dwg;
  Dwg_Object *obj;
  int error;
  static const char json[]
      = "{\"created_by\":\"add_test\",\"FILEHEADER\":{\"version\":\"AC1015\"},"
        "\"OBJECTS\":[{\"entity\":\"LINE\",\"index\":0,\"type\":19,"
        "\"handle\":[0,1,20],\"preview\":\"ZZ4142434445464748\"}]}";

  failed = 0;
  error = json_import_text (json, &dwg);
  if (error >= DWG_ERR_CRITICAL)
    fail ("json_invalid_hex: dwg_read_json failed with 0x%x", error);
  obj = first_object (&dwg, DWG_TYPE_LINE);
  if (!obj)
    fail ("json_invalid_hex: no LINE");
  else
    {
      // Builds with NDEBUG decode without checks: ZZ gives 0 there and the
      // rest is decoded. Either way no byte is left uninitialized.
      static const unsigned char decoded[]
          = { 0, 0x41, 0x42, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48 };
      Dwg_Object_Entity *ent = obj->tio.entity;
      unsigned sum = 0;
      if (ent->preview)
        for (BITCODE_BLL k = 0; k < ent->preview_size; k++)
          sum |= ent->preview[k];
      if (!sum)
        ok ("json_invalid_hex: preview zero-filled");
      else if (ent->preview_size == sizeof (decoded)
               && !memcmp (ent->preview, decoded, sizeof (decoded)))
        ok ("json_invalid_hex: preview decoded without checks");
      else
        fail ("json_invalid_hex: preview neither zero-filled nor decoded");
    }
  dwg_free (&dwg);
  return numfailed ();
}

// Internal bookkeeping fields such as __iterator are not imported.
static int
test_json_internal_keys (void)
{
  Dwg_Data dwg;
  Dwg_Object *obj;
  int error;
  static const char json[]
      = "{\"created_by\":\"add_test\",\"FILEHEADER\":{\"version\":\"AC1015\"},"
        "\"OBJECTS\":[{\"entity\":\"LINE\",\"index\":0,\"type\":19,"
        "\"handle\":[0,1,20],\"__iterator\":4000000000}]}";

  failed = 0;
  error = json_import_text (json, &dwg);
  if (error >= DWG_ERR_CRITICAL)
    fail ("json_internal_keys: dwg_read_json failed with 0x%x", error);
  obj = first_object (&dwg, DWG_TYPE_LINE);
  if (!obj)
    fail ("json_internal_keys: no LINE");
  else if (obj->tio.entity->__iterator)
    fail ("json_internal_keys: __iterator imported");
  else
    ok ("json_internal_keys: __iterator ignored");
  dwg_free (&dwg);
  return numfailed ();
}

// LTYPE strings_area_size is the size of the imported strings_area
// buffer, not a JSON value (CWE-126).
static int
test_json_ltype_strings_area (void)
{
  Dwg_Data dwg;
  Dwg_Object *obj;
  int error;
  static const char json[]
      = "{\"created_by\":\"add_test\",\"FILEHEADER\":{\"version\":\"AC1018\"},"
        "\"OBJECTS\":[{\"object\":\"LTYPE\",\"index\":0,\"type\":57,"
        "\"handle\":[0,1,20],\"strings_area\":\"41420043\","
        "\"strings_area_size\":512}]}";

  failed = 0;
  error = json_import_text (json, &dwg);
  if (error >= DWG_ERR_CRITICAL)
    fail ("json_ltype_strings_area: dwg_read_json failed with 0x%x", error);
  obj = first_object (&dwg, DWG_TYPE_LTYPE);
  if (!obj)
    fail ("json_ltype_strings_area: no LTYPE");
  else
    {
      Dwg_Object_LTYPE *_obj = obj->tio.object->tio.LTYPE;
      if (_obj->strings_area_size != 256 || !_obj->strings_area
          || _obj->strings_area[4] || _obj->strings_area[255])
        fail ("json_ltype_strings_area: strings_area_size %u",
              (unsigned)_obj->strings_area_size);
      else
        ok ("json_ltype_strings_area: strings_area_size 256");
    }
  dwg_free (&dwg);
  return numfailed ();
}

// SPATIAL_INDEX tree_size and binary_size are the sizes of the imported
// buffers, whatever the key order (CWE-125).
static int
test_json_spatial_index_sizes (void)
{
  Dwg_Data dwg;
  Dwg_Object *obj;
  int error;
  static const char json[]
      = "{\"created_by\":\"add_test\",\"FILEHEADER\":{\"version\":\"AC1015\"},"
        "\"OBJECTS\":[{\"object\":\"SPATIAL_INDEX\",\"index\":0,"
        "\"type\":500,\"handle\":[0,1,20],\"tree_size\":1000,"
        "\"tree_data\":\"4142\",\"binary_data\":\"41\","
        "\"binary_size\":200}]}";

  failed = 0;
  error = json_import_text (json, &dwg);
  if (error >= DWG_ERR_CRITICAL)
    fail ("json_spatial_index_sizes: dwg_read_json failed with 0x%x", error);
  obj = first_object (&dwg, DWG_TYPE_SPATIAL_INDEX);
  if (!obj)
    fail ("json_spatial_index_sizes: no SPATIAL_INDEX");
  else
    {
      Dwg_Object_SPATIAL_INDEX *_obj = obj->tio.object->tio.SPATIAL_INDEX;
      if (_obj->tree_size != 2 || _obj->binary_size != 1)
        fail ("json_spatial_index_sizes: tree_size %u, binary_size %u",
              (unsigned)_obj->tree_size, (unsigned)_obj->binary_size);
      else
        ok ("json_spatial_index_sizes: sizes of the buffers");
    }
  dwg_free (&dwg);
  return numfailed ();
}

// An AcDs record size never exceeds its data, and a repeated AcDs section
// does not change num_segidx (CWE-130, CWE-125).
static int
test_json_acds_sizes (void)
{
  Dwg_Data dwg;
  int error;
  static const char json[]
      = "{\"created_by\":\"add_test\",\"FILEHEADER\":{\"version\":\"AC1032\"},"
        "\"AcDs\":{\"segments\":[{}],"
        "\"records\":[{\"data\":\"AA\",\"size\":1000000}]},"
        "\"AcDs\":{\"segidx\":[{},{},{},{}]}}";

  failed = 0;
  error = json_import_text (json, &dwg);
  if (error >= DWG_ERR_CRITICAL)
    fail ("json_acds_sizes: dwg_read_json failed with 0x%x", error);
  if (dwg.acds.num_records != 1 || !dwg.acds.records
      || dwg.acds.records[0].size != 1)
    fail ("json_acds_sizes: record size %u for 1 byte",
          dwg.acds.records ? (unsigned)dwg.acds.records[0].size : 0U);
  else if (dwg.acds.num_segidx > 1)
    fail ("json_acds_sizes: num_segidx %u for 1 segment",
          (unsigned)dwg.acds.num_segidx);
  else
    ok ("json_acds_sizes: record size and num_segidx bounded");
  dwg_free (&dwg);
  return numfailed ();
}

// An invalid point is skipped: the field keeps its value, and the next
// keys are read (CWE-457).
static int
test_json_invalid_point (void)
{
  Dwg_Data dwg;
  Dwg_Object *obj;
  int error;
  static const char json[]
      = "{\"created_by\":\"add_test\",\"FILEHEADER\":{\"version\":\"AC1015\"},"
        "\"OBJECTS\":[{\"entity\":\"LINE\",\"index\":0,\"type\":19,"
        "\"handle\":[0,1,20],\"start\":[1.0],\"end\":[2.0,3.0,4.0]}]}";

  failed = 0;
  error = json_import_text (json, &dwg);
  if (error >= DWG_ERR_CRITICAL)
    fail ("json_invalid_point: dwg_read_json failed with 0x%x", error);
  obj = first_object (&dwg, DWG_TYPE_LINE);
  if (!obj)
    fail ("json_invalid_point: no LINE");
  else
    {
      Dwg_Entity_LINE *_obj = obj->tio.entity->tio.LINE;
      if (_obj->start.x != 0.0 || _obj->start.y != 0.0 || _obj->start.z != 0.0
          || _obj->end.x != 2.0 || _obj->end.z != 4.0)
        fail ("json_invalid_point: start (%f, %f, %f) end (%f, %f, %f)",
              _obj->start.x, _obj->start.y, _obj->start.z, _obj->end.x,
              _obj->end.y, _obj->end.z);
      else
        ok ("json_invalid_point: invalid start skipped");
    }
  dwg_free (&dwg);
  return numfailed ();
}
#endif

int
main (int argc, char *argv[])
{
  int error = 0;
  char *trace = getenv ("LIBREDWG_TRACE");    // read_dwg
  char *debugenv = getenv ("LIBREDWG_DEBUG"); // keep files
  int dxf = 0;
  loglevel = is_make_silent () ? 0 : 2; // print ok

  if (trace)
    tracelevel = atoi (trace);
  else
    tracelevel = 0;
  if (debugenv) // -1 for all, 0 for none, 12 for ATTRIB only
    debug = atoi (debugenv);
  else
    debug = 0;

#if !defined(_WIN32) && !defined(DISABLE_DXF)
  error = test_viewport_vx_realloc ();
  error += test_mlinestyle_obj_realloc ();
  error += test_mlinestyle_nonfinite_angle ();
  error += test_dxf_file_termination ();
#elif !defined(DISABLE_DXF)
  error = test_viewport_vx_realloc ();
  error += test_mlinestyle_obj_realloc ();
#else
  error = test_mlinestyle_obj_realloc ();
#endif
#ifndef DISABLE_DXF
  error += test_dxf_union_selectors ();
  error += test_dxf_no_header ();
  error += test_dxf_dimstyle_defaults ();
  error += test_dxf_preR13_upconvert ();
  error += test_dxf_preR13_polylines ();
  error += test_dxf_empty_xdata_string ();
  error += test_dxf_xrecord_refs ();
  error += test_dxf_xrecord_payload_groups ();
  error += test_dxf_sat_v1 ();
  error += test_dxf_spline_tolerances ();
  error += test_attrib_lock_flags ();
  error += test_dxf_solid_elevation ();
  error += test_preR13_dxf_blocks_to_r2000 ();
  error += test_preR13_default_extrusion ();
  error += test_preR13_extrusion_opts ();
  error += test_dxf_preR13_minsert ();
  error += test_dxf_inherit_polyline_widths ();
  error += test_lwpolyline_to_preR13 ();
  error += test_r11_to_old_versions ();
  error += test_preR13_dwg_optional_fields ();
  error += test_polyline_3d_to_preR13 ();
  error += test_lwpolyline_to_preR13_dxf ();
  error += test_preR13_dxfb ();
  error += test_dxf_dictionary_empty_item ();
  error += test_preR13_dxf_entities ();
  error += test_preR13_dxf_optional_fields ();
  error += test_preR13_dxf_tables ();
  error += test_utf16_layer_ref ();
  error += test_write_solid_trace_elevation ();
  error += test_dxf_write_file ();
  error += test_incomplete_block_header ();
  error += test_add_polyline_dxf_sequence ();
#  ifndef DISABLE_JSON
  error += test_json_write_file ();
#  endif
  error += test_material_dxf ();
  error += test_object_ref_chunks ();
  error += test_multileader_vertices ();
  error += test_repeat_dxf (R_2_10, 0);
  error += test_repeat_dxf (R_2000, 0);
  error += test_repeat_dxf (R_2000, 1);
  error += test_hatch_many_paths ();
  error += test_dxf_eed_binary ();
  error += test_dxf_integer_padding ();
  error += test_dxf_reused_modelspace_error ();
  error += test_dxf_eval_node_missing_handle ();
  error += test_dxf_oleclient_ownership ();
  error += test_dxf_spline_grouped_weights ();
  error += test_dxf_proxy_entity ();
  error += test_dxf_proxy_from_dxf ("AC1015");
  error += test_dxf_proxy_from_dxf ("AC1032");
  error += test_dxf_fields_in_order ();
  error += test_dxf_proxy_entity_from_dxf ();
  error += test_dxf_geodata_class_version ();
  error += test_find_space_blocks ();
  error += test_model_space_header_ref ();
  error += test_nolinks_entity_links ();
  error += test_dxf_header_angbase ();
  error += test_dxf_low_handles ();
  error += test_dxf_wide_handles ();
  error += test_dxf_color_name ();
  error += test_dxf_color_roundtrip ();
  error += test_dxf_style_flags ();
  error += test_dxf_visualstyle_comment ();
  error += test_dxf_leader_context_points ();
  error += test_dxf_material_filename ("AC1015", R_2000);
  error += test_dxf_material_filename ("AC1021", R_2007);
  error += test_dxf_dropped_viewport ();
  error += test_dxf_no_modelspace ();
  error += test_dxf_read_file_missing ();
  error += test_dxf_pointcloudcolormap_version ();
  error += test_dxf_classes_error ();
  error += test_dxf_classes_incomplete ();
  error += test_dxf_color_name_r2000 ();
  error += test_dxf_dropped_entity_names ();
  error += test_dxf_block_no_block_header ();
  error += test_dxf_polyline_of_previous_dxf ();
#endif
#ifndef DISABLE_JSON
  error += test_json_sab_size ();
  error += test_json_union_selectors ();
  error += test_json_table_cells ();
  error += test_json_3dsolid_block_size ();
  error += test_json_material_gentextures ();
#  ifndef DISABLE_DXF
  error += test_dxfb_proxy_graphics ();
#  endif
  error += test_json_dotted_pointer_keys_struct ();
  error += test_json_dotted_pointer_keys_array ();
  error += test_json_class_types ();
  error += test_json_upconv_acidblockref_owner ();
  error += test_json_upconv_dropped_owner ();
  error += test_tablectrl_get_entry_no_entries ();
  error += test_encrypt_SAT1_short_text ();
  error += test_class_object_type ();
  error += test_pointcloud_clippings ();
  error += test_proxy_graphics ();
  error += test_json_back_pointers ();
  error += test_json_table_cells_import ();
  error += test_json_eed_no_value ();
  error += test_json_3dsolid_block_size_import ();
  error += test_json_3dsolid_sab_blocks ();
  error += test_json_fixed_matrix ();
  error += test_json_invalid_hex ();
  error += test_json_internal_keys ();
  error += test_json_ltype_strings_area ();
  error += test_json_spatial_index_sizes ();
  error += test_json_acds_sizes ();
  error += test_json_invalid_point ();
#endif
  error += test_names ();
  error += test_api_version ();
  error += test_duplicate_handle_r2018 ();
  error += test_add_table_r2018 ();
  error += test_preR13_dwg_as_r2000 ();
  error += test_add_solids_r2018 ();
  error += test_add_underlays_drawobjs (R_2000, "add_underlays_2000.dwg");
  error += test_add_underlays_drawobjs (R_2018, "add_underlays_2018.dwg");
  error += test_add_render (R_2007, "add_render_2007.dwg");
  error += test_add_render (R_2018, "add_render_2018.dwg");
  error += test_add_wipeout_mesh_helix (R_2000, "add_wmh_2000.dwg");
  error += test_add_wipeout_mesh_helix (R_2007, "add_wmh_2007.dwg");
  error += test_add_wipeout_mesh_helix (R_2010, "add_wmh_2010.dwg");
  error += test_add_wipeout_mesh_helix (R_2018, "add_wmh_2018.dwg");
  error += test_add_dynblock_linear ();
  error += test_add_dynblock_visibility ();
  error += test_add_dynblock_insert ();
  error += test_add_dynblock_flip ();
  error += test_add_dynblock_rotation ();
  error += test_add_dynblock_point ();
  error += test_add_dynblock_xy ();
  error += test_add_dynblock_polar ();

#ifndef DISABLE_DXF
  for (; dxf < 2; dxf++)
#endif
    {
      error += test_add (DWG_TYPE_LINE, "add_line_2000", dxf);
      error += test_add (DWG_TYPE_TEXT, "add_text_2000", dxf);
      error += test_add (DWG_TYPE_CIRCLE, "add_circle_2000", dxf);
      error += test_add (DWG_TYPE_ARC, "add_arc_2000", dxf);
      error += test_add (DWG_TYPE_LWPOLYLINE, "add_lwpline_2000", dxf);
      error += test_add (DWG_TYPE_POLYLINE_2D, "add_pl2d_2000", dxf);
      error += test_add (DWG_TYPE_POLYLINE_3D, "add_pl3d_2000", dxf);
      error += test_add (DWG_TYPE_POLYLINE_MESH, "add_pmesh_2000", dxf);
      error += test_add (DWG_TYPE_POLYLINE_PFACE, "add_pface_2000", dxf);
      error += test_add (DWG_TYPE_SPLINE, "add_spline_2000", dxf);
      error += test_add (DWG_TYPE_INSERT, "add_insert_2000", dxf);
      error
          += test_add ((const Dwg_Object_Type)TEMP_XREF, "add_xref_2000", dxf);
      error += test_add (DWG_TYPE_REPEAT, "add_repeat_r210", dxf);
      error += test_add (DWG_TYPE_ENDREP, "add_endrep_r210", dxf);
      error += test_add (DWG_TYPE_MINSERT, "add_minsert_2000", dxf);
      if (debug == cnt || debug == -1)
        error += test_add (DWG_TYPE_ATTRIB, "add_attrib_2000", dxf);
      else
        ok ("skip ATTRIB TODO add_Attribute");
      error += test_add (DWG_TYPE_DIMENSION_ALIGNED, "add_dimali_2000", dxf);
      error += test_add (DWG_TYPE_DIMENSION_ANG2LN, "add_dimang_2000", dxf);
      error += test_add (DWG_TYPE_DIMENSION_ANG3PT, "add_dim3pt_2000", dxf);
      error += test_add (DWG_TYPE_DIMENSION_DIAMETER, "add_dimdia_2000", dxf);
      error += test_add (DWG_TYPE_DIMENSION_ORDINATE, "add_dimord_2000", dxf);
      error += test_add (DWG_TYPE_DIMENSION_RADIUS, "add_dimrad_2000", dxf);
      error += test_add (DWG_TYPE_ARC_DIMENSION, "add_dimarc_2000", dxf);
      error += test_add (DWG_TYPE_DIMENSION_LINEAR, "add_dimlin_2000", dxf);
      error += test_add (DWG_TYPE_POINT, "add_point_2000", dxf);
      error += test_add (DWG_TYPE__3DFACE, "add_3dface_2000", dxf);
      error += test_add (DWG_TYPE__3DLINE, "add_3dline_r9", dxf);
      error += test_add (DWG_TYPE_SOLID, "add_solid_2000", dxf);
      error += test_add (DWG_TYPE_TRACE, "add_trace_2000", dxf);
      error += test_add (DWG_TYPE_SHAPE, "add_shape_2000", dxf);
      error += test_add (DWG_TYPE_VIEWPORT, "add_viewport_2000", dxf);
      error += test_add (DWG_TYPE_ELLIPSE, "add_ellipse_2000", dxf);
      error += test_add (DWG_TYPE_REGION, "add_region_2000", dxf);
      error += test_add (DWG_TYPE_RAY, "add_ray_2000", dxf);
      error += test_add (DWG_TYPE_XLINE, "add_xline_2000", dxf);
      error += test_add (DWG_TYPE_DICTIONARY, "add_dict_2000", dxf);
      error += test_add (DWG_TYPE_DICTIONARYWDFLT, "add_dictwdflt_2000", dxf);
      error += test_add (DWG_TYPE_OLE2FRAME, "add_ole2frame_2000", dxf);
      error += test_add (DWG_TYPE_MTEXT, "add_mtext_2000", dxf);
      error += test_add (DWG_TYPE_LEADER, "add_leader_2000", dxf);
      error += test_add (DWG_TYPE_TOLERANCE, "add_tolerance_2000", dxf);
      error += test_add (DWG_TYPE_MLINESTYLE, "add_mlstyle_2000", dxf);
      error += test_add (DWG_TYPE_MLINE, "add_mline_2000", dxf);
      error += test_add (DWG_TYPE_MLEADERSTYLE, "add_mleaderstyle_2000", dxf);
      error += test_add (DWG_TYPE_MULTILEADER, "add_mleader_2000", dxf);
      error += test_add (DWG_TYPE_DIMSTYLE, "add_dimstyle_2000", dxf);
      error += test_add (DWG_TYPE_UCS, "add_ucs_2000", dxf);
      // error += test_add (DWG_TYPE_VX_TABLE_RECORD, "add_vx_2000", dxf);
      error += test_add (DWG_TYPE_HATCH, "add_hatch_2000", dxf);
      error += test_add (DWG_TYPE_XRECORD, "add_xrecord_2000", dxf);
      error += test_add (DWG_TYPE_VBA_PROJECT, "add_vba_2000", dxf);
      error += test_add (DWG_TYPE_LAYOUT, "add_layout_2000", dxf);
      error += test_add (DWG_TYPE_PLOTSETTINGS, "add_plotsettings_2000", dxf);
      error += test_add (DWG_TYPE_SECTIONOBJECT, "add_section_2000", dxf);
      error += test_add (DWG_TYPE_LIGHT, "add_light_2000", dxf);
      error += test_add (DWG_TYPE_SUN, "add_sun_2000", dxf);
      error += test_add (DWG_TYPE_CAMERA, "add_camera_2000", dxf);
      error += test_add (DWG_TYPE_GEODATA, "add_geodata_2000", dxf);
      error += test_add (DWG_TYPE_MATERIAL, "add_material_2000", dxf);
#ifdef HAVE_DWG_ADD_PDFUNDERLAY
      error += test_add (DWG_TYPE_PDFUNDERLAY, "add_pdfunderlay_2000", dxf);
      error += test_add ((const Dwg_Object_Type)TEMP_PDFDEFINITION1,
                         "add_pdfdef1_2000", dxf);
      error += test_add ((const Dwg_Object_Type)TEMP_PDFDEFINITION2,
                         "add_pdfdef2_2000", dxf);
      error += test_add ((const Dwg_Object_Type)TEMP_PDFDEFINITION3,
                         "add_pdfdef3_2000", dxf);
#endif
#ifdef HAVE_DWG_ADD_LAYER_FILTER
      error += test_add (DWG_TYPE_LAYER_FILTER, "add_layfilt_2000", dxf);
#endif
#ifdef HAVE_DWG_ADD_LAYER_INDEX
      error += test_add (DWG_TYPE_LAYER_INDEX, "add_layidx_2000", dxf);
#endif
#ifdef HAVE_DWG_ADD_SPATIAL_FILTER
      error += test_add (DWG_TYPE_SPATIAL_FILTER, "add_spatialfilt_2000", dxf);
#endif
#ifdef HAVE_DWG_ADD_SPATIAL_INDEX
      error += test_add (DWG_TYPE_SPATIAL_INDEX, "add_spatialidx_2000", dxf);
#endif
      error += test_add (DWG_TYPE_ACSH_TORUS_CLASS, "add_torus_2000", dxf);
      error += test_add (DWG_TYPE_ACSH_SPHERE_CLASS, "add_sphere_2000", dxf);
      error
          += test_add (DWG_TYPE_ACSH_CYLINDER_CLASS, "add_cylinder_2000", dxf);
      error += test_add (DWG_TYPE_ACSH_CONE_CLASS, "add_cone_2000", dxf);
      error += test_add (DWG_TYPE_ACSH_WEDGE_CLASS, "add_wedge_2000", dxf);
      error += test_add (DWG_TYPE_ACSH_BOX_CLASS, "add_box_2000", dxf);
#ifdef HAVE_DWG_ADD_CHAMFER
      error += test_add (DWG_TYPE_ACSH_CHAMFER_CLASS, "add_chamfer_2000", dxf);
#endif
#ifdef HAVE_DWG_ADD_PYRAMID
      error += test_add (DWG_TYPE_ACSH_PYRAMID_CLASS, "add_pyramid_2000", dxf);
#endif
#ifdef HAVE_DWG_ADD_ELLIPTICAL_CONE
      error += test_add ((const Dwg_Object_Type)TEMP_ELLIPTICAL_CONE,
                         "add_ellcone_2000", dxf);
#endif
#ifdef HAVE_DWG_ADD_ELLIPTICAL_CYLINDER
      error += test_add ((const Dwg_Object_Type)TEMP_ELLIPTICAL_CYLINDER,
                         "add_ellcyl_2000", dxf);
#endif
#ifdef HAVE_DWG_ADD_EXTRUDED_SOLID
      error += test_add ((const Dwg_Object_Type)TEMP_EXTRUDED_SOLID,
                         "add_extsolid_2000", dxf);
#endif
#ifdef HAVE_DWG_ADD_EXTRUDED_PATH
      error += test_add ((const Dwg_Object_Type)TEMP_EXTRUDED_PATH,
                         "add_extpath_2000", dxf);
#endif
#ifdef HAVE_DWG_ADD_REVOLVED_SOLID
      error += test_add ((const Dwg_Object_Type)TEMP_REVOLVED_SOLID,
                         "add_revsolid_2000", dxf);
#endif
#ifdef HAVE_DWG_ADD_TABLESTYLE
      error += test_add (DWG_TYPE_TABLESTYLE, "add_tablestyle_2000", dxf);
#endif
#ifdef HAVE_DWG_ADD_TABLE
      error += test_add (DWG_TYPE_TABLE, "add_table_2000", dxf);
#endif
#ifdef HAVE_DWG_ADD_TABLECONTENT
      error += test_add (DWG_TYPE_TABLECONTENT, "add_tablecontent_2000", dxf);
#endif
#ifdef HAVE_DWG_ADD_TABLEGEOMETRY
      error
          += test_add (DWG_TYPE_TABLEGEOMETRY, "add_tablegeometry_2000", dxf);
#endif

      error
          += test_add (DWG_TYPE_WIPEOUTVARIABLES, "add_wipeoutvars_2000", dxf);
      error += test_add (DWG_TYPE_WIPEOUT, "add_wipeout_2000", dxf);
      error += test_add (DWG_TYPE_MESH, "add_mesh_2000", dxf);
      error += test_add (DWG_TYPE_HELIX, "add_helix_2000", dxf);
    }

#ifndef DISABLE_DXF
  error += test_dxf_count_resets ();
  error += test_clip_verts_rect ();
  error += test_dxf_evalexpr_repeated ();
  error += test_dxf_breakdata_repeated ();
  error += test_dxf_hatch_boundary_repeated ();
  error += test_dxf_mleader_breaks ();
  error += test_dxf_truncated_pairs ();
  error += test_dxf_xdata_point_type ();
  error += test_xrecord_xdata_array ();
  error += test_dxf_counts_vs_input ();
  error += test_dxf_ole2frame_empty ();
  error += test_dxf_dictionary_no_name ();
  error += test_dxf_leader_no_points ();
  error += test_dxf_block_entity_fixedtype ();
#endif
  error += test_preR13_negative_table_count ();
  error += test_preR13_preset_r2000 ();
  error += test_owned_entity_vertex_cycle ();
  error += test_get_layers_no_entries ();
  error += test_find_table_extname_nulls ();
  error += test_owned_subentity_iterator ();
  error += test_bmp_header_size_wrap ();
  error += test_pdfunderlay_empty_filename ();
  error += test_add_api_errors ();

  return error;
}
