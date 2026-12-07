/* -*- c -*- */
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
 * acid.spec: the specification of the ACID classes, Inventor drawings.
 * Included by acid.c. The structs are in dwg-acid.h.
 *
 * reverse engineered by Reini Urban, with the help of ghidra and Fable 5
 *
 * Only seen with r2013 DWGs, where the strings and handles are in their own
 * streams. The handles are read in the order of the Inventor drawing
 * enabler.
 */

/* Most items have their data only in the handle or string stream, so the
   count is checked against the stream with the smallest part of an item. */
#ifdef IS_DECODER
#  define ACID_CHKCOUNT(num, minbits, stream)                                 \
    if ((int64_t)_obj->num * (minbits) > AVAIL_BITS (stream))                 \
      {                                                                       \
        LOG_ERROR ("Invalid %s." #num " %lu", SAFEDXFNAME,                    \
                   (unsigned long)_obj->num);                                 \
        _obj->num = 0;                                                        \
        return DWG_ERR_VALUEOUTOFBOUNDS;                                      \
      }
#else
#  define ACID_CHKCOUNT(num, minbits, stream)
#endif

/* AcIdVersion, the IDW_VERSION of the NOD. The enabler always writes 1 */
DWG_OBJECT (ACIDVERSION)
  SUBCLASS (AcIdVersion);
  FIELD_BL (version, 0);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

/* AcIdInternalVersion, the IDW_INTERNAL_VERSION of the NOD */
DWG_OBJECT (ACIDINTERNALVERSION)
  SUBCLASS (AcIdInternalVersion);
  FIELD_BL (version, 0);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

/* AcIdStream, in the dictionaries below the IDW_DICT_ROOT of the NOD */
DWG_OBJECT (ACIDSTREAM)
  SUBCLASS (AcIdStream);
  FIELD_BL (class_version, 90);
  FIELD_BL (data_size, 90);
  FIELD_BINARY (data, FIELD_VALUE (data_size), 310);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

/* AcIdObjectToNotify, the IDW_NOTIFIER of the NOD */
DWG_OBJECT (ACIDOBJECTTONOTIFY)
  SUBCLASS (AcIdObjectToNotify);
  FIELD_BL (num_objects, 0);
  ACID_CHKCOUNT (num_objects, 2, dat);
  REPEAT_C (num_objects, objects, Dwg_ACIDOBJECTTONOTIFY_object)
  REPEAT_BLOCK
      SUB_FIELD_HANDLE (objects[rcount1], object, 4, 0);
      SUB_FIELD_BL (objects[rcount1], status, 0);
      SET_PARENT_OBJ (objects[rcount1]);
  END_REPEAT_BLOCK
  END_REPEAT (objects);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

/* The key of an entry is in the string stream, its handle in the handle
   stream. The map 3 has only keys. */
#define ACID_MAP_ENTRIES(map, idx, rcount, REPEAT_ENTRIES)                    \
  SUB_FIELD_BL (map, num_entries, 0);                                         \
  if (idx != 3)                                                               \
    {                                                                         \
      ACID_CHKCOUNT (map.num_entries, 8, hdl_dat);                            \
    }                                                                         \
  else                                                                        \
    {                                                                         \
      ACID_CHKCOUNT (map.num_entries, 2, str_dat);                            \
    }                                                                         \
  REPEAT_ENTRIES (map.num_entries, map.entries, Dwg_ACIDMAPPINGS_entry)       \
  REPEAT_BLOCK                                                                \
      SUB_FIELD_T (map.entries[rcount], key, 0);                              \
      if (idx != 3)                                                           \
        {                                                                     \
          SUB_FIELD_HANDLE (map.entries[rcount], ref, 4, 0);                  \
        }                                                                     \
      SET_PARENT_OBJ (map.entries[rcount]);                                   \
  END_REPEAT_BLOCK                                                            \
  END_REPEAT (map.entries);                                                   \
  SET_PARENT_OBJ (map)

/* AcIdMappings, the IDW_MAPPINGS of the NOD */
DWG_OBJECT (ACIDMAPPINGS)
  SUBCLASS (AcIdMappings);
  DECODER { FIELD_VALUE (num_maps) = 9; }
  JSON { FIELD_BL (num_maps, 0); }
  REPEAT (num_maps, maps, Dwg_ACIDMAPPINGS_map)
  REPEAT_BLOCK
      ACID_MAP_ENTRIES (maps[rcount1], rcount1, rcount2, REPEAT2_C);
  END_REPEAT_BLOCK
  END_REPEAT (maps);
  FIELD_BL (num_sheets, 0);
  ACID_CHKCOUNT (num_sheets, 8, hdl_dat);
  REPEAT_C (num_sheets, sheets, Dwg_ACIDMAPPINGS_sheet)
  REPEAT_BLOCK
      SUB_FIELD_BL (sheets[rcount1], flags, 0);
      SUB_FIELD_T (sheets[rcount1], name, 0);
      SUB_FIELD_T (sheets[rcount1], name2, 0);
      DECODER { FIELD_VALUE (sheets[rcount1].num_maps) = 9; }
      JSON { SUB_FIELD_BL (sheets[rcount1], num_maps, 0); }
      REPEAT2 (sheets[rcount1].num_maps, sheets[rcount1].maps, Dwg_ACIDMAPPINGS_map)
      REPEAT_BLOCK
          ACID_MAP_ENTRIES (sheets[rcount1].maps[rcount2], rcount2, rcount3, REPEAT3_C);
      END_REPEAT_BLOCK
      END_REPEAT (sheets[rcount1].maps);
      SUB_FIELD_BL (sheets[rcount1], num_views, 0);
      ACID_CHKCOUNT (sheets[rcount1].num_views, 3, dat);
      REPEAT2_C (sheets[rcount1].num_views, sheets[rcount1].views, Dwg_ACIDMAPPINGS_view)
      REPEAT_BLOCK
          SUB_FIELD_T (sheets[rcount1].views[rcount2], key, 0);
          SUB_FIELD_HANDLE (sheets[rcount1].views[rcount2], insert, 4, 0);
          SUB_FIELD_HANDLE (sheets[rcount1].views[rcount2], blockref, 4, 0);
          SUB_FIELD_B (sheets[rcount1].views[rcount2], flag1, 0);
          SUB_FIELD_B (sheets[rcount1].views[rcount2], has_blockref, 0);
          SUB_FIELD_B (sheets[rcount1].views[rcount2], flag3, 0);
          SET_PARENT_OBJ (sheets[rcount1].views[rcount2]);
      END_REPEAT_BLOCK
      END_REPEAT (sheets[rcount1].views);
      SUB_FIELD_BL (sheets[rcount1], num_subviews, 0);
      ACID_CHKCOUNT (sheets[rcount1].num_subviews, 1, dat);
      REPEAT2_C (sheets[rcount1].num_subviews, sheets[rcount1].subviews, Dwg_ACIDMAPPINGS_subview)
      REPEAT_BLOCK
          SUB_FIELD_T (sheets[rcount1].subviews[rcount2], key, 0);
          SUB_FIELD_HANDLE (sheets[rcount1].subviews[rcount2], blockref, 4, 0);
          SUB_FIELD_B (sheets[rcount1].subviews[rcount2], flag, 0);
          SET_PARENT_OBJ (sheets[rcount1].subviews[rcount2]);
      END_REPEAT_BLOCK
      END_REPEAT (sheets[rcount1].subviews);
      SUB_FIELD_BL (sheets[rcount1], num_unknown, 0);
      SUB_FIELD_T (sheets[rcount1], layer_key, 0);
      SUB_FIELD_HANDLE (sheets[rcount1], layer, 4, 0);
      SET_PARENT_OBJ (sheets[rcount1]);
  END_REPEAT_BLOCK
  END_REPEAT (sheets);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

/* AcIdLineData: 2 points, at least 12 bits */
#define ACID_LINES(num, lines)                                                \
  FIELD_BL (num, 0);                                                          \
  ACID_CHKCOUNT (num, 12, dat);                                               \
  REPEAT_C (num, lines, Dwg_ACIDCOMPLEXENTITY_line)                           \
  REPEAT_BLOCK                                                                \
      SUB_FIELD_3BD (lines[rcount1], start, 0);                               \
      SUB_FIELD_3BD (lines[rcount1], end, 0);                                 \
      SUB_FIELD_HANDLE (lines[rcount1], ref, 4, 0);                           \
      SET_PARENT_OBJ (lines[rcount1]);                                        \
  END_REPEAT_BLOCK                                                            \
  END_REPEAT (lines)

#define ACID_CIRCLES(num, circles)                                            \
  FIELD_BL (num, 0);                                                          \
  ACID_CHKCOUNT (num, 14, dat);                                               \
  REPEAT_C (num, circles, Dwg_ACIDCOMPLEXENTITY_circle)                       \
  REPEAT_BLOCK                                                                \
      SUB_FIELD_3BD (circles[rcount1], center, 0);                            \
      SUB_FIELD_3BD (circles[rcount1], normal, 0);                            \
      SUB_FIELD_BD (circles[rcount1], radius, 0);                             \
      SET_PARENT_OBJ (circles[rcount1]);                                      \
  END_REPEAT_BLOCK                                                            \
  END_REPEAT (circles)

#define ACID_ARCS(num, arcs)                                                  \
  FIELD_BL (num, 0);                                                          \
  ACID_CHKCOUNT (num, 22, dat);                                               \
  REPEAT_C (num, arcs, Dwg_ACIDCOMPLEXENTITY_arc)                             \
  REPEAT_BLOCK                                                                \
      SUB_FIELD_3BD (arcs[rcount1], center, 0);                               \
      SUB_FIELD_3BD (arcs[rcount1], normal, 0);                               \
      SUB_FIELD_BD (arcs[rcount1], radius, 0);                                \
      SUB_FIELD_3BD (arcs[rcount1], ref_vector, 0);                           \
      SUB_FIELD_BD (arcs[rcount1], angle, 0);                                 \
      SET_PARENT_OBJ (arcs[rcount1]);                                         \
  END_REPEAT_BLOCK                                                            \
  END_REPEAT (arcs)

/* AcIdComplexEntity: three lists of logical curves, and three of the
   graphical curves, their drawn segments */
DWG_ENTITY (ACIDCOMPLEXENTITY)
  SUBCLASS (AcIdComplexEntity);
  ACID_LINES (num_logical_lines, logical_lines);
  ACID_CIRCLES (num_logical_circles, logical_circles);
  ACID_ARCS (num_logical_arcs, logical_arcs);
  ACID_LINES (num_graphical_lines, graphical_lines);
  ACID_CIRCLES (num_graphical_circles, graphical_circles);
  ACID_ARCS (num_graphical_arcs, graphical_arcs);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

/* AcIdViewArc, AcIdViewCircle, AcIdViewEllipse, AcIdViewLine and
   AcIdViewSpline: only the common entity data and the viewport, without the
   geometry of their AcDbCurve parent. No DXF groups. */
DWG_ENTITY (ACIDVIEWARC)
  SUBCLASS (AcIdViewArc);
  COMMON_ENTITY_HANDLE_DATA;
  FIELD_HANDLE (viewport, 4, 0);
DWG_ENTITY_END

DWG_ENTITY (ACIDVIEWCIRCLE)
  SUBCLASS (AcIdViewCircle);
  COMMON_ENTITY_HANDLE_DATA;
  FIELD_HANDLE (viewport, 4, 0);
DWG_ENTITY_END

DWG_ENTITY (ACIDVIEWELLIPSE)
  SUBCLASS (AcIdViewEllipse);
  COMMON_ENTITY_HANDLE_DATA;
  FIELD_HANDLE (viewport, 4, 0);
DWG_ENTITY_END

DWG_ENTITY (ACIDVIEWLINE)
  SUBCLASS (AcIdViewLine);
  COMMON_ENTITY_HANDLE_DATA;
  FIELD_HANDLE (viewport, 4, 0);
DWG_ENTITY_END

DWG_ENTITY (ACIDVIEWSPLINE)
  SUBCLASS (AcIdViewSpline);
  COMMON_ENTITY_HANDLE_DATA;
  FIELD_HANDLE (viewport, 4, 0);
DWG_ENTITY_END

#undef ACID_CHKCOUNT
#undef ACID_MAP_ENTRIES
#undef ACID_LINES
#undef ACID_CIRCLES
#undef ACID_ARCS
