/* -*- c -*- */
/*****************************************************************************/
/*  LibreDWG - free implementation of the DWG file format                    */
/*                                                                           */
/*  Copyright (C) 2018-2026 Free Software Foundation, Inc.                   */
/*                                                                           */
/*  This library is free software, licensed under the terms of the GNU       */
/*  General Public License as published by the Free Software Foundation,     */
/*  either version 3 of the License, or (at your option) any later version.  */
/*  You should have received a copy of the GNU General Public License        */
/*  along with this program.  If not, see <http://www.gnu.org/licenses/>.    */
/*****************************************************************************/

/*
 * dwg2.spec: more DWG entities and objects specification
 * written by Reini Urban
 */

 #include "spec.h"

/* shared macros from dwg.spec */
#include "dwg_spec_shared.h"

/* (continued from dwg.spec) */
DWG_OBJECT (GEODATA)

  SUBCLASS (AcDbGeoData)
#if defined(IS_ENCODER) || defined(IS_DXF)
  // The layout follows the version written: class version 1 for r2009, 2 for
  // r2010 (default), 3 for r2013 (same as r2010)
  dwg_convert_GEODATA (_obj, dat->version);
#endif
  UNTIL (R_2007) // r2009, class_version 1 really
    {
      FIELD_BL (class_version, 90);
      DXF { FIELD_BS (coord_type, 70); }
      FIELD_HANDLE (host_block, 4, 330);
      FIELD_BS (coord_type, 0); // 0 unknown, 1 local grid, 2 projected grid,
                                // 3 geographic (defined by latitude/longitude) (default)
      FIELD_3BD_1 (ref_pt, 40); // wrong in ODA docs?
      FIELD_BL (units_value_horiz, 91); // 0-12, hor_units
      FIELD_3BD (design_pt, 10);
      FIELD_3BD (obs_pt, 11);    // always 0,0,0
      FIELD_3BD (up_dir, 210);
      // in radians, clockwise from the y axis. The DXF has degrees
      FIELD_BD (north_dir_angle_rad, 52);
      FIELD_3BD_1 (scale_vec, 43); // always 1,1,1

      FIELD_T (coord_system_def, 301); // & 303 if too long
      FIELD_T (geo_rss_tag, 302);
      FIELD_BD (unit_scale_horiz, 46); // hor_unit_scale
      FIELD_T (coord_system_datum, 303); //obsolete, ""
      FIELD_T (coord_system_wkt, 304);   //obsolete, ""
    }
  else // r2010+
    {
      FIELD_BL (class_version, 90);
      FIELD_HANDLE (host_block, 4, 330);
      FIELD_BS (coord_type, 70); // 0 unknown, 1 local grid, 2 projected grid,
                                 // 3 geographic (defined by latitude/longitude) (default)
      FIELD_3BD (design_pt, 10);
      FIELD_3BD (ref_pt, 11);
      FIELD_BD (unit_scale_horiz, 40);
      FIELD_BL (units_value_horiz, 91); // hor_units
      FIELD_BD (unit_scale_vert, 41);   // 0xffffffff
      FIELD_BL (units_value_vert, 92);  // vert_units
      FIELD_3BD (up_dir, 210);
      FIELD_2RD (north_dir, 12); // obsolete: 1,1
      // Civil3D fields:
      FIELD_BL (scale_est, 95); // None = 1 (default: ScaleEstMethodUnity),
                                // User defined = 2, Grid scale at reference point = 3,
                                // Prismodial = 4
      FIELD_BD (user_scale_factor, 141);
      FIELD_B (do_sea_level_corr, 294);
      FIELD_BD (sea_level_elev, 142);
      FIELD_BD (coord_proj_radius, 143);
      FIELD_T (coord_system_def, 301); // and 303 if longer
      FIELD_T (geo_rss_tag, 302);
    }
  if (FIELD_VALUE (class_version) > 10)
    return DWG_ERR_VALUEOUTOFBOUNDS;
  FIELD_T (observation_from_tag, 305);
  FIELD_T (observation_to_tag, 306);
  FIELD_T (observation_coverage_tag, 307);
  FIELD_BL (num_geomesh_pts, 93);
  COUNTOUTOFBOUNDS (num_geomesh_pts, 256, dat)
  REPEAT_N (FIELD_VALUE (num_geomesh_pts), geomesh_pts, Dwg_GEODATA_meshpt)
  REPEAT_BLOCK
#ifdef IS_DXF
      // class version 1 has them at 12 and 13, so that the 14 of the civil
      // data below is no mesh point
      if (dat->version <= R_2007)
        {
          SUB_FIELD_2RD (geomesh_pts[rcount1],source_pt, 12);
          SUB_FIELD_2RD (geomesh_pts[rcount1],dest_pt, 13);
        }
      else
#endif
        {
          SUB_FIELD_2RD (geomesh_pts[rcount1],source_pt, 13);
          SUB_FIELD_2RD (geomesh_pts[rcount1],dest_pt, 14);
        }
  END_REPEAT_BLOCK
  END_REPEAT (geomesh_pts);
  FIELD_BL (num_geomesh_faces, 96);
  COUNTOUTOFBOUNDS (num_geomesh_faces, 6, dat)
  REPEAT_N (FIELD_VALUE (num_geomesh_faces), geomesh_faces, Dwg_GEODATA_meshface)
  REPEAT_BLOCK
      SUB_FIELD_BL (geomesh_faces[rcount1],face1, 97);
      SUB_FIELD_BL (geomesh_faces[rcount1],face2, 98);
      SUB_FIELD_BL (geomesh_faces[rcount1],face3, 99);
  END_REPEAT_BLOCK
  END_REPEAT (geomesh_faces);

  UNTIL (R_2007) // r2009, class_version 1
    {
      // Other writers have this block in the DXF also, only for this class
      // version
      DXF { VALUE_TFF ("CIVIL3D_DATA_BEGIN", 3); }
      FIELD_B (has_civil_data, 0); // 1
      FIELD_B (obsolete_false, 292); // 0
      FIELD_2RD (ref_pt2d, 14);     // (y, x)
      FIELD_2RD (ref_pt2d, 15);
      FIELD_BL (unknown1, 93); // always 0
      FIELD_BL (unknown2, 94); // always 0
      DXF { FIELD_B (unknown_b, 293); } // 0
      FIELD_2RD (zero1, 16);   // always origin (0,0)
      FIELD_2RD (zero2, 17);
      FIELD_B (unknown_b, 0); // 0. only this one in the DWG
      // in degrees, not converted for the DXF
      DXF { VALUE_RD (_obj->north_dir_angle_deg, 54); }
      else
        {
          FIELD_BD (north_dir_angle_deg, 54);
        }
      FIELD_BD (north_dir_angle_rad, 140);
      FIELD_BL (scale_est, 95);
      FIELD_BD (user_scale_factor, 141);
      FIELD_B (do_sea_level_corr, 294);
      FIELD_BD (sea_level_elev, 142);
      FIELD_BD (coord_proj_radius, 143);
      DXF { VALUE_TFF ("CIVIL3D_DATA_END", 4); }
    }
  START_OBJECT_HANDLE_STREAM;

DWG_OBJECT_END

//pg.220, 20.4.91
DWG_OBJECT (RASTERVARIABLES)
  SUBCLASS (AcDbRasterVariables)
  FIELD_BL (class_version, 90);
  if (FIELD_VALUE (class_version) > 10)
    return DWG_ERR_VALUEOUTOFBOUNDS;
  FIELD_BS (image_frame, 70);
  FIELD_BS (image_quality, 71);
  FIELD_BS (units, 72);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// 20.4.93 page 221
DWG_OBJECT (SORTENTSTABLE)

  SUBCLASS (AcDbSortentsTable)
  FIELD_BL (num_ents, 0);
  // each handle needs at least one byte of the object
  DECODER { VALUEOUTOFBOUNDS (num_ents, obj->size) }
  // read these code 0 handles from the normal stream
  str_dat = hdl_dat; hdl_dat = dat;
  HANDLE_VECTOR (sort_ents, num_ents, 0, 0);
  hdl_dat = str_dat;

  START_OBJECT_HANDLE_STREAM;
  FIELD_HANDLE (block_owner, 4, 330); // mspace or pspace
  HANDLE_VECTOR_N (ents, FIELD_VALUE (num_ents), 4, 0);

  DXF {
    for (vcount = 0; vcount < _obj->num_ents; vcount++)
      {
        // skip both ent and sort_ent if ent is invalid, to keep pairing
        if (!_obj->ents[vcount] || !_obj->ents[vcount]->obj
            || !_obj->ents[vcount]->absolute_ref)
          continue;
        FIELD_HANDLE (ents[vcount], 4, 331);
        FIELD_HANDLE (sort_ents[vcount], 0, 5);
      }
  }

DWG_OBJECT_END

//pg.222, 20.4.94 to clip external references
DWG_OBJECT (SPATIAL_FILTER)

  SUBCLASS (AcDbFilter)
  SUBCLASS (AcDbSpatialFilter)
  FIELD_BS (num_clip_verts, 70);
  COUNTOUTOFBOUNDS (num_clip_verts, 128, dat)
  FIELD_2RD_VECTOR (clip_verts, num_clip_verts, 10);
  FIELD_3BD (extrusion, 210);
  FIELD_3BD (origin, 11);
  FIELD_BS (display_boundary_on, 71);
  FIELD_BS (front_clip_on, 72);
  if (FIELD_VALUE (front_clip_on))
    FIELD_BD (front_clip_z, 40);

  FIELD_BS (back_clip_on, 73);
  if (FIELD_VALUE (back_clip_on))
    FIELD_BD (back_clip_z, 40);

  FIELD_VECTOR_N (inverse_transform, BD, 12, 40);
  FIELD_VECTOR_N (transform, BD, 12, 40);

  START_OBJECT_HANDLE_STREAM;

DWG_OBJECT_END

//pg.153, unstable
DWG_OBJECT (SPATIAL_INDEX)

  SUBCLASS (AcDbIndex)
  FIELD_TIMEBLL (last_updated, 40);
  SUBCLASS (AcDbSpatialIndex)
#ifdef IS_DXF
  // as AutoCAD: the scales and origins, the tree, but not the binary_data
  VALUE_RD (_obj->x_scale, 40);
  VALUE_RD (_obj->x_origin, 40);
  VALUE_RD (_obj->y_scale, 40);
  VALUE_RD (_obj->y_origin, 40);
  VALUE_RD (_obj->z_scale, 40);
  VALUE_RD (_obj->z_origin, 40);
  FIELD_BL (num_hdls, 90);
  HANDLE_VECTOR (hdls, num_hdls, 5, 330);
  FIELD_BL (tree_size, 90);
  FIELD_BINARY (tree_data, FIELD_VALUE (tree_size), 310);
  VALUE_TFF ("END ACDBSPATIALINDEX BINARY DATA", 1);
#else
  // per axis: quantized = (coordinate - origin) * scale, as 32 bit
  FIELD_BD (x_scale, 0);
  FIELD_BD (x_origin, 0);
  FIELD_BD (y_scale, 0);
  FIELD_BD (y_origin, 0);
  FIELD_BD (z_scale, 0);
  FIELD_BD (z_origin, 0);
  FIELD_BL (tree_size, 90);
  FIELD_BINARY (tree_data, FIELD_VALUE (tree_size), 310);
#  ifdef IS_DECODER
  dwg_decode_spatial_index_tree (obj, _obj);
#  endif
#  if !defined(IS_DECODER) && !defined(IS_ENCODER)
  // decoded from the tree_data, the encoder writes the tree_data
  FIELD_BL (num_nodes, 0);
  REPEAT (num_nodes, nodes, Dwg_SPATIAL_INDEX_node)
  REPEAT_BLOCK
      SUB_FIELD_RS (nodes[rcount1], depth, 0);
      SUB_FIELD_RC (nodes[rcount1], code, 0);
      SUB_FIELD_B (nodes[rcount1], has_range, 0);
      if (_obj->nodes[rcount1].has_range)
        {
          SUB_FIELD_RS (nodes[rcount1], min_x, 0);
          SUB_FIELD_RS (nodes[rcount1], max_x, 0);
          SUB_FIELD_RS (nodes[rcount1], min_y, 0);
          SUB_FIELD_RS (nodes[rcount1], max_y, 0);
          SUB_FIELD_RS (nodes[rcount1], min_z, 0);
          SUB_FIELD_RS (nodes[rcount1], max_z, 0);
        }
      SUB_FIELD_BL (nodes[rcount1], num_hdls, 0);
      SUB_HANDLE_VECTOR (nodes[rcount1], hdls, num_hdls, 4, 0);
      SET_PARENT_OBJ (nodes[rcount1]);
  END_REPEAT_BLOCK
  END_REPEAT (nodes)
#  endif
  FIELD_BL (num_hdls, 90);
  FIELD_RCu (binary_size, 0);
  FIELD_BINARY (binary_data, FIELD_VALUE (binary_size), 0);
  HANDLE_VECTOR (hdls, num_hdls, 5, 330);
#endif

  START_OBJECT_HANDLE_STREAM;

DWG_OBJECT_END

// 20.4.101.3 Content format for TABLECONTENT and CellStyle_Field
#define ContentFormat_fields(fmt)                 \
  DXF { VALUE_TFF ("CONTENTFORMAT", 300) }        \
  DXF { VALUE_TFF ("CONTENTFORMAT_BEGIN", 1) }    \
  FIELD_BLx (fmt.property_override_flags, 90);    \
  FIELD_BLx (fmt.property_flags, 91);             \
  FIELD_BLx (fmt.value_data_type, 92);            \
  FIELD_BLx (fmt.value_unit_type, 93);            \
  FIELD_T (fmt.value_format_string, 300);         \
  FIELD_BD (fmt.rotation, 40);                    \
  FIELD_BD (fmt.block_scale, 140);                \
  FIELD_BL (fmt.cell_alignment, 94);              \
  FIELD_CMTC (fmt.content_color, 62);             \
  FIELD_HANDLE (fmt.text_style, 5, 340);          \
  FIELD_BD (fmt.text_height, 144);                \
  DXF { VALUE_TFF ("CONTENTFORMAT_END", 309) }

// Cell style 20.4.101.4 for TABLE, TABLECONTENT, TABLESTYLE, and CELLSTYLEMAP
#define CellStyle_fields(sty)						\
  DXF { VALUE_TFF ("TABLEFORMAT_BEGIN", 1) }				\
  FIELD_BL (sty.type, 90);						\
  FIELD_BSx (sty.data_flags, 170);					\
  if (FIELD_VALUE (sty.data_flags))					\
    {									\
      FIELD_BLx (sty.property_override_flags, 91);			\
      FIELD_BLx (sty.merge_flags, 92);					\
      FIELD_CMTC (sty.bg_color, 62);					\
      FIELD_BL (sty.content_layout, 93);				\
      ContentFormat_fields (sty.content_format);			\
      FIELD_BSx (sty.margin_override_flags, 171);			\
      if (FIELD_VALUE (sty.margin_override_flags))			\
	{								\
	  DXF { VALUE_TFF ("MARGIN", 301) }				\
	  DXF { VALUE_TFF ("CELLMARGIN_BEGIN", 1) }			\
	  FIELD_BD (sty.vert_margin, 40);				\
	  FIELD_BD (sty.horiz_margin, 40);				\
	  FIELD_BD (sty.bottom_margin, 40);				\
	  FIELD_BD (sty.right_margin, 40);				\
	  FIELD_BD (sty.margin_horiz_spacing, 40);			\
	  FIELD_BD (sty.margin_vert_spacing, 40);			\
	  DXF { VALUE_TFF ("CELLMARGIN_END", 309) }			\
	}								\
      FIELD_BL (sty.num_borders, 94); /* 0-6 */			\
      VALUEOUTOFBOUNDS (sty.num_borders, 6);				\
      REPEAT4 (sty.num_borders, sty.borders, Dwg_GridFormat)		\
      REPEAT_BLOCK							\
	DXF {								\
	  if (FIELD_VALUE (sty.borders[rcount4].index_mask))		\
	    {								\
	      SUB_FIELD_BL (sty.borders[rcount4],index_mask, 95);	\
	      VALUE_TFF ("GRIDFORMAT", 302);				\
	      VALUE_TFF ("GRIDFORMAT_BEGIN", 1);			\
	    }								\
	}								\
	SUB_FIELD_BLx (sty.borders[rcount4],index_mask, 0);		\
	if (FIELD_VALUE (sty.borders[rcount4].index_mask))		\
	  {								\
	    SUB_FIELD_BL (sty.borders[rcount4],border_overrides, 90);	\
	    SUB_FIELD_BL (sty.borders[rcount4],border_type, 91);	\
	    SUB_FIELD_CMTC (sty.borders[rcount4],color, 62);		\
	    SUB_FIELD_BLd (sty.borders[rcount4],linewt, 92);		\
	    SUB_FIELD_HANDLE (sty.borders[rcount4],ltype, 5, 340);	\
	    SUB_FIELD_BL (sty.borders[rcount4],visible, 93);		\
	    SUB_FIELD_BD (sty.borders[rcount4],double_line_spacing, 40);\
	  }								\
	DXF { VALUE_TFF ("GRIDFORMAT_END", 309) }			\
      END_REPEAT_BLOCK							\
      END_REPEAT (sty.borders);						\
    }									\
  DXF { VALUE_TFF ("TABLEFORMAT_END", 309) }

// clang-format off
#define row tdata.rows[rcount1]
#define cell row.cells[rcount2]
#define content cell.cell_contents[rcount3]
#define geom cell.geometry[rcount4]
#define attr content.attrs[rcount4]
#define merged fdata.merged_cells[rcount1]

// pg.237 20.4.97 for TABLE (2010+) and TABLECONTENT
#define TABLECONTENTs_fields					\
  SUBCLASS (AcDbLinkedData)                                     \
  FIELD_T (ldata.name, 1);					\
  FIELD_T (ldata.description, 300);				\
  SUBCLASS (AcDbLinkedTableData)                                \
  FIELD_BL (tdata.num_cols, 90);				\
  REPEAT (tdata.num_cols, tdata.cols, Dwg_TableDataColumn)	\
  REPEAT_BLOCK							\
      DXF { VALUE_TFF ("COLUMN", 300); VALUE_TFF ("LINKEDTABLEDATACOLUMN_BEGIN", 1); } \
      SUB_FIELD_T (tdata.cols[rcount1],name, 300);		\
      SUB_FIELD_BL (tdata.cols[rcount1],custom_data, 91);	\
      DXF { VALUE_TFF ("CUSTOMDATA", 301); VALUE_TFF ("DATAMAP_BEGIN", 1); } \
      SUB_FIELD_BL (tdata.cols[rcount1],num_customdata_items, 90);	\
      REPEAT3 (tdata.cols[rcount1].num_customdata_items, tdata.cols[rcount1].customdata_items, Dwg_TABLE_CustomDataItem) \
      REPEAT_BLOCK						\
          SUB_FIELD_T (tdata.cols[rcount1].customdata_items[rcount3],name, 300); \
          DXF { VALUE_TFF ("DATAMAP_VALUE", 301); }		\
          TABLE_value_fields (tdata.cols[rcount1].customdata_items[rcount3].value); \
          DXF { SINCE (R_2007) { VALUE_TFF ("ACVALUE_END", 304); } } \
          if (error & DWG_ERR_INVALIDTYPE)			\
            {							\
              JSON_END_REPEAT (tdata.cols[rcount1].customdata_items); \
              JSON_END_REPEAT (tdata.cols);			\
              return error;					\
            }							\
          SET_PARENT_FIELD (tdata.cols[rcount1].customdata_items[rcount3], col_parent, &_obj->tdata.cols[rcount1]); \
      END_REPEAT_BLOCK						\
      END_REPEAT (tdata.cols[rcount1].customdata_items);	\
      DXF { VALUE_TFF ("DATAMAP_END", 309);			\
            VALUE_TFF ("LINKEDTABLEDATACOLUMN_END", 309);	\
            VALUE_TFF ("FORMATTEDTABLEDATACOLUMN_BEGIN", 1);	\
            VALUE_TFF ("COLUMNTABLEFORMAT", 300); }		\
      CellStyle_fields (tdata.cols[rcount1].cellstyle);		\
      DXF { VALUE_TFF ("FORMATTEDTABLEDATACOLUMN_END", 309);	\
            VALUE_TFF ("TABLECOLUMN_BEGIN", 1); }		\
      SUB_FIELD_BL (tdata.cols[rcount1],cellstyle_id, 90);	\
      SUB_FIELD_BD (tdata.cols[rcount1],width, 40);		\
      DXF { VALUE_TFF ("TABLECOLUMN_END", 309); }		\
      SET_PARENT (tdata.cols[rcount1], &_obj->tdata);		\
  END_REPEAT_BLOCK						\
  END_REPEAT (tdata.cols);					\
  FIELD_BL (tdata.num_rows, 91);				\
  REPEAT (tdata.num_rows, tdata.rows, Dwg_TableRow)		\
  REPEAT_BLOCK							\
      DXF { VALUE_TFF ("ROW", 301); VALUE_TFF ("LINKEDTABLEDATAROW_BEGIN", 1); } \
      FIELD_BL (row.num_cells, 90);				\
      REPEAT2 (row.num_cells, row.cells, Dwg_TableCell)		\
      REPEAT_BLOCK						\
          DXF { VALUE_TFF ("CELL", 300); VALUE_TFF ("LINKEDTABLEDATACELL_BEGIN", 1); } \
          SUB_FIELD_BL (cell,flag, 90);				\
          SUB_FIELD_T (cell,tooltip, 300);			\
          SUB_FIELD_BL (cell,customdata, 91);			\
          DXF { VALUE_TFF ("CUSTOMDATA", 301); VALUE_TFF ("DATAMAP_BEGIN", 1); } \
          SUB_FIELD_BL (cell,num_customdata_items, 90);		\
          REPEAT3 (cell.num_customdata_items, cell.customdata_items, Dwg_TABLE_CustomDataItem) \
          REPEAT_BLOCK						\
              SUB_FIELD_T (cell.customdata_items[rcount3],name, 300);	 \
              DXF { VALUE_TFF ("DATAMAP_VALUE", 301); }	\
              TABLE_value_fields (cell.customdata_items[rcount3].value); \
              DXF { SINCE (R_2007) { VALUE_TFF ("ACVALUE_END", 304); } } \
              if (error & DWG_ERR_INVALIDTYPE)			\
                {						\
                  JSON_END_REPEAT (cell.customdata_items);	\
                  JSON_END_REPEAT (row.cells);			\
                  JSON_END_REPEAT (tdata.rows);			\
                  return error;					\
                }						\
              SET_PARENT_FIELD (cell.customdata_items[rcount3], cell_parent, &_obj->cell);\
          END_REPEAT_BLOCK					\
          END_REPEAT (cell.customdata_items);			\
          DXF { VALUE_TFF ("DATAMAP_END", 309); }		\
          /* AutoCAD writes 1 for the DWG value 3 */		\
          DXF { VALUE_BL (FIELD_VALUE (cell.has_linked_data) ? 1 : 0, 92); } \
          else { SUB_FIELD_BL (cell,has_linked_data, 92); }	\
          if (FIELD_VALUE (cell.has_linked_data))		\
            {							\
              SUB_FIELD_HANDLE (cell,data_link, 5, 340);	\
              SUB_FIELD_BL (cell,num_rows, 93);			\
              SUB_FIELD_BL (cell,num_cols, 94);			\
              SUB_FIELD_BL (cell,unknown, 96);			\
            }							\
          SUB_FIELD_BL (cell,num_cell_contents, 95);		\
          REPEAT3 (cell.num_cell_contents, cell.cell_contents, Dwg_TableCellContent) \
          REPEAT_BLOCK						\
              DXF { VALUE_TFF ("CONTENT", 302); VALUE_TFF ("CELLCONTENT_BEGIN", 1); } \
              SUB_FIELD_BL (content,type, 90);			\
              if (FIELD_VALUE (content.type) == 1)		\
                {						\
                  DXF { VALUE_TFF ("VALUE", 300) }              \
                  /* 20.4.99 Value, page 241 */         	\
                  TABLE_value_fields (content.value)		\
                  DXF { SINCE (R_2007) { VALUE_TFF ("ACVALUE_END", 304); } } \
                  if (error & DWG_ERR_INVALIDTYPE)		\
                    {						\
                      JSON_END_REPEAT (cell.cell_contents);	\
                      JSON_END_REPEAT (row.cells);		\
                      JSON_END_REPEAT (tdata.rows);		\
                      return error;				\
                    }						\
                }						\
              else if (FIELD_VALUE (content.type) == 2) { /* Field */	\
                SUB_FIELD_HANDLE (content,handle, 3, 340);	\
              }							\
              else if (FIELD_VALUE (content.type) == 4) { /* Block */	\
                SUB_FIELD_HANDLE (content,handle, 3, 340);	\
              }							\
              SUB_FIELD_BL (content,num_attrs, 91);		\
              REPEAT4 (content.num_attrs, content.attrs, Dwg_TableCellContent_Attr) \
              REPEAT_BLOCK					\
                  SUB_FIELD_HANDLE (attr,attdef, 5, 330);	\
                  SUB_FIELD_T (attr,value, 301);		\
                  SUB_FIELD_BL (attr,index, 92);		\
                  SET_PARENT (attr, &_obj->content);	        \
              END_REPEAT_BLOCK					\
              END_REPEAT (content.attrs);			\
              DXF { VALUE_TFF ("CELLCONTENT_END", 309) }        \
              DXF { VALUE_TFF ("FORMATTEDCELLCONTENT_BEGIN", 1) }  \
              FIELD_BS (content.has_content_format_overrides, 170) \
              if (FIELD_VALUE (content.has_content_format_overrides)) \
                {						\
                  ContentFormat_fields (content.content_format);\
                }						\
              DXF { VALUE_TFF ("FORMATTEDCELLCONTENT_END", 309) } \
              SET_PARENT (content, &_obj->cell);                \
          END_REPEAT_BLOCK					\
          END_REPEAT (cell.cell_contents);			\
          DXF { VALUE_TFF ("LINKEDTABLEDATACELL_END", 309);	\
                VALUE_TFF ("FORMATTEDTABLEDATACELL_BEGIN", 1);	\
                VALUE_TFF ("CELLTABLEFORMAT", 300); }		\
          CellStyle_fields (cell.cellstyle);			\
          DXF { VALUE_TFF ("FORMATTEDTABLEDATACELL_END", 309);	\
                VALUE_TFF ("TABLECELL_BEGIN", 1); }		\
          SUB_FIELD_BL (cell, style_id, 90);			\
          SUB_FIELD_BL (cell, has_geom_data, 91);		\
          if (FIELD_VALUE (cell.has_geom_data))			\
            {							\
              SUB_FIELD_BL (cell,geom_data_flag, 91);		\
              SUB_FIELD_BD (cell,width_w_gap, 40);		\
              SUB_FIELD_BD (cell,height_w_gap, 41);		\
              SUB_FIELD_BL (cell,num_geometry, 94);		\
              SUB_FIELD_HANDLE (cell,tablegeometry, 4, 330);	\
              REPEAT4 (cell.num_geometry, cell.geometry, Dwg_CellContentGeometry) \
              REPEAT_BLOCK					\
                  SUB_FIELD_3BD (geom,dist_top_left, 10);	\
                  SUB_FIELD_3BD (geom,dist_center, 11);		\
                  SUB_FIELD_BD (geom,content_width, 43);	\
                  SUB_FIELD_BD (geom,content_height, 44);	\
                  SUB_FIELD_BD (geom,width, 45);		\
                  SUB_FIELD_BD (geom,height, 46);		\
                  SUB_FIELD_BL (geom,flags, 95);		\
                  SET_PARENT_FIELD (geom, cell_parent, &_obj->cell); \
              END_REPEAT_BLOCK					\
              END_REPEAT (cell.geometry);			\
            }							\
          DXF { VALUE_TFF ("TABLECELL_END", 309); }		\
          SET_PARENT_FIELD (cell, row_parent, &_obj->row);	\
      END_REPEAT_BLOCK						\
      END_REPEAT (row.cells);					\
      SUB_FIELD_BL (row,custom_data, 91);			\
      DXF { VALUE_TFF ("CUSTOMDATA", 301); VALUE_TFF ("DATAMAP_BEGIN", 1); } \
      SUB_FIELD_BL (row,num_customdata_items, 90);		\
      REPEAT3 (row.num_customdata_items, row.customdata_items, Dwg_TABLE_CustomDataItem) \
      REPEAT_BLOCK						\
          SUB_FIELD_T (row.customdata_items[rcount3],name, 300);\
          DXF { VALUE_TFF ("DATAMAP_VALUE", 301); }		\
          TABLE_value_fields (row.customdata_items[rcount3].value);\
          DXF { SINCE (R_2007) { VALUE_TFF ("ACVALUE_END", 304); } } \
          if (error & DWG_ERR_INVALIDTYPE)			\
            {							\
              JSON_END_REPEAT (row.customdata_items);		\
              JSON_END_REPEAT (tdata.rows);			\
              return error;					\
            }							\
          SET_PARENT_FIELD (row.customdata_items[rcount3], row_parent, &_obj->row); \
      END_REPEAT_BLOCK						\
      END_REPEAT (row.customdata_items);			\
      DXF { VALUE_TFF ("DATAMAP_END", 309);			\
            VALUE_TFF ("LINKEDTABLEDATAROW_END", 309);		\
            VALUE_TFF ("FORMATTEDTABLEDATAROW_BEGIN", 1);	\
            VALUE_TFF ("ROWTABLEFORMAT", 300); }		\
      CellStyle_fields (row.cellstyle);				\
      DXF { VALUE_TFF ("FORMATTEDTABLEDATAROW_END", 309);	\
            VALUE_TFF ("TABLEROW_BEGIN", 1); }			\
      SUB_FIELD_BL (row,style_id, 90);				\
      SUB_FIELD_BD (row,height, 40);				\
      DXF { VALUE_TFF ("TABLEROW_END", 309); }			\
      SET_PARENT (row, &_obj->tdata);				\
  END_REPEAT_BLOCK						\
  END_REPEAT (tdata.rows);					\
  FIELD_BL (tdata.num_field_refs, 92);				\
  HANDLE_VECTOR (tdata.field_refs, tdata.num_field_refs, 3, 360); \
  SUBCLASS (AcDbFormattedTableData)				\
  DXF { VALUE_TFF ("TABLEFORMAT", 300); }			\
  CellStyle_fields (fdata.cellstyle);				\
  FIELD_BL (fdata.num_merged_cells, 90);			\
  REPEAT (fdata.num_merged_cells, fdata.merged_cells, Dwg_FormattedTableMerged)	\
  REPEAT_BLOCK							\
      SUB_FIELD_BL (merged,top_row, 91);			\
      SUB_FIELD_BL (merged,left_col, 92);			\
      SUB_FIELD_BL (merged,bottom_row, 93);			\
      SUB_FIELD_BL (merged,right_col, 94);			\
      SET_PARENT (merged, &_obj->fdata);			\
  END_REPEAT_BLOCK						\
  END_REPEAT (fdata.merged_cells)

// clang-format on

DWG_OBJECT (TABLECONTENT)
  HANDLE_UNKNOWN_BITS;
  TABLECONTENTs_fields;

  START_OBJECT_HANDLE_STREAM;
  SUBCLASS (AcDbTableContent)
  FIELD_HANDLE (tablestyle, 3, 340);
DWG_OBJECT_END

// pg.229 20.4.96, as ACAD_TABLE (varies)
// works ok for the pre-2010 variant, deriving from INSERT
// r2010+ it is TABLECONTENT
// The DXF has only the pre-R2010 cells, also for R2010+. They are downconverted.
#ifdef IS_DXF
#  define TABLE_R2010 if (0)
#else
#  define TABLE_R2010 SINCE (R_2010b)
#endif

DWG_ENTITY (TABLE)

  HANDLE_UNKNOWN_BITS;
    SUBCLASS (AcDbBlockReference)
    FIELD_3BD (ins_pt, 10);
    VERSIONS (R_13b1, R_14) {
      FIELD_3BD_1 (scale, 41);
    }
    JSON {
      FIELD_BB (scale_flag, 0);
      FIELD_3BD_1 (scale, 41);
    }
    DXF_OR_PRINT {
      if (_obj->scale.x != 1.0 || _obj->scale.y != 1.0 || _obj->scale.z != 1.0)
        FIELD_3BD_1 (scale, 41);
    }
    DECODER_OR_ENCODER {
      SINCE (R_2000b)
      {
        FIELD_BB (scale_flag, 0);
        switch (FIELD_VALUE (scale_flag))
          {
            case 0:
              FIELD_VALUE (scale.x) = 1.0;
              FIELD_DD (scale.y, FIELD_VALUE (scale.x), 42);
              FIELD_DD (scale.z, FIELD_VALUE (scale.x), 43);
              break;
            case 1:
              FIELD_VALUE (scale.x) = 1.0;
              FIELD_DD (scale.y, 1.0, 42);
              FIELD_DD (scale.z, 1.0, 43);
              break;
            case 2:
              FIELD_RD (scale.x, 41);
              FIELD_VALUE (scale.y) = FIELD_VALUE (scale.x);
              FIELD_VALUE (scale.z) = FIELD_VALUE (scale.x);
              break;
            case 3:
              FIELD_VALUE (scale.x) = 1.0;
              FIELD_VALUE (scale.y) = 1.0;
              FIELD_VALUE (scale.z) = 1.0;
              break;
            default:
              LOG_ERROR ("Invalid scale_flag in TABLE entity %d\n",
                         (int)FIELD_VALUE (scale_flag));
              _obj->scale_flag = 0;
              DEBUG_HERE_OBJ
              return DWG_ERR_INVALIDTYPE;
              //break;
          }
  #ifndef IS_FREE
        FIELD_3PT_TRACE (scale, DD, 41);
  #endif
      }
    }

    FIELD_BD0 (rotation, 50);
    FIELD_3BD (extrusion, 210);
    FIELD_B (has_attribs, 66);

    SINCE (R_2004) {
      if (FIELD_VALUE (has_attribs))
        FIELD_BL (num_owned, 0);
      VALUEOUTOFBOUNDS (num_owned, 10000)
    }
    FIELD_HANDLE (block_header, 5, 2);
    VERSIONS (R_13b1, R_2000)
      {
        if (FIELD_VALUE (has_attribs))
          {
            FIELD_HANDLE (first_attrib, 4, 0);
            FIELD_HANDLE (last_attrib, 4, 0);
          }
      }

    SINCE (R_2004)
      {
  #if defined (IS_JSON) || defined (IS_DXF)
        if (!_obj->attribs && _obj->num_owned)
          _obj->num_owned = 0;
  #endif
        HANDLE_VECTOR (attribs, num_owned, 4, 0)
      }
    if (FIELD_VALUE (has_attribs)) {
      FIELD_HANDLE (seqend, 3, 0);
    }
  TABLE_R2010 //AC1024
    {
      FIELD_RC (unknown_rc, 0);
      FIELD_HANDLE (unknown_h, 4, 0);
      FIELD_BL (unknown_bl, 0);
      VERSIONS (R_2010b, R_2010)
        FIELD_B (unknown_b, 0); // default 1
      SINCE (R_2013)
        FIELD_BL (unknown_bl1, 0);
      // i.e. TABLECONTENT: 20.4.96.2 AcDbTableContent subclass: 20.4.97
      // FIXME: same offset as TABLECONTENT, or subclass
      TABLECONTENTs_fields;

#undef row
#undef cell
#undef content
#undef geom
#undef attr
#undef merged

    }
  else {

#if defined IS_ENCODER || defined IS_DXF
    if (dwg->header.from_version >= R_2010b)
      downconvert_TABLE ((Dwg_Object *)obj);
#endif
    SUBCLASS (AcDbTable)
    FIELD_HANDLE (tablestyle, 5, 342);
    // DXF 2 is the block name (above), as AutoCAD and ODA also write the
    // handle of the BLOCK_RECORD as 343
    DXF { FIELD_HANDLE (block_header, 5, 343); }
    FIELD_BS (flag_for_table_value, 90);
    FIELD_3BD (horiz_direction, 11);
    FIELD_BL (num_cols, 92);
    COUNTOUTOFBOUNDS (num_cols, 2, dat)
    FIELD_BL (num_rows, 91);
    COUNTOUTOFBOUNDS (num_rows, 2, dat)
    FIELD_VECTOR (col_widths, BD, num_cols, 142);
    FIELD_VECTOR (row_heights, BD, num_rows, 141);
    // Only the decoder derives the count. All other backends walk the cells
    // which were really allocated, num_rows * num_cols may be larger.
    DECODER {
      // a cell needs at least 18 bits (BS RC B B BL BL BD)
      if ((int64_t)_obj->num_rows * _obj->num_cols * 18 > AVAIL_BITS (dat))
        {
          LOG_ERROR ("Invalid TABLE num_rows %u * num_cols %u",
                     (unsigned)_obj->num_rows, (unsigned)_obj->num_cols);
          return DWG_ERR_VALUEOUTOFBOUNDS;
        }
      FIELD_VALUE (num_cells) = (BITCODE_BL)FIELD_VALUE (num_rows) * FIELD_VALUE (num_cols);
    }
    #define cell cells[rcount1]
    REPEAT_C (num_cells, cells, Dwg_TABLE_Cell)
    REPEAT_BLOCK
        //SUBCLASS (AcDbDataCell)
        SUB_FIELD_BS (cell,type, 171);
        SUB_FIELD_RC (cell,flags, 172);
        SUB_FIELD_B (cell,is_merged_value, 173);
        SUB_FIELD_B (cell,is_autofit_flag, 174);
        SUB_FIELD_BL (cell,merged_width_flag, 175);
        SUB_FIELD_BL (cell,merged_height_flag, 176);
        DXF {
          PRE (R_2007) {
            // 16 bit signed
            VALUE_BSd ((BITCODE_BSd)_obj->cell.cell_flag_override, 177);
          } LATER_VERSIONS {
            SUB_FIELD_BL (cell,cell_flag_override, 91);
          }
          SUB_FIELD_BS (cell,virtual_edge_flag, 178);
        }
        SUB_FIELD_BD (cell,rotation, 145);

        if (FIELD_VALUE (cell.type) == 1)
          { /* text cell */
            // 344 is the FIELD of the text. The decoder keeps the text style
            // override (0x10) in the same field, then the FIELD is lost.
#if defined(IS_ENCODER) || defined(IS_DXF)
            if (FIELD_VALUE (cell.additional_data_flag)
                && (FIELD_VALUE (cell.cell_flag_override) & 0x10))
              {
                ENCODER {
                  Dwg_Object_Ref *_field = NULL;
                  VALUE_HANDLE (_field, field, 3, 344);
                }
              }
            else
#endif
            SUB_FIELD_HANDLE0 (cell,text_style, 3, 344);
            // TODO: <r2007 and empty style and shorter than 250, single dxf 1 line
            // else split into mult. text lines
            // R2007 has the text only in the cell value, the DWG also: the
            // string stream has only its format and value string.
            PRE (R_2007) {
              SUB_FIELD_T (cell,text_value, 1);
            }
            LATER_VERSIONS {
              // set by the DXF importer and the downconverter
              FREE { SUB_FIELD_T (cell,text_value, 1); }
            }
            SUB_FIELD_B (cell,additional_data_flag, 0);
          }
        if (FIELD_VALUE (cell.type) == 2)
          { /* block cell */
            SUB_FIELD_HANDLE0 (cell,block_handle, 3, 340);
            SUB_FIELD_BD (cell,block_scale, 144);
            SUB_FIELD_B (cell,additional_data_flag, 0);
            if (FIELD_VALUE (cell.additional_data_flag))
              {
                #define attr cell.attr_defs[rcount2]
                REPEAT2 (cell.num_attr_defs, cell.attr_defs, Dwg_TABLE_AttrDef)
                REPEAT_BLOCK
                    SUB_FIELD_HANDLE (cell.attr_defs[rcount2],attdef, 4, 331);
                    SUB_FIELD_BS (cell.attr_defs[rcount2],index, 179);
                    SUB_FIELD_T (cell.attr_defs[rcount2],text, 300); // dxf?
                END_REPEAT_BLOCK
                END_REPEAT (cell.attr_defs);
                //total_num_attr_defs += FIELD_VALUE (cell.num_attr_defs);
                #undef attr
              }
          }
        if (FIELD_VALUE (cells) &&
            (FIELD_VALUE (cell.type) == 1 ||
             FIELD_VALUE (cell.type) == 2))
          { /* common to both text and block cells */
            if (FIELD_VALUE (cell.additional_data_flag) == 1)
              {
                BITCODE_BL cell_flag;
                SUB_FIELD_BL (cell,cell_flag_override, 0);
                cell_flag = FIELD_VALUE (cell.cell_flag_override);
                SUB_FIELD_RC (cell,virtual_edge_flag, 0);

                if (cell_flag & 0x01)
                  SUB_FIELD_BS (cell,cell_alignment, 170);
                if (cell_flag & 0x02)
                  SUB_FIELD_B (cell,bg_fill_none, 283);
                if (cell_flag & 0x04)
                  SUB_FIELD_CMTC (cell,bg_color, 63);
                if (cell_flag & 0x08)
                  {
                    SUB_FIELD_CMTC (cell,content_color, 64);
                  }
                if (cell_flag & 0x10) {
                  // overrides the text_style of the text cell above, a NULL
                  // ref which is not in the global object_ref vector
                  DECODER {
                    Dwg_Object_Ref *_old = _obj->cell.text_style;
                    if (_old && !_old->handleref.is_global)
                      free (_old);
                    _obj->cell.text_style = NULL;
                  }
                  SUB_FIELD_HANDLE (cell,text_style, 3, 7);
                }
                if (cell_flag & 0x20)
                  SUB_FIELD_BD (cell,text_height, 140);
                if (cell_flag & 0x00040)
                  SUB_FIELD_CMTC (cell,top_grid_color, 69);
                if (cell_flag & 0x00400)
                  SUB_FIELD_BS (cell,top_grid_linewt, 279);
                if (cell_flag & 0x04000)
                  SUB_FIELD_BS (cell,top_visibility, 289);
                if (cell_flag & 0x00080)
                  SUB_FIELD_CMTC (cell,right_grid_color, 65);
                if (cell_flag & 0x00800)
                  SUB_FIELD_BS (cell,right_grid_linewt, 275);
                if (cell_flag & 0x08000)
                  SUB_FIELD_BS (cell,right_visibility, 285);
                if (cell_flag & 0x00100)
                  SUB_FIELD_CMTC (cell,bottom_grid_color, 66);
                if (cell_flag & 0x01000)
                  SUB_FIELD_BS (cell,bottom_grid_linewt, 276);
                if (cell_flag & 0x10000)
                  SUB_FIELD_BS (cell,bottom_visibility, 286);
                if (cell_flag & 0x00200)
                  SUB_FIELD_CMTC (cell,left_grid_color, 68);
                if (cell_flag & 0x02000)
                  SUB_FIELD_BS (cell,left_grid_linewt, 278);
                if (cell_flag & 0x20000)
                SUB_FIELD_BL (cell,left_visibility, 288);
              }
        SINCE (R_2007)
          {
            SUB_FIELD_BL (cell,unknown, 92);

            // 20.4.99 Value, page 241
            DXF { VALUE_TFF ("CELL_VALUE", 301) }
            TABLE_value_fields (cell.value)
            DXF { VALUE_TFF ("ACVALUE_END", 304) }
            if (error & DWG_ERR_INVALIDTYPE)
              {
                JSON_END_REPEAT (cells);
                return error;
              }
          }
          }
        SET_PARENT_OBJ (cell);
    END_REPEAT_BLOCK
#if defined (IS_FREE)
    // 6cb65e748: cells may hold a bogus non-pointer value (observed 0x21,
    // the subclass marker byte) when the TABLE object memory is overwritten
    // by the aliased TABLECONTENT decode. Only free plausible heap pointers;
    // glibc aligns every allocation to 16 bytes, so reject unaligned values.
    if (FIELD_VALUE (cells)
        && ((size_t)FIELD_VALUE (cells) % 16) == 0)
      free (FIELD_VALUE (cells));
    FIELD_VALUE (cells) = NULL;
#else
    END_REPEAT (cells);
#endif
    #undef cell
    /* End Cell Data (remaining data applies to entire table)*/

    /* COMMON: */
    FIELD_B (has_table_overrides, 0);
    if (FIELD_VALUE (has_table_overrides))
      {
        BITCODE_BL table_flag;
        FIELD_BL (table_flag_override, 93);
        table_flag = FIELD_VALUE (table_flag_override);
        if (table_flag & 0x0001)
          FIELD_B (title_suppressed, 280);
        // ODA spec: header suppressed, always true, do not read any data
#if defined(IS_DECODER)
        FIELD_VALUE (header_suppressed) = 1;
#elif !defined(IS_ENCODER)
        FIELD_B (header_suppressed, 281);
#endif
        if (table_flag & 0x0004)
          FIELD_BS (flow_direction, 70);
        if (table_flag & 0x0008)
          FIELD_BD (horiz_cell_margin, 40);
        if (table_flag & 0x0010)
          FIELD_BD (vert_cell_margin, 41);
        if (table_flag & 0x0020)
          FIELD_CMTC (title_row_color, 64); // CMTC?
        if (table_flag & 0x0040)
          FIELD_CMTC (header_row_color, 64); // CMTC?
        if (table_flag & 0x0080)
          FIELD_CMTC (data_row_color, 64);
        if (table_flag & 0x0100)
          FIELD_B (title_row_fill_none, 283);
        if (table_flag & 0x0200)
          FIELD_B (header_row_fill_none, 283);
        if (table_flag & 0x0400)
          FIELD_B (data_row_fill_none, 283);
        if (table_flag & 0x0800)
          FIELD_CMTC (title_row_fill_color, 63); // CMTC?
        if (table_flag & 0x1000)
          FIELD_CMTC (header_row_fill_color, 63); // CMTC?
        if (table_flag & 0x2000)
          FIELD_CMTC (data_row_fill_color, 63);
        if (table_flag & 0x4000)
          FIELD_BS (title_row_alignment, 170);
        if (table_flag & 0x8000)
          FIELD_BS (header_row_alignment, 170);
        if (table_flag & 0x10000)
          FIELD_BS (data_row_alignment, 170);
        if (table_flag & 0x20000)
          FIELD_HANDLE (title_text_style, 5, 343);
        if (table_flag & 0x40000)
          {
            FIELD_HANDLE (header_text_style, 5, 343);
            //FIELD_HANDLE (header_row_style_override, ANYCODE, 7); ??
          }
        if (table_flag & 0x80000)
          FIELD_HANDLE (data_text_style, 5, 343);
        if (table_flag & 0x100000)
          FIELD_BD (title_row_height, 140);
        if (table_flag & 0x200000)
          FIELD_BD (header_row_height, 140);
        if (table_flag & 0x400000)
          FIELD_BD (data_row_height, 140);
      }

    FIELD_B (has_border_color_overrides, 0);
    if (FIELD_VALUE (has_border_color_overrides))
      {
        BITCODE_BL border_color;
        FIELD_BL (border_color_overrides_flag, 94);
        border_color = FIELD_VALUE (border_color_overrides_flag);
        if (border_color & 0x0001)
          FIELD_CMTC (title_horiz_top_color, 64);
        if (border_color & 0x0002)
          FIELD_CMTC (title_horiz_ins_color, 65);
        if (border_color & 0x0004)
          FIELD_CMTC (title_horiz_bottom_color, 66);
        if (border_color & 0x0008)
          FIELD_CMTC (title_vert_left_color, 63);
        if (border_color & 0x0010)
          FIELD_CMTC (title_vert_ins_color, 68);
        if (border_color & 0x0020)
          FIELD_CMTC (title_vert_right_color, 69);
        if (border_color & 0x0040)
          FIELD_CMTC (header_horiz_top_color, 64);
        if (border_color & 0x0080)
          FIELD_CMTC (header_horiz_ins_color, 65);
        if (border_color & 0x0100)
          FIELD_CMTC (header_horiz_bottom_color, 66);
        if (border_color & 0x0200)
          FIELD_CMTC (header_vert_left_color, 63);
        if (border_color & 0x0400)
          FIELD_CMTC (header_vert_ins_color, 68);
        if (border_color & 0x0800)
          FIELD_CMTC (header_vert_right_color, 69);
        if (border_color & 0x1000)
          FIELD_CMTC (data_horiz_top_color, 64);
        if (border_color & 0x2000)
          FIELD_CMTC (data_horiz_ins_color, 65);
        if (border_color & 0x4000)
          FIELD_CMTC (data_horiz_bottom_color, 66);
        if (border_color & 0x8000)
          FIELD_CMTC (data_vert_left_color, 63);
        if (border_color & 0x10000)
          FIELD_CMTC (data_vert_ins_color, 68);
        if (border_color & 0x20000)
          FIELD_CMTC (data_vert_right_color, 69);
      }

    FIELD_B (has_border_lineweight_overrides, 0);
    if (FIELD_VALUE (has_border_lineweight_overrides))
      {
        BITCODE_BL border_linewt;
        FIELD_BL (border_lineweight_overrides_flag, 95);
        border_linewt = FIELD_VALUE (border_lineweight_overrides_flag);
        if (border_linewt & 0x0001)
          FIELD_BS (title_horiz_top_linewt, 0);
        if (border_linewt & 0x0002)
          FIELD_BS (title_horiz_ins_linewt, 0);
        if (border_linewt & 0x0004)
          FIELD_BS (title_horiz_bottom_linewt, 0);
        if (border_linewt & 0x0008)
          FIELD_BS (title_vert_left_linewt, 0);
        if (border_linewt & 0x0010)
          FIELD_BS (title_vert_ins_linewt, 0);
        if (border_linewt & 0x0020)
          FIELD_BS (title_vert_right_linewt, 0);
        if (border_linewt & 0x0040)
          FIELD_BS (header_horiz_top_linewt, 0);
        if (border_linewt & 0x0080)
          FIELD_BS (header_horiz_ins_linewt, 0);
        if (border_linewt & 0x0100)
          FIELD_BS (header_horiz_bottom_linewt, 0);
        if (border_linewt & 0x0200)
          FIELD_BS (header_vert_left_linewt, 0);
        if (border_linewt & 0x0400)
          FIELD_BS (header_vert_ins_linewt, 0);
        if (border_linewt & 0x0800)
          FIELD_BS (header_vert_right_linewt, 0);
        if (border_linewt & 0x1000)
          FIELD_BS (data_horiz_top_linewt, 0);
        if (border_linewt & 0x2000)
          FIELD_BS (data_horiz_ins_linewt, 0);
        if (border_linewt & 0x4000)
          FIELD_BS (data_horiz_bottom_linewt, 0);
        if (border_linewt & 0x8000)
          FIELD_BS (data_vert_left_linewt, 0);
        if (border_linewt & 0x10000)
          FIELD_BS (data_vert_ins_linewt, 0);
        if (border_linewt & 0x20000)
          FIELD_BS (data_vert_right_linewt, 0);
      }

    FIELD_B (has_border_visibility_overrides, 0);
    if (FIELD_VALUE (has_border_visibility_overrides))
      {
        BITCODE_BL border_visibility;
        FIELD_BL (border_visibility_overrides_flag, 96);
        border_visibility = FIELD_VALUE (border_visibility_overrides_flag);
        if (border_visibility & 0x0001)
          FIELD_BS (title_horiz_top_visibility, 0);
        if (border_visibility & 0x0002)
          FIELD_BS (title_horiz_ins_visibility, 0);
        if (border_visibility & 0x0004)
          FIELD_BS (title_horiz_bottom_visibility, 0);
        if (border_visibility & 0x0008)
          FIELD_BS (title_vert_left_visibility, 0);
        if (border_visibility & 0x0010)
          FIELD_BS (title_vert_ins_visibility, 0);
        if (border_visibility & 0x0020)
          FIELD_BS (title_vert_right_visibility, 0);
        if (border_visibility & 0x0040)
          FIELD_BS (header_horiz_top_visibility, 0);
        if (border_visibility & 0x0080)
          FIELD_BS (header_horiz_ins_visibility, 0);
        if (border_visibility & 0x0100)
          FIELD_BS (header_horiz_bottom_visibility, 0);
        if (border_visibility & 0x0200)
          FIELD_BS (header_vert_left_visibility, 0);
        if (border_visibility & 0x0400)
          FIELD_BS (header_vert_ins_visibility, 0);
        if (border_visibility & 0x0800)
          FIELD_BS (header_vert_right_visibility, 0);
        if (border_visibility & 0x1000)
          FIELD_BS (data_horiz_top_visibility, 0);
        if (border_visibility & 0x2000)
          FIELD_BS (data_horiz_ins_visibility, 0);
        if (border_visibility & 0x4000)
          FIELD_BS (data_horiz_bottom_visibility, 0);
        if (border_visibility & 0x8000)
          FIELD_BS (data_vert_left_visibility, 0);
        if (border_visibility & 0x10000)
          FIELD_BS (data_vert_ins_visibility, 0);
        if (border_visibility & 0x20000)
          FIELD_BS (data_vert_right_visibility, 0);
      }

    COMMON_ENTITY_HANDLE_DATA;
  }
  // not in the DXF, as AutoCAD
  TABLE_R2010
  {
    //... p237
    FIELD_BS (unknown_bs, 0); //default 38
    FIELD_3BD (hor_dir, 11);
    FIELD_BL (has_break_data, 0); //BL or B?
    if (FIELD_VALUE (has_break_data))
      {
        FIELD_BL (break_flag, 0);
        FIELD_BL (break_flow_direction, 0);
        FIELD_BD (break_spacing, 0);
        FIELD_BL (break_unknown1, 0);
        FIELD_BL (break_unknown2, 0);
        FIELD_BL (num_break_heights, 0);
        VALUEOUTOFBOUNDS (num_break_heights, 5000)
        REPEAT (num_break_heights, break_heights, Dwg_TABLE_BreakHeight)
        REPEAT_BLOCK
            SUB_FIELD_3BD (break_heights[rcount1],position, 0);
            SUB_FIELD_BD (break_heights[rcount1],height, 0);
            SUB_FIELD_BL (break_heights[rcount1],flag, 0); // default: 2
            SET_PARENT_OBJ (break_heights[rcount1]);
        END_REPEAT_BLOCK
        END_REPEAT (break_heights);
      }
    FIELD_BL (num_break_rows, 0);
    VALUEOUTOFBOUNDS (num_break_rows, 5000)
    REPEAT (num_break_rows, break_rows, Dwg_TABLE_BreakRow)
    REPEAT_BLOCK
        SUB_FIELD_3BD (break_rows[rcount1],position, 0);
        SUB_FIELD_BL (break_rows[rcount1],start, 0);
        SUB_FIELD_BL (break_rows[rcount1],end, 0);
        SET_PARENT_OBJ (break_rows[rcount1]);
    END_REPEAT_BLOCK
    END_REPEAT (break_rows);

    COMMON_ENTITY_HANDLE_DATA;
    FIELD_HANDLE (tablestyle, 5, 342);
  }

DWG_ENTITY_END

#undef row
#undef cell
#undef content
#undef geom
#undef attr
#undef merged

// The pre-r2010 row styles are three embedded structs, data, title, header.
// grid: top, horizontal inside, bottom, left, vertical inside, right
#define Border_fields(rs, border, i)                                          \
  FIELD_BSd (rs.border.linewt, 274 + i);                                      \
  FIELD_B (rs.border.visible, 284 + i);                                       \
  FIELD_CMTC (rs.border.color, 64 + i)
#define Rowstyle_fields(rs)                                                   \
  FIELD_HANDLE (rs.text_style, 5, 7); /* TODO in DXF by name */               \
  FIELD_BD (rs.text_height, 140);                                             \
  FIELD_BS (rs.text_alignment, 170);                                          \
  FIELD_CMTC (rs.text_color, 62);                                             \
  FIELD_CMTC (rs.fill_color, 63);                                             \
  FIELD_B (rs.has_bgcolor, 283);                                              \
  Border_fields (rs, top_border, 0);                                          \
  Border_fields (rs, hor_border, 1);                                          \
  Border_fields (rs, bot_border, 2);                                          \
  Border_fields (rs, left_border, 3);                                         \
  Border_fields (rs, vert_border, 4);                                         \
  Border_fields (rs, right_border, 5);                                        \
  /* the encoder may allocate it for a r2007+ target from an older source, */ \
  /* so free it regardless of from_version */                                \
  FREE { FIELD_TU (rs.format_string, 1); }                                    \
  SINCE (R_2007)                                                             \
  {                                                                           \
    FIELD_BL (rs.data_type, 90);                                              \
    FIELD_BL (rs.unit_type, 91);                                              \
    /* a NULL string would be skipped, and desync the string stream */         \
    ENCODER {                                                                 \
      if (!FIELD_VALUE (rs.format_string))                                    \
        FIELD_VALUE (rs.format_string) = bit_new_T (0, CP_UTF16);             \
    }                                                                         \
    FIELD_TU (rs.format_string, 1);                                           \
  }

// See TABLE and p20.4.101
// Added with r2005. unstable for r2010+
// TABLESTYLE only contains the Table (R24), _Title, _Header and _Data cell style.
// In the DXF AutoCAD writes the classic table style for all versions, with
// the row styles data, title, header. The r2010+ CELLSTYLE structure is not
// DXF: AUDIT reports a TABLESTYLE written with it.
#define Rowstyle_dxf_fields(rs)                                               \
  FIELD_HANDLE (rs.text_style, 5, 7);                                         \
  FIELD_BD (rs.text_height, 140);                                             \
  FIELD_BS (rs.text_alignment, 170);                                          \
  FIELD_CMTC (rs.text_color, 62);                                             \
  FIELD_CMTC (rs.fill_color, 63);                                             \
  FIELD_B (rs.has_bgcolor, 283);                                              \
  SINCE (R_2007)                                                             \
  {                                                                           \
    FIELD_BL (rs.data_type, 90);                                              \
    FIELD_BL (rs.unit_type, 91);                                              \
    FIELD_TU (rs.format_string, 1);                                           \
  }                                                                           \
  Border_fields (rs, top_border, 0);                                          \
  Border_fields (rs, hor_border, 1);                                          \
  Border_fields (rs, bot_border, 2);                                          \
  Border_fields (rs, left_border, 3);                                         \
  Border_fields (rs, vert_border, 4);                                         \
  Border_fields (rs, right_border, 5)

DWG_OBJECT (TABLESTYLE)
  HANDLE_UNKNOWN_BITS;
  SUBCLASS (AcDbTableStyle)
#ifdef IS_DXF
  if (dwg->header.from_version > R_2007)
    downconvert_TABLESTYLE ((Dwg_Object *)obj);
  SINCE (R_2010b) {
    VALUE_RC (0, 280); // class version
  }
  FIELD_T (name, 3);
  FIELD_BS (flow_direction, 70);
  FIELD_BS (flags, 71);
  FIELD_BD (horiz_cell_margin, 40);
  FIELD_BD (vert_cell_margin, 41);
  FIELD_B (is_title_suppressed, 280);
  FIELD_B (is_header_suppressed, 281);
  Rowstyle_dxf_fields (data_rowstyle);
  Rowstyle_dxf_fields (title_rowstyle);
  Rowstyle_dxf_fields (header_rowstyle);
#else
  UNTIL (R_2007) {
#if defined IS_ENCODER || defined IS_DXF
    // first, it sets the margins
    if (dwg->header.from_version > R_2007)
      downconvert_TABLESTYLE ((Dwg_Object *)obj);
#endif
    FIELD_T (name, 3);
    FIELD_BS (flow_direction, 70);
    FIELD_BS (flags, 71);
    FIELD_BD (horiz_cell_margin, 40);
    FIELD_BD (vert_cell_margin, 41);
    FIELD_B (is_title_suppressed, 280);
    FIELD_B (is_header_suppressed, 281);
  }
  LATER_VERSIONS { // r2010+
#ifdef IS_ENCODER
    if (dwg->header.from_version <= R_2007)
      upconvert_TABLESTYLE (obj);
#endif
    FIELD_RCd (unknown_rc, 70);
    FIELD_T (name, 3);
    FIELD_BL (unknown_bl1, 0);
    FIELD_BL (unknown_bl2, 0);
    FIELD_HANDLE (cellstyle_handle, DWG_HDL_HARDOWN, 0);
    CellStyle_fields (sty.cellstyle); // lgtm[cpp/use-after-free] codeql[cpp/use-after-free]
    DXF { VALUE_TFF ("CELLSTYLE_BEGIN", 1) }
    FIELD_BL0 (sty.id, 90);
    FIELD_BL0 (sty.type, 91);
    FIELD_T0 (sty.name, 300);
    DXF { VALUE_TFF ("CELLSTYLE_END", 309) }

    DECODER {
      FIELD_VALUE (flow_direction)
          = (_obj->sty.cellstyle.property_override_flags & 0x10000) ? 1 : 0;
    }
    // The non-custom cell styles: title (1), header (2), data (3).
    // In the DXF they only exist in the CELLSTYLEMAP.
    FIELD_BL (num_cellstyles, 0);
    VALUEOUTOFBOUNDS (num_cellstyles, 100)
#ifndef IS_DXF
    REPEAT (num_cellstyles, cellstyles, Dwg_TABLESTYLE_cellstyle)
    REPEAT_BLOCK
        // the id before the cell style repeats the id after it
        DECODER_OR_ENCODER {
          SUB_FIELD_BL (cellstyles[rcount1], id, 0);
        }
        CellStyle_fields (cellstyles[rcount1].cellstyle);
        SUB_FIELD_BL (cellstyles[rcount1], id, 90);
        SUB_FIELD_BL (cellstyles[rcount1], type, 91);
        SUB_FIELD_T (cellstyles[rcount1], name, 300);
        SET_PARENT (cellstyles[rcount1], (Dwg_Object_TABLESTYLE*)_obj);
    END_REPEAT_BLOCK
    END_REPEAT (cellstyles);
#endif
  }

  UNTIL (R_2007) {
    DECODER_OR_ENCODER {
      _obj->data_rowstyle.parent = _obj;
      _obj->title_rowstyle.parent = _obj;
      _obj->header_rowstyle.parent = _obj;
    }
    // 0: data, 1: title, 2: header
    Rowstyle_fields (data_rowstyle);
    Rowstyle_fields (title_rowstyle);
    Rowstyle_fields (header_rowstyle);
  }
#endif /* IS_DXF */
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// pg.246 20.4.102 and TABLE
// added with r2008, backcompat with r2007
// The cellstyle map can contain custom cell styles, whereas the TABLESTYLE
// only contains the Table (R24), _Title, _Header and _Data cell style.
DWG_OBJECT (CELLSTYLEMAP)
  SUBCLASS (AcDbCellStyleMap)
  FIELD_BL (num_cells, 90);
  REPEAT (num_cells, cells, Dwg_TABLESTYLE_cellstyle)
  REPEAT_BLOCK
      DXF { VALUE_TFF ("CELLSTYLE", 300); }
      CellStyle_fields (cells[rcount1].cellstyle);
      DXF { VALUE_TFF ("CELLSTYLE_BEGIN", 1) }
      SUB_FIELD_BL (cells[rcount1],id, 90);
      SUB_FIELD_BL (cells[rcount1],type, 91);
      SUB_FIELD_T (cells[rcount1],name, 300);
      DXF { VALUE_TFF ("CELLSTYLE_END", 309) }
      SET_PARENT (cells[rcount1], (Dwg_Object_TABLESTYLE*)_obj);
  END_REPEAT_BLOCK
  END_REPEAT (cells);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// pg.246 20.4.103
// unstable. Cannot be encoded for now
DWG_OBJECT (TABLEGEOMETRY)
  HANDLE_UNKNOWN_BITS;
  SUBCLASS (AcDbTableGeometry)
  FIELD_BL (numrows, 90);
  FIELD_BL (numcols, 91);
  FIELD_BL (num_cells, 92);
  // 2 BL and 2 BD each, at least 8 bits: empty cells have only 8 bits
  COUNTOUTOFBOUNDS (num_cells, 8, dat)
  REPEAT_C (num_cells, cells, Dwg_TABLEGEOMETRY_Cell)
  REPEAT_BLOCK
      #define cell cells[rcount1]
      SUB_FIELD_BL (cell,geom_data_flag, 93);
      SUB_FIELD_BD (cell,width_w_gap, 40);
      SUB_FIELD_BD (cell,height_w_gap, 41);
      SUB_FIELD_HANDLE (cell,tablegeometry, 4, 330);
      SUB_FIELD_BL (cell,num_geometry, 94);
      COUNTOUTOFBOUNDS (cell.num_geometry, 22, dat)
      REPEAT2 (cell.num_geometry, cell.geometry, Dwg_CellContentGeometry)
      REPEAT_BLOCK
          #define geom cell.geometry[rcount2]
          SUB_FIELD_3BD (geom,dist_top_left, 10);
          SUB_FIELD_3BD (geom,dist_center, 11);
          SUB_FIELD_BD (geom,content_width, 43);
          SUB_FIELD_BD (geom,content_height, 44);
          SUB_FIELD_BD (geom,width, 45);
          SUB_FIELD_BD (geom,height, 46);
          SUB_FIELD_BL (geom,flags, 95);
          SET_PARENT_FIELD (geom, geom_parent, &_obj->cell);
          #undef geom
      END_REPEAT_BLOCK
      END_REPEAT (cell.geometry);
      SET_PARENT_OBJ (cell);
      #undef cell
  END_REPEAT_BLOCK
  END_REPEAT (cells);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

//(79 + varies) pg.247 20.4.104
DWG_OBJECT (XRECORD)

  DXF {
    SUBCLASS (AcDbXrecord)
    SINCE (R_2000b) {
      FIELD_BS0 (cloning, 280);
    }
  }
  ENCODER {
    size_t pos = bit_position (dat);
    unsigned xdata_size = _obj->xdata_size;
    FIELD_BL (xdata_size, 0);
    FIELD_XDATA (xdata, xdata_size);
    if (xdata_size != _obj->xdata_size)
      { // easiest is to write both again.
        // else do BL patching with very unlikely bitwise memmove
        bit_set_position (dat, pos);
        FIELD_BL (xdata_size, 0);
        FIELD_XDATA (xdata, xdata_size);
      }
  } else {
    FIELD_BL (xdata_size, 0);
    FIELD_XDATA (xdata, xdata_size);
  }
  SINCE (R_2000b) {
#ifndef IS_DXF
    FIELD_BS (cloning, 280);
#endif
  }

  START_OBJECT_HANDLE_STREAM;
  DECODER {
      for (vcount=0; bit_position (hdl_dat) < obj->handlestream_size; vcount++)
        {
          FIELD_VALUE (objid_handles) = vcount
            ? (BITCODE_H*)realloc (FIELD_VALUE (objid_handles),
                                   (vcount+1) * sizeof (Dwg_Object_Ref))
            : (BITCODE_H*)malloc (sizeof (Dwg_Object_Ref));
          FIELD_HANDLE_N (objid_handles[vcount], vcount, ANYCODE, 0);
          if (!FIELD_VALUE (objid_handles[vcount]))
            {
              if (!vcount) {
                free (FIELD_VALUE (objid_handles));
                FIELD_VALUE (objid_handles) = NULL;
              }
              break;
            }
        }
      FIELD_VALUE (num_objid_handles) = vcount;
    }
#ifndef IS_FREE
  FIELD_TRACE (num_objid_handles, BL);
#endif
#ifndef IS_DECODER
  HANDLE_VECTOR (objid_handles, num_objid_handles, 4, 0);
#endif
#ifdef IS_DXF
  if (FIELD_VALUE (objid_handles)) {
    REPEAT (num_objid_handles, objid_handles, BITCODE_H)
      VALUE_HANDLE (_obj->objid_handles[rcount1], objid_handles, 4, 340);
    END_REPEAT (objid_handles)
  }
#endif

DWG_OBJECT_END

//(80 + varies)
/// DXF as ACDBPLACEHOLDER
DWG_OBJECT (PLACEHOLDER)
  // no own data members
  // no SUBCLASS marker
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// SCALE (varies)
// 20.4.92 page 221
DWG_OBJECT (SCALE)
  SUBCLASS (AcDbScale)
  FIELD_BS (flag, 70); // always 0
  FIELD_T (name, 300);
  FIELD_BD (paper_units, 140);
  FIELD_BD (drawing_units, 141);
  FIELD_B (is_unit_scale, 290);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// VBA_PROJECT (81 + varies), a blob
DWG_OBJECT (VBA_PROJECT)

  SINCE (R_2000b) {
    SUBCLASS (AcDbVbaProject)
    ENCODER {
      if (!FIELD_VALUE (data)) // an imported size without its data
        FIELD_VALUE (data_size) = 0;
    }
#ifndef IS_JSON
    FIELD_BL (data_size, 90);
#endif
#ifndef IS_FREE
#  ifdef IS_ENCODER
    // since r2004 the VBA data are in the VBAProject section
    if (dat->version >= R_2004)
      {
      }
    else
#  endif
    if (!obj->size || _obj->data_size < obj->size)
      {
        FIELD_BINARY (data, FIELD_VALUE (data_size), 310);
      }
    else
      {
        LOG_ERROR ("Invalid data_size ignored");
        DECODER
        {
          // the data are in the VBAProject section
          if (dwg->vbaproject.size && dwg->vbaproject.unknown_bits)
            {
              FIELD_VALUE (data) = (BITCODE_RC *)malloc (dwg->vbaproject.size);
              if (FIELD_VALUE (data))
                {
                  memcpy (FIELD_VALUE (data), dwg->vbaproject.unknown_bits,
                          dwg->vbaproject.size);
                  FIELD_VALUE (data_size) = dwg->vbaproject.size;
                }
              else
                FIELD_VALUE (data_size) = 0;
            }
          else
            FIELD_VALUE (data_size) = 0;
        }
      }
#else
    FIELD_BINARY (data, FIELD_VALUE (data_size), 310);
#endif

    START_OBJECT_HANDLE_STREAM;
  }
  // before r2000 the data are not part of the object, but an import from DXF
  // or JSON still allocates them
  FREE {
    FIELD_BINARY (data, FIELD_VALUE (data_size), 0);
  }

DWG_OBJECT_END

#define MLEADER_CONTEXT_DATA_body                                                  \
  FIELD_BD (ctx.scale_factor, 40);                                                 \
  FIELD_3BD (ctx.content_base, 10);                                                \
  FIELD_BD (ctx.text_height, 41);                                                  \
  FIELD_BD (ctx.arrow_size, 140);                                                  \
  FIELD_BD (ctx.landing_gap, 145);                                                 \
  FIELD_BS (ctx.text_left, 174);                                                   \
  FIELD_BS (ctx.text_right, 175);                                                  \
  FIELD_BS (ctx.text_angletype, 176);                                              \
  FIELD_BS (ctx.text_alignment, 177);                                              \
  FIELD_B (ctx.has_content_txt, 290);                                              \
  if (FIELD_VALUE (ctx.has_content_txt))                                           \
    {                                                                              \
      DECODER { FIELD_VALUE (ctx.content.txt.type) = 2; }                          \
      FIELD_T (ctx.content.txt.default_text, 304);                                 \
      FIELD_3BD (ctx.content.txt.normal, 11);                                      \
      FIELD_HANDLE (ctx.content.txt.style, 5, 340);                                \
      FIELD_3BD (ctx.content.txt.location, 12);                                    \
      FIELD_3BD (ctx.content.txt.direction, 13);                                   \
      FIELD_BD (ctx.content.txt.rotation, 42);                                     \
      FIELD_BD (ctx.content.txt.width, 43);                                        \
      FIELD_BD (ctx.content.txt.height, 44);                                       \
      FIELD_BD (ctx.content.txt.line_spacing_factor, 45);                          \
      FIELD_BS (ctx.content.txt.line_spacing_style, 170);                          \
      FIELD_CMC (ctx.content.txt.color, 90);                                       \
      FIELD_BS (ctx.content.txt.alignment, 171);                                   \
      FIELD_BS (ctx.content.txt.flow, 172);                                        \
      FIELD_CMC (ctx.content.txt.bg_color, 91);                                    \
      FIELD_BD (ctx.content.txt.bg_scale, 141);                                    \
      FIELD_BL (ctx.content.txt.bg_transparency, 92);                              \
      FIELD_B (ctx.content.txt.is_bg_fill, 291);                                   \
      FIELD_B (ctx.content.txt.is_bg_mask_fill, 292);                              \
      FIELD_BS (ctx.content.txt.col_type, 173);                                    \
      FIELD_B (ctx.content.txt.is_height_auto, 293);                               \
      FIELD_BD (ctx.content.txt.col_width, 142);                                   \
      FIELD_BD (ctx.content.txt.col_gutter, 143);                                  \
      FIELD_B (ctx.content.txt.is_col_flow_reversed, 294);                         \
      FIELD_BL (ctx.content.txt.num_col_sizes, 0);                                 \
      /*VALUEOUTOFBOUNDS (ctx.content.txt.num_col_sizes, 5000)*/                   \
      FIELD_VECTOR (ctx.content.txt.col_sizes, BD, ctx.content.txt.num_col_sizes, 144); \
      FIELD_B (ctx.content.txt.word_break, 295);                                   \
      FIELD_B (ctx.content.txt.unknown, 0);                                        \
      DXF { VALUE_B (0, 296); }                                                    \
    }                                                                              \
  else /* a union. either txt or blk */                                            \
    {                                                                              \
      FIELD_B (ctx.has_content_blk, 296);                                          \
      if (FIELD_VALUE (ctx.has_content_blk))                                       \
        {                                                                          \
          DECODER { FIELD_VALUE (ctx.content.txt.type) = 1; }                      \
          FIELD_HANDLE (ctx.content.blk.block_table, 4, 341);                      \
          FIELD_3BD (ctx.content.blk.normal, 14);                                  \
          FIELD_3BD (ctx.content.blk.location, 15);                                \
          FIELD_3BD (ctx.content.blk.scale, 16);                                   \
          FIELD_BD (ctx.content.blk.rotation, 46);                                 \
          FIELD_CMC (ctx.content.blk.color, 93);                                   \
          FIELD_VECTOR_N (ctx.content.blk.transform, BD, 16, 47);                  \
        }                                                                          \
    }                                                                              \
                                                                                   \
  FIELD_3BD (ctx.base, 110);                                                       \
  FIELD_3BD (ctx.base_dir, 111);  /* dxf only 2d? */                               \
  FIELD_3BD (ctx.base_vert, 112); /* dxf only 2d */                                \
  FIELD_B (ctx.is_normal_reversed, 297);                                           \
  /* END MLEADER_AnnotContext */

#define MLEADER_CONTEXT_DATA_fields                                                \
  DXF_OR_PRINT { VALUE_TFF ("CONTEXT_DATA{", 300); } /* AcDbObjectContextData */   \
  MLEADER_CONTEXT_DATA_body

#define MLEADER_LEADERS_fields \
  FIELD_BL (ctx.num_leaders, 0); \
  VALUEOUTOFBOUNDS (ctx.num_leaders, 5000) /* MAX_LEADER_NUMBER */ \
  REPEAT (ctx.num_leaders, ctx.leaders, Dwg_LEADER_Node) \
  REPEAT_BLOCK \
      DXF_OR_PRINT { VALUE_TFF ("LEADER{", 302); } \
      SUB_FIELD_B (ctx.leaders[rcount1], has_lastleaderlinepoint, 290); \
      SUB_FIELD_B (ctx.leaders[rcount1], has_dogleg, 291); \
      if (FIELD_VALUE (ctx.leaders[rcount1].has_lastleaderlinepoint)) \
        SUB_FIELD_3BD (ctx.leaders[rcount1], lastleaderlinepoint, 10); \
      if (FIELD_VALUE (ctx.leaders[rcount1].has_dogleg)) \
        SUB_FIELD_3BD (ctx.leaders[rcount1], dogleg_vector, 11); \
      SUB_FIELD_BL (ctx.leaders[rcount1], num_breaks, 0); \
      VALUEOUTOFBOUNDS (ctx.leaders[rcount1].num_breaks, 5000) \
      REPEAT2 (ctx.leaders[rcount1].num_breaks, ctx.leaders[rcount1].breaks, Dwg_LEADER_Break) \
      REPEAT_BLOCK \
          SUB_FIELD_3BD (ctx.leaders[rcount1].breaks[rcount2], start, 11); \
          SUB_FIELD_3BD (ctx.leaders[rcount1].breaks[rcount2], end, 12); \
          SET_PARENT (ctx.leaders[rcount1].breaks[rcount2], (struct _dwg_LEADER_Line *)&_obj->ctx.leaders[rcount1]); \
      END_REPEAT_BLOCK \
      END_REPEAT (ctx.leaders[rcount1].breaks); \
      SUB_FIELD_BL (ctx.leaders[rcount1], branch_index, 90); \
      SUB_FIELD_BD (ctx.leaders[rcount1], dogleg_length, 40); \
      SUB_FIELD_BL (ctx.leaders[rcount1], num_lines, 0); \
      VALUEOUTOFBOUNDS (ctx.leaders[rcount1].num_lines, 5000) \
      REPEAT2 (ctx.leaders[rcount1].num_lines, ctx.leaders[rcount1].lines, Dwg_LEADER_Line) \
      REPEAT_BLOCK \
          DXF_OR_PRINT { VALUE_TFF ("LEADER_LINE{", 304); } \
          SUB_FIELD_BL (ctx.leaders[rcount1].lines[rcount2], num_points, 0); \
          FIELD_3DPOINT_VECTOR (ctx.leaders[rcount1].lines[rcount2].points, ctx.leaders[rcount1].lines[rcount2].num_points, 10); \
          SUB_FIELD_BL (ctx.leaders[rcount1].lines[rcount2], num_breaks, 0); \
          VALUEOUTOFBOUNDS (ctx.leaders[rcount1].lines[rcount2].num_breaks, 5000) \
          REPEAT3 (ctx.leaders[rcount1].lines[rcount2].num_breaks, ctx.leaders[rcount1].lines[rcount2].breaks, Dwg_LEADER_Break) \
          REPEAT_BLOCK \
              SUB_FIELD_3BD (ctx.leaders[rcount1].lines[rcount2].breaks[rcount3], start, 11); \
              SUB_FIELD_3BD (ctx.leaders[rcount1].lines[rcount2].breaks[rcount3], end, 12); \
              SET_PARENT (ctx.leaders[rcount1].lines[rcount2].breaks[rcount3], &_obj->ctx.leaders[rcount1].lines[rcount2]); \
          END_REPEAT_BLOCK \
          END_REPEAT (ctx.leaders[rcount1].lines[rcount2].breaks); \
          SUB_FIELD_BL (ctx.leaders[rcount1].lines[rcount2], line_index, 91); \
          SINCE (R_2010b) \
            { \
              SUB_FIELD_BS (ctx.leaders[rcount1].lines[rcount2], type, 170); \
              SUB_FIELD_CMC (ctx.leaders[rcount1].lines[rcount2], color, 92); \
              SUB_FIELD_HANDLE (ctx.leaders[rcount1].lines[rcount2], ltype, 5, 340); \
              SUB_FIELD_BLd (ctx.leaders[rcount1].lines[rcount2], linewt, 171); \
              SUB_FIELD_BD (ctx.leaders[rcount1].lines[rcount2], arrow_size, 40); \
              SUB_FIELD_HANDLE (ctx.leaders[rcount1].lines[rcount2], arrow_handle, 5, 341); \
              SUB_FIELD_BL (ctx.leaders[rcount1].lines[rcount2], flags, 93); \
            } \
            SET_PARENT (ctx.leaders[rcount1].lines[rcount2], &_obj->ctx.leaders[rcount1]); \
          DXF_OR_PRINT { VALUE_TFF ("}", 305); } \
        END_REPEAT_BLOCK \
      END_REPEAT (ctx.leaders[rcount1].lines) \
      SINCE (R_2010b) \
        SUB_FIELD_BS (ctx.leaders[rcount1], attach_dir, 271); \
      DXF_OR_PRINT { VALUE_TFF ("}", 303); } \
      SET_PARENT (ctx.leaders[rcount1], (struct _dwg_entity_MULTILEADER *)_obj); \
  END_REPEAT_BLOCK \
  END_REPEAT (ctx.leaders)



/* pg. 157, 20.4.48 (varies)
   AcDbMLeader
 */
DWG_ENTITY (MULTILEADER)

  HANDLE_UNKNOWN_BITS;
  SUBCLASS (AcDbMLeader)
  SINCE (R_2010b) {
    FIELD_BS (class_version, 270); // default 2. 1 <= r2004
    VALUEOUTOFBOUNDS (class_version, 10)
  }
#ifdef IS_DXF
  MLEADER_CONTEXT_DATA_fields;
#endif
  MLEADER_LEADERS_fields;

#ifndef IS_DXF
  MLEADER_CONTEXT_DATA_fields; // lgtm[cpp/use-after-free] codeql[cpp/use-after-free]
#endif
  SINCE (R_2010b)
    {
      FIELD_BS (ctx.text_top, 273);
      FIELD_BS (ctx.text_bottom, 272);
    }
  DXF_OR_PRINT { VALUE_TFF ("}", 301); }
  /* end CONTEXT_DATA */

  FIELD_HANDLE (mleaderstyle, 5, 340);
  FIELD_BLx (flags, 90); // override flags
  FIELD_BS (type, 170);
  FIELD_CMC (line_color, 91);
  FIELD_HANDLE (line_ltype, 5, 341);
  FIELD_BLd (line_linewt, 171);
  FIELD_B (has_landing, 290);
  FIELD_B (has_dogleg, 291);
  FIELD_BD (landing_dist, 41);
  DECODER {
    if (bit_isnan (FIELD_VALUE (landing_dist)))
      {
        FIELD_VALUE (landing_dist) = 0.0;
        return DWG_ERR_VALUEOUTOFBOUNDS;
      }
  }
  FIELD_HANDLE0 (arrow_handle, 5, 342);
  FIELD_BD0 (arrow_size, 42);
  FIELD_BS (style_content, 172);
  FIELD_HANDLE (text_style, 5, 343);
  FIELD_BS (text_left, 173);
  FIELD_BS (text_right, 95);
  FIELD_BS (text_angletype, 174);
  FIELD_BS (text_alignment, 175); // unknown at ODA
  FIELD_CMC (text_color, 92);
  FIELD_B (has_text_frame, 292);
  FIELD_HANDLE0 (block_style, 5, 344);
  FIELD_CMC (block_color, 93);
  FIELD_3BD (block_scale, 10);
  FIELD_BD (block_rotation, 43);
  FIELD_BS (style_attachment, 176);
  FIELD_B (is_annotative, 293);

  VERSIONS (R_14, R_2007)
    {
      FIELD_BL (num_arrowheads, 0);
      VALUEOUTOFBOUNDS (num_arrowheads, 5000)
      REPEAT (num_arrowheads, arrowheads, Dwg_LEADER_ArrowHead)
      REPEAT_BLOCK
          SUB_FIELD_B (arrowheads[rcount1],is_default, 94);
          SUB_FIELD_HANDLE (arrowheads[rcount1],arrowhead, 5, 345);
          SET_PARENT_OBJ (arrowheads[rcount1]);
      END_REPEAT_BLOCK
      END_REPEAT (arrowheads);
    }

  SINCE (R_14)
    {

      FIELD_BL (num_blocklabels, 0);
      VALUEOUTOFBOUNDS (num_blocklabels, 5000)
      REPEAT (num_blocklabels, blocklabels, Dwg_LEADER_BlockLabel)
      REPEAT_BLOCK
          SUB_FIELD_HANDLE (blocklabels[rcount1],attdef, 4, 330);
          SUB_FIELD_T (blocklabels[rcount1],label_text, 302);
          SUB_FIELD_BS (blocklabels[rcount1],ui_index, 177);
          SUB_FIELD_BD (blocklabels[rcount1],width, 44);
          SET_PARENT_OBJ (blocklabels[rcount1]);
      END_REPEAT_BLOCK
      END_REPEAT (blocklabels)
      FIELD_B (is_neg_textdir, 294);
      FIELD_BS (ipe_alignment, 178);
      FIELD_BS (justification, 179);
      FIELD_BD (scale_factor, 45);
    }

  SINCE (R_2010b)
    {
      FIELD_BS (attach_dir, 271);
      FIELD_BS (attach_top, 273);
      FIELD_BS (attach_bottom, 272);
    }
  SINCE (R_2013b)
    FIELD_B (is_text_extended, 295);

  COMMON_ENTITY_HANDLE_DATA;

DWG_ENTITY_END

/* par 20.4.87 (varies) */
DWG_OBJECT (MLEADERSTYLE)

  SUBCLASS (AcDbMLeaderStyle)
  SINCE (R_2010b) {
    IF_ENCODE_FROM_EARLIER {
      FIELD_VALUE (class_version) = 2;
    }
    // else set on EED for APPID “ACAD_MLEADERVER”
    FIELD_BS (class_version, 179);
    VALUEOUTOFBOUNDS (class_version, 10)
  }
  else {
    FIELD_VALUE (class_version) = 2;
    JSON { FIELD_BS (class_version, 0); }
  }
  FIELD_BS (content_type, 170);
  FIELD_BS (mleader_order, 171);
  FIELD_BS (leader_order, 172);
  FIELD_BL (max_points, 90);
  FIELD_BD (first_seg_angle, 40);
  FIELD_BD (second_seg_angle, 41);
  FIELD_BS (type, 173);
  FIELD_CMC (line_color, 91);
  FIELD_HANDLE (line_type, 5, 340);
  FIELD_BLd (linewt, 92);
  FIELD_B (has_landing, 290);
  FIELD_BD (landing_gap, 42);
  FIELD_B (has_dogleg, 291);
  FIELD_BD (landing_dist, 43);
  FIELD_T (description, 3);
  FIELD_HANDLE (arrow_head, 5, 341);
  FIELD_BD (arrow_head_size, 44);
  FIELD_T (text_default, 300);
  FIELD_HANDLE (text_style, 5, 342);
  FIELD_BS (attach_left, 174);
  FIELD_BS (attach_right, 178);
  if (FIELD_VALUE (class_version) >= 2) {
    ENCODER {
      LOG_TRACE("  with class_version 2:\n");
    }
    FIELD_BS (text_angle_type, 175);
  }
  FIELD_BS (text_align_type, 176);
  FIELD_CMC (text_color, 93); // as RGB only
  FIELD_BD (text_height, 45);
  FIELD_B (has_text_frame, 292);
  if (FIELD_VALUE (class_version) >= 2) {
    ENCODER {
      LOG_TRACE("  with class_version 2:\n");
    }
    FIELD_B (text_always_left, 297);
  } else {
    DXF {
      FIELD_B (text_always_left, 297); // in DXF always
    }
  }
  FIELD_BD (align_space, 46);
  FIELD_HANDLE (block, 5, 343);
  FIELD_CMC (block_color, 94);
  JSON {
    FIELD_3BD (block_scale, 0)
  } else {
    FIELD_BD (block_scale.x, 47);
    FIELD_BD (block_scale.y, 49);
    FIELD_BD (block_scale.z, 140);
  }
  FIELD_B (use_block_scale, 293);
  FIELD_BD (block_rotation, 141);
  FIELD_B (use_block_rotation, 294);
  FIELD_BS (block_connection, 177);
  FIELD_BD (scale, 142);
  // GH #1749: is_annotative comes first in the DWG, but second in the DXF
  DXF {
    FIELD_B (is_changed, 295);
    FIELD_B (is_annotative, 296);
  } else {
    FIELD_B (is_annotative, 296);
    FIELD_B (is_changed, 295);
  }
  FIELD_BD (break_size, 143);

  SINCE (R_2010b)
    {
      FIELD_BS (attach_dir, 271);
      FIELD_BS (attach_top, 273);
      FIELD_BS (attach_bottom, 272);
    }
  SINCE (R_2013b) {
    FIELD_B (text_extended, 298);
  }
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

////////////////////
// These variable objects are not described in the spec:
//

DWG_OBJECT (WIPEOUTVARIABLES)
  SUBCLASS (AcDbWipeoutVariables)
  //DXF { VALUE_BL (0, 90); } /* class_version */
  FIELD_BS (display_frame, 70);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// R2000+ picture. undocumented (varies)
// stable. cannot be encoded for now
DWG_ENTITY (WIPEOUT)

  // HANDLE_UNKNOWN_BITS;
  SUBCLASS (AcDbWipeout)
  // this must be an exact copy of AcDbRasterImage
  FIELD_BL (class_version, 90);
  VALUEOUTOFBOUNDS (class_version, 10)
  FIELD_3DPOINT (origin, 10);
  FIELD_3DPOINT (uvec, 11);
  FIELD_3DPOINT (vvec, 12);
  FIELD_2RD (image_size, 13); //2RD or 2BD? unknown says 2BD
  FIELD_HANDLE (imagedef, 5, 340);
  FIELD_BS (display_props, 70);
  FIELD_B (clipping, 280);
  FIELD_RC (brightness, 281);
  FIELD_RC (contrast, 282);
  FIELD_RC (fade, 283);
  FIELD_HANDLE (imagedefreactor, 3, 360);
  SINCE (R_2010b) {
    FIELD_B (clip_mode, 0);
  }
  // a rect clip boundary has exactly 2 verts in the file; the decoder
  // reads them without a count. The encoder and the dxf writer write a
  // rect with any other count as a polygon with that count, so the
  // written file reads back as imported
  ENCODER {
    if (FIELD_VALUE (clip_boundary_type) == 1
        && FIELD_VALUE (num_clip_verts) != 2)
      {
        LOG_WARN ("WIPEOUT: a rect clip boundary has " FORMAT_BL
                  " verts, written as a polygon",
                  FIELD_VALUE (num_clip_verts));
        FIELD_VALUE (clip_boundary_type) = 2;
      }
  }
  DXF {
    if (FIELD_VALUE (clip_boundary_type) == 1
        && FIELD_VALUE (num_clip_verts) != 2)
      {
        LOG_WARN ("WIPEOUT: a rect clip boundary has " FORMAT_BL
                  " verts, written as a polygon",
                  FIELD_VALUE (num_clip_verts));
        FIELD_VALUE (clip_boundary_type) = 2;
      }
  }
  FIELD_BS (clip_boundary_type, 71); // 1 rect, 2 polygon
  if (FIELD_VALUE (clip_boundary_type) == 1)
    FIELD_VALUE (num_clip_verts) = 2;
  else
    FIELD_BL (num_clip_verts, 91);
  COUNTOUTOFBOUNDS (num_clip_verts, 128, dat)
  FIELD_2RD_VECTOR (clip_verts, num_clip_verts, 14);
  DXF { SINCE (R_2010b) { // is_inverted
    FIELD_B (clip_mode, 290);
  } }
  COMMON_ENTITY_HANDLE_DATA;

DWG_ENTITY_END

// (varies)
DWG_OBJECT (PDFDEFINITION)
  SUBCLASS (AcDbUnderlayDefinition)
  FIELD_T (filename, 1);
  FIELD_T (name, 2);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (DGNDEFINITION)
  SUBCLASS (AcDbUnderlayDefinition)
  FIELD_T (filename, 1);
  FIELD_T (name, 2);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// no coverage
DWG_OBJECT (DWFDEFINITION)
  SUBCLASS (AcDbUnderlayDefinition)
  FIELD_T (filename, 1);
  FIELD_T (name, 2);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// (varies)
// In C++ as UNDERLAYREFERENCE. A bit better than WIPEOUT.
#define UNDERLAY_fields                                                 \
  SUBCLASS (AcDbUnderlayReference)                                      \
  FIELD_HANDLE (definition_id, 5, 340);                                 \
  FIELD_3BD (extrusion, 0);                                             \
  FIELD_3DPOINT (ins_pt, 10);                                           \
  FIELD_BD0 (angle, 0);                                                 \
  DXF {                                                                 \
    if (_obj->scale.x != 1.0 || _obj->scale.y != 1.0 || _obj->scale.z != 1.0) \
      FIELD_3BD_1 (scale, 41);                                          \
  }                                                                     \
  else {                                                                \
    FIELD_3BD_1 (scale, 41);                                            \
  }                                                                     \
  DXF {                                                                 \
    FIELD_BD0 (angle, 50);                                              \
    FIELD_BE (extrusion, 210);                                          \
  }                                                                     \
  FIELD_RC0 (flag, 280);                                                \
  FIELD_RCd (contrast, 281); /* 20-100. def: 100. DXF optional */       \
  FIELD_RCd (fade, 282);     /* 0-80. DXF opt */                        \
  FIELD_BL (num_clip_verts, 0);                                         \
  COUNTOUTOFBOUNDS (num_clip_verts, 128, dat)                           \
    FIELD_2RD_VECTOR (clip_verts, num_clip_verts, 11);                  \
  if (FIELD_VALUE (flag) & 16)                                          \
    {                                                                   \
      FIELD_BS0 (num_clip_inverts, 170);                                \
      FIELD_2RD_VECTOR (clip_inverts, num_clip_inverts, 12);            \
    }                                                                   \
  COMMON_ENTITY_HANDLE_DATA;

DWG_ENTITY (PDFUNDERLAY)
  UNDERLAY_fields
DWG_ENTITY_END

// no coverage yet
DWG_ENTITY (DGNUNDERLAY)
  UNDERLAY_fields
DWG_ENTITY_END

// no coverage yet
DWG_ENTITY (DWFUNDERLAY)
  UNDERLAY_fields
DWG_ENTITY_END

DWG_ENTITY (CAMERA) // i.e. a named view, not persistent in a DWG. CAMERADISPLAY=1
  //HANDLE_UNKNOWN_BITS
  COMMON_ENTITY_HANDLE_DATA;
  FIELD_HANDLE (view, 5, 0);
DWG_ENTITY_END

// sectionplane, r2007+
DWG_ENTITY (SECTIONOBJECT)
  //HANDLE_UNKNOWN_BITS
  SUBCLASS (AcDbSection)
  FIELD_BL (state, 90);
  FIELD_BL (flags, 91);
  FIELD_T (name, 1);
  FIELD_3BD (vert_dir, 10);
  FIELD_BD (top_height, 40);
  FIELD_BD (bottom_height, 41);
  FIELD_BS (indicator_alpha, 70);
  FIELD_CMTC (indicator_color, 62); //dxf doc bug: 63, 411
  FIELD_BL (num_verts, 92);
  FIELD_3DPOINT_VECTOR (verts, num_verts, 11);
  FIELD_BL (num_blverts, 93);
  FIELD_3DPOINT_VECTOR (blverts, num_blverts, 12);

  COMMON_ENTITY_HANDLE_DATA;
  FIELD_HANDLE (section_settings, 3, 360); // hard owner
DWG_ENTITY_END

DWG_OBJECT (SECTION_MANAGER)
  //HANDLE_UNKNOWN_BITS
  SUBCLASS (AcDbSectionManager)
  // set when the list of sections is not stored
  FIELD_B (is_live, 70);
  if (!FIELD_VALUE (is_live))
    {
      FIELD_BL (num_sections, 90);
    }
  START_OBJECT_HANDLE_STREAM;
  if (!FIELD_VALUE (is_live))
    {
      HANDLE_VECTOR (sections, num_sections, 4, 330);
    }
DWG_OBJECT_END

// Unstable
DWG_OBJECT (SECTION_SETTINGS)
  HANDLE_UNKNOWN_BITS;
  SUBCLASS (AcDbSectionSettings)
  FIELD_BL (curr_type, 90);
  FIELD_BL (num_types, 91);
  VALUEOUTOFBOUNDS (num_types, 4) // max 4 types: live on/off, 2d, 3d
  REPEAT (num_types, types, Dwg_SECTION_typesettings)
  REPEAT_BLOCK
      DXF { VALUE_TFF ("SectionTypeSettings", 1); }
      SUB_FIELD_BL (types[rcount1], type, 90);
      SUB_FIELD_BL (types[rcount1], generation, 91);
      SUB_FIELD_BL (types[rcount1], num_sources, 92);
      SUB_HANDLE_VECTOR (types[rcount1], sources, num_sources, 5, 330);
      SUB_FIELD_HANDLE (types[rcount1], destblock, 4, 331);
      SUB_FIELD_T (types[rcount1], destfile, 1);
      SUB_FIELD_BL (types[rcount1], num_geom, 93);
      REPEAT2 (types[rcount1].num_geom, types[rcount1].geom, Dwg_SECTION_geometrysettings)
      REPEAT_BLOCK
          DXF { VALUE_TFF ("SectionGeometrySettings", 2); }
          // the type of the owning type settings, and which geometry: 1 the
          // intersection boundary, 2 the intersection fill, 4 the background
          // lines, 8 the foreground lines, 16 the curve tangency lines
          SUB_FIELD_BL (types[rcount1].geom[rcount2], section_type, 90);
          SUB_FIELD_BL (types[rcount1].geom[rcount2], geometry, 91);
          SUB_FIELD_BL (types[rcount1].geom[rcount2], flags, 92);
          SUB_FIELD_CMTC (types[rcount1].geom[rcount2], color, 62);
          SUB_FIELD_T (types[rcount1].geom[rcount2], layer, 8);
          SUB_FIELD_T (types[rcount1].geom[rcount2], ltype, 6);
          SUB_FIELD_BD (types[rcount1].geom[rcount2], ltype_scale, 40);
          SUB_FIELD_T (types[rcount1].geom[rcount2], plotstyle, 1);
#ifdef IS_DXF
          VALUE_RSd ((BITCODE_BSd)_obj->types[rcount1].geom[rcount2].linewt, 370);
#else
          SUB_FIELD_BLd (types[rcount1].geom[rcount2], linewt, 370);
#endif
          SUB_FIELD_BS (types[rcount1].geom[rcount2], face_transparency, 70);
          SUB_FIELD_BS (types[rcount1].geom[rcount2], edge_transparency, 71);
          SUB_FIELD_BL (types[rcount1].geom[rcount2], hatch_type, 72);
          ENCODER {
            if (bit_empty_T (_obj->types[rcount1].geom[rcount2].hatch_pattern))
              {
                free (_obj->types[rcount1].geom[rcount2].hatch_pattern);
                _obj->types[rcount1].geom[rcount2].hatch_pattern = bit_utf8_to_T ("SOLID");
              }
          }
          SUB_FIELD_T (types[rcount1].geom[rcount2], hatch_pattern, 2);
          DECODER {
            if (bit_empty_T (_obj->types[rcount1].geom[rcount2].hatch_pattern))
              {
                free (_obj->types[rcount1].geom[rcount2].hatch_pattern);
                _obj->types[rcount1].geom[rcount2].hatch_pattern = bit_utf8_to_T ("SOLID");
              }
          }
          SUB_FIELD_BD (types[rcount1].geom[rcount2], hatch_angle, 41);
          SUB_FIELD_BD (types[rcount1].geom[rcount2], hatch_scale, 42);
          SUB_FIELD_BD (types[rcount1].geom[rcount2], hatch_spacing, 43);
          DXF { VALUE_TFF ("SectionGeometrySettingsEnd", 3); }
          SET_PARENT (types[rcount1].geom[rcount2], &_obj->types[rcount1]);
      END_REPEAT_BLOCK
      END_REPEAT (types[rcount1].geom)
      DXF { VALUE_TFF ("SectionTypeSettingsEnd", 3); }
      SET_PARENT_OBJ (types[rcount1]);
  END_REPEAT_BLOCK
  END_REPEAT (types)
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

#ifndef IS_DXF

/* UNKNOWN (varies)
   container to hold a unknown class entity, see classes.inc
   every DEBUGGING class holds a bits array, an prefix offset and a bitsize.
   It starts after the common_entity|object_data until and goes until the end
   of final padding, to the CRC.
   (obj->address+obj->common_size/8 .. obj->address+obj->size)
 */
DWG_ENTITY (UNKNOWN_ENT)
  HANDLE_UNKNOWN_BITS;
  //COMMON_ENTITY_HANDLE_DATA; // including this
DWG_ENTITY_END

/* container to hold a raw class object (varies) */
DWG_OBJECT (UNKNOWN_OBJ)
  HANDLE_UNKNOWN_BITS;
DWG_OBJECT_END

// just a dummy dwg filer, ignored for dxf.
// for now we use it as empty PROXY_OBJECT
DWG_OBJECT (DUMMY)
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

#endif /* IS_DXF */

DWG_OBJECT (LONG_TRANSACTION)
  HANDLE_UNKNOWN_BITS;
  SUBCLASS (AcDbLongTransaction)
  LOG_INFO ("TODO LONG_TRANSACTION\n");
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// (varies) UNSTABLE
DWG_OBJECT (OBJECT_PTR) //empty? only xdata. CAseDLPNTableRecord
  HANDLE_UNKNOWN_BITS;
  DEBUG_HERE_OBJ
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

/* In work area:
   The following entities/objects are all stored with partial fields,
   plus as raw bits for examples/unknown.
   Coverage might be missing for some cases, or field names may change.
 */

// abstract subclass. as field value. AutoCAD and ODA write just the value
// in the DXF, with the code as its DXF code, or the 309 NULL marker for
// -9999. The code 0 keeps its 70 before the marker.
#define AcDbEvalVariant_fields(value)                                         \
  {                                                                           \
    int dxf;                                                                  \
    DXF                                                                       \
    {                                                                         \
      if (!FIELD_VALUE (value.code))                                          \
        {                                                                     \
          VALUE_BS (0, 70);                                                   \
        }                                                                     \
    }                                                                         \
    else                                                                      \
    {                                                                         \
      SUB_FIELD_BSd (value, code, 70);                                        \
    }                                                                         \
    dxf = FIELD_VALUE (value.code);                                           \
    /* -9999 is the null variant, without a value */                          \
    if (dxf && (BITCODE_BSd)dxf != -9999)                                     \
      switch (dwg_resbuf_value_type (dxf))                                    \
        {                                                                     \
        case DWG_VT_REAL:                                                     \
          SUB_FIELD_BD (value, u.bd, dxf);                                    \
          break;                                                              \
        case DWG_VT_INT32:                                                    \
          SUB_FIELD_BL (value, u.bl, dxf);                                    \
          break;                                                              \
        case DWG_VT_INT16:                                                    \
          SUB_FIELD_BS (value, u.bs, dxf);                                    \
          break;                                                              \
        case DWG_VT_INT8:                                                     \
          SUB_FIELD_RC (value, u.rc, dxf);                                    \
          break;                                                              \
        case DWG_VT_STRING:                                                   \
          SUB_FIELD_T (value, u.text, dxf);                                   \
          break;                                                              \
        case DWG_VT_HANDLE:                                                   \
          SUB_FIELD_HANDLE (value, u.handle, 5, dxf);                         \
          break;                                                              \
        case DWG_VT_OBJECTID: /* soft/hard pointer, soft/hard owner */        \
          SUB_FIELD_HANDLE (value, u.handle,                                  \
                            (dxf < 340   ? 4                                  \
                             : dxf < 350 ? 5                                  \
                             : dxf < 360 ? 2                                  \
                             : dxf < 370 ? 3                                  \
                                         : 5),                                \
                            dxf);                                             \
          break;                                                              \
        case DWG_VT_BINARY:                                                   \
        case DWG_VT_POINT3D:                                                  \
        case DWG_VT_INVALID:                                                  \
        case DWG_VT_INT64:                                                    \
        case DWG_VT_BOOL:                                                     \
        default:                                                              \
          LOG_ERROR ("Invalid EvalVariant.value.type %d", dxf);               \
          break;                                                              \
        }                                                                     \
    else                                                                      \
      {                                                                       \
        DXF { VALUE_TFF ("AcDbEvalVariant NULL = -9999", 309) }               \
      }                                                                       \
  }

#define AcDbValueParam_fields(valprefix)                                \
  FIELD_BL (valprefix.class_version, 90);                               \
  FIELD_T (valprefix.name, 1);                                          \
  FIELD_BL (valprefix.unit_type, 90);                                   \
  FIELD_BL (valprefix.num_vars, 90);                                    \
  REPEAT2 (valprefix.num_vars, valprefix.vars, Dwg_VALUEPARAM_vars)     \
  REPEAT_BLOCK                                                          \
    AcDbEvalVariant_fields (valprefix.vars[rcount2].value);             \
    FIELD_HANDLE (valprefix.vars[rcount2].handle, 4, 330);              \
  END_REPEAT_BLOCK                                                      \
  END_REPEAT (valprefix.vars)                                           \
  FIELD_HANDLE (valprefix.controlled_objdep, 4, 330)

#define AcDbAssocDependency_fields                         \
  SUBCLASS (AcDbAssocDependency);                          \
  FIELD_BS (assocdep.class_version, 90); /* 2 */           \
  VALUEOUTOFBOUNDS (assocdep.class_version, 3);            \
  FIELD_BL (assocdep.status, 90);                          \
  FIELD_B (assocdep.is_read_dep, 290);                     \
  FIELD_B (assocdep.is_write_dep, 290);                    \
  FIELD_B (assocdep.is_attached_to_object, 290);           \
  FIELD_B (assocdep.is_delegating_to_owning_action, 290);  \
  FIELD_BLd (assocdep.order, 90); /* -1 or 0 or -10000 */  \
  FIELD_HANDLE (assocdep.dep_on, 4, 330);                  \
  FIELD_B (assocdep.has_name, 290);                        \
  if (FIELD_VALUE (assocdep.has_name)) {                   \
    FIELD_T (assocdep.name, 1);                            \
  }                                                        \
  FIELD_HANDLE (assocdep.readdep, 4, 330);                 \
  FIELD_HANDLE (assocdep.node, 4, 330);                    \
  FIELD_HANDLE (assocdep.dep_body, 3, 360);                \
  FIELD_BLd (assocdep.depbodyid, 90)

// (varies) STABLE
// See AcDbAssocDependency.h
DWG_OBJECT (ASSOCDEPENDENCY)
  HANDLE_UNKNOWN_BITS;
  SUBCLASS (AcDbAssocDependency);
  FIELD_BS (class_version, 90);
  VALUEOUTOFBOUNDS (class_version, 3);
  FIELD_BL (status, 90);
  FIELD_B (is_read_dep, 290);
  FIELD_B (is_write_dep, 290);
  FIELD_B (is_attached_to_object, 290);
  FIELD_B (is_delegating_to_owning_action, 290);
  FIELD_BLd (order, 90); /* -1 or 0 */
  FIELD_HANDLE (dep_on, 4, 330);
  FIELD_B (has_name, 290);
  if (FIELD_VALUE (has_name)) {
    FIELD_T (name, 1);
  }
  FIELD_HANDLE (readdep, 4, 330);
  FIELD_HANDLE (node, 4, 330);
  FIELD_HANDLE (dep_body, 3, 360);
  FIELD_BLd (depbodyid, 90);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

#define AcDbAssocActionParam_fields                                           \
  SUBCLASS (AcDbAssocActionParam)                                             \
  SINCE (R_2013b)                                                             \
  {                                                                           \
    if (!IF_IS_DXF)                                                           \
      _obj->is_r2013 = 1;                                                     \
  }                                                                           \
  FIELD_BS (is_r2013, 90);                                                    \
  SINCE (R_2013b)                                                             \
  {                                                                           \
    FIELD_BL (aap_version, 90);                                               \
  }                                                                           \
  FIELD_T (name, 1)

#define AcDbAssocActionBody_fields  \
  SUBCLASS (AcDbAssocActionBody)    \
  FIELD_BL (aab_version, 90)

// The AcDbAssocParamBasedActionBody subclass exists only before r2013b.
// in_dxf reads it by its marker from any DXF version, so free it whenever
// present. The DXF writers keep it when the source had it, unlike AutoCAD,
// which writes none to a r2013+ DXF (GH #1736).
#if defined(IS_FREE)
#  define PRE_PARAMBASED
#elif defined(IS_DXF)
#  define PRE_PARAMBASED                                                      \
    if (dat->from_version < R_2013b || dat->version < R_2013b)
#else
#  define PRE_PARAMBASED PRE (R_2013b)
#endif

// embedded struct, not inlined
#define AcDbAssocParamBasedActionBody_fields(pab)           \
  AcDbAssocParamBasedActionBody_fields_dep (pab, 1)

// the surface action bodies have no l5 and assocdep without values, as the
// ODA DXF of ASSOCPLANESURFACEACTIONBODY and the DWG of AutoCAD
#define AcDbAssocParamBasedActionBody_fields_dep(pab, has_dep) \
  PRE_PARAMBASED {                                          \
    SUBCLASS (AcDbAssocParamBasedActionBody);               \
    SUB_FIELD_BL (pab,version, 90);                         \
    SUB_FIELD_BL (pab,minor, 90);                           \
    SUB_FIELD_BL (pab,num_deps, 90);                        \
    SUB_HANDLE_VECTOR (pab,deps, num_deps, 3, 360);         \
    SUB_FIELD_BL (pab,l4, 90);                              \
    SUB_FIELD_BL (pab,num_values, 90);                      \
    if (has_dep && !FIELD_VALUE (pab.num_values)) {         \
      SUB_FIELD_BL (pab,l5, 90);                            \
      SUB_FIELD_HANDLE (pab,assocdep, 4, 330);              \
    }                                                       \
    REPEAT (pab.num_values, pab.values, Dwg_VALUEPARAM)     \
    REPEAT_BLOCK                                            \
        AcDbValueParam_fields (pab.values[rcount1])         \
    END_REPEAT_BLOCK                                        \
    END_REPEAT (pab.values)                                 \
  }

#define AcDbAssocSurfaceActionBody_fields(sab)                          \
  SUBCLASS (AcDbAssocSurfaceActionBody)                                 \
  SUB_FIELD_BL (sab,version, 90);                                       \
  SUB_FIELD_HANDLE (sab,assocdep, 5, 330);                              \
  SUB_FIELD_B  (sab,is_semi_assoc, 290);                                \
  SUB_FIELD_BL (sab,action_step_id, 90);                                \
  SUB_FIELD_B  (sab,has_transform_after_initial_creation, 290);         \
  if (FIELD_VALUE (sab.has_transform_after_initial_creation))           \
    {                                                                   \
      SUB_FIELD_VECTOR_N (sab, transform_after_initial_creation, BD,    \
                          16, 40);                                      \
    }                                                                   \
  SUB_FIELD_BS (sab,previous_evaluation_status, 70)

/* The fillet and the offset surface have no path */
#define AcDbAssocSurfaceActionBodyBase_fields               \
  AcDbAssocActionBody_fields;                               \
  AcDbAssocParamBasedActionBody_fields_dep (pab, 0);        \
  AcDbAssocSurfaceActionBody_fields (sab)

#define AcDbAssocPathBasedSurfaceActionBody_fields          \
  AcDbAssocSurfaceActionBodyBase_fields;                    \
  SUBCLASS (AcDbAssocPathBasedSurfaceActionBody)            \
  FIELD_BL (pbsab_status, 90)

// (varies) UNSTABLE
// works ok on all Surface_20* but this coverage seems limited.
// See AcDbAssocActionBody.h
DWG_OBJECT (ASSOCPLANESURFACEACTIONBODY)
  HANDLE_UNKNOWN_BITS;
  AcDbAssocPathBasedSurfaceActionBody_fields; // lgtm[cpp/use-after-free] codeql[cpp/use-after-free]
  SUBCLASS (AcDbAssocPlaneSurfaceActionBody)
  FIELD_BL (class_version, 90);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// (varies) UNSTABLE
DWG_OBJECT (ASSOCEXTENDSURFACEACTIONBODY)
  HANDLE_UNKNOWN_BITS;
  AcDbAssocPathBasedSurfaceActionBody_fields; // lgtm[cpp/use-after-free] codeql[cpp/use-after-free]
  SUBCLASS (AcDbAssocExtendSurfaceActionBody)
  FIELD_BL (class_version, 90);
  FIELD_RC (option, 280);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// (varies) UNSTABLE
// See AcDbAssocActionBody.h and ASSOCPLANESURFACEACTIONBODY
DWG_OBJECT (ASSOCEXTRUDEDSURFACEACTIONBODY)
  HANDLE_UNKNOWN_BITS;
  AcDbAssocPathBasedSurfaceActionBody_fields; // lgtm[cpp/use-after-free] codeql[cpp/use-after-free]
  SUBCLASS (AcDbAssocExtrudedSurfaceActionBody)
  FIELD_BL (class_version, 90);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// (varies) UNSTABLE
// See AcDbAssocActionBody.h and ASSOCPLANESURFACEACTIONBODY
DWG_OBJECT (ASSOCLOFTEDSURFACEACTIONBODY)
  HANDLE_UNKNOWN_BITS;
  AcDbAssocPathBasedSurfaceActionBody_fields; // lgtm[cpp/use-after-free] codeql[cpp/use-after-free]
  SUBCLASS (AcDbAssocLoftedSurfaceActionBody)
  FIELD_BL (class_version, 90);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// (varies) UNSTABLE
DWG_OBJECT (ASSOCNETWORKSURFACEACTIONBODY)
  HANDLE_UNKNOWN_BITS;
  AcDbAssocPathBasedSurfaceActionBody_fields; // lgtm[cpp/use-after-free] codeql[cpp/use-after-free]
  SUBCLASS (AcDbAssocNetworkSurfaceActionBody)
  FIELD_BL (class_version, 90);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// (varies) UNSTABLE
DWG_OBJECT (ASSOCOFFSETSURFACEACTIONBODY)
  HANDLE_UNKNOWN_BITS;
  AcDbAssocSurfaceActionBodyBase_fields; // lgtm[cpp/use-after-free] codeql[cpp/use-after-free]
  SUBCLASS (AcDbAssocOffsetSurfaceActionBody)
  FIELD_BL (class_version, 90);
  FIELD_B (repair, 290);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// (varies) UNSTABLE
// See AcDbAssocActionBody.h and ASSOCPLANESURFACEACTIONBODY
DWG_OBJECT (ASSOCREVOLVEDSURFACEACTIONBODY)
  HANDLE_UNKNOWN_BITS;
  AcDbAssocPathBasedSurfaceActionBody_fields; // lgtm[cpp/use-after-free] codeql[cpp/use-after-free]
  SUBCLASS (AcDbAssocRevolvedSurfaceActionBody)
  FIELD_BL (class_version, 90);
  FIELD_B (reverse_axis, 290);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// (varies) UNSTABLE
DWG_OBJECT (ASSOCTRIMSURFACEACTIONBODY)
  HANDLE_UNKNOWN_BITS;
  AcDbAssocPathBasedSurfaceActionBody_fields; // lgtm[cpp/use-after-free] codeql[cpp/use-after-free]
  SUBCLASS (AcDbAssocTrimSurfaceActionBody)
  FIELD_BL (class_version, 90);
  FIELD_B (auto_extend, 290);
  FIELD_B (untrimmed, 290);
  FIELD_BD (distance, 40);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// (varies) UNSTABLE
DWG_OBJECT (ASSOCBLENDSURFACEACTIONBODY)
  HANDLE_UNKNOWN_BITS;
  AcDbAssocPathBasedSurfaceActionBody_fields; // lgtm[cpp/use-after-free] codeql[cpp/use-after-free]
  SUBCLASS (AcDbAssocBlendSurfaceActionBody)
  FIELD_BL (class_version, 90);
  // the AcDbBlendOptions
  FIELD_B (simplify, 290);
  FIELD_B (b2, 291);
  FIELD_B (solid, 292);
  FIELD_BS (quality, 72);
  FIELD_B (has_coplanar_point, 293);
  if (FIELD_VALUE (has_coplanar_point))
    {
      FIELD_3BD (coplanar_point, 10);
    }
  FIELD_B (has_coplanar_direction, 294);
  if (FIELD_VALUE (has_coplanar_direction))
    {
      FIELD_3BD (coplanar_direction, 210);
    }
  FIELD_BS (drive_mode, 73);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// (varies) UNSTABLE
// See AcDbAssocActionBody.h and ASSOCPLANESURFACEACTIONBODY
DWG_OBJECT (ASSOCPATCHSURFACEACTIONBODY)
  HANDLE_UNKNOWN_BITS;
  AcDbAssocPathBasedSurfaceActionBody_fields; // lgtm[cpp/use-after-free] codeql[cpp/use-after-free]
  SUBCLASS (AcDbAssocPatchSurfaceActionBody)
  FIELD_BL (class_version, 90);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// (varies) UNSTABLE
DWG_OBJECT (ASSOCFILLETSURFACEACTIONBODY)
  HANDLE_UNKNOWN_BITS;
  AcDbAssocSurfaceActionBodyBase_fields; // lgtm[cpp/use-after-free] codeql[cpp/use-after-free]
  SUBCLASS (AcDbAssocFilletSurfaceActionBody)
  FIELD_BL (class_version, 90);
  FIELD_BS (trim_mode, 70);
  FIELD_2RD (hint_point1, 10);
  FIELD_2RD (hint_point2, 10);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

/*
TvVisualStyle:
  FIELD_T (name, 0);
  FIELD_B (is_default, 0);
 */

// r2007+ STABLE
// dbvisualstyle.h
DWG_OBJECT (VISUALSTYLE)
  SUBCLASS (AcDbVisualStyle)

  UNTIL (R_2007) {
    DECODER { // unstable might exit, use sane defaults
      FIELD_VALUE (edge_crease_angle) = 1.0;
      FIELD_VALUE (edge_opacity) = 1.0;
      FIELD_VALUE (edge_width) = 1;
      FIELD_VALUE (edge_silhouette_width) = 3; // or 5
      FIELD_VALUE (edge_overhang) = 6;
      FIELD_VALUE (edge_jitter) = 2;
      FIELD_VALUE (display_settings) = 1;
      SINCE (R_2010b) {
        FIELD_VALUE (internal_only) = 1;
        FIELD_VALUE (edge_crease_angle_int) = 1;
        FIELD_VALUE (edge_color_int) = 1;
        FIELD_VALUE (edge_opacity_int) = 1;
        FIELD_VALUE (edge_width_int) = 1;
        FIELD_VALUE (edge_overhang_int) = 1;
        FIELD_VALUE (edge_jitter_int) = 1;
        FIELD_VALUE (edge_silhouette_color_int) = 1;
        FIELD_VALUE (edge_silhouette_width_int) = 1;
      }
    }
  }

  FIELD_T (description, 2);
  FIELD_BL (style_type, 70); // enum of internal styles, 0-27
  PRE (R_2010b) {
    FIELD_BL (face_lighting_model, 71);
    FIELD_BL (face_lighting_quality, 72);
    FIELD_BL (face_color_mode, 73);
    DXF { FIELD_BL (face_modifier, 90); }
    FIELD_BD (face_opacity, 40);
    FIELD_BD (face_specular, 41);
    DXF { VALUE_BL (5, 62); } // color
    FIELD_CMC (face_mono_color, 63);
    FIELD_BL (face_modifier, 0);

    FIELD_BL (edge_model, 74);
    FIELD_BL (edge_style, 91);
    FIELD_CMC (edge_intersection_color, 64);
    FIELD_CMC (edge_obscured_color, 65);
    FIELD_BLd (edge_obscured_ltype, 75);
    DXF { FIELD_BL (edge_intersection_ltype, 175); }
    FIELD_BD (edge_crease_angle, 42);
    if (_obj->edge_crease_angle < -360.0 || _obj->edge_crease_angle > 360.0)
    {
      LOG_ERROR ("Invalid edge_crease_angle %f, skipping", _obj->edge_crease_angle);
      _obj->edge_crease_angle = 0.0;
      return DWG_ERR_VALUEOUTOFBOUNDS;
    }

    FIELD_BL (edge_modifier, 92);
    FIELD_CMC (edge_color, 66);
    FIELD_BD (edge_opacity, 43);
    FIELD_CAST (edge_width, BS, BL, 76); // 1
    FIELD_CAST (edge_overhang, BS, BL, 77); // 6
    FIELD_BL (edge_jitter, 78); // 2 documented as BS
    FIELD_CMC (edge_silhouette_color, 67);
    FIELD_CAST (edge_silhouette_width, BS, BL, 79); // 3 or 5
    FIELD_CAST (edge_halo_gap, RC, BL, 170); // 0
    FIELD_CAST (edge_isolines, BS, BL, 171);
    VALUEOUTOFBOUNDS (edge_isolines, 5000)
    FIELD_B (edge_do_hide_precision, 290);
    FIELD_CAST (edge_style_apply, BS, BL, 174);
    FIELD_CAST (edge_intersection_ltype, BS, BL, 0); // DXF above
    FIELD_BL (display_settings, 93); // 1
    FIELD_BLd (display_brightness_bl, 44); // 0
    DECODER {
      FIELD_VALUE (display_brightness) = (double)FIELD_VALUE (display_brightness_bl);
    }
#ifdef IS_DECODER
    if ((long)obj->hdlpos - (long)bit_position (dat) >= 1L + TYPE_MAXELEMSIZE (BL)) {
#endif
    FIELD_BL (display_shadow_type, 173); // 0
    DXF { FIELD_B (internal_only, 291); }
    SINCE (R_2007) {
      FIELD_BD (bd2007_45, 45);  // 0.0
    }
    FIELD_B (internal_only, 0);
#ifdef IS_DECODER
    }
#endif
  }
  SINCE (R_2010b) {
    // The DWG has always 2, the DXF 2 with r2010 and 3 since r2013
    DXF { VALUE_BS (dat->version < R_2013 ? 2 : 3, 177); }
    else {
      ENCODER {
        if (!_obj->ext_lighting_model || _obj->ext_lighting_model == 3)
          _obj->ext_lighting_model = 2;
      }
      FIELD_BS (ext_lighting_model, 177);
    }
    FIELD_B (internal_only, 291);
    if (!IF_IS_DXF || dat->version == R_2010 || dat->version == R_2010b) {
      FIELD_BL (face_lighting_model, 71);       FIELD_BS (face_lighting_model_int, 176);   /* 0 */
      FIELD_BL (face_lighting_quality, 72);     FIELD_BS (face_lighting_quality_int, 176); /* 1 */
      FIELD_BL (face_color_mode, 73);           FIELD_BS (face_color_mode_int, 176);       /* 2 */
      FIELD_CAST (face_modifier, BS, BL, 90);   FIELD_BS (face_modifier_int, 176);
      FIELD_BD (face_opacity, 40);              FIELD_BS (face_opacity_int, 176);
      FIELD_BD (face_specular, 41);             FIELD_BS (face_specular_int, 176);
      FIELD_CMC (face_mono_color, 63);          FIELD_BS (face_mono_color_int, 176);
      FIELD_BL (edge_model, 74);                FIELD_BS (edge_model_int, 176);
      FIELD_BL (edge_style, 91);                FIELD_BS (edge_style_int, 176);
      FIELD_CMC (edge_intersection_color, 64);  FIELD_BS (edge_intersection_color_int, 176);
      FIELD_CMC (edge_obscured_color, 65);      FIELD_BS (edge_obscured_color_int, 176);
      FIELD_BL (edge_obscured_ltype, 75);       FIELD_BS (edge_obscured_ltype_int, 176);
      FIELD_BL (edge_intersection_ltype, 175);  FIELD_BS (edge_intersection_ltype_int, 176);
      FIELD_BD (edge_crease_angle, 42);         FIELD_BS (edge_crease_angle_int, 176);
      FIELD_BL (edge_modifier, 92);             FIELD_BS (edge_modifier_int, 176); // this may be 0,1, or 2
      FIELD_CMC (edge_color, 66);               FIELD_BS (edge_color_int, 176);
      FIELD_BD (edge_opacity, 43);              FIELD_BS (edge_opacity_int, 176);
      FIELD_BL (edge_width, 76);                FIELD_BS (edge_width_int, 176);
      FIELD_BL (edge_overhang, 77);             FIELD_BS (edge_overhang_int, 176);
      FIELD_BL (edge_jitter, 78);               FIELD_BS (edge_jitter_int, 176);
      FIELD_CMC (edge_silhouette_color, 67);    FIELD_BS (edge_silhouette_color_int, 176);
      FIELD_BL (edge_silhouette_width, 79);     FIELD_BS (edge_silhouette_width_int, 176);
      FIELD_BL (edge_halo_gap, 170);            FIELD_BS (edge_halo_gap_int, 176);
      FIELD_BL (edge_isolines, 171);
      VALUEOUTOFBOUNDS (edge_isolines, 5000)    FIELD_BS (edge_isolines_int, 176);
      FIELD_B (edge_do_hide_precision, 290);    FIELD_BS (edge_do_hide_precision_int, 176);

      FIELD_BL (display_settings, 93);          FIELD_BS (display_settings_int, 176);
      FIELD_BD (display_brightness, 44);        FIELD_BS (display_brightness_int, 176);
      DECODER {
        if (FIELD_VALUE (display_brightness) >= -INT32_MAX && FIELD_VALUE (display_brightness) < INT32_MAX)
          FIELD_VALUE (display_brightness_bl) = (BITCODE_BLd)FIELD_VALUE (display_brightness);
      }
      FIELD_BL (display_shadow_type, 173);      FIELD_BS (display_shadow_type_int, 176);
    } /* DXF 2010 */

    SINCE (R_2013b) {
      DXF {
        if (!_obj->num_props) _obj->num_props = 58;
        FIELD_BS (num_props, 70);
        FIELD_BL (face_lighting_model, 90);       FIELD_BS (face_lighting_model_int, 176);   /* 0 */
        FIELD_BL (face_lighting_quality, 90);     FIELD_BS (face_lighting_quality_int, 176); /* 1 */
        FIELD_BL (face_color_mode, 90);           FIELD_BS (face_color_mode_int, 176);       /* 2 */
        FIELD_CAST (face_modifier, BS, BL, 90);   FIELD_BS (face_modifier_int, 176);
        FIELD_BD (face_opacity, 40);              FIELD_BS (face_opacity_int, 176);
        FIELD_BD (face_specular, 40);             FIELD_BS (face_specular_int, 176);
        FIELD_CMC (face_mono_color, 62);          FIELD_BS (face_mono_color_int, 176);
        FIELD_BL (edge_model, 90);                FIELD_BS (edge_model_int, 176);
        FIELD_BL (edge_style, 90);                FIELD_BS (edge_style_int, 176);
        FIELD_CMC (edge_intersection_color, 62);  FIELD_BS (edge_intersection_color_int, 176);
        FIELD_CMC (edge_obscured_color, 62);      FIELD_BS (edge_obscured_color_int, 176);
        FIELD_BL (edge_obscured_ltype, 90);       FIELD_BS (edge_obscured_ltype_int, 176);
        FIELD_BL (edge_intersection_ltype, 90);   FIELD_BS (edge_intersection_ltype_int, 176);
        FIELD_BD (edge_crease_angle, 40);         FIELD_BS (edge_crease_angle_int, 176);
        FIELD_BL (edge_modifier, 90);             FIELD_BS (edge_modifier_int, 176);
        FIELD_CMC (edge_color, 62);               FIELD_BS (edge_color_int, 176);
        FIELD_BD (edge_opacity, 40);              FIELD_BS (edge_opacity_int, 176);
        FIELD_BL (edge_width, 90);                FIELD_BS (edge_width_int, 176);
        FIELD_BL (edge_overhang, 90);             FIELD_BS (edge_overhang_int, 176);
        FIELD_BL (edge_jitter, 90);               FIELD_BS (edge_jitter_int, 176);
        FIELD_CMC (edge_silhouette_color, 62);    FIELD_BS (edge_silhouette_color_int, 176);
        FIELD_BL (edge_silhouette_width, 90);     FIELD_BS (edge_silhouette_width_int, 176);
        FIELD_BL (edge_halo_gap, 90);             FIELD_BS (edge_halo_gap_int, 176);
        FIELD_BL (edge_isolines, 90);             FIELD_BS (edge_isolines_int, 176);
        FIELD_B (edge_do_hide_precision, 290);    FIELD_BS (edge_do_hide_precision_int, 176);
        FIELD_BL (display_settings, 90);          FIELD_BS (display_settings_int, 176);
        FIELD_BD (display_brightness, 40);        FIELD_BS (display_brightness_int, 176);
        FIELD_BL (display_shadow_type, 90);       FIELD_BS (display_shadow_type_int, 176);
      }

      DECODER { FIELD_VALUE (num_props) = 58; }
      // 290 290 290 290 290 290 290 290 290 90 40 40
      // 90 62 90 90 62 290 90 90 90 290 90 62
      // 40 90 1 290 40 40
      FIELD_B (b_prop1c, 290);                FIELD_BS (b_prop1c_int, 176);
      FIELD_B (b_prop1d, 290);                FIELD_BS (b_prop1d_int, 176);
      FIELD_B (b_prop1e, 290);                FIELD_BS (b_prop1e_int, 176);
      FIELD_B (b_prop1f, 290);                FIELD_BS (b_prop1f_int, 176);
      FIELD_B (b_prop20, 290);                FIELD_BS (b_prop20_int, 176);
      FIELD_B (b_prop21, 290);                FIELD_BS (b_prop21_int, 176);
      FIELD_B (b_prop22, 290);                FIELD_BS (b_prop22_int, 176);
      FIELD_B (b_prop23, 290);                FIELD_BS (b_prop23_int, 176);
      FIELD_B (b_prop24, 290);                FIELD_BS (b_prop24_int, 176);
      FIELD_BL (bl_prop25, 90);               FIELD_BS (bl_prop25_int, 176);
      FIELD_BD (bd_prop26, 40);               FIELD_BS (bd_prop26_int, 176);
      FIELD_BD (bd_prop27, 40);               FIELD_BS (bd_prop27_int, 176);

      FIELD_BL (bl_prop28, 90);               FIELD_BS (bl_prop28_int, 176);
      FIELD_CMC (c_prop29, 62);               FIELD_BS (c_prop29_int, 176);
      FIELD_BL (bl_prop2a, 90);               FIELD_BS (bl_prop2a_int, 176);
      FIELD_BL (bl_prop2b, 90);               FIELD_BS (bl_prop2b_int, 176);
      FIELD_CMC (c_prop2c, 62);               FIELD_BS (c_prop2c_int, 176);
      FIELD_B (b_prop2d, 290);                FIELD_BS (b_prop2d_int, 176);
      FIELD_BL (bl_prop2e, 90);               FIELD_BS (bl_prop2e_int, 176);
      FIELD_BL (bl_prop2f, 90);               FIELD_BS (bl_prop2f_int, 176);
      FIELD_BL (bl_prop30, 90);               FIELD_BS (bl_prop30_int, 176);
      FIELD_B (b_prop31, 290);                FIELD_BS (b_prop31_int, 176);
      FIELD_BL (bl_prop32, 90);               FIELD_BS (bl_prop32_int, 176);
      FIELD_CMC (c_prop33, 62);               FIELD_BS (c_prop33_int, 176);

      FIELD_BD (bd_prop34, 40);               FIELD_BS (bd_prop34_int, 176);
      FIELD_BL (edge_wiggle, 90);             FIELD_BS (edge_wiggle_int, 176);  // prop 0x35
      FIELD_T (strokes, 1);                   FIELD_BS (strokes_int, 176);      // prop 0x36
      FIELD_B (b_prop37, 290);                FIELD_BS (b_prop37_int, 176);
      FIELD_BD (bd_prop38, 40);               FIELD_BS (bd_prop38_int, 176);
      FIELD_BD (bd_prop39, 40);               FIELD_BS (bd_prop39_int, 176);
    }
  }
  // out_dxf may have set it from the roundtrip XRECORD of an earlier DWG
#ifdef IS_FREE
  FREE_IF (_obj->strokes);
#endif
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

/* LIGHT: SpotLight, PointLight, DistantLight. dbLight.h
 */
DWG_ENTITY (LIGHT)

  SUBCLASS (AcDbLight);
  FIELD_BL (class_version, 90);
  VALUEOUTOFBOUNDS (class_version, 10)
  FIELD_T (name, 1);
  FIELD_BL (type, 70);
  LOG_LIGHT_TYPE
  FIELD_B (status, 290);
#ifdef IS_DXF
  UNTIL (R_2000i) {
    FIELD_BL (light_color.rgb, 90);
  } else {
    FIELD_CMC (light_color, 63);
  }
#else
  FIELD_CMC (light_color, 63);
#endif
  FIELD_B (plot_glyph, 291); /* if it's plottable */
  FIELD_BD (intensity, 40);
  FIELD_3BD (position, 10);
  FIELD_3BD (target, 11);
  FIELD_BL (attenuation_type, 72);
  LOG_LIGHT_ATTENUATION_TYPE
  FIELD_B (use_attenuation_limits, 292);
  FIELD_BD (attenuation_start_limit, 41);
  FIELD_BD (attenuation_end_limit, 42);
  FIELD_BD (hotspot_angle, 50);
  FIELD_BD (falloff_angle, 51);
  FIELD_B (cast_shadows, 293);
  FIELD_BL (shadow_type, 73);
  FIELD_BS (shadow_map_size, 91);
  FIELD_RCd (shadow_map_softness, 280);

  DECODER {
    // LIGHTINGUNITS is a member of the AcDbVariableDictionary
    // NOD => DICTIONARY => DICTIONARYVAR
    // may not be cached
    BITCODE_T value = dwg_variable_dict (dwg, "LIGHTINGUNITS");
    LOG_TRACE_T_AS ("vardict.LIGHTINGUNITS", value, T, 0);
    if (bit_eq_T (value, "2")) /* PHOTOMETRIC */
      FIELD_VALUE (is_photometric) = 1;
  }
  LOG_TRACE ("is_photometric: %d\n", FIELD_VALUE (is_photometric));
  if (FIELD_VALUE (is_photometric))
  {
    FIELD_B (has_photometric_data, 1);
    // IES light model
    if (FIELD_VALUE (has_photometric_data))
      {
        DXF { VALUE_B (0, 295); }
        FIELD_B (has_webfile, 290);
        FIELD_T (webfile, 300);
        FIELD_BS (physical_intensity_method, 70);
        FIELD_BD (physical_intensity, 40);
        FIELD_BD (illuminance_dist, 41);
        FIELD_BS (lamp_color_type, 71); //0: temp. in kelvin, 1: as preset
        FIELD_BD (lamp_color_temp, 42);
        FIELD_BS (lamp_color_preset, 72);
        FIELD_3BD_1 (web_rotation, 43);
        // ExtendedLigthShape
        FIELD_BS (extlight_shape, 73);
        LOG_LIGHT_EXTLIGHT_SHAPE
        FIELD_BD (extlight_length, 46);
        FIELD_BD (extlight_width, 47);
        FIELD_BD (extlight_radius, 48);
        FIELD_BS (webfile_type, 74);
        FIELD_BS (web_symetry, 75);
        FIELD_BS (has_target_grip, 76); //bool
        FIELD_BD (web_flux, 49);
        FIELD_BD (web_angle1, 50);
        FIELD_BD (web_angle2, 51);
        FIELD_BD (web_angle3, 52);
        FIELD_BD (web_angle4, 53);
        FIELD_BD (web_angle5, 54);
        FIELD_BS (glyph_display_type, 77);
      }
  }
  COMMON_ENTITY_HANDLE_DATA;

DWG_ENTITY_END

// (varies)
// ENHANCEDBLOCK => AcDbDynamicBlockRoundTripPurgePreventer
// DXF: ACDB_DYNAMICBLOCKPURGEPREVENTER_VERSION
// same struct as BLOCKREPRESENTATION
DWG_OBJECT (DYNAMICBLOCKPURGEPREVENTER)
  HANDLE_UNKNOWN_BITS;
  SUBCLASS (AcDbDynamicBlockPurgePreventer)
  FIELD_BS (flag, 70); //1 class_version would be 90
  START_OBJECT_HANDLE_STREAM;
  FIELD_HANDLE (block, 5, 0)
DWG_OBJECT_END

// ACDB_BLOCKREPRESENTATION_DATA
// same struct as above
DWG_OBJECT (BLOCKREPRESENTATION)
  HANDLE_UNKNOWN_BITS;
  SUBCLASS (AcDbBlockRepresentationData)
  FIELD_BS (flag, 70);
  START_OBJECT_HANDLE_STREAM;
  FIELD_HANDLE (block, 3, 340);
DWG_OBJECT_END

// UNSTABLE
DWG_OBJECT (DBCOLOR)
  SUBCLASS (AcDbColor)
  FIELD_CMC (color, 62);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// (varies) UNSTABLE
// dbhelix.h
DWG_ENTITY (HELIX)
  HANDLE_UNKNOWN_BITS;
  SUBCLASS (AcDbSpline)
  FIELD_BL (scenario, 0);
  LOG_SPLINE_SCENARIO
  UNTIL (R_2013) {
    if (FIELD_VALUE (scenario) != 1 && FIELD_VALUE (scenario) != 2)
      LOG_ERROR ("unknown scenario %d", FIELD_VALUE (scenario));
    DECODER {
      if (FIELD_VALUE (scenario) == 1)
        FIELD_VALUE (splineflags) = 8;
      else if (FIELD_VALUE (scenario) == 2)
        FIELD_VALUE (splineflags) = 9;
    }
  }
  SINCE (R_2013b) {
    FIELD_BL (splineflags, 0);
    LOG_SPLINE_SPLINEFLAGS
    FIELD_BL (knotparam, 0);
    LOG_SPLINE_KNOTPARAM
    // fit points only with method fit points and bit 8. splineflags 1
    // alone is a control point spline (GH #1774)
    if ((FIELD_VALUE (splineflags) & 9) == 9)
      FIELD_VALUE (scenario) = 2;
    if (FIELD_VALUE (knotparam) == 15)
      FIELD_VALUE (scenario) = 1;
  }

  // extrusion on planar
  DXF { VALUE_RD (0.0, 210); VALUE_RD (0.0, 220); VALUE_RD (1.0, 230);
        FIELD_BL (flag, 70);
      }
  FIELD_BL (degree, 71);

  if (FIELD_VALUE (scenario) & 1) { // spline
    FIELD_B (rational, 0); // flag bit 2
    FIELD_B (closed_b, 0); // flag bit 0
    FIELD_B (periodic, 0); // flag bit 1
    FIELD_BD (knot_tol, 42); // def: 0.0000001
    FIELD_BD (ctrl_tol, 43); // def: 0.0000001
    FIELD_BL (num_knots, 72);
    FIELD_BL (num_ctrl_pts, 73);
    FIELD_B (weighted, 0);

    DECODER {
      // not 32
      FIELD_VALUE (flag) = 8 +          /* planar */
        FIELD_VALUE (closed_b) +        /* 1 */
        (FIELD_VALUE (periodic) << 1) + /* 2 */
        (FIELD_VALUE (rational) << 2);  /* 4 */
        // ignore method fit points and closed bits
        /*((FIELD_VALUE (splineflags) & ~5) << 7)*/
      LOG_TRACE ("=> flag: %d [70]\n", FIELD_VALUE (flag));
    }
    FIELD_VECTOR (knots, BD, num_knots, 40);
    REPEAT (num_ctrl_pts, ctrl_pts, Dwg_SPLINE_control_point)
    REPEAT_BLOCK
        SUB_FIELD_3BD_inl (ctrl_pts[rcount1], xyz, 10);
        if (!FIELD_VALUE (weighted))
          FIELD_VALUE (ctrl_pts[rcount1].w) = 0; // skipped when encoding
        else
          SUB_FIELD_BD (ctrl_pts[rcount1], w, 41);
        SET_PARENT (ctrl_pts[rcount1], (Dwg_Entity_SPLINE*)_obj);
    END_REPEAT_BLOCK
    END_REPEAT (ctrl_pts);
  }
  else { // bezier spline, scenario 2
    DECODER {
      // flag 32 in DXF
      FIELD_VALUE (flag) = 8 + 32 + // planar, not rational
        // ignore method fit points and closed bits
        ((FIELD_VALUE (splineflags) & ~5) << 7);
      LOG_TRACE ("=> flag: %d [70]\n", FIELD_VALUE (flag));
    }
    FIELD_BD (fit_tol, 44); // def: 0.0000001
    FIELD_3BD (beg_tan_vec, 12);
    FIELD_3BD (end_tan_vec, 13);
    FIELD_BL (num_fit_pts, 74);
    FIELD_3DPOINT_VECTOR (fit_pts, num_fit_pts, 11);
  }

  // DXF and JSON imports may have all the arrays, with any scenario
#ifdef IS_FREE
  FREE_IF (_obj->knots);
  FREE_IF (_obj->ctrl_pts);
  FREE_IF (_obj->fit_pts);
#endif

  SUBCLASS (AcDbHelix)
  FIELD_BL (major_version, 90);
  FIELD_BL (maint_version, 91);
  FIELD_3BD (axis_base_pt, 10);
  FIELD_3BD (start_pt, 11);
  FIELD_3BD (axis_vector, 12);
  FIELD_BD (radius, 40);
  FIELD_BD (turns, 41);
  FIELD_BD (turn_height, 42);
  FIELD_B (handedness, 290);
  FIELD_RC (constraint_type, 280);

  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

/* Until r2010 the AcDbAssocActionBody writes the param based level, whose
   l5 and assocdep are the version and the assoc_dep of this level. Since
   r2013 the AcDbAssocActionBody version (2), then this version (0). */
#define AcDbAssocAnnotationActionBody_fields      \
  UNTIL (R_2010) {                                \
    AcDbAssocActionBody_fields;                   \
    AcDbAssocParamBasedActionBody_fields (pab);   \
  }                                               \
  LATER_VERSIONS {                                \
    DXF { SUBCLASS (AcDbAssocActionBody); }       \
    FIELD_BS (aab_version, 90);                   \
    FIELD_BS (aaab_version, 90);                  \
    FIELD_HANDLE (assoc_dep, 4, 330);             \
  }

// undocumented fields, unstable, but looks stable.
// types: Sphere|Cylinder|Cone|Torus|Box|Wedge|Pyramid
DWG_ENTITY (MESH)
  SUBCLASS (AcDbSubDMesh)
  FIELD_BS (dlevel, 71);       // version, 2
  FIELD_B (is_watertight, 72); // blend_crease 0
  // DXF 91 is the subdivision level, not a vertex count. Only the
  // level 0 mesh follows.
  FIELD_BL (num_subdiv_vertex, 91);
  FIELD_BL (num_vertex, 92); //14 @14
  FIELD_3DPOINT_VECTOR (vertex, num_vertex, 10);
  FIELD_BL (num_faces, 93); // 30
  FIELD_VECTOR (faces, BL, num_faces, 90);

  FIELD_BL (num_edges, 94); // 19
  REPEAT (num_edges, edges, Dwg_MESH_edge)
  REPEAT_BLOCK
      SUB_FIELD_BL (edges[rcount1], idxfrom, 90);
      SUB_FIELD_BL (edges[rcount1], idxto, 90);
      SET_PARENT_OBJ (edges[rcount1]);
  END_REPEAT_BLOCK
  END_REPEAT (edges);
  // or FIELD_VECTOR (edges, BL, num_edges * 2, 90);
  FIELD_BL (num_crease, 95); // edge creases 19
  FIELD_VECTOR (crease, BD, num_crease, 140);
  // the color, material and mapper overrides of single faces, edges or
  // vertices
  FIELD_BL (num_subent_overrides, 90);
  VALUEOUTOFBOUNDS (num_subent_overrides, 50000);
  REPEAT (num_subent_overrides, subent_overrides, Dwg_MESH_subent_override)
  REPEAT_BLOCK
      SUB_FIELD_BL (subent_overrides[rcount1], subent, 91);
      SUB_FIELD_BL (subent_overrides[rcount1], num_props, 92);
      SET_PARENT_OBJ (subent_overrides[rcount1]);
      VALUEOUTOFBOUNDS (subent_overrides[rcount1].num_props, 4);
      REPEAT2 (subent_overrides[rcount1].num_props,
               subent_overrides[rcount1].props, Dwg_MESH_subent_prop)
      REPEAT_BLOCK
#define prop subent_overrides[rcount1].props[rcount2]
          SUB_FIELD_BL (prop, type, 90);
          SET_PARENT (prop, &_obj->subent_overrides[rcount1]);
          switch (FIELD_VALUE (prop.type))
            {
            case 0:
              SUB_FIELD_CMC (prop, color, 62);
              break;
            case 1:
              SUB_FIELD_HANDLE (prop, material, 5, 330);
              break;
            case 2:
              SUB_FIELD_BL (prop, value, 90);
              break;
            case 3: // the mapper is not in the DXF
              SUB_FIELD_BS (prop, mapper_projection, 0);
              SUB_FIELD_BS (prop, mapper_autotransform, 0);
              SUB_FIELD_BS (prop, mapper_u_tiling, 0);
              SUB_FIELD_BS (prop, mapper_v_tiling, 0);
              SUB_FIELD_VECTOR_N (prop, mapper_transmatrix, BD, 16, 0);
              break;
            default:
              LOG_ERROR ("Invalid MESH subent prop type " FORMAT_BL,
                         FIELD_VALUE (prop.type));
              error |= DWG_ERR_INVALIDTYPE;
              break;
            }
      END_REPEAT_BLOCK
      END_REPEAT (subent_overrides[rcount1].props);
  END_REPEAT_BLOCK
  END_REPEAT (subent_overrides);
#undef prop
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// unstable
DWG_OBJECT (LIGHTLIST)
  HANDLE_UNKNOWN_BITS;
  SUBCLASS (AcDbLightList)
  FIELD_BL (class_version, 90);
  FIELD_BL (num_lights, 90);
  REPEAT (num_lights, lights, Dwg_LIGHTLIST_light)
  REPEAT_BLOCK
      // ODA writes the handle in the main data stream, with the code 0
#if defined(IS_DECODER)
      {
        Dwg_Object_Ref *_hr = dwg_decode_handleref (dat, obj, dwg);
        _obj->lights[rcount1].handle = _hr;
        if (_hr)
          LOG_TRACE ("lights[%d].handle: " FORMAT_REF " [H 5]\n",
                     (int)rcount1, ARGS_REF (_hr));
      }
#elif defined(IS_ENCODER)
      {
        Dwg_Object_Ref *_hr = _obj->lights[rcount1].handle;
        Dwg_Handle _h = { 0, 0, 0, 0UL };
        if (_hr)
          _h = _hr->handleref;
        _h.code = 0;
        bit_write_H (dat, &_h);
        LOG_TRACE ("lights[%d].handle: " FORMAT_H " [H 5]\n", (int)rcount1,
                   ARGS_H (_h));
      }
#else
      SUB_FIELD_HANDLE (lights[rcount1],handle, 5, 5)
#endif
      SUB_FIELD_T (lights[rcount1],name, 1)
  END_REPEAT_BLOCK
  END_REPEAT (lights)
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// hard-owned child of AcDbViewportTableRecord or AcDbViewport 361
// DXF docs put that as Entity, wrong!
DWG_OBJECT (SUN)
  SUBCLASS (AcDbSun)
  FIELD_BL (class_version, 90);
  VALUEOUTOFBOUNDS (class_version, 10)
  FIELD_B (is_on, 290);       // status, isOn
  FIELD_CMC (color, 63);      // with 421
  FIELD_BD (intensity, 40);   //
  FIELD_B (has_shadow, 291);  // shadow on/off
  FIELD_BL (julian_day, 91);
  FIELD_BL (msecs, 92);
  FIELD_B (is_dst, 292);      // isDayLightSavingsOn
  FIELD_BL (shadow_type, 70); // 0 raytraced, 1 shadow maps
  VALUEOUTOFBOUNDS (shadow_type, 2)
  FIELD_BS (shadow_mapsize, 71); // max 3968
  VALUEOUTOFBOUNDS (shadow_mapsize, 3968)
  FIELD_RCd (shadow_softness, 280);

  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

#define AcDbRenderSettings_fields                                             \
    SUBCLASS (AcDbRenderSettings)                                             \
    FIELD_BL (class_version, 90);                                             \
    FIELD_T (name, 1);                                                        \
    FIELD_B (materials_enabled, 290);                                               \
    FIELD_B (texture_sampling, 290);                                    \
    FIELD_B (backfaces_enabled, 290);                                         \
    FIELD_B (shadows_enabled, 290);                                     \
    FIELD_T (preview_image_file_name, 1);                                      \
    FIELD_T (description, 1);                                                 \
    FIELD_BL (display_index, 90);

DWG_OBJECT (RENDERSETTINGS)
  AcDbRenderSettings_fields;
  SINCE (R_2013) {
    FIELD_B (is_predefined, 290);
  }
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (MENTALRAYRENDERSETTINGS)
  AcDbRenderSettings_fields;
  SUBCLASS (AcDbMentalRayRenderSettings);
  FIELD_BL (mr_version, 90); /* = 2 */
  FIELD_BL (sampling_min, 90);
  FIELD_BL (sampling_max, 90);
  FIELD_BL (sampling_mr_filter, 70);
  FIELD_BD (sampling_filter1, 40);
  FIELD_BD (sampling_filter2, 40);
  FIELD_BD (sampling_contrast_color1, 40);
  FIELD_BD (sampling_contrast_color2, 40);
  FIELD_BD (sampling_contrast_color3, 40);
  FIELD_BD (sampling_contrast_color4, 40);
  FIELD_BL (shadow_mode, 70);
  FIELD_B  (shadow_maps_enabled, 290);
  FIELD_B  (ray_tracing_enabled, 290);
  FIELD_BL (ray_trace_depth1, 90);
  FIELD_BL (ray_trace_depth2, 90);
  FIELD_BL (ray_trace_depth3, 90);
  FIELD_B  (global_illumination_enabled, 290);
  FIELD_BL (gi_sample_count, 90);
  FIELD_B  (gi_sample_radius_enabled, 290);
  FIELD_BD (gi_sample_radius, 40);
  FIELD_BL (gi_photons_per_light, 90);
  FIELD_BL (photon_trace_depth1, 90);
  FIELD_BL (photon_trace_depth2, 90);
  FIELD_BL (photon_trace_depth3, 90);
  FIELD_B  (final_gathering_enabled, 290);
  FIELD_BL (fg_ray_count, 90);
  FIELD_B  (fg_sample_radius_state1, 290);
  FIELD_B  (fg_sample_radius_state2, 290);
  FIELD_B  (fg_sample_radius_state3, 290);
  FIELD_BD (fg_sample_radius1, 40);
  FIELD_BD (fg_sample_radius2, 40);
  FIELD_BD (light_luminance_scale, 40);
  FIELD_BL (diagnostics_mode, 70);
  FIELD_BL (diagnostics_grid_mode, 70);
  FIELD_BD (diagnostics_grid_float, 40);
  FIELD_BL (diagnostics_photon_mode, 70);
  FIELD_BL (diagnostics_bsp_mode, 70);
  FIELD_B  (export_mi_enabled, 290);
  FIELD_T  (export_mi_file_name, 1);
  FIELD_BL (tile_size, 90);
  FIELD_BL (tile_order, 70);
  FIELD_BL (memory_limit, 90);
  FIELD_B  (diagnostics_samples_mode, 290);
  FIELD_BD (energy_multiplier, 40);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (RAPIDRTRENDERSETTINGS)
  AcDbRenderSettings_fields;
  SUBCLASS (AcDbRapidRTRenderSettings)
  FIELD_BL (rapidrt_version, 90);
  FIELD_BL (render_target, 70); // level=0, time=1, infinite=2
  FIELD_BL (render_level, 90);
  FIELD_BL (render_time, 90);
  FIELD_BL (lighting_model, 70); // simplistic=0, basic=1, advanced=2
  FIELD_BL (filter_type, 70);
  FIELD_BD (filter_width, 40);
  FIELD_BD (filter_height, 40);
  FIELD_B (is_predefined, 290);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

/* MATERIAL classes */

// each color writes RC flag, BD factor, BL rgb if flag=1
#define MAT_COLOR(color, dxf1, dxf2, dxf3)                                    \
  {                                                                           \
    FIELD_RC (color.flag, dxf1);     /* 0 Use current color, 1 Override */    \
    FIELD_BD (color.factor, dxf2);   /* 0.0 - 1.0 */                          \
    if (_obj->color.flag == 1)                                                \
      {                                                                       \
        FIELD_BLx (color.rgb, dxf3);                                          \
      }                                                                       \
  }

// We need to declare it first, because it's recursive. Only here
DWG_SUBCLASS_DECL (MATERIAL, Texture_diffusemap);

/* if source == 2 */
#define MAT_TEXTURE(map, value)                                               \
  {                                                                           \
    FIELD_BS (map.texturemode, 277);                                          \
    if (FIELD_VALUE (map.texturemode) == 0)                                   \
      {                                                                       \
        /* woodtexture */                                                     \
        MAT_COLOR (map.color1, 278, 460, 95);                                 \
        MAT_COLOR (map.color2, 279, 461, 96);                                 \
        FIELD_BD (map.radial_noise, 462);                                     \
        FIELD_BD (map.axial_noise, 463);                                      \
        FIELD_BD (map.grain_thickness, 464);                                  \
      }                                                                       \
    else if (FIELD_VALUE (map.texturemode) == 1)                              \
      {                                                                       \
        /* marbletexture */                                                   \
        MAT_COLOR (map.color1, 280, 465, 97);                                 \
        MAT_COLOR (map.color2, 281, 466, 98);                                 \
      }                                                                       \
    else if (FIELD_VALUE (map.texturemode) == 2)                              \
      {                                                                       \
        /* generic texture variant */                                         \
        FIELD_BS (genproctype, 0);                                            \
        switch (_obj->genproctype) {                                          \
        case 1:                                                               \
          FIELD_B (genprocvalbool, 291); break;                               \
        case 2:                                                               \
          FIELD_BS (genprocvalint, 271); break;                               \
        case 3:                                                               \
          FIELD_BD (genprocvalreal, 469); break;                              \
        case 4:                                                               \
          FIELD_CMC (genprocvalcolor, 62); break;                             \
        case 5:                                                               \
          FIELD_T (genprocvaltext, 301); break;                               \
        case 6:                                                               \
          DECODER                                                             \
          {                                                                   \
            if (_obj->gentextures)                                            \
              {                                                               \
                LOG_ERROR ("recursive MATERIAL.gentextures");                 \
                return DWG_ERR_VALUEOUTOFBOUNDS;                              \
              }                                                               \
          }                                                                   \
          FIELD_BS (num_gentextures, 0);                                      \
          REPEAT (num_gentextures, gentextures, Dwg_MATERIAL_gentexture)      \
          REPEAT_BLOCK                                                        \
            _obj->gentextures[rcount1].material = _obj;                       \
            SUB_FIELD_T (gentextures[rcount1], genprocname, 300);             \
            /* The texture is read into the same MATERIAL. Only the decoder */ \
            /* recurses, the others would re-enter this case forever. */      \
            DECODER                                                           \
            {                                                                 \
              LOG_WARN ("recursive MATERIAL.gentextures");                    \
              CALL_SUBCLASS (_obj->gentextures[rcount1].material, MATERIAL,   \
                             Texture_diffusemap);                             \
            }                                                                 \
            SET_PARENT_OBJ (gentextures[rcount1]);                            \
          END_REPEAT_BLOCK                                                    \
          END_REPEAT (gentextures)                                            \
          FIELD_B (genproctableend, 292);                                     \
        default:                                                              \
          break;                                                              \
         }                                                                    \
      }                                                                       \
  }

#define MAT_MAPPER(map, dxf4, dxf5, dxf6, dxf7)                               \
  {                                                                           \
    /* 0 Inherit, 1 Planar (def), 2 Box, 3 Cylinder, 4 Sphere */              \
    FIELD_RC (map.projection, dxf4);                                          \
    /* 0 Inherit, 1 Tile (def), 2 Crop, 3 Clamp, 4 Mirror */                  \
    FIELD_RC (map.tiling, dxf5);                                              \
    /* 1 no, 2: scale to curr ent, 4: w/ current block transform */           \
    FIELD_RC (map.autotransform, dxf6);                                       \
    /* the decoder always reads 16 BD. A DXF without the 43.. matrix groups or  \
       an API user leaves it NULL: default to the identity */                   \
    ENCODER {                                                                 \
      if (!_obj->map.transmatrix)                                             \
        {                                                                     \
          _obj->map.transmatrix                                               \
              = (BITCODE_BD *)calloc (16, sizeof (BITCODE_BD));               \
          if (_obj->map.transmatrix)                                          \
            _obj->map.transmatrix[0] = _obj->map.transmatrix[5]               \
                = _obj->map.transmatrix[10] = _obj->map.transmatrix[15] = 1.0; \
        }                                                                     \
    }                                                                         \
    FIELD_VECTOR_N (map.transmatrix, BD, 16, dxf7);                           \
  }

/* The procedural textures (source 2) are only supported with DEBUG_CLASSES.
   DXF import does not read them, and the nested textures are recursive.
   Write them as a map without a file, i.e. no map. */
#ifdef DEBUG_CLASSES
#  define MAT_NO_PROCEDURAL(map)
#else
#  define MAT_UNPROCEDURAL(map)                                               \
  if (_obj->map.source == 2)                                                  \
    {                                                                         \
      LOG_WARN ("MATERIAL " FORMAT_RLLx ".%s: procedural texture dropped",   \
                obj->handle.value, #map);                                     \
      _obj->map.source = 1;                                                   \
      free (_obj->map.filename); /* set by the DXF importer */                \
      _obj->map.filename = NULL;                                              \
    }
#  define MAT_NO_PROCEDURAL(map)                                              \
  ENCODER { MAT_UNPROCEDURAL (map) }                                          \
  DXF { MAT_UNPROCEDURAL (map) }
#endif

#define MAT_MAP(map, dxf1, dxf2, dxf3, dxf4, dxf5, dxf6, dxf7)                \
  FIELD_BD (map.blendfactor, dxf1);                                           \
  MAT_MAPPER (map, dxf4, dxf5, dxf6, dxf7);                                   \
  MAT_NO_PROCEDURAL (map);                                                    \
  FIELD_RC (map.source, dxf2); /* 0 scene, 1 file (def), 2 procedural */      \
  if (FIELD_VALUE (map.source) == 1)                                          \
    {                                                                         \
      FIELD_T (map.filename, dxf3); /* if NULL no map */                      \
    }                                                                         \
  else if (FIELD_VALUE (map.source) == 2)                                     \
    MAT_TEXTURE (map, 0)                                                      \
  /* the DXF importer sets the filename for any source */                     \
  FREE { FIELD_T (map.filename, dxf3); }

#define Texture_diffusemap_fields MAT_TEXTURE (diffusemap, 0)
DWG_SUBCLASS (MATERIAL, Texture_diffusemap);

// (varies)
DWG_OBJECT (MATERIAL)
  //HANDLE_UNKNOWN_BITS
  SUBCLASS (AcDbMaterial)
  FIELD_T (name, 1);
  FIELD_T (description, 2);
  MAT_COLOR (ambient_color, 70, 40, 90);
  MAT_COLOR (diffuse_color, 71, 41, 91);

  MAT_MAP (diffusemap, 42, 72, 3, 73, 74, 75, 43);
  // diffusemap.source==2 emits its procedural texture inline via MAT_MAP,
  // like every other map. Do NOT emit it again here unconditionally: for the
  // common source!=2 case that produced a spurious 277/278/460/279/461 block
  // (no procedural texture), which ODA rejects as a MATERIAL syntax error.
  MAT_COLOR (specular_color, 76, 45, 92);
  DXF { FIELD_BD (specular_gloss_factor, 44); }
  MAT_MAP (specularmap, 46, 77, 4, 78, 79, 170, 47);
  FIELD_BD (specular_gloss_factor, 0); // def: 0.5
  MAT_MAP (reflectionmap, 48, 171, 6, 172, 173, 174, 49);
  FIELD_BD (opacity_percent, 140);      // def: 1.0
  MAT_MAP (opacitymap, 141, 175, 7, 176, 177, 178, 142);
  MAT_MAP (bumpmap, 143, 179, 8, 270, 271, 272, 144);
  FIELD_BD (refraction_index, 145);     // def: 1.0
  MAT_MAP (refractionmap, 146, 273, 9, 274, 275, 276, 147);

  SINCE (R_2007) {
    // no DXF if 0
    FIELD_BD0 (translucence, 148);
    FIELD_BD0 (self_illumination, 149);
    FIELD_BD0 (reflectivity, 468);
    FIELD_BL0 (illumination_model, 93);
    FIELD_BL (channel_flags, 94); // 0 is not the default 127 of in_dxf
    FIELD_BL0 (mode, 282);
  }

  // The advanced material properties (DXF 460-465, 270-273, 290, 293) are
  // not part of the DWG object. They are stored in an ADVMATERIAL XRECORD
  // in the extension dictionary of the material.
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_ENTITY (ARC_DIMENSION)
  COMMON_ENTITY_DIMENSION
  SUBCLASS (AcDbArcDimension)
  FIELD_3BD (def_pt, 0);
  FIELD_3BD (xline1_pt, 13);
  FIELD_3BD (xline2_pt, 14);
  FIELD_3BD (center_pt, 15);
  FIELD_B (is_partial, 70);
  FIELD_BD (arc_start_param, 40);
  FIELD_BD (arc_end_param, 41);
  FIELD_B (has_leader, 71);
  FIELD_3BD (leader1_pt, 16);
  FIELD_3BD (leader2_pt, 17);

  COMMON_ENTITY_HANDLE_DATA;
  FIELD_HANDLE (dimstyle, 5, 0);
  FIELD_HANDLE (block, 5, 0);
DWG_ENTITY_END

// as ACAD_LAYERFILTERS in the NOD
DWG_OBJECT (LAYER_FILTER)
  SUBCLASS (AcDbLayerFilter)
  FIELD_BL (num_names, 0);
  FIELD_VECTOR_T (names, T, num_names, 8);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// abstract subclass. requires evalexpr
#define AcDbEvalExpr_fields                                                   \
  SUBCLASS (AcDbEvalExpr)                                                     \
  DXF { FIELD_BL (evalexpr.nodeid, 90); }                                     \
  FIELD_BLd (evalexpr.parentid, 0);                                           \
  DXF {                                                                       \
    VALUE_BL (FIELD_VALUE (evalexpr.major) ? FIELD_VALUE (evalexpr.major)     \
                                           : 33, 98);                         \
    VALUE_BL (FIELD_VALUE (evalexpr.minor) ? FIELD_VALUE (evalexpr.minor)     \
                                           : 29, 99);                         \
  } else {                                                                    \
    FIELD_BL (evalexpr.major, 98);                                            \
    FIELD_BL (evalexpr.minor, 99);                                            \
  }                                                                           \
  if (IF_IS_DXF && FIELD_VALUE (evalexpr.value_code) == -9999)                \
    {                                                                         \
      ; /* 70 -9999 not in DXF */                                             \
    }                                                                         \
  else                                                                        \
    {                                                                         \
      DXF { VALUE_TFF ("", 1); }                                              \
      FIELD_BSd (evalexpr.value_code, 70);                                    \
      /* TODO not a union yet */                                              \
      switch (_obj->evalexpr.value_code)                                      \
        {                                                                     \
        case 40:                                                              \
          FIELD_BD (evalexpr.value.num40, 40);                                \
          break;                                                              \
        case 10:                                                              \
          FIELD_2RD (evalexpr.value.pt2d, 10);                                \
          break;                                                              \
        case 11:                                                              \
          FIELD_2RD (evalexpr.value.pt3d, 11);                                \
          break;                                                              \
        case 1:                                                               \
          FIELD_T (evalexpr.value.text1, 1);                                  \
          break;                                                              \
        case 90:                                                              \
          FIELD_BL (evalexpr.value.long90, 90);                               \
          break;                                                              \
        case 91:                                                              \
          FIELD_HANDLE (evalexpr.value.handle91, 5, 91);                      \
          break;                                                              \
        case 70:                                                              \
          FIELD_BS (evalexpr.value.short70, 70);                              \
          break;                                                              \
        case -9999:                                                           \
        default:                                                              \
          break;                                                              \
        }                                                                     \
    }                                                                         \
  FIELD_BL (evalexpr.nodeid, 0)

#define AcDbShHistoryNode_fields(history_node)                          \
  SUBCLASS (AcDbShHistoryNode);                                         \
  FIELD_BL (history_node.major, 90);                                    \
  FIELD_BL (history_node.minor, 91);                                    \
  {                                                                     \
    /* the DXF has all of the codes 50-55 in degrees, but out_dxf only 50-54 */ \
    BITCODE_BD _trans15 = 0.0;                                          \
    const int _is_dxf = IF_IS_DXF && FIELD_VALUE (history_node.trans);  \
    if (_is_dxf)                                                        \
      {                                                                 \
        _trans15 = FIELD_VALUE (history_node.trans[15]);                \
        FIELD_VALUE (history_node.trans[15]) = rad2deg (_trans15);      \
      }                                                                 \
    FIELD_VECTOR_N1 (history_node.trans, BD, 16, 40);                   \
    if (_is_dxf)                                                        \
      FIELD_VALUE (history_node.trans[15]) = _trans15;                  \
  }                                                                     \
  FIELD_CMC (history_node.color, 62);                                   \
  FIELD_BL (history_node.step_id, 92);                                  \
  FIELD_HANDLE (history_node.material, 5, 347)

// Stable
// same as Wedge
DWG_OBJECT (ACSH_BOX_CLASS)
  //HANDLE_UNKNOWN_BITS
  AcDbEvalExpr_fields; // lgtm[cpp/use-after-free] codeql[cpp/use-after-free]
  AcDbShHistoryNode_fields (history_node); // lgtm[cpp/use-after-free] codeql[cpp/use-after-free]
  SUBCLASS (AcDbShPrimitive)
  SUBCLASS (AcDbShBox)
  FIELD_BL (major, 90); //33
  FIELD_BL (minor, 91); //29
  FIELD_BD (length, 40);
  FIELD_BD (width, 41);
  FIELD_BD (height, 42);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// Stable
DWG_OBJECT (ACSH_WEDGE_CLASS)
  //HANDLE_UNKNOWN_BITS
  AcDbEvalExpr_fields; // lgtm[cpp/use-after-free] codeql[cpp/use-after-free]
  AcDbShHistoryNode_fields (history_node); // lgtm[cpp/use-after-free] codeql[cpp/use-after-free]
  SUBCLASS (AcDbShPrimitive);
  SUBCLASS (AcDbShWedge);
  FIELD_BL (major, 90); //33
  FIELD_BL (minor, 91); //29
  FIELD_BD (length, 40);
  FIELD_BD (width, 41);
  FIELD_BD (height, 42);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// Stable
DWG_OBJECT (ACSH_SPHERE_CLASS)
  AcDbEvalExpr_fields; // lgtm[cpp/use-after-free] codeql[cpp/use-after-free]
  AcDbShHistoryNode_fields (history_node); // lgtm[cpp/use-after-free] codeql[cpp/use-after-free]
  SUBCLASS (AcDbShPrimitive);
  SUBCLASS (AcDbShSpere);
  FIELD_BL (major, 90); //33
  FIELD_BL (minor, 91); //29
  FIELD_BD (radius, 40);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// Stable
DWG_OBJECT (ACSH_CYLINDER_CLASS)
  AcDbEvalExpr_fields; // lgtm[cpp/use-after-free] codeql[cpp/use-after-free]
  AcDbShHistoryNode_fields (history_node); // lgtm[cpp/use-after-free] codeql[cpp/use-after-free]
  SUBCLASS (AcDbShPrimitive);
  SUBCLASS (AcDbShCylinder);
  FIELD_BL (major, 90);
  FIELD_BL (minor, 91);
  FIELD_BD (height, 40);
  FIELD_BD (major_radius, 41);
  FIELD_BD (minor_radius, 42);
  FIELD_BD (x_radius, 43);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// Unstable
DWG_OBJECT (ACSH_CONE_CLASS)
  AcDbEvalExpr_fields; // lgtm[cpp/use-after-free] codeql[cpp/use-after-free]
  AcDbShHistoryNode_fields (history_node); // lgtm[cpp/use-after-free] codeql[cpp/use-after-free]
  SUBCLASS (AcDbShPrimitive);
  SUBCLASS (AcDbShCone);
  FIELD_BL (major, 90);
  FIELD_BL (minor, 91);
  /* same as Cylinder */
  FIELD_BD (height, 40);
  FIELD_BD (major_radius, 41);
  FIELD_BD (minor_radius, 42);
  FIELD_BD (x_radius, 43);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END


DWG_OBJECT (ACSH_PYRAMID_CLASS)
  AcDbEvalExpr_fields; // lgtm[cpp/use-after-free] codeql[cpp/use-after-free]
  AcDbShHistoryNode_fields (history_node); // lgtm[cpp/use-after-free] codeql[cpp/use-after-free]
  SUBCLASS (AcDbShPrimitive);
  SUBCLASS (AcDbShPyramid);
  FIELD_BL (major, 90); //33
  FIELD_BL (minor, 91); //29
  FIELD_BD (height, 40);
  FIELD_BL (sides, 92);
  FIELD_BD (radius, 41);
  FIELD_BD (topradius, 42);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (ACSH_FILLET_CLASS)
  //HANDLE_UNKNOWN_BITS;
  AcDbEvalExpr_fields; // lgtm[cpp/use-after-free] codeql[cpp/use-after-free]
  AcDbShHistoryNode_fields (history_node); // lgtm[cpp/use-after-free] codeql[cpp/use-after-free]
  SUBCLASS (AcDbShFillet);
  FIELD_BL (major, 90); //33
  FIELD_BL (minor, 91); //1 or 29
  FIELD_BL (method, 92);
  FIELD_BL (num_edges, 93);
  FIELD_VECTOR (edges, BL, num_edges, 94)
  FIELD_BL (num_radiuses, 95);
  FIELD_VECTOR (radiuses, BD, num_radiuses, 41)
  FIELD_BL (num_startsetbacks, 96);
  FIELD_VECTOR (startsetbacks, BD, num_startsetbacks, 42)
  FIELD_BL (num_endsetbacks, 97);
  FIELD_VECTOR (endsetbacks, BD, num_endsetbacks, 43)
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (ACSH_CHAMFER_CLASS)
  AcDbEvalExpr_fields; // lgtm[cpp/use-after-free] codeql[cpp/use-after-free]
  AcDbShHistoryNode_fields (history_node); // lgtm[cpp/use-after-free] codeql[cpp/use-after-free]
  SUBCLASS (AcDbShChamfer);
  FIELD_BL (major, 90); //33
  FIELD_BL (minor, 91); //1
  FIELD_BL (method, 92);
  FIELD_BD (base_dist, 41);
  FIELD_BD (other_dist, 42);
  FIELD_BL (num_edges, 93);
  FIELD_VECTOR (edges, BL, num_edges, 94)
  FIELD_BL (base_face, 95);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (ACSH_TORUS_CLASS)
  AcDbEvalExpr_fields; // lgtm[cpp/use-after-free] codeql[cpp/use-after-free]
  AcDbShHistoryNode_fields (history_node); // lgtm[cpp/use-after-free] codeql[cpp/use-after-free]
  SUBCLASS (AcDbShPrimitive);
  SUBCLASS (AcDbShTorus);
  FIELD_BL (major, 90); //33
  FIELD_BL (minor, 91); //1
  FIELD_BD (major_radius, 40);
  FIELD_BD (minor_radius, 41);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (ACSH_BREP_CLASS)
  AcDbEvalExpr_fields; // lgtm[cpp/use-after-free] codeql[cpp/use-after-free]
  AcDbShHistoryNode_fields (history_node); // lgtm[cpp/use-after-free] codeql[cpp/use-after-free]
  SUBCLASS (AcDbShBrep);
  /* Unlike an entity, a BREP history node stores its modeler data inline
     and has no wireframe or solid history trailer. */
  DXF {
    FIELD_BL (major, 90);
    FIELD_BL (minor, 91);
    FIELD_B (acis_empty, 290);
    if (!FIELD_VALUE (acis_empty))
      {
        if (FIELD_VALUE (version) != 2 || !FIELD_VALUE (acis_data)
            || !FIELD_VALUE (sab_size))
          return DWG_ERR_INVALIDTYPE;
        FIELD_BS (version, 70);
        FIELD_BINARY (acis_data, FIELD_VALUE (sab_size), 310);
      }
  }
#ifdef IS_DECODER
  FIELD_B (acis_empty, 290);
  error |= decode_3dsolid_ex (dat, hdl_dat, obj,
                             (Dwg_Entity_3DSOLID *)_obj, 1);
#endif
#ifdef IS_ENCODER
  FIELD_B (acis_empty, 290);
  if (!FIELD_VALUE (acis_empty))
    {
      if (FIELD_VALUE (version) != 2 || !FIELD_VALUE (acis_data)
          || !FIELD_VALUE (sab_size))
        return DWG_ERR_INVALIDTYPE;
      FIELD_B (unknown, 0);
      FIELD_BS (version, 70);
      bit_write_TF (dat, FIELD_VALUE (acis_data), FIELD_VALUE (sab_size));
    }
#endif
  JSON { JSON_3DSOLID }
  FREE_3DSOLID
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (ACSH_BOOLEAN_CLASS)
  AcDbEvalExpr_fields; // lgtm[cpp/use-after-free] codeql[cpp/use-after-free]
  AcDbShHistoryNode_fields (history_node); // lgtm[cpp/use-after-free] codeql[cpp/use-after-free]
  SUBCLASS (AcDbShBoolean);
  FIELD_BL (major, 90);
  FIELD_BL (minor, 91);
  FIELD_RCd (operation, 280);
  FIELD_BL (operand1, 92);
  FIELD_BL (operand2, 93);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (ACSH_HISTORY_CLASS)
  SUBCLASS (AcDbShHistory);
  FIELD_BL (major, 90);
  FIELD_BL (minor, 91);
  FIELD_HANDLE (owner, 3, 360);
  FIELD_BL (h_nodeid, 92);
  FIELD_B (show_history, 280);
  FIELD_B (record_history, 281);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

/* TODO replace by CALL_PRIVATE (ASSOCACTION) */
#define AcDbAssocAction_fields                                                \
  SUBCLASS (AcDbAssocAction);                                                 \
  /* until r2010: 1, 2013+: 2 */                                              \
  FIELD_BS (class_version, 90);                                               \
  /* 0 WellDefined, 1 UnderConstrained, 2 OverConstrained,                    \
     3 Inconsistent, 4 NotEvaluated, 5 NotAvailable,                          \
     6 RejectedByClient */                                                    \
  FIELD_BL (geometry_status, 90);                                             \
  FIELD_HANDLE (owningnetwork, 4, 330);                                       \
  FIELD_HANDLE (actionbody, 3, 360);                                          \
  FIELD_BL (action_index, 90);                                                \
  FIELD_BL (max_assoc_dep_index, 90);                                         \
  FIELD_BL (num_deps, 90);                                                    \
  REPEAT (num_deps, deps, Dwg_ASSOCACTION_Deps)                               \
  REPEAT_BLOCK                                                                \
  {                                                                           \
    int dxf = _obj->deps[rcount1].is_owned ? 360 : 330;                       \
    int code = _obj->deps[rcount1].is_owned ? 3 : 4;                          \
    SUB_FIELD_B (deps[rcount1], is_owned, 0);                                 \
    SUB_FIELD_HANDLE (deps[rcount1], dep, code, dxf);                         \
  }                                                                           \
  END_REPEAT_BLOCK                                                            \
  END_REPEAT (deps);                                                          \
  if (FIELD_VALUE (class_version) > 1)                                        \
    {                                                                         \
      VALUE_BS (0, 90);                                                       \
      FIELD_BL (num_owned_params, 90);                                        \
      HANDLE_VECTOR (owned_params, num_owned_params, 3, 360);                 \
      VALUE_BS (0, 90);                                                       \
      FIELD_BL (num_values, 90);                                              \
      REPEAT (num_values, values, Dwg_VALUEPARAM)                             \
      REPEAT_BLOCK                                                            \
        AcDbValueParam_fields (values[rcount1]);                              \
      END_REPEAT_BLOCK                                                        \
      END_REPEAT (values);                                                    \
    }

// (varies) stable
// call as dwg_##action_ASSOCACTION_private
DWG_OBJECT (ASSOCACTION)
  AcDbAssocAction_fields;
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

#define AdDbAssocIndexPersSubentId_fields \
  DXF { FIELD_T (classname, 1) }       \
  else {                               \
    PRE (R_2013) {                     \
      FIELD_T (classname, 0);          \
    } LATER_VERSIONS {                 \
      FIELD_B (has_classname, 0);      \
      FIELD_BL (bl1, 0);               \
    }                                  \
  }                                    \
  FIELD_BS (class_version, 90);        \
  FIELD_BL (subent_type, 90);          \
  FIELD_BL (subent_index, 90);         \
  FIELD_B (dependent_on_compound_object, 290)

#ifdef IS_DXF
#  define AcDbAssocPersSubentId_dxf_classname                         \
    if (FIELD_VALUE (classname)) {                                    \
      FIELD_T (classname, 1);                                         \
    } else if (FIELD_VALUE (class_code) == 1) {                       \
      VALUE_TVc ("AcDbAssocSingleEdgePersSubentId", 1);               \
    } else if (FIELD_VALUE (class_code) == 3) {                       \
      VALUE_TVc ("AcDbAssocEdgePersSubentId", 1);                     \
    } else if (FIELD_VALUE (class_code) == 5) {                       \
      VALUE_TVc ("AcDbAssocAsmBasedEntityPersSubentId", 1);           \
    }
#else
#  define AcDbAssocPersSubentId_dxf_classname FIELD_T (classname, 1);
#endif

#define AcDbAssocPersSubentId_fields                                  \
  SUBCLASS (AcDbAssocPersSubentId);                                   \
  DXF {                                                               \
    AcDbAssocPersSubentId_dxf_classname                               \
  }                                                                   \
  else {                                                              \
    PRE (R_2013) {                                                    \
      FIELD_T (classname, 1);                                         \
    } LATER_VERSIONS {                                                \
      FIELD_B (has_classname, 0);                                     \
      FIELD_BL (class_code, 0);                                       \
      DECODER {                                                       \
        FIELD_VALUE (num_values)                                      \
            = FIELD_VALUE (class_code) == 3 ? 3 : 0;                  \
      }                                                               \
      FIELD_VECTOR (values, BL, num_values, 0);                       \
    }                                                                 \
  }                                                                   \
  FREE { FIELD_TV (classname, 1); } /* set by the DXF importer */      \
  FIELD_B (dependent_on_compound_object, 290)

#define AcDbAssocEdgePersSubentId_fields \
  DXF { FIELD_T (classname, 1) }         \
  else {                                 \
    PRE (R_2013) {                       \
      FIELD_T (classname, 0);            \
    } LATER_VERSIONS {                   \
      FIELD_B (has_classname, 0);        \
      FIELD_BL (bl1, 0);                 \
    }                                    \
  }                                      \
  FIELD_BS (class_version, 90);          \
  FIELD_BL (index1, 90);                 \
  FIELD_BL (index2, 90);                 \
  FIELD_B (dependent_on_compound_object, 290)

DWG_OBJECT (ASSOCVALUEDEPENDENCY)
  //HANDLE_UNKNOWN_BITS;
  AcDbAssocDependency_fields; // lgtm[cpp/use-after-free] codeql[cpp/use-after-free]
  SUBCLASS (AcDbAssocValueDependency);
  FIELD_BL (class_version, 90);
  FIELD_T (name, 1);
  AcDbEvalVariant_fields (value);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (ASSOCGEOMDEPENDENCY)
  AcDbAssocDependency_fields; // lgtm[cpp/use-after-free] codeql[cpp/use-after-free]
  SUBCLASS (AcDbAssocGeomDependency);
  FIELD_BS (class_version, 90); // always 0
  FIELD_B (enabled, 290);       // always 1
  AcDbAssocPersSubentId_fields;
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// (varies) stable
// Subclass of AcDbAssocAction
// Object1 --ReadDep--> Action1 --WriteDep1--> Object2 --ReadDep--> Action2 ...
DWG_OBJECT (ASSOCNETWORK)
  AcDbAssocAction_fields;
  SUBCLASS (AcDbAssocNetwork);
  FIELD_BS (network_version, 90);
  FIELD_BL (network_action_index, 90);
  FIELD_BL (num_actions, 90);
  VALUEOUTOFBOUNDS (num_actions, 100)
  REPEAT (num_actions, actions, Dwg_ASSOCACTION_Deps)
  REPEAT_BLOCK
  {
    int dxf = _obj->actions[rcount1].is_owned ? 360 : 330;
    int code = _obj->actions[rcount1].is_owned ? DWG_HDL_HARDOWN : DWG_HDL_SOFTPTR;
    SUB_FIELD_B (actions[rcount1], is_owned, 0);
    SUB_FIELD_HANDLE (actions[rcount1], dep, code, dxf);
  }
  END_REPEAT_BLOCK
  END_REPEAT (actions);
  FIELD_BL (num_owned_actions, 90);
  HANDLE_VECTOR (owned_actions, num_owned_actions, 4, 330);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

#define AcDbBlockElement_fields                                           \
  AcDbEvalExpr_fields;                                                    \
  SUBCLASS (AcDbBlockElement);                                            \
  FIELD_T (name, 300);                                                    \
  /* the version of the block element, as evalexpr.major/minor. Set the */\
  /* AutoCAD defaults when missing, e.g. from the add API */              \
  ENCODER {                                                               \
    if (!FIELD_VALUE (be_major) && !FIELD_VALUE (be_minor)) {             \
      PRE (R_2007) {                                                      \
        FIELD_VALUE (be_major) = 25;                                      \
        FIELD_VALUE (be_minor) = 104;                                     \
      } LATER_VERSIONS {                                                  \
        FIELD_VALUE (be_major) = 33;                                      \
        FIELD_VALUE (be_minor) = 29;                                      \
      }                                                                   \
    }                                                                     \
  }                                                                       \
  FIELD_BL (be_major, 98);                                                \
  FIELD_BL (be_minor, 99);                                                \
  FIELD_BL (eed1071, 1071)

#define AcDbBlockGrip_fields                    \
  AcDbBlockElement_fields;                      \
  SUBCLASS (AcDbBlockGrip);                     \
  FIELD_BL (bg_bl91, 91);                       \
  FIELD_BL (bg_bl92, 92);                       \
  FIELD_3BD (bg_location, 1010);                \
  FIELD_B (bg_insert_cycling, 280);             \
  FIELD_BLd (bg_insert_cycling_weight, 93)

#define AcDbBlockParameter_fields               \
  AcDbBlockElement_fields;                      \
  SUBCLASS (AcDbBlockParameter);                \
  FIELD_B (show_properties, 280);               \
  FIELD_B (chain_actions, 281)

#define AcDbBlockAction_fields                                 \
  AcDbBlockElement_fields;                                     \
  SUBCLASS (AcDbBlockAction);                                  \
  DXF                                                          \
  {                                                            \
    FIELD_BL (num_actions, 70);                                \
    FIELD_VECTOR (actions, BL, num_actions, 91);               \
    FIELD_BL (num_deps, 71);                                   \
    HANDLE_VECTOR (deps, num_deps, 4, 330);                    \
    FIELD_3BD (display_location, 1010);                        \
  }                                                            \
  else                                                         \
  {                                                            \
    FIELD_3BD (display_location, 0);                           \
    FIELD_BL (num_deps, 71);                                   \
    HANDLE_VECTOR (deps, num_deps, 4, 330);                    \
    FIELD_BL (num_actions, 70);                                \
    FIELD_VECTOR (actions, BL, num_actions, 91);               \
  }

#define AcDbBlockGripExpr_fields                                              \
  SUBCLASS (AcDbBlockGripExpr);                                               \
  FIELD_BL (grip_type, 91); /* ?? */                                          \
  FIELD_T (grip_expr, 300)

#define BlockParam_Connection(conn, dxf1, dxf2)                               \
  FIELD_BL (conn.code, dxf1);                                                 \
  FIELD_T (conn.name, dxf2)

#define BlockAction_ConnectionPt(conn_pt, dxf1, dxf2)                         \
  FIELD_BL (conn_pt.code, dxf1);                                              \
  FIELD_T (conn_pt.name, dxf2)

/* JSON writes all of them up to start + n as array, the first ones are \
   written again by AcDbBlockActionWithBasePt */                              \
#define BlockAction_ConnectionPts(conn_pts, start, n, dxf1, dxf2)             \
  JSON { JSON_CONNECTIONPTS (conn_pts, start + n); }                          \
  else DXF {                                                                  \
    for (vcount = start; vcount < (start + n); vcount++) {                    \
      FIELD_BL (conn_pts[vcount].code, dxf1 + vcount);                        \
    }                                                                         \
    for (vcount = start; vcount < (start + n); vcount++) {                    \
      FIELD_T (conn_pts[vcount].name, dxf2 + vcount);                         \
    }                                                                         \
  } else {                                                                    \
    for (vcount = start; vcount < (start + n); vcount++) {                    \
      FIELD_BL (conn_pts[vcount].code, 0);                                    \
      FIELD_T (conn_pts[vcount].name, 0);                                     \
    }                                                                         \
  }

/* JSON with the var prefix, as two value sets in BLOCKXYPARAMETER and \
   BLOCKPOLARPARAMETER would share the same keys */                           \
#define AcDbBlockParamValueSet_fields(var, i_code, d_code, s_code, t_code)    \
  JSON {                                                                      \
    FIELD_T (var.desc, t_code);                                               \
    FIELD_BL (var.flags, i_code);                                             \
    FIELD_BD (var.minimum, d_code);                                           \
    FIELD_BD (var.maximum, d_code + 1);                                       \
    FIELD_BD (var.increment, d_code + 2);                                     \
    FIELD_VECTOR (var.valuelist, BD, var.num_valuelist, d_code + 3);         \
  } else {                                                                    \
    /* not in the DWG, but imported from DXF or JSON */                       \
    DXF_OR_FREE { SUB_FIELD_T (var, desc, t_code); }                          \
    SUB_FIELD_BL (var, flags, i_code);                                        \
    SUB_FIELD_BD (var, minimum, d_code);                                      \
    SUB_FIELD_BD (var, maximum, d_code + 1);                                  \
    SUB_FIELD_BD (var, increment, d_code + 2);                                \
    SUB_FIELD_BS (var, num_valuelist, s_code);                                \
    SUB_FIELD_VECTOR (var, valuelist, BD, num_valuelist, d_code + 3);         \
  }

#define BlockParam_PropInfo(_prop, num_code, d_code, t_code)         \
  SUB_FIELD_BL (_prop, num_connections, num_code);                   \
  REPEAT2 (_prop.num_connections, _prop.connections, Dwg_BLOCKPARAMETER_connection) \
  REPEAT_BLOCK                                                       \
      SUB_FIELD_BL (_prop.connections[rcount2], code, d_code);       \
      SUB_FIELD_T (_prop.connections[rcount2], name, t_code);        \
  END_REPEAT_BLOCK                                                   \
  END_REPEAT (_prop.connections)

#define AcDbBlock1PtParameter_fields              \
  AcDbBlockParameter_fields;                      \
  SUBCLASS (AcDbBlock1PtParameter);               \
  FIELD_3BD (def_pt, 1010);                       \
  DXF { FIELD_BL (next_nodeid, 93); }             \
  BlockParam_PropInfo (prop1, 170, 91, 301);      \
  BlockParam_PropInfo (prop2, 171, 92, 302);      \
  FIELD_BL (next_nodeid, 0)

#define AcDbBlock2PtParameter_fields              \
  AcDbBlockParameter_fields;                      \
  SUBCLASS (AcDbBlock2PtParameter);               \
  FIELD_3BD (def_basept, 1010);                   \
  FIELD_3BD (def_endpt, 1011);                    \
  DXF {                                           \
    VALUE_BL (4, 170); /* =num_prop_states */     \
    FIELD_VECTOR_N (prop_states, BL, 4, 91);      \
  }                                               \
  BlockParam_PropInfo (prop1, 171, 92, 301);      \
  BlockParam_PropInfo (prop2, 172, 93, 302);      \
  BlockParam_PropInfo (prop3, 173, 94, 303);      \
  BlockParam_PropInfo (prop4, 174, 95, 304);      \
  FIELD_VECTOR_N (prop_states, BL, 4, 0);         \
  FIELD_BS (parameter_base_location, 177);        \
  if (0) {                                        \
    FIELD_3BD (upd_basept, 0);                    \
    FIELD_3BD (basept, 0);                        \
    FIELD_3BD (upd_endpt, 0);                     \
    FIELD_3BD (endpt, 0);                         \
  }

#define AcDbBlockActionWithBasePt_fields          \
  AcDbBlockAction_fields;                         \
  SUBCLASS (AcDbBlockActionWithBasePt);           \
  FIELD_3BD (offset, 0);                          \
  BlockAction_ConnectionPts (conn_pts, 0, 2, 92, 301); \
  DXF { FIELD_3BD (offset, 1011); }               \
  FIELD_B (dependent, 280);                       \
  FIELD_3BD (base_pt, 1012)
  /* if (0) {
    FIELD_3BD (stretch_pt, 0);
  } */

#define AcDbBlockAction_doubles_fields            \
  FIELD_BD (distance_multiplier, 140);            \
  FIELD_BD (angle_offset, 141);                   \
  FIELD_RC (action_xy_type, 280)

#define AcDbBlockConstraintParameter_fields                \
  AcDbBlock2PtParameter_fields;                            \
  SUBCLASS (AcDbBlockConstraintParameter);                 \
  FIELD_HANDLE (dependency, 5, 330)

#define AcDbBlockLinearConstraintParameter_fields     \
  AcDbBlockConstraintParameter_fields;                \
  SUBCLASS (AcDbBlockLinearConstraintParameter);      \
  FIELD_T (expr_name, 305);                           \
  FIELD_T (expr_description, 306);                    \
  FIELD_BD (value, 140);                              \
  AcDbBlockParamValueSet_fields (value_set,96,141,175,307)


DWG_OBJECT (BLOCKVISIBILITYGRIP)
  AcDbBlockGrip_fields; // lgtm[cpp/use-after-free] codeql[cpp/use-after-free]
  SUBCLASS (AcDbBlockVisibilityGrip);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (BLOCKGRIPLOCATIONCOMPONENT)
  AcDbEvalExpr_fields; // lgtm[cpp/use-after-free] codeql[cpp/use-after-free]
  AcDbBlockGripExpr_fields;
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (BLOCKALIGNMENTGRIP)
  AcDbBlockGrip_fields; // lgtm[cpp/use-after-free] codeql[cpp/use-after-free]
  SUBCLASS (AcDbBlockAlignmentGrip);
  FIELD_3BD_1 (orientation, 140);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (BLOCKALIGNMENTPARAMETER)
  AcDbBlock2PtParameter_fields; // lgtm[cpp/use-after-free] codeql[cpp/use-after-free]
  SUBCLASS (AcDbBlockAlignmentParameter);
  FIELD_B (align_perpendicular, 280)
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (BLOCKLINEARPARAMETER)
  AcDbBlock2PtParameter_fields; // lgtm[cpp/use-after-free] codeql[cpp/use-after-free]
  SUBCLASS (AcDbBlockLinearParameter);
  FIELD_T (distance_name, 305);
  FIELD_T (distance_desc, 306);
  FIELD_BD (distance, 140);
  AcDbBlockParamValueSet_fields (value_set,96,141,175,307);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (BLOCKBASEPOINTPARAMETER)
  AcDbBlock1PtParameter_fields; // lgtm[cpp/use-after-free] codeql[cpp/use-after-free]
  SUBCLASS (AcDbBlockBasepointParameter);
  FIELD_3BD (pt, 1011);
  FIELD_3BD (base_pt, 1012)
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (BLOCKFLIPPARAMETER)
  AcDbBlock2PtParameter_fields; // lgtm[cpp/use-after-free] codeql[cpp/use-after-free]
  SUBCLASS (AcDbBlockFlipParameter);
  FIELD_T (flip_label, 305);
  FIELD_T (flip_label_desc, 306);
  FIELD_T (base_state_label, 307);
  FIELD_T (flipped_state_label, 308);
  FIELD_3BD (def_label_pt, 1012);
  FIELD_BL (updated_flip_code, 96);
  FIELD_T (updated_flip_name, 309);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (BLOCKFLIPGRIP)
  AcDbBlockGrip_fields; // lgtm[cpp/use-after-free] codeql[cpp/use-after-free]
  SUBCLASS (AcDbBlockFlipGrip);
  FIELD_BL (combined_state, 0);
  FIELD_3BD_1 (orientation, 140);
  DXF { FIELD_BL (combined_state, 93); }
  /*FIELD_BS (upd_state, 0);
    FIELD_BS (state, 0);*/
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (BLOCKLINEARGRIP)
  AcDbBlockGrip_fields; // lgtm[cpp/use-after-free] codeql[cpp/use-after-free]
  SUBCLASS (AcDbBlockLinearGrip);
  FIELD_3BD_1 (orientation, 140);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (BLOCKLOOKUPGRIP)
  AcDbBlockGrip_fields; // lgtm[cpp/use-after-free] codeql[cpp/use-after-free]
  // AcDbBlockLookUpGrip with "LookUp", as AutoCAD writes this marker
  // (the CLASSES section has "Lookup"); AutoCAD rejects the other
  // spelling.
  SUBCLASS (AcDbBlockLookUpGrip);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (BLOCKXYPARAMETER)
  AcDbBlock2PtParameter_fields; // lgtm[cpp/use-after-free] codeql[cpp/use-after-free]
  SUBCLASS (AcDbBlockXYParameter);
  FIELD_T (y_label, 305);
  FIELD_T (x_label, 306);
  FIELD_T (y_label_desc, 307);
  FIELD_T (x_label_desc, 308);
  FIELD_BD (x_value, 141);
  FIELD_BD (y_value, 140);
  DXF {
    AcDbBlockParamValueSet_fields (y_value_set,97,146,176,309);
    AcDbBlockParamValueSet_fields (x_value_set,96,142,175,410);
  } else {
    AcDbBlockParamValueSet_fields (x_value_set,96,142,175,410);
    AcDbBlockParamValueSet_fields (y_value_set,97,146,176,309);
  }
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (BLOCKMOVEACTION)
  AcDbBlockAction_fields; // lgtm[cpp/use-after-free] codeql[cpp/use-after-free]
  SUBCLASS (AcDbBlockMoveAction);
  JSON { JSON_CONNECTIONPTS (conn_pts, 2); }
  else {
    BlockAction_ConnectionPt (conn_pts[0], 92, 301);
    BlockAction_ConnectionPt (conn_pts[1], 93, 302);
  }
  AcDbBlockAction_doubles_fields;
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (BLOCKFLIPACTION)
  AcDbBlockAction_fields; // lgtm[cpp/use-after-free] codeql[cpp/use-after-free]
  SUBCLASS (AcDbBlockFlipAction);
  BlockAction_ConnectionPts (conn_pts, 0, 4, 92, 301);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (BLOCKROTATIONPARAMETER)
  AcDbBlock2PtParameter_fields; // lgtm[cpp/use-after-free] codeql[cpp/use-after-free]
  SUBCLASS (AcDbBlockRotationParameter);
  FIELD_3BD (def_base_angle_pt, 0);
  FIELD_T (angle_name, 305);
  FIELD_T (angle_desc, 306);
  DXF { FIELD_3BD (def_base_angle_pt, 1011); }
  FIELD_BD (angle, 140);
  AcDbBlockParamValueSet_fields (angle_value_set,96,141,175,307);
  //FIELD_3BD (base_angle_pt, 0);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (BLOCKROTATEACTION)
  AcDbBlockActionWithBasePt_fields; // lgtm[cpp/use-after-free] codeql[cpp/use-after-free]
  SUBCLASS (AcDbBlockRotationAction);
  BlockAction_ConnectionPts (conn_pts, 2, 1, 94, 303);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (BLOCKROTATIONGRIP)
  AcDbBlockGrip_fields; // lgtm[cpp/use-after-free] codeql[cpp/use-after-free]
  SUBCLASS (AcDbBlockRotationGrip);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (BLOCKSCALEACTION)
  AcDbBlockActionWithBasePt_fields; // lgtm[cpp/use-after-free] codeql[cpp/use-after-free]
  SUBCLASS (AcDbBlockScaleAction);
  // codes 94-96, 303-305 into conn_pts[2..4]; [0..1] are the two
  // WithBasePt connection points. starting at 0 would overwrite them.
  BlockAction_ConnectionPts (conn_pts, 2, 3, 92, 301);
  FIELD_RC (scale_type, 0);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// ACAD_ENHANCEDBLOCK?
DWG_OBJECT (BLOCKVISIBILITYPARAMETER)
  AcDbBlock1PtParameter_fields; // lgtm[cpp/use-after-free] codeql[cpp/use-after-free]
  SUBCLASS (AcDbBlockVisibilityParameter);
  FIELD_B (is_initialized, 281);
  FIELD_T (blockvisi_name, 301);
  FIELD_T (blockvisi_desc, 302);
  FIELD_B (cur_state, 91);
  FIELD_BL (num_blocks, 93);
  HANDLE_VECTOR (blocks, num_blocks, 4, 331);
  FIELD_BL (num_states, 92);
  REPEAT (num_states, states, Dwg_BLOCKVISIBILITYPARAMETER_state)
  REPEAT_BLOCK
      SUB_FIELD_T (states[rcount1], name, 303);
      SUB_FIELD_BL (states[rcount1], num_blocks, 94);
      SUB_HANDLE_VECTOR (states[rcount1], blocks, num_blocks, 4, 332);
      SUB_FIELD_BL (states[rcount1], num_params, 95);
      SUB_HANDLE_VECTOR (states[rcount1], params, num_params, 4, 333);
      SET_PARENT_OBJ (states[rcount1]);
  END_REPEAT_BLOCK
  END_REPEAT (states)
  //FIELD_T (cur_state_name, 0);
  //FIELD_BL (cur_state, 0);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// stable
// arrays of nodes (of EvalExpr) and edges
// ACAD_EVALUATION_GRAPH
DWG_OBJECT (EVALUATION_GRAPH)
  //HANDLE_UNKNOWN_BITS;
  SUBCLASS (AcDbEvalGraph);
  FIELD_BLd (first_nodeid, 96);
  FIELD_BLd (first_nodeid_copy, 97);// always same as first_nodeid
  FIELD_BL (num_nodes, 0);
  REPEAT (num_nodes, nodes, Dwg_EVAL_Node)
  REPEAT_BLOCK
      SUB_FIELD_BL (nodes[rcount1], id, 91); // starting with 0
      SUB_FIELD_BL (nodes[rcount1], edge_flags, 93); // always 32
      if (_obj->nodes[rcount1].edge_flags != 32) {
        _obj->nodes[rcount1].edge_flags = 0;
        _obj->num_nodes = rcount1;
        break;
      }
      SUB_FIELD_BLd (nodes[rcount1], nextid, 95); // 1
      SUB_FIELD_HANDLE (nodes[rcount1], evalexpr, 3, 360);
      SUB_FIELD_VECTOR_INL (nodes[rcount1], node, BLd, 4, 92)
      if (FIELD_VALUE (has_graph))
        SUB_FIELD_B (nodes[rcount1], active_cycles, 0);
      SET_PARENT_OBJ (nodes[rcount1]);
  END_REPEAT_BLOCK
  END_REPEAT (nodes)

  FIELD_BL (num_edges, 0);
  REPEAT (num_edges, edges, Dwg_EVAL_Edge)
  REPEAT_BLOCK
      SUB_FIELD_BL (edges[rcount1], id, 92); // starting with 0
      SUB_FIELD_BLd (edges[rcount1], nextid, 93); //
      SUB_FIELD_BLd (edges[rcount1], incoming_edge, 94); // incoming edges
      SUB_FIELD_BLd (edges[rcount1], source_node, 91); //
      SUB_FIELD_BLd (edges[rcount1], destination_node, 91); //
      SUB_FIELD_BLd (edges[rcount1], out_edge[0], 92); //
      SUB_FIELD_BLd (edges[rcount1], out_edge[1], 92); //
      SUB_FIELD_BLd (edges[rcount1], out_edge[2], 92); //
      SUB_FIELD_BLd (edges[rcount1], out_edge[3], 92); //
      SUB_FIELD_BLd (edges[rcount1], out_edge[4], 92); //
      SET_PARENT_OBJ (edges[rcount1]);
  END_REPEAT_BLOCK
  END_REPEAT (edges)

  START_OBJECT_HANDLE_STREAM;
  //HANDLE_VECTOR (evalexpr, num_evalexpr, 5, 360);
DWG_OBJECT_END

DWG_ENTITY (PLANESURFACE)
  ACTION_3DSOLID;
  SUBCLASS (AcDbSurface);
  FIELD_BS (u_isolines, 71);
  FIELD_BS (v_isolines, 72);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// A plain AcDbSurface, with the layout of the PLANESURFACE
DWG_ENTITY (SURFACE)
  ACTION_3DSOLID;
  SUBCLASS (AcDbSurface);
  FIELD_BS (u_isolines, 71);
  FIELD_BS (v_isolines, 72);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

#define AcDbObjectContextData_fields                                    \
  SUBCLASS (AcDbObjectContextData);                                     \
  FIELD_BS (class_version, 70);                                         \
  FIELD_B (is_default, 290)

#define AcDbAnnotScaleObjectContextData_fields                          \
  AcDbObjectContextData_fields;                                         \
  SUBCLASS (AcDbAnnotScaleObjectContextData);                           \
  FIELD_HANDLE (scale, 5, 340)

#define AcDbTextObjectContextData_fields                                \
  FIELD_BS (horizontal_mode, 70);                                       \
  FIELD_BD (rotation, 50);                                              \
  FIELD_2RD (ins_pt, 10);                                               \
  FIELD_2RD (alignment_pt, 11)

//  #ifdef IS_DXF
//    FIELD_HANDLE_NAME (block, 2, BLOCK_HEADER);
#define AcDbDimensionObjectContextData_fields           \
  SUBCLASS (AcDbDimensionObjectContextData);            \
  DXF { FIELD_HANDLE0 (dimension.block, 5, 2); }        \
  DXF { FIELD_B (dimension.b293, 293); }                \
  FIELD_2RD (dimension.def_pt, 10); /* text location */ \
  FIELD_B (dimension.is_def_textloc, 294); /* 1 */      \
  FIELD_BD (dimension.text_rotation, 140);              \
  FIELD_HANDLE (dimension.block, 5, 0);                 \
  FIELD_B (dimension.b293, 0);                          \
  FIELD_B (dimension.dimtofl, 298);                     \
  FIELD_B (dimension.dimosxd, 291);                     \
  FIELD_B (dimension.dimatfit, 70);                     \
  FIELD_B (dimension.dimtix, 292);                      \
  FIELD_B (dimension.dimtmove, 71);                     \
  FIELD_RC (dimension.override_code, 280);              \
  FIELD_B (dimension.has_arrow2, 295);                  \
  FIELD_B (dimension.flip_arrow2, 296);                 \
  FIELD_B (dimension.flip_arrow1, 297)

// (varies)
// 1-6 references, see associativity bits 1-8.
DWG_OBJECT (DIMASSOC)

  SUBCLASS (AcDbDimAssoc);
  FIELD_HANDLE (dimensionobj, 4, 330);
  FIELD_BLx (associativity, 90);
  FIELD_B (trans_space_flag, 70);
  FIELD_RC (rotated_type, 71);
  REPEAT_CN (6, ref, Dwg_DIMASSOC_Ref) // i.e. AcDbOsnapPointRef
  REPEAT_BLOCK
      // There could be up to 6 refs. They follow the set bits of
      // associativity in sequence, not by bit position: each ref with a
      // lastpt ref (75) is followed by its companion ref, which takes no
      // bit of its own. The storage is filled from 0 without holes: a ref
      // is due in slot rcount1 only if the previous slot's ref has a
      // lastpt ref, or a set bit of associativity is still unconsumed.
      {
        BITCODE_BL nbits = 0, consumed = 0,
            mask = FIELD_VALUE (associativity) & 0x3f;
        while (mask)
          {
            nbits++;
            mask &= mask - 1;
          }
        for (vcount = 0; vcount < rcount1; vcount++)
          if (vcount == 0 || !FIELD_VALUE (ref[vcount - 1].has_lastpt_ref))
            consumed++; // slot vcount consumed a bit ref
        if ((rcount1 == 0
             || !FIELD_VALUE (ref[rcount1 - 1].has_lastpt_ref))
            && consumed >= nbits)
          {
#ifdef IS_JSON
            ENDHASH;
#endif
            continue;
          }
      }
      LOG_HANDLE ("DIMASSOC_Ref.rcount1: %d\n", rcount1);
      SUB_FIELD_T  (ref[rcount1], classname, 1); // "AcDbOsnapPointRef"
      SUB_FIELD_RC (ref[rcount1], osnap_type, 72); // 0-13
      // idpaths:
      SUB_FIELD_BS (ref[rcount1], num_xrefs, 0);
      SUB_HANDLE_VECTOR (ref[rcount1], xrefs, num_xrefs, 4, 331);

      /* A reference without any xrefs, as an _End last-point reference, has
         no main subent. An osnap_type 0 (none) with xrefs has one. */
      if (FIELD_VALUE (ref[rcount1].num_xrefs) > 0)
        {
          SUB_FIELD_BS (ref[rcount1], main_subent_type, 73);
          SUB_FIELD_BL (ref[rcount1], main_gsmarker, 91);
          SUB_FIELD_BS (ref[rcount1], num_xrefpaths, 0);
          FIELD_VECTOR_TS (ref[rcount1].xrefpaths, T, ref[rcount1].num_xrefpaths, 301)
        }

      SUB_FIELD_BD (ref[rcount1], osnap_dist, 40);
      SUB_FIELD_3BD (ref[rcount1], osnap_pt, 10);

      // restrict only when writing, not when reading?
      if (FIELD_VALUE (ref[rcount1].osnap_type) == 6
          || FIELD_VALUE (ref[rcount1].osnap_type) == 11)
        {
          SUB_FIELD_BL (ref[rcount1], num_intsectobj, 0); // no count in DXF
          SUB_HANDLE_VECTOR (ref[rcount1], intsectobj, num_intsectobj, 5, 332);
          SUB_FIELD_BS (ref[rcount1], intersec_subent_type, 74);
          SUB_FIELD_BL (ref[rcount1], intersec_gsmarker, 92);
          SUB_FIELD_BS (ref[rcount1], num_intersec_xrefpaths, 0);
          FIELD_VECTOR_TS (ref[rcount1].intersec_xrefpaths, T, ref[rcount1].num_intersec_xrefpaths, 302)
        }
      SUB_FIELD_B (ref[rcount1], has_lastpt_ref, 75);
      FIELD_VALUE(has_lastpt_ref) = SUB_FIELD_VALUE(ref[rcount1], has_lastpt_ref);
      SET_PARENT_OBJ (ref[rcount1]);
  END_REPEAT_BLOCK
  END_REPEAT (ref)

  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// Static persistent subentity manager. Record meanings are partly understood.
// Layout verified against the available class_version 2 samples.
DWG_OBJECT (PERSUBENTMGR)
  SUBCLASS (AcDbPersSubentManager);
  FIELD_BL (class_version, 90); //2
  VALUEOUTOFBOUNDS (class_version, 3);
  FIELD_BL (unknown_0, 90); //always 0
  FIELD_BL (unknown_2, 90); //always 2

  FIELD_BL (last_step_id, 90);
  FIELD_BL (num_records, 90);
  REPEAT (num_records, records, Dwg_PERSUBENTMGR_Record)
  REPEAT_BLOCK
    SUB_FIELD_BL (records[rcount1], record_type, 90);
    SUB_FIELD_BL (records[rcount1], unknown_bl, 90);
    SUB_FIELD_BL (records[rcount1], num_history_ids, 90);
    SUB_FIELD_VECTOR (records[rcount1], history_ids, BL, num_history_ids, 90);
    SUB_FIELD_BL (records[rcount1], num_data_values, 90);
    SUB_FIELD_VECTOR (records[rcount1], data_values, BL, num_data_values, 90);
    SET_PARENT_OBJ (records[rcount1]);
  END_REPEAT_BLOCK
  END_REPEAT (records);
  FIELD_BL (num_history_ids, 90);
  FIELD_VECTOR (history_ids, BL, num_history_ids, 90);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

#define SweepOptions_fields  \
  FIELD_BD (draft_angle, 42); \
  FIELD_BD (draft_start_distance, 43); \
  FIELD_BD (draft_end_distance, 44); \
  FIELD_BD (twist_angle, 45); \
  FIELD_BD (scale_factor, 48); \
  FIELD_BD (align_angle, 49); \
  FIELD_VECTOR_N (sweep_entity_transmatrix, BD, 16, 46); \
  FIELD_VECTOR_N (path_entity_transmatrix, BD, 16, 47); \
  FIELD_B (is_solid, 290); \
  FIELD_BS (sweep_alignment_flags, 70); \
  FIELD_BS (path_flags, 71); \
  FIELD_B (align_start, 292); \
  FIELD_B (bank, 293); \
  FIELD_B (base_point_set, 294); \
  FIELD_B (sweep_entity_transform_computed, 295); \
  FIELD_B (path_entity_transform_computed, 296); \
  FIELD_3BD (reference_vector_for_controlling_twist, 11)

// The DWG order of the sweep options: the twist vector sits between the
// base_point_set and the sweep_entity_transform_computed bit, the matrices
// follow (verified with AutoCAD r2018 SWEPTSURFACE)
#define SweepOptions_dwg_fields  \
  FIELD_BD (draft_angle, 42); \
  FIELD_BD (draft_start_distance, 43); \
  FIELD_BD (draft_end_distance, 44); \
  FIELD_BD (twist_angle, 45); \
  FIELD_BD (scale_factor, 48); \
  FIELD_BD (align_angle, 49); \
  FIELD_B (is_solid, 290); \
  FIELD_BS (sweep_alignment_flags, 70); \
  FIELD_BS (path_flags, 71); \
  FIELD_B (align_start, 292); \
  FIELD_B (bank, 293); \
  FIELD_B (base_point_set, 294); \
  FIELD_3BD (reference_vector_for_controlling_twist, 11); \
  FIELD_B (sweep_entity_transform_computed, 295); \
  FIELD_B (path_entity_transform_computed, 296); \
  FIELD_VECTOR_N (sweep_entity_transmatrix, BD, 16, 46); \
  FIELD_VECTOR_N (path_entity_transmatrix, BD, 16, 47)

// The sweep profile: the class version, the size in bits and the data.
// The size is in bits, the DXF and JSON have the bytes as hex.
#undef SurfaceBits
#define SurfaceBits(name, size) \
  { \
    BITCODE_BL _##name##_bytes = (FIELD_VALUE (size) + 7) / 8; \
    FIELD_BINARY (name, _##name##_bytes, 310); \
  }
#define ExtrudedSurface_profile  \
  FIELD_BL (class_version, 90); \
  FIELD_BL (bindata_size, 90); \
  VALUEOUTOFBOUNDS (bindata_size, 8 * 65536); \
  SurfaceBits (bindata, bindata_size)


// r2007+
DWG_ENTITY (EXTRUDEDSURFACE)

  ACTION_3DSOLID;
  SUBCLASS (AcDbSurface);
  FIELD_BS (u_isolines, 71);
  FIELD_BS (v_isolines, 72);
  SUBCLASS (AcDbExtrudedSurface);
#ifdef IS_DXF
  // ODA writes the sweep profile first, then the sweep vector and matrix,
  // then the sweep options with the matrices.
  ExtrudedSurface_profile;
  FIELD_3BD (sweep_vector, 10);
  FIELD_VECTOR_N (sweep_transmatrix, BD, 16, 40);
  SweepOptions_fields;
#else
  // The DWG has the options with the twist vector first, then the matrices
  // and the sweep profile last (verified with an r2018 file).
  SweepOptions_dwg_fields;
  FIELD_3BD (sweep_vector, 10);
  FIELD_VECTOR_N (sweep_transmatrix, BD, 16, 40);
  ExtrudedSurface_profile;
#endif

  COMMON_ENTITY_HANDLE_DATA;
  //FIELD_HANDLE (sweep_entity, 5, 0);
  //FIELD_HANDLE (path_entity, 5, 0);

DWG_ENTITY_END


// r2007+
DWG_ENTITY (REVOLVEDSURFACE)

  ACTION_3DSOLID;
  SUBCLASS (AcDbSurface);
  FIELD_BS (u_isolines, 71);
  FIELD_BS (v_isolines, 72);
  SUBCLASS (AcDbRevolvedSurface);
#define RevolvedSurface_draft \
  FIELD_BD (draft_angle, 43); \
  FIELD_BD (draft_start_distance, 44); \
  FIELD_BD (draft_end_distance, 45); \
  FIELD_BD (twist_angle, 46)
#define RevolvedSurface_axis \
  FIELD_3BD (axis_point, 10); \
  FIELD_3BD (axis_vector, 11); \
  FIELD_BD (revolve_angle, 40); \
  FIELD_BD (start_angle, 41); \
  FIELD_VECTOR_N (revolved_entity_transmatrix, BD, 16, 42)
#ifdef IS_DXF
  // the profile first, as with the EXTRUDEDSURFACE
  ExtrudedSurface_profile;
  RevolvedSurface_axis;
  RevolvedSurface_draft;
  FIELD_B (solid, 290);
  FIELD_B (close_to_axis, 291);
#else
  // The DWG has the draft options and the bits first, then the axis, and
  // the profile last (verified with an AutoCAD r2018 file).
  RevolvedSurface_draft;
  FIELD_B (solid, 290);
  FIELD_B (close_to_axis, 291);
  RevolvedSurface_axis;
  ExtrudedSurface_profile;
#endif
#undef RevolvedSurface_draft
#undef RevolvedSurface_axis

  COMMON_ENTITY_HANDLE_DATA;

DWG_ENTITY_END

DWG_ENTITY (SWEPTSURFACE)

  ACTION_3DSOLID;
  SUBCLASS (AcDbSurface);
  FIELD_BS (u_isolines, 71);
  FIELD_BS (v_isolines, 72);
  SUBCLASS (AcDbSweptSurface);
#define SweptSurface_profiles \
  FIELD_BL (class_version, 90); \
  FIELD_BL (sweepdata_size, 90); \
  VALUEOUTOFBOUNDS (sweepdata_size, 8 * 65536); \
  SurfaceBits (sweepdata, sweepdata_size); \
  FIELD_BL (path_entity_id, 91); \
  FIELD_BL (pathdata_size, 90); \
  VALUEOUTOFBOUNDS (pathdata_size, 8 * 65536); \
  SurfaceBits (pathdata, pathdata_size)
#ifdef IS_DXF
  SweptSurface_profiles;
  FIELD_VECTOR_N (sweep_transmatrix, BD, 16, 40);
  FIELD_VECTOR_N (path_transmatrix, BD, 16, 41);
  SweepOptions_fields;
#else
  // The DWG order, as with the EXTRUDEDSURFACE (verified with an AutoCAD
  // r2018 file): the options with the two matrices, the two more
  // matrices, then the sweep and the path profile
  SweepOptions_dwg_fields;
  FIELD_VECTOR_N (sweep_transmatrix, BD, 16, 40);
  FIELD_VECTOR_N (path_transmatrix, BD, 16, 41);
  SweptSurface_profiles;
#endif
#undef SweptSurface_profiles

  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

DWG_OBJECT (MTEXTATTRIBUTEOBJECTCONTEXTDATA)
  AcDbAnnotScaleObjectContextData_fields;
  AcDbTextObjectContextData_fields;
#ifndef IS_DXF
  // ODA writes no AcDbMTextAttributeObjectContextData subclass marker
  SUBCLASS (AcDbMTextAttributeObjectContextData);
#endif
  FIELD_B (enable_context, 290);
  if (FIELD_VALUE (enable_context))
    {
      // The context data of the embedded MTEXT, an MTEXTOBJECTCONTEXTDATA
      // after two 0, with a null owner (GH #1685). Verified with
      // acadrust issue177/annotative_2018.dwg and ODA's DXF of it.
      DXF { VALUE_TFF ("Embedded Object", 101); }
#ifndef IS_DXF
      FIELD_BS (unknown_bs1, 0);
      FIELD_BS (unknown_bs2, 0);
#endif
      // after the scale of the object in the handle stream
      FIELD_HANDLE (context_owner, 4, 0);
#ifdef IS_JSON
      KEY (context);
      HASH;
#endif
      DXF { SUBCLASS (AcDbObjectContextData); }
      SUB_FIELD_BS (context, class_version, 70);
      SUB_FIELD_B (context, is_default, 290);
      DXF { SUBCLASS (AcDbAnnotScaleObjectContextData); }
      SUB_FIELD_HANDLE (context, scale, 5, 340);
      SUB_FIELD_BL (context, attachment, 70);
      SUB_FIELD_3BD (context, x_axis_dir, 10);
      SUB_FIELD_3BD (context, ins_pt, 11);
      SUB_FIELD_BD (context, rect_width, 40);
      SUB_FIELD_BD (context, rect_height, 41);
      SUB_FIELD_BD (context, extents_width, 42);
      SUB_FIELD_BD (context, extents_height, 43);
      SUB_FIELD_BL (context, column_type, 71);
      SUB_VALUEOUTOFBOUNDS (context, column_type, 2);
      if (_obj->context.column_type)
        {
          SUB_FIELD_BL (context, num_column_heights, 72);
          SUB_FIELD_BD (context, column_width, 44);
          SUB_FIELD_BD (context, gutter, 45);
          SUB_FIELD_B (context, auto_height, 73);
          SUB_FIELD_B (context, flow_reversed, 74);
          if (!_obj->context.auto_height && _obj->context.column_type == 2)
            {
              SUB_FIELD_VECTOR (context, column_heights, BD,
                                num_column_heights, 46);
            }
        }
#ifdef IS_JSON
      ENDHASH;
#endif
    }
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// (varies) UNSTABLE
DWG_OBJECT (DATATABLE)
#ifdef IS_DXF
  UNTIL (R_2000i) {
    SUBCLASS (ACDBDATATABLE);
  } LATER_VERSIONS {
    SUBCLASS (AcDbDataTable);
  }
#endif
  FIELD_BS (flags, 70);
  FIELD_BL (num_cols, 90);
  FIELD_BL (num_rows, 91);
  FIELD_T (table_name, 1);
  // A cell takes at least one bit. REPEAT would reject the rows with the
  // size of a Dwg_DATATABLE_row per cell, but a double or integer cell is 2 bits.
  DECODER {
    if (AVAIL_BITS (dat) < 0
        || (uint64_t)_obj->num_cols * _obj->num_rows
               > (uint64_t)AVAIL_BITS (dat))
      {
        LOG_ERROR ("Invalid DATATABLE.num_cols %u x num_rows %u",
                   (unsigned)_obj->num_cols, (unsigned)_obj->num_rows);
        return DWG_ERR_VALUEOUTOFBOUNDS;
      }
  }
  REPEAT (num_cols, cols, Dwg_DATATABLE_column)
  REPEAT_BLOCK
      SUB_FIELD_BL (cols[rcount1],type, 92);
      SUB_FIELD_T (cols[rcount1],text, 2);
      // Each cell of a known type takes some bits, check them before
      // allocating the rows. A cell of another type takes none.
      DECODER {
        BITCODE_BL _type = _obj->cols[rcount1].type;
        int64_t _bits = _type == 4 ? 6 : _type == 6 ? 1 : 2;
        if (_type < 1 || _type > 6 || _type == 5)
          {
            LOG_ERROR ("Invalid DATATABLE column type %u", (unsigned)_type);
            return DWG_ERR_VALUEOUTOFBOUNDS;
          }
        if ((int64_t)_obj->num_rows * _bits > AVAIL_BITS (dat))
          {
            LOG_ERROR ("Invalid DATATABLE.num_rows %u",
                       (unsigned)_obj->num_rows);
            return DWG_ERR_VALUEOUTOFBOUNDS;
          }
      }

      REPEAT2_C (num_rows, cols[rcount1].rows, Dwg_DATATABLE_row) //CellType?
      REPEAT_BLOCK
          // the column type selects the cell payload
          switch (_obj->cols[rcount1].type)
            {
            case 1: // integer
              SUB_FIELD_BL (cols[rcount1].rows[rcount2],value.data_long, 93);
              break;
            case 2: // double
              SUB_FIELD_BD (cols[rcount1].rows[rcount2],value.data_double, 40);
              break;
            case 3: // text
              SUB_FIELD_T (cols[rcount1].rows[rcount2],value.data_string, 3);
              break;
            case 4: // point
              SUB_FIELD_3BD (cols[rcount1].rows[rcount2],value.data_3dpoint, 10);
              break;
            case 6: // object id. In the DWG in the handle stream below.
#if !defined (IS_DECODER) && !defined (IS_ENCODER)
              SUB_FIELD_HANDLE (cols[rcount1].rows[rcount2],value.data_handle, 3, 360);
#endif
              break;
            default:
              LOG_ERROR ("Unhandled DATATABLE column type %u",
                         (unsigned)_obj->cols[rcount1].type);
              break;
            }
          SET_PARENT (cols[rcount1].rows[rcount2], &_obj->cols[rcount1]);
      END_REPEAT_BLOCK
      END_REPEAT (cols[rcount1].rows)
      SET_PARENT_OBJ (cols[rcount1]);
  END_REPEAT_BLOCK
  END_REPEAT (cols)
  START_OBJECT_HANDLE_STREAM;
#if defined (IS_DECODER) || defined (IS_ENCODER)
  for (rcount1 = 0; rcount1 < _obj->num_cols; rcount1++)
    {
      if (!_obj->cols || _obj->cols[rcount1].type != 6
          || !_obj->cols[rcount1].rows)
        continue;
      for (rcount2 = 0; rcount2 < _obj->num_rows; rcount2++)
        {
          SUB_FIELD_HANDLE (cols[rcount1].rows[rcount2],value.data_handle, 3, 360);
        }
    }
#endif
DWG_OBJECT_END

// Class AcDbSweepOptions? UNSTABLE
// dbSweepOptions.h dbsurf.h
// The profiles: the class id of the sweep entity, the method (92), and of
// the path entity (93, 0 without a path). A curve (ARC 17, CIRCLE 18, LINE
// 19, ..., LWPOLYLINE 77) follows with its size in bits and its data. Any
// other entity (a REGION 37, a POLYLINE_3D 16) follows with its ACIS (the
// 3DSOLID header acis_empty, unknown, version, and the SAB, or the SAT in
// the DXF) instead.
#define ACSH_SWEEP_profile_fields \
  FIELD_BL (method, 92); /* 77, 18 or 37 */ \
  if (ACSH_IS_CURVE (FIELD_VALUE (method))) \
    { \
      FIELD_BL (sweep_entity_size, 90); /* 744 */ \
      VALUEOUTOFBOUNDS (sweep_entity_size, 8 * 65536); \
      SurfaceBits (sweep_entity, sweep_entity_size); \
    } \
  else if (FIELD_VALUE (method)) \
    { \
      ACSH_DECODE_ACIS (0); \
      ACSH_ENCODE_ACIS (0); \
      ACSH_DXF_ACIS (0); \
    } \
  FIELD_BL (path_entity_type, 93); /* 77 */ \
  if (ACSH_IS_CURVE (FIELD_VALUE (path_entity_type))) \
    { \
      FIELD_BL (path_entity_size, 90); /* 480 */ \
      VALUEOUTOFBOUNDS (path_entity_size, 8 * 65536); \
      SurfaceBits (path_entity, path_entity_size); \
    } \
  else if (FIELD_VALUE (path_entity_type)) \
    { \
      ACSH_DECODE_ACIS (1); \
      ACSH_ENCODE_ACIS (1); \
      ACSH_DXF_ACIS (1); \
    }
#define ACSH_SWEEP_free_acis_1(encr_sat_data, num_blocks, block_size, \
                               acis_data) \
  if (_obj->encr_sat_data) \
    { \
      BITCODE_BL _i; \
      for (_i = 0; _i <= _obj->num_blocks; _i++) \
        free (_obj->encr_sat_data[_i]); \
      free (_obj->encr_sat_data); \
    } \
  free (_obj->block_size); \
  free (_obj->acis_data)
#define ACSH_SWEEP_free_acis \
  FREE { \
    ACSH_SWEEP_free_acis_1 (shsw_encr_sat_data, shsw_num_blocks, \
                            shsw_block_size, shsw_acis_data); \
    ACSH_SWEEP_free_acis_1 (shsw_path_encr_sat_data, shsw_path_num_blocks, \
                            shsw_path_block_size, shsw_path_acis_data); \
  }
// the options in the DXF order
#define ACSH_SWEEP_dxf_fields \
  FIELD_BD (draft_angle, 42); /* 0.0 */ \
  FIELD_BD (start_draft_dist, 43); /* 0.0 */ \
  FIELD_BD (end_draft_dist, 44); /* 0.0 */ \
  FIELD_BD (twist_angle, 45); /* 0.0 */ \
  FIELD_BD (scale_factor, 48); /* 1.0 */ \
  FIELD_BD (align_angle, 49); /* 0.0 */ \
  FIELD_VECTOR_N (sweepentity_transform, BD, 16, 46); \
  FIELD_VECTOR_N (pathentity_transform, BD, 16, 47); \
  FIELD_BS (align_option, 70); /* 2 */ \
  FIELD_BS (miter_option, 71); /* 2 */ \
  FIELD_B (is_solid, 290); /* 1 */ \
  FIELD_B (align_start, 292); /* 1 */ \
  FIELD_B (bank, 293); /* 0 */ \
  FIELD_B (base_point_set, 294); /* 1 */ \
  FIELD_B (sweep_entity_transform_computed, 295); /* 1 */ \
  FIELD_B (path_entity_transform_computed, 296); /* 1 */ \
  FIELD_3BD (reference_vector_for_controlling_twist, 11) /* 0,0,0 */
// and in the DWG order, as with the SWEPTSURFACE (verified with
// example_2010.dwg and JW.dwg), with the profile last
#define ACSH_SWEEP_dwg_fields \
  FIELD_BD (draft_angle, 42); /* 0.0 */ \
  FIELD_BD (start_draft_dist, 43); /* 0.0 */ \
  FIELD_BD (end_draft_dist, 44); /* 0.0 */ \
  FIELD_BD (twist_angle, 45); /* 0.0 */ \
  FIELD_BD (scale_factor, 48); /* 1.0 */ \
  FIELD_BD (align_angle, 49); /* 0.0 */ \
  FIELD_B (is_solid, 290); /* 1 */ \
  FIELD_BS (align_option, 70); /* 2 */ \
  FIELD_BS (miter_option, 71); /* 2 */ \
  FIELD_B (align_start, 292); /* 1 */ \
  FIELD_B (bank, 293); /* 0 */ \
  FIELD_B (base_point_set, 294); /* 1 */ \
  FIELD_3BD (reference_vector_for_controlling_twist, 11); /* 0,0,0 */ \
  FIELD_B (sweep_entity_transform_computed, 295); /* 1 */ \
  FIELD_B (path_entity_transform_computed, 296); /* 1 */ \
  FIELD_VECTOR_N (sweepentity_transform, BD, 16, 46); \
  FIELD_VECTOR_N (pathentity_transform, BD, 16, 47)

// unstable, but dxf roundtrips ok
DWG_OBJECT (ACSH_SWEEP_CLASS)
  //HANDLE_UNKNOWN_BITS;
  AcDbEvalExpr_fields;
  AcDbShHistoryNode_fields (history_node);
  SUBCLASS (AcDbShPrimitive);
  SUBCLASS (AcDbShSweepBase);
  FIELD_BL (major, 90); //33
  FIELD_BL (minor, 91); //29
  FIELD_3BD (direction, 10); //0,0,0
#ifdef IS_DXF
  ACSH_SWEEP_profile_fields;
  ACSH_SWEEP_dxf_fields;
#else
  ACSH_SWEEP_dwg_fields;
  ACSH_SWEEP_profile_fields;
#endif
  SUBCLASS (AcDbShSweep);
  ACSH_SWEEP_free_acis
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// unstable, but dxf roundtrips ok
DWG_OBJECT (ACSH_EXTRUSION_CLASS)
  //HANDLE_UNKNOWN_BITS;
  AcDbEvalExpr_fields;
  AcDbShHistoryNode_fields (history_node);
  SUBCLASS (AcDbShPrimitive);
  SUBCLASS (AcDbShSweepBase);
  FIELD_BL (major, 90); //33
  FIELD_BL (minor, 91); //29
  FIELD_3BD (direction, 10); //0,0,0
#ifdef IS_DXF
  ACSH_SWEEP_profile_fields;
  ACSH_SWEEP_dxf_fields;
#else
  ACSH_SWEEP_dwg_fields;
  ACSH_SWEEP_profile_fields;
#endif
  SUBCLASS (AcDbShExtrusion);
  ACSH_SWEEP_free_acis
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// unstable, but dxf roundtrips ok
DWG_OBJECT (ACSH_REVOLVE_CLASS)
  //HANDLE_UNKNOWN_BITS;
  AcDbEvalExpr_fields;
  AcDbShHistoryNode_fields (history_node);
  SUBCLASS (AcDbShPrimitive);
  SUBCLASS (AcDbShRevolve);
  FIELD_BL (major, 90); //33
  FIELD_BL (minor, 91); //29
  FIELD_3BD (axis_pt, 10);
  FIELD_3BD (direction, 11);
  FIELD_BD (revolve_angle, 40);
  FIELD_BD (start_angle, 41);
#ifdef IS_DXF
  // the profile in the DXF before the draft options, in the DWG last
  FIELD_BL (method, 92); //77
  FIELD_BL (bindata_size, 90);
  VALUEOUTOFBOUNDS (bindata_size, 8 * 65536);
  SurfaceBits (bindata, bindata_size);
#endif
  FIELD_BD (draft_angle, 43);
  FIELD_BD (draft_start_distance, 44);
  FIELD_BD (draft_end_distance, 45);
  FIELD_BD (twist_angle, 46);
  FIELD_B (solid, 290);
  FIELD_B (is_close_to_axis, 291);
#ifndef IS_DXF
  FIELD_BL (method, 92); //77
  FIELD_BL (bindata_size, 90);
  VALUEOUTOFBOUNDS (bindata_size, 8 * 65536);
  SurfaceBits (bindata, bindata_size);
#endif
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// The loft profile, the size in bits (verified with the condominium)
#define ACSH_LOFT_profile(name, bl, sz) \
  SUB_FIELD_BL (name[rcount1], method, bl); \
  SUB_FIELD_BL (name[rcount1], size, sz); \
  VALUEOUTOFBOUNDS (name[rcount1].size, 8 * 65536); \
  { \
    BITCODE_BL _bytes = (FIELD_VALUE (name[rcount1].size) + 7) / 8; \
    FIELD_BINARY (name[rcount1].data, _bytes, 310); \
  }
// unstable, but dxf roundtrips ok
DWG_OBJECT (ACSH_LOFT_CLASS)
  //HANDLE_UNKNOWN_BITS;
  AcDbEvalExpr_fields;
  AcDbShHistoryNode_fields (history_node);
  SUBCLASS (AcDbShPrimitive);
  SUBCLASS (AcDbShLoft);
  DXF { VALUE_BL (33, 90); VALUE_BL (29, 91); }
  FIELD_BL (num_crosssects, 92);
  REPEAT (num_crosssects, crosssects, Dwg_ACSH_LOFT_profile)
  REPEAT_BLOCK
    ACSH_LOFT_profile (crosssects, 93, 94)
    SET_PARENT_OBJ (crosssects[rcount1]);
  END_REPEAT_BLOCK
  END_REPEAT (crosssects);
  FIELD_BL (num_guides, 95);
  REPEAT (num_guides, guides, Dwg_ACSH_LOFT_profile)
  REPEAT_BLOCK
    ACSH_LOFT_profile (guides, 96, 97)
    SET_PARENT_OBJ (guides[rcount1]);
  END_REPEAT_BLOCK
  END_REPEAT (guides);
  // the class id of the path entity. TODO when not 0 its size (99) and
  // data (310) follow, as with the profiles
  FIELD_BL (path_entity_type, 98);
#ifdef IS_DXF
  FIELD_BL (plane_normal_lofting_type, 70);
#endif
  FIELD_BD (start_draft_angle, 41);
  FIELD_BD (end_draft_angle, 42);
  FIELD_BD (start_draft_magnitude, 43);
  FIELD_BD (end_draft_magnitude, 44);
  FIELD_B (arc_length_parameterization, 290);
  FIELD_B (no_twist, 291);
  FIELD_B (align_direction, 292);
  FIELD_B (simple_surfaces, 293);
  FIELD_B (closed_surfaces, 294);
  FIELD_B (solid, 295);
  FIELD_B (ruled_surface, 296);
  FIELD_B (virtual_guide, 297);
#ifndef IS_DXF
  FIELD_BL (plane_normal_lofting_type, 70);
#endif
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END
#undef ACSH_LOFT_profile

DWG_ENTITY (NURBSURFACE)
  ACTION_3DSOLID;
  SUBCLASS (AcDbSurface);
  FIELD_BS (u_isolines, 71);
  FIELD_BS (v_isolines, 72);
  SUBCLASS (AcDbNurbSurface);
  SINCE (R_2013b) {
    FIELD_BS (short170, 170);
    FIELD_B (cv_hull_display, 290);
    FIELD_3BD (uvec1, 10);
    FIELD_3BD (vvec1, 11);
    FIELD_3BD (uvec2, 12);
    FIELD_3BD (vvec2, 13);
  }
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// unstable, but dxf roundtrips ok
// See AcDbAssocActionBody.h and ASSOCPLANESURFACEACTIONBODY
DWG_OBJECT (ASSOCSWEPTSURFACEACTIONBODY)
  //HANDLE_UNKNOWN_BITS;
  AcDbAssocPathBasedSurfaceActionBody_fields;
  SUBCLASS (AcDbAssocSweptSurfaceActionBody);
  FIELD_BL (class_version, 90);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// unstable, but dxf roundtrips ok
// See AcDbAssocActionBody.h and AcDbAssocDimDependencyBody.h
DWG_OBJECT (ASSOCALIGNEDDIMACTIONBODY)
  //HANDLE_UNKNOWN_BITS;
  AcDbAssocAnnotationActionBody_fields;
  SUBCLASS (ACDBASSOCALIGNEDDIMACTIONBODY);
  //SUBCLASS (AcDbAssocAlignedDimActionBody);
  FIELD_BL (class_version, 90);
  //or status, 90 //has dimension_node or read_node?
  START_OBJECT_HANDLE_STREAM;
  FIELD_HANDLE (read_node, 4, 330);
  FIELD_HANDLE (dimension_node, 4, 330);
DWG_OBJECT_END

// unstable, but dxf roundtrips ok
DWG_OBJECT (MLEADEROBJECTCONTEXTDATA)
  //HANDLE_UNKNOWN_BITS;
  AcDbAnnotScaleObjectContextData_fields;
  // no subclass marker of its own in DXF. The same AnnotContext as the
  // MULTILEADER, but without the CONTEXT_DATA{ wrapper
#ifdef IS_DXF
  MLEADER_CONTEXT_DATA_body;
#endif
  MLEADER_LEADERS_fields;
#ifndef IS_DXF
  MLEADER_CONTEXT_DATA_body;
#endif
  SINCE (R_2010b)
    {
#ifdef IS_DXF
      FIELD_BS (ctx.text_bottom, 272);
      FIELD_BS (ctx.text_top, 273);
#else
      FIELD_BS (ctx.text_top, 273);
      FIELD_BS (ctx.text_bottom, 272);
#endif
    }
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

/*=============================================================================*/

// The LOFTEDSURFACE cross sections and guide curves have the class version
// 77, the size in bits and the data.
#define LoftProfileData(name)                                                 \
  {                                                                           \
    BITCODE_BL _loft_bytes = (FIELD_VALUE (name.data_size) + 7) / 8;          \
    FIELD_BINARY (name.data, _loft_bytes, 310);                               \
  }
#define LoftProfiles                                                          \
  REPEAT (num_cross_sections, cross_sections, Dwg_LOFTEDSURFACE_Profile)      \
  REPEAT_BLOCK                                                                \
      SUB_FIELD_BL (cross_sections[rcount1], class_version, 90);              \
      SUB_FIELD_BL (cross_sections[rcount1], data_size, 90);                  \
      VALUEOUTOFBOUNDS (cross_sections[rcount1].data_size, 8 * 65536);        \
      LoftProfileData (cross_sections[rcount1]);                              \
      SET_PARENT (cross_sections[rcount1], (Dwg_Entity_LOFTEDSURFACE *)_obj); \
  END_REPEAT_BLOCK                                                            \
  END_REPEAT (cross_sections);                                                \
  REPEAT (num_guide_curves, guide_curves, Dwg_LOFTEDSURFACE_Profile)          \
  REPEAT_BLOCK                                                                \
      SUB_FIELD_BL (guide_curves[rcount1], class_version, 90);                \
      SUB_FIELD_BL (guide_curves[rcount1], data_size, 90);                    \
      VALUEOUTOFBOUNDS (guide_curves[rcount1].data_size, 8 * 65536);          \
      LoftProfileData (guide_curves[rcount1]);                                \
      SET_PARENT (guide_curves[rcount1], (Dwg_Entity_LOFTEDSURFACE *)_obj);   \
  END_REPEAT_BLOCK                                                            \
  END_REPEAT (guide_curves)

// r2007+
DWG_ENTITY (LOFTEDSURFACE)

  ACTION_3DSOLID;

  SUBCLASS (AcDbSurface);
  FIELD_BS (u_isolines, 71);
  FIELD_BS (v_isolines, 72);
  SUBCLASS (AcDbLoftedSurface);
  FIELD_VECTOR_N (loft_entity_transmatrix, BD, 16, 40);

#ifdef IS_DXF
  LoftProfiles;
  FIELD_BL (plane_normal_lofting_type, 70);
  FIELD_BD (start_draft_angle, 41);
  FIELD_BD (end_draft_angle, 42);
  FIELD_BD (start_draft_magnitude, 43);
  FIELD_BD (end_draft_magnitude, 44);
  FIELD_B (arc_length_parameterization, 290);
  FIELD_B (no_twist, 291);
  FIELD_B (align_direction, 292);
  FIELD_B (simple_surfaces, 293);
  FIELD_B (closed_surfaces, 294);
  FIELD_B (solid, 295);
  FIELD_B (ruled_surface, 296);
  FIELD_B (virtual_guide, 297);
#else
  // The DWG order, verified with an r2018 file: the number of the cross
  // sections and guide curves, the options, then the profiles
  FIELD_BS (num_cross_sections, 0);
  FIELD_BS (num_guide_curves, 0);
  VALUEOUTOFBOUNDS (num_cross_sections, 5000);
  VALUEOUTOFBOUNDS (num_guide_curves, 5000);
  FIELD_B (has_path_entity, 0);
  FIELD_BD (start_draft_angle, 41);
  FIELD_BD (end_draft_angle, 42);
  FIELD_BD (start_draft_magnitude, 43);
  FIELD_BD (end_draft_magnitude, 44);
  FIELD_B (arc_length_parameterization, 290);
  FIELD_B (no_twist, 291);
  FIELD_B (align_direction, 292);
  FIELD_B (simple_surfaces, 293);
  FIELD_B (closed_surfaces, 294);
  FIELD_B (solid, 295);
  FIELD_B (ruled_surface, 296);
  FIELD_B (virtual_guide, 297);
  FIELD_BL (plane_normal_lofting_type, 70);
  LoftProfiles;
#endif

  COMMON_ENTITY_HANDLE_DATA;

DWG_ENTITY_END
#undef LoftProfiles
#undef LoftProfileData

DWG_OBJECT (ASSOCEDGEACTIONPARAM)
  AcDbAssocActionParam_fields;
  SUBCLASS (AcDbAssocSingleDependencyActionParam);
  FIELD_BL (asdap_class_version, 90);
  FIELD_HANDLE (dep, 4, 330);
  SUBCLASS (AcDbAssocEdgeActionParam);
  FIELD_BL (class_version, 90);
  FIELD_HANDLE (param, 3, 330);
  FIELD_B (has_action, 290);
  /* action_type: 11 arc, 17 ellipse, 23 3d line segment, 47 composite.
     Not yet known: 19 line, 27 generic 3d curve, 42 3d nurbs curve */
  FIELD_BL (action_type, 90);
  if (_obj->action_type == 47) // composite of num_curves curves
    {
      FIELD_BL (num_curves, 90);
      VALUEOUTOFBOUNDS (num_curves, 5000)
    }
  else
    {
      DECODER { FIELD_VALUE (num_curves) = 1; }
    }
  REPEAT (num_curves, curves, Dwg_ASSOCEDGEACTIONPARAM_Curve)
  REPEAT_BLOCK
      if (_obj->action_type == 47)
        {
          SUB_FIELD_BL (curves[rcount1], type, 90);
        }
      else
        {
          DECODER { FIELD_VALUE (curves[rcount1].type) = _obj->action_type; }
          // the JSON importer has no action_type switch
          JSON { SUB_FIELD_BL (curves[rcount1], type, 90); }
        }
      switch (_obj->curves[rcount1].type)
        {
        case 11: // arc
          SUB_FIELD_3BD (curves[rcount1], pt, 10);
          SUB_FIELD_3BD (curves[rcount1], vec1, 10);
          SUB_FIELD_3BD (curves[rcount1], vec2, 10);
          SUB_FIELD_BD (curves[rcount1], radius, 40);
          SUB_FIELD_BD (curves[rcount1], start_angle, 40);
          SUB_FIELD_BD (curves[rcount1], end_angle, 40);
          SINCE (R_2013b)
          {
            SUB_FIELD_BD (curves[rcount1], unknown_bd, 40);
          }
          break;
        case 17: // ellipse
          SUB_FIELD_3BD (curves[rcount1], pt, 10);
          SUB_FIELD_3BD (curves[rcount1], vec1, 10);
          SUB_FIELD_3BD (curves[rcount1], vec2, 10);
          SUB_FIELD_BD (curves[rcount1], radius, 40);
          SUB_FIELD_BD (curves[rcount1], minor_radius, 40);
          SUB_FIELD_BD (curves[rcount1], start_angle, 40);
          SUB_FIELD_BD (curves[rcount1], end_angle, 40);
          SINCE (R_2013b)
          {
            SUB_FIELD_BD (curves[rcount1], unknown_bd, 40);
          }
          break;
        case 23: // 3d line segment
          SUB_FIELD_3BD (curves[rcount1], pt, 10);
          SUB_FIELD_3BD (curves[rcount1], vec1, 10);
          break;
        default:
          LOG_ERROR ("Unknown ASSOCEDGEACTIONPARAM curve type %u",
                     _obj->curves[rcount1].type);
          error |= DWG_ERR_INVALIDTYPE;
          JSON_END_REPEAT (curves);
          return error;
        }
      SET_PARENT (curves[rcount1], (Dwg_Object_ASSOCEDGEACTIONPARAM *)_obj);
  END_REPEAT_BLOCK
  END_REPEAT (curves);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (ASSOC3POINTANGULARDIMACTIONBODY)
  //HANDLE_UNKNOWN_BITS;
  AcDbAssocAnnotationActionBody_fields;
  SUBCLASS (AcDbAssoc3PointAngularDimActionBody);
  FIELD_BL (class_version, 90);
  START_OBJECT_HANDLE_STREAM;
  FIELD_HANDLE (read_node, 4, 330);
  FIELD_HANDLE (dimension_node, 4, 330);
  FIELD_HANDLE (assocdep, 4, 330);
DWG_OBJECT_END

// The same DWG fields as ASSOCALIGNEDDIMACTIONBODY. The class version is an
// Int16 0 (as BL the same bits).
DWG_OBJECT (ASSOCROTATEDDIMACTIONBODY)
  AcDbAssocAnnotationActionBody_fields;
  SUBCLASS (ACDBASSOCROTATEDDIMACTIONBODY);
  FIELD_BL (class_version, 90);
  START_OBJECT_HANDLE_STREAM;
  FIELD_HANDLE (read_node, 4, 330);
  FIELD_HANDLE (dimension_node, 4, 330);
DWG_OBJECT_END

// The same DWG fields as ASSOCALIGNEDDIMACTIONBODY. AutoCAD and ODA write
// and expect the subclass marker of ASSOC3POINTANGULARDIMACTIONBODY.
DWG_OBJECT (ASSOCORDINATEDIMACTIONBODY)
  AcDbAssocAnnotationActionBody_fields;
  SUBCLASS (ACDBASSOC3POINTANGULARDIMACTIONBODY);
  FIELD_BL (class_version, 90);
  START_OBJECT_HANDLE_STREAM;
  FIELD_HANDLE (read_node, 4, 330);
  FIELD_HANDLE (dimension_node, 4, 330);
DWG_OBJECT_END

// The dependency ids with their dependencies
DWG_OBJECT (ASSOCMLEADERACTIONBODY)
  AcDbAssocAnnotationActionBody_fields;
  SUBCLASS (ACDBASSOCMLEADERACTIONBODY);
  FIELD_BL (class_version, 90);
  FIELD_BL (num_actions, 90);
  VALUEOUTOFBOUNDS (num_actions, 5000)
  REPEAT (num_actions, actions, Dwg_ASSOCACTIONBODY_action)
  REPEAT_BLOCK
    SUB_FIELD_BL (actions[rcount1], depid, 90);
    SUB_FIELD_HANDLE (actions[rcount1], dep, 4, 330);
    SET_PARENT_OBJ (actions[rcount1]);
  END_REPEAT_BLOCK
  END_REPEAT (actions);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// ODA registers it with the dxfname ACDbAssocRestoreEntityStateActionBody.
// No param based level, also not until r2010.
DWG_OBJECT (ASSOCRESTOREENTITYSTATEACTIONBODY)
  AcDbAssocActionBody_fields;
  SUBCLASS (AcDbAssocRestoreEntityStateActionBody);
  FIELD_BL (class_version, 90);
  START_OBJECT_HANDLE_STREAM;
  FIELD_HANDLE (backup_entity, 4, 330);
DWG_OBJECT_END

/* In work area:
   The following entities/objects are only stored as raw UNKNOWN_ENT/OBJ,
   unless enabled via --enable-debug/-DDEBUG_CLASSES */

#if defined (DEBUG_CLASSES) || defined (IS_FREE)

/* Both have the same body. The radius, or the base and the other distance
   are the value params of the pab. */
#define AcDbAssocEdgeFilletChamferActionBody_fields                    \
  SUBCLASS (AcDbAssocEdgeFilletChamferActionBody);                     \
  FIELD_BS (class_version, 90);                                        \
  FIELD_B (has_base_face, 290);                                        \
  if (FIELD_VALUE (has_base_face))                                     \
    {                                                                  \
      AcDbAssocPersSubentId_fields;                                    \
    }                                                                  \
  if (FIELD_VALUE (class_version) >= 1)                                \
    {                                                                  \
      /* a point and two vectors per input edge */                     \
      FIELD_BL (num_handle_points, 90);                                \
      FIELD_3DPOINT_VECTOR (handle_points, num_handle_points, 10);     \
      FIELD_BL (num_handle_vectors1, 90);                              \
      FIELD_3DPOINT_VECTOR (handle_vectors1, num_handle_vectors1, 10); \
      FIELD_BL (num_handle_vectors2, 90);                              \
      FIELD_3DPOINT_VECTOR (handle_vectors2, num_handle_vectors2, 10); \
    }

DWG_OBJECT (ASSOCEDGECHAMFERACTIONBODY)
  HANDLE_UNKNOWN_BITS;
  AcDbAssocPathBasedSurfaceActionBody_fields;
  AcDbAssocEdgeFilletChamferActionBody_fields;
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (ASSOCEDGEFILLETACTIONBODY)
  HANDLE_UNKNOWN_BITS;
  AcDbAssocPathBasedSurfaceActionBody_fields;
  AcDbAssocEdgeFilletChamferActionBody_fields;
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// subclass only
//DWG_OBJECT (OBJECTCONTEXTDATA)
//  HANDLE_UNKNOWN_BITS;
//  SUBCLASS (AcDbObjectContextData);
//  SINCE (R_2010b) {
//    FIELD_BS (class_version, 70);
//    if (FIELD_VALUE (class_version) > 10)
//      return DWG_ERR_VALUEOUTOFBOUNDS;
//  }
//  else {
//    IF_ENCODE_FROM_EARLIER {
//      FIELD_VALUE (class_version) = 3;
//    }
//  }
//  FIELD_B (is_default, 290);
//  FIELD_B (has_xdic, 0);
//  START_OBJECT_HANDLE_STREAM;
//DWG_OBJECT_END

DWG_OBJECT (CONTEXTDATAMANAGER)
  HANDLE_UNKNOWN_BITS;
  SUBCLASS (AcDbContextDataManager);
  FIELD_HANDLE (objectcontext, 5, 0);
  FIELD_BL (num_submgrs, 0);
  REPEAT (num_submgrs, submgrs, Dwg_CONTEXTDATA_submgr)
  REPEAT_BLOCK
      SUB_FIELD_HANDLE (submgrs[rcount1],handle, 5, 0);
      SUB_FIELD_BL (submgrs[rcount1],num_entries, 90);
      REPEAT2 (submgrs[rcount1].num_entries, submgrs[rcount1].entries, Dwg_CONTEXTDATA_dict)
      REPEAT_BLOCK
          SUB_FIELD_HANDLE (submgrs[rcount1].entries[rcount2],itemhandle, 5, 350);
          SUB_FIELD_T (submgrs[rcount1].entries[rcount2],text, 3);
          SET_PARENT (submgrs[rcount1].entries[rcount2], &_obj->submgrs[rcount1]);
      END_REPEAT_BLOCK
      END_REPEAT (submgrs[rcount1].entries)
      SET_PARENT_OBJ (submgrs[rcount1]);
  END_REPEAT_BLOCK
  END_REPEAT (submgrs)

  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

#endif /* DEBUG_CLASSES || IS_FREE */

/* The linestyle components of the AcDgnLS module. No DXF groups, no
   subclass markers. Every class level starts with a version, which must
   be 1. All ids are hard pointers, in the order as filed. */
#define AcDbLSComponent_fields                                                \
  FIELD_BS (component_version, 0);                                            \
  FIELD_BS (component_type, 0);                                               \
  FIELD_T (description, 0);                                                   \
  FIELD_BINARY (component_uid, 16, 0)

/* LSINTERNALCOMPONENT starts with the same members */
#define AcDbLSStrokePatternComponent_fields                                   \
  FIELD_BS (pattern_version, 0);                                              \
  FIELD_B (has_iteration_limit, 0);                                           \
  FIELD_B (is_single_segment, 0);                                             \
  FIELD_BS (phase_mode, 0);                                                   \
  FIELD_BLd (iteration_limit, 0);                                             \
  FIELD_BD (phase, 0);                                                        \
  FIELD_BD (auto_phase, 0);                                                   \
  FIELD_BL (num_strokes, 0);                                                  \
  REPEAT (num_strokes, strokes, Dwg_LSSTROKEPATTERNCOMPONENT_stroke)          \
  REPEAT_BLOCK                                                                \
      SUB_FIELD_B (strokes[rcount1], is_dash, 0);                             \
      SUB_FIELD_B (strokes[rcount1], no_invert_at_origin, 0);                 \
      SUB_FIELD_B (strokes[rcount1], no_invert_at_end, 0);                    \
      SUB_FIELD_B (strokes[rcount1], can_be_scaled, 0);                       \
      SUB_FIELD_B (strokes[rcount1], bypass_corner, 0);                       \
      SUB_FIELD_BD (strokes[rcount1], length, 0);                             \
      SUB_FIELD_BD (strokes[rcount1], start_width, 0);                        \
      SUB_FIELD_BD (strokes[rcount1], end_width, 0);                          \
      SUB_FIELD_BS (strokes[rcount1], cap_mode, 0);                           \
      SUB_FIELD_BS (strokes[rcount1], width_mode, 0);                         \
      SET_PARENT (strokes[rcount1],                                           \
                  (struct _dwg_object_LSSTROKEPATTERNCOMPONENT *)_obj);       \
  END_REPEAT_BLOCK                                                            \
  END_REPEAT (strokes)

DWG_OBJECT (LSDEFINITION)
  FIELD_BS (class_version, 0);
  FIELD_BD (unit_def, 0);
  FIELD_BD (unit_scale, 0);
  FIELD_BS (units_type, 0);
  FIELD_B (is_physical, 0);
  FIELD_BLd (style_number, 0);
  FIELD_B (is_snappable, 0);
  FIELD_B (is_continuous, 0);
  FIELD_B (is_element, 0);
  FIELD_B (is_sc_scale_independent, 0);
  FIELD_T (name, 0);
  FIELD_BINARY (component_uid, 16, 0);
  START_OBJECT_HANDLE_STREAM;
  FIELD_HANDLE (component, 5, 0);
DWG_OBJECT_END

DWG_OBJECT (LSCOMPOUNDCOMPONENT)
  AcDbLSComponent_fields;
  FIELD_BS (class_version, 0);
  FIELD_BL (num_components, 0);
  REPEAT (num_components, components, Dwg_LSCOMPOUNDCOMPONENT_component)
  REPEAT_BLOCK
      SUB_FIELD_BD (components[rcount1], offset_to_component, 0);
      SUB_FIELD_HANDLE (components[rcount1], component, 5, 0);
      SET_PARENT_OBJ (components[rcount1]);
  END_REPEAT_BLOCK
  END_REPEAT (components)
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (LSSTROKEPATTERNCOMPONENT)
  AcDbLSComponent_fields;
  AcDbLSStrokePatternComponent_fields;
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (LSINTERNALCOMPONENT)
  AcDbLSComponent_fields;
  AcDbLSStrokePatternComponent_fields;
  FIELD_BS (class_version, 0);
  FIELD_BL (hardware_style, 0);
  FIELD_B (is_hardware_style, 0);
  FIELD_BL (line_code, 0);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (LSPOINTCOMPONENT)
  AcDbLSComponent_fields;
  FIELD_BS (class_version, 0);
  // filed before the ids of the symbols
  FIELD_HANDLE (stroke_component, 5, 0);
  FIELD_BL (num_symbols, 0);
  REPEAT (num_symbols, symbols, Dwg_LSPOINTCOMPONENT_symbol)
  REPEAT_BLOCK
      SUB_FIELD_B (symbols[rcount1], partial_strokes, 0);
      SUB_FIELD_B (symbols[rcount1], clip_partial, 0);
      SUB_FIELD_B (symbols[rcount1], allow_stretch, 0);
      SUB_FIELD_B (symbols[rcount1], partial_projected, 0);
      SUB_FIELD_B (symbols[rcount1], use_symbol_color, 0);
      SUB_FIELD_B (symbols[rcount1], use_symbol_weight, 0);
      SUB_FIELD_BS (symbols[rcount1], justification, 0);
      SUB_FIELD_BS (symbols[rcount1], rotation_type, 0);
      SUB_FIELD_BS (symbols[rcount1], vertex_mask, 0);
      SUB_FIELD_BD (symbols[rcount1], x_offset, 0);
      SUB_FIELD_BD (symbols[rcount1], y_offset, 0);
      SUB_FIELD_BD (symbols[rcount1], angle, 0);
      SUB_FIELD_BLd (symbols[rcount1], stroke_number, 0);
      SUB_FIELD_HANDLE (symbols[rcount1], symbol_component, 5, 0);
      SET_PARENT_OBJ (symbols[rcount1]);
  END_REPEAT_BLOCK
  END_REPEAT (symbols)
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (LSSYMBOLCOMPONENT)
  AcDbLSComponent_fields;
  FIELD_BS (class_version, 0);
  FIELD_BD (stored_unit_scale, 0);
  FIELD_BD (unit_scale, 0);
  FIELD_B (has_unit_scale, 0);
  FIELD_B (is3d, 0);
  START_OBJECT_HANDLE_STREAM;
  FIELD_HANDLE (block_table_record, 5, 0);
DWG_OBJECT_END

/* The center marks and center lines of the AcDbSmartCenter module. One
   filer for all six classes, the version must be 0. Their data are the
   params of the owning ASSOCACTION. ODA writes the params into the body
   before r2013, as in the other param based action bodies. The DXF names
   are the mixed-case class names. */
#define AcDbSmartCenterActionBody_fields                                      \
  AcDbAssocActionBody_fields;                                                 \
  AcDbAssocParamBasedActionBody_fields (pab);                                 \
  SUBCLASS (AcDbSmartCenterActionBody)                                        \
  FIELD_BS (class_version, 90)

// dxfname: AcDbCenterMarkActionBody
DWG_OBJECT (CENTERMARKACTIONBODY)
  AcDbSmartCenterActionBody_fields;
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// dxfname: AcDbCenterLineActionBody
DWG_OBJECT (CENTERLINEACTIONBODY)
  AcDbSmartCenterActionBody_fields;
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

#if defined (DEBUG_CLASSES) || defined (IS_FREE)

// dxfname: AcDbSmartCenterActionBodyBase
// Not created by ODA, which writes no class_version for it.
DWG_OBJECT (SMARTCENTERACTIONBODYBASE)
  HANDLE_UNKNOWN_BITS;
  AcDbSmartCenterActionBody_fields;
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// dxfname: AcDbSmartCenterActionBody
// Not created by ODA.
DWG_OBJECT (SMARTCENTERACTIONBODY)
  HANDLE_UNKNOWN_BITS;
  AcDbSmartCenterActionBody_fields;
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// dxfname: AcDbCenterMarkPatternActionBody
// Unknown to ODA.
DWG_OBJECT (CENTERMARKPATTERNACTIONBODY)
  HANDLE_UNKNOWN_BITS;
  AcDbSmartCenterActionBody_fields;
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// dxfname: AcDbEdgeExtensionActionBody
// Unknown to ODA.
DWG_OBJECT (EDGEEXTENSIONACTIONBODY)
  HANDLE_UNKNOWN_BITS;
  AcDbSmartCenterActionBody_fields;
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// (varies) DEBUGGING
DWG_OBJECT (SUNSTUDY)

  HANDLE_UNKNOWN_BITS;
  SUBCLASS (AcDbSunStudy);
  FIELD_BL (class_version, 90);
  VALUEOUTOFBOUNDS (class_version, 10)
  FIELD_T (setup_name, 1);
  FIELD_T (description, 2);
  FIELD_BL (output_type, 70);
  if (FIELD_VALUE (output_type) == 0) // Sheet_Set
    {
      FIELD_T (sheet_set_name, 3);
      FIELD_B (use_subset, 290);
      FIELD_T (sheet_subset_name, 4);
    }
  FIELD_B (select_dates_from_calendar, 291);
  FIELD_BL (num_dates, 91);
  VALUEOUTOFBOUNDS (num_dates, 10000)
  REPEAT (num_dates, dates, Dwg_SUNSTUDY_Dates)
  REPEAT_BLOCK
      SUB_FIELD_BL (dates[rcount1], julian_day, 90);
      SUB_FIELD_BL (dates[rcount1], msecs, 90);
  END_REPEAT_BLOCK
  END_REPEAT (dates);
  FIELD_B (select_range_of_dates, 292);
  if (FIELD_VALUE (select_range_of_dates))
    {
       FIELD_BL (start_time, 93);
       FIELD_BL (end_time, 94);
       FIELD_BL (interval, 95);
    }
  FIELD_BL (num_hours, 73);
  VALUEOUTOFBOUNDS (num_hours, 10000)
  FIELD_VECTOR (hours, B, num_hours, 290);
  // the handles are in the handle stream, here only for the DXF order
  FIELD_HANDLE (page_setup_wizard, 5, 340);
  FIELD_HANDLE (view, 5, 341);
  FIELD_HANDLE (visualstyle, 2, 342);
  FIELD_BL (shade_plot_type, 74);
  FIELD_BL (numvports, 75);
  FIELD_BL (numrows, 76);
  FIELD_BL (numcols, 77);
  FIELD_BD (spacing, 40);
  FIELD_B (lock_viewports, 293);
  FIELD_B (label_viewports, 294);
  FIELD_HANDLE (text_style, 2, 343);
  START_OBJECT_HANDLE_STREAM;

DWG_OBJECT_END

#endif /* DEBUG_CLASSES || IS_FREE */

DWG_ENT_SUBCLASS_DECL (GEOPOSITIONMARKER, AcDbMTextObjectEmbedded);

// (varies)
// in DXF as POSITIONMARKER (rename?, no), command: GEOMARKPOSITION, GEOMARKPOINT
// r2014+, but ODA writes it to all versions since r2000. Checked with ODA
// conversions r2000 to r2018.
DWG_ENTITY (GEOPOSITIONMARKER)

  HANDLE_UNKNOWN_BITS;
  SUBCLASS (AcDbGeoPositionMarker);
  FIELD_BL (class_version, 90); // 0
  FIELD_3BD (position, 10);
  FIELD_BD (radius, 40);
  FIELD_T (notes, 1);
  FIELD_BD (landing_gap, 40);
  FIELD_B (mtext_visible, 290);
  FIELD_RCd (text_alignment, 280);
  FIELD_B (enable_frame_text, 290);
  // no annotative data after the embedded MTEXT, unlike ATTRIB
  if (FIELD_VALUE (enable_frame_text)) {
    CALL_SUBCLASS (_obj, GEOPOSITIONMARKER, AcDbMTextObjectEmbedded);
  }
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

DWG_ENT_SUBCLASS (GEOPOSITIONMARKER, AcDbMTextObjectEmbedded)

// See AcDbAssocPersSubentIdPE.h
// The dynamic variant
DWG_OBJECT (ASSOCPERSSUBENTMANAGER)
  HANDLE_UNKNOWN_BITS;
  SUBCLASS (AcDbAssocPersSubentManager);
  FIELD_BL (class_version, 90); //1 or 2 (r2013+)
  FIELD_BL (naming_version, 90); //3
  FIELD_BL (unknown_0, 90); //0
  FIELD_BL (unknown_2, 90); //2

  FIELD_BL (last_step_id, 90);
  FIELD_BL (num_records, 90); // numassocsubents?
  FIELD_BL (num_steps, 90);
  FIELD_VECTOR (steps, BL, num_steps, 90);
  FIELD_BL (num_subents, 90);
  FIELD_VECTOR (subents, BL, num_subents, 90);
  if (FIELD_VALUE (class_version) == 2) {
    FIELD_BL (num_used_ids, 90); //0
  }
  // with every version, also in the DXF
  FIELD_B  (is_created_in_hammer_beta2, 290); //0

  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// The material of a face of a solid, a node of the history.
DWG_OBJECT (ACSH_SUBENT_MATERIAL_CLASS)
  AcDbEvalExpr_fields; // lgtm[cpp/use-after-free] codeql[cpp/use-after-free]
  AcDbShHistoryNode_fields (history_node); // lgtm[cpp/use-after-free] codeql[cpp/use-after-free]
  SUBCLASS (AcDbShSubentMaterial);
  FIELD_BL (major, 90); //33
  FIELD_BL (minor, 91); //29
  FIELD_BL (operand, 92);
  FIELD_BL (subent, 93);
  START_OBJECT_HANDLE_STREAM;
  FIELD_HANDLE (material, 4, 331);
DWG_OBJECT_END

// The color of a face or an edge of a solid, a node of the history as the
// ACSH_SUBENT_MATERIAL_CLASS. For an ACSH_SUBENT_COLOR_CLASS, not yet seen
// in a drawing. The color is there since the history_node version 26.11.
#define AcDbShSubentColor_fields                                              \
    SUBCLASS (AcDbShSubentColor)                                              \
    FIELD_BL (color.major, 90); /* 33 */                                      \
    FIELD_BL (color.minor, 91); /* 29 */                                      \
    FIELD_BL (color.operand, 92);                                             \
    FIELD_BL (color.subent, 93);                                              \
    FIELD_B (color.is_face_variable, 290);                                    \
    if (FIELD_VALUE (history_node.major) > 26                                 \
        || (FIELD_VALUE (history_node.major) == 26                            \
            && FIELD_VALUE (history_node.minor) >= 11))                       \
      FIELD_CMC (color.color_value, 63)

DWG_OBJECT (ACSH_SUBENT_COLOR_CLASS)
  AcDbEvalExpr_fields;
  AcDbShHistoryNode_fields (history_node);
  AcDbShSubentColor_fields;
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

#define CLASS_HAS(x) 1


// (varies)
// Stored in ACAD_BIM_DEFINITIONS dictionary. Checked with ODA conversions
// r2000 to r2018.
DWG_OBJECT (NAVISWORKSMODELDEF)
  HANDLE_UNKNOWN_BITS;
  SUBCLASS (AcDbNavisworksModelDef);
  FIELD_BS (class_version, 70);
  FIELD_T (source_file_name, 1);
  FIELD_B (loaded, 290);
  FIELD_3BD (min_extent, 10);
  FIELD_3BD (max_extent, 11);
  FIELD_B (dwg_model_item_visible, 290); // DWG_model_item_visible
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// DXF name "Coordination Model", ODA OdDbNavisworksReference. r2000 to r2018
DWG_ENTITY (NAVISWORKSMODEL)
  HANDLE_UNKNOWN_BITS;
  SUBCLASS (AcDbNavisworksModel);
  FIELD_BS (class_version, 70);
  FIELD_HANDLE (definition, 5, 340);
  FIELD_VECTOR_N (transformation, BD, 16, 40);
  FIELD_BD (insertion_unit_scale_factor, 40);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

#if defined (DEBUG_CLASSES) || defined (IS_FREE)

// LiveMap raster image underlay r2015+. A raster image with the map data.
DWG_ENTITY (GEOMAPIMAGE)
  HANDLE_UNKNOWN_BITS;
  // an exact copy of AcDbRasterImage. Not in the DXF.
#ifndef IS_DXF
  SUBCLASS (AcDbRasterImage);
  FIELD_BL (class_version, 90);
  VALUEOUTOFBOUNDS (class_version, 10);
  FIELD_3DPOINT (origin, 10);
  FIELD_3DPOINT (uvec, 11);
  FIELD_3DPOINT (vvec, 12);
  FIELD_2RD (image_size, 13);
  FIELD_HANDLE (imagedef, 5, 340);
  FIELD_BS (display_props, 70);
  FIELD_B (clipping, 280);
  FIELD_RC (brightness, 281);
  FIELD_RC (contrast, 282);
  FIELD_RC (fade, 283);
  FIELD_HANDLE (imagedefreactor, 3, 360);
  SINCE (R_2010b) {
    FIELD_B (clip_mode, 0);
  }
  ENCODER {
    if (FIELD_VALUE (clip_boundary_type) == 1
        && FIELD_VALUE (num_clip_verts) != 2)
      {
        LOG_WARN ("GEOMAPIMAGE: a rect clip boundary has " FORMAT_BL
                  " verts, written as a polygon",
                  FIELD_VALUE (num_clip_verts));
        FIELD_VALUE (clip_boundary_type) = 2;
      }
  }
  FIELD_BS (clip_boundary_type, 71); // 1 rect, 2 polygon
  if (FIELD_VALUE (clip_boundary_type) == 1)
    {
      DECODER { FIELD_VALUE (num_clip_verts) = 2; }
    }
  else
    FIELD_BL (num_clip_verts, 91);
  VALUEOUTOFBOUNDS (num_clip_verts, 5000);
  FIELD_2RD_VECTOR (clip_verts, num_clip_verts, 14);
#endif

  SUBCLASS (AcDbGeoMap);
  FIELD_BS (geomap_class_version, 70);
  FIELD_HANDLE (viewport, 4, 330);
  FIELD_3BD (image_bottom_left_pt, 10);
  FIELD_3BD (attribution_pt, 10);
  FIELD_BD (image_width, 40);
  FIELD_BD (image_height, 40);
  FIELD_RC (lod, 280);
  FIELD_RC (resolution, 280);
  FIELD_RC (map_type, 280);
  FIELD_3BD (u_pixel, 10);
  FIELD_3BD (v_pixel, 10);
  FIELD_RC (geoimage_brightness, 280);
  FIELD_RC (geoimage_contrast, 280);
  FIELD_RC (geoimage_fade, 280);
  FIELD_B (is_out_of_date, 290);
  // the BGRA image
  ENCODER {
    // the importers set image_data_size by the data
    if (!FIELD_VALUE (image_data)
        || FIELD_VALUE (image_data_size)
               != FIELD_VALUE (image_pixel_width)
                      * FIELD_VALUE (image_pixel_height) * 4)
      {
        LOG_WARN ("GEOMAPIMAGE: image_data_size " FORMAT_BL
                  " does not match " FORMAT_BL " x " FORMAT_BL
                  " pixels, written without",
                  FIELD_VALUE (image_data_size),
                  FIELD_VALUE (image_pixel_width),
                  FIELD_VALUE (image_pixel_height));
        FIELD_VALUE (image_pixel_width) = 0;
        FIELD_VALUE (image_pixel_height) = 0;
        FIELD_VALUE (image_data_size) = 0;
      }
  }
  FIELD_BL (image_pixel_width, 90);
  FIELD_BL (image_pixel_height, 90);
  VALUEOUTOFBOUNDS (image_pixel_width, 16384);
  VALUEOUTOFBOUNDS (image_pixel_height, 16384);
  DECODER {
    FIELD_VALUE (image_data_size) = FIELD_VALUE (image_pixel_width)
                                    * FIELD_VALUE (image_pixel_height) * 4;
  }
  FIELD_BINARY (image_data, FIELD_VALUE (image_data_size), 310);
  // the 4 corners
  FIELD_BL (num_vertices, 0);
  VALUEOUTOFBOUNDS (num_vertices, 5000);
  FIELD_3DPOINT_VECTOR (vertices, num_vertices, 0);
  FIELD_BL (num_attribution_strings, 90);
  VALUEOUTOFBOUNDS (num_attribution_strings, 5000);
  FIELD_VECTOR_T (attribution_strings, T, num_attribution_strings, 1);
  FIELD_CMC (attribution_color, 63);
  FIELD_BD (attribution_text_size, 40);
  ENCODER {
    if (FIELD_VALUE (geomap_clip_boundary_type) == 1
        && FIELD_VALUE (num_geomap_clip_verts) != 2)
      FIELD_VALUE (geomap_clip_boundary_type) = 2;
  }
  DXF {
    if (FIELD_VALUE (geomap_clip_boundary_type) == 1
        && FIELD_VALUE (num_geomap_clip_verts) != 2)
      FIELD_VALUE (geomap_clip_boundary_type) = 2;
  }
  FIELD_BS (geomap_clip_boundary_type, 71); // 1 rect, 2 polygon
  if (FIELD_VALUE (geomap_clip_boundary_type) == 1)
    {
      DXF { FIELD_BL (num_geomap_clip_verts, 91); }
      DECODER { FIELD_VALUE (num_geomap_clip_verts) = 2; }
    }
  else
    FIELD_BL (num_geomap_clip_verts, 91);
  VALUEOUTOFBOUNDS (num_geomap_clip_verts, 5000);
  FIELD_2RD_VECTOR (geomap_clip_verts, num_geomap_clip_verts, 14);
  FIELD_HANDLE (geomap_imagedef, 3, 0); // hard owner, not in the DXF
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

#endif /* DEBUG_CLASS || IS_FREE */

// UNSTABLE
DWG_OBJECT (ANNOTSCALEOBJECTCONTEXTDATA)
  HANDLE_UNKNOWN_BITS;
  AcDbAnnotScaleObjectContextData_fields;
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// UNSTABLE: ALDIMOBJECTCONTEXTDATA with one or two points (GH #1683)
DWG_OBJECT (ANGDIMOBJECTCONTEXTDATA)
  HANDLE_UNKNOWN_BITS;
  AcDbAnnotScaleObjectContextData_fields;
  AcDbDimensionObjectContextData_fields;
  SUBCLASS (AcDbAngularDimensionObjectContextData);
  FIELD_3BD (arc_pt, 11);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (DMDIMOBJECTCONTEXTDATA)
  HANDLE_UNKNOWN_BITS;
  AcDbAnnotScaleObjectContextData_fields;
  AcDbDimensionObjectContextData_fields;
  SUBCLASS (AcDbDiametricDimensionObjectContextData);
  FIELD_3BD (first_arc_pt, 11);
  FIELD_3BD (def_pt, 12);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (ORDDIMOBJECTCONTEXTDATA)
  HANDLE_UNKNOWN_BITS;
  AcDbAnnotScaleObjectContextData_fields;
  AcDbDimensionObjectContextData_fields;
  SUBCLASS (AcDbOrdinateDimensionObjectContextData);
  FIELD_3BD (feature_location_pt, 11); // = origin
  FIELD_3BD (leader_endpt, 12);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (RADIMOBJECTCONTEXTDATA)
  HANDLE_UNKNOWN_BITS;
  AcDbAnnotScaleObjectContextData_fields;
  AcDbDimensionObjectContextData_fields;
  SUBCLASS (AcDbRadialDimensionObjectContextData);
  FIELD_3BD (first_arc_pt, 11);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// UNSTABLE: verified with an ODA r2018 DWG of a synthetic DXF
DWG_OBJECT (RADIMLGOBJECTCONTEXTDATA)
  HANDLE_UNKNOWN_BITS;
  AcDbAnnotScaleObjectContextData_fields;
  AcDbDimensionObjectContextData_fields;
  // derived from the RADIMOBJECTCONTEXTDATA, as ODA writes it
  SUBCLASS (AcDbRadialDimensionObjectContextData);
  FIELD_3BD (first_arc_pt, 11);
  SUBCLASS (AcDbRadialDimensionLargeObjectContextData);
  FIELD_3BD (ovr_center, 12);
  FIELD_3BD (jog_point, 13);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (DATALINK)
  HANDLE_UNKNOWN_BITS;
  SUBCLASS (AcDbDataLink);
  FIELD_T (data_adapter, 1);
  FIELD_T (description, 300);
  FIELD_T (tooltip, 301);
  FIELD_T (connection_string, 302);
  FIELD_BL (option, 90); // 2
  FIELD_BL (update_option, 91); // 1179649
  FIELD_BL (flags, 92); // 1
  FIELD_BS (year, 170);
  FIELD_BS (month, 171);
  FIELD_BS (day, 172);
  FIELD_BS (hour, 173);
  FIELD_BS (minute, 174);
  FIELD_BS (seconds, 175);
  FIELD_BS (msec, 176);
  FIELD_BS (path_option, 177); // 1
  FIELD_BL (status_flags, 93); // 0
  FIELD_T (update_status, 304);
  FIELD_BL (num_deps, 94);
  DXF {
    HANDLE_VECTOR (deps, num_deps, 4, 330);
    FIELD_HANDLE (hardowner, DWG_HDL_HARDOWN, 360);
    VALUE_TFF ("CUSTOMDATA", 305);
    VALUE_TFF ("DATAMAP_BEGIN", 1);
  }
#ifdef IS_DECODER
  // Some r2007+ DATALINKs end here, at the start of the string stream.
  // ODA reads them as 90 0.
  SINCE (R_2007)
  {
    size_t strstart = obj->bitsize ? obj->bitsize - 1 : 0;
    if (obj->has_strings && obj->stringstream_size)
      {
        size_t strsize = 16 + (obj->stringstream_size >= 0x8000 ? 16 : 0)
                         + obj->stringstream_size;
        strstart = strstart > strsize ? strstart - strsize : 0;
      }
    if (bit_position (dat) + 2 > strstart)
      {
        _obj->num_customdata = 0;
        LOG_TRACE ("num_customdata: 0 (no data left) [BL 90]\n");
      }
    else
      FIELD_BL (num_customdata, 90);
  }
  else
#endif
  FIELD_BL (num_customdata, 90);
  REPEAT (num_customdata, customdata, Dwg_DATALINK_customdata)
  REPEAT_BLOCK
      // ACEXCEL_UPDATEOPTIONS, ACEXCEL_CONNECTION_STRING, ACEXCEL_SOURCEDATE
      SUB_FIELD_T (customdata[rcount1], key, 300);
      DXF { VALUE_TFF ("DATAMAP_VALUE", 301); }
      // r2007+ an AcValue, as in TABLECONTENT. Before only type and value.
      TABLE_value_fields (customdata[rcount1].value)
      DXF { SINCE (R_2007) { VALUE_TFF ("ACVALUE_END", 304); } }
#ifndef IS_FREE // free the rest also
      if (error & DWG_ERR_INVALIDTYPE)
        {
          // the rest cannot be read
          DECODER { _obj->num_customdata = rcount1 + 1; }
          JSON_END_REPEAT (customdata);
          return error;
        }
#endif
      SET_PARENT_OBJ (customdata[rcount1]);
  END_REPEAT_BLOCK
  END_REPEAT (customdata)
  DXF { VALUE_TFF ("DATAMAP_END", 309); }
  else {
    HANDLE_VECTOR (deps, num_deps, 4, 0);
    FIELD_HANDLE (hardowner, DWG_HDL_HARDOWN, 360);
  }
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (ALDIMOBJECTCONTEXTDATA)
  HANDLE_UNKNOWN_BITS;
  AcDbAnnotScaleObjectContextData_fields;
  AcDbDimensionObjectContextData_fields; // lgtm[cpp/use-after-free] codeql[cpp/use-after-free]
  SUBCLASS (AcDbAlignedDimensionObjectContextData);
  FIELD_3BD (dimline_pt, 11);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// in DXF as ACDB_MTEXTOBJECTCONTEXTDATA_CLASS
DWG_OBJECT (MTEXTOBJECTCONTEXTDATA)
  AcDbAnnotScaleObjectContextData_fields;
  FIELD_BL (attachment, 70);
  // DWG and DXF alike: the direction first, then the insertion point
  FIELD_3BD (x_axis_dir, 10);
  FIELD_3BD (ins_pt, 11);
  FIELD_BD (rect_width, 40);
  FIELD_BD (rect_height, 41);
  FIELD_BD (extents_width, 42);
  FIELD_BD (extents_height, 43);
  FIELD_BL (column_type, 71);
  VALUEOUTOFBOUNDS (column_type, 2);
  if (FIELD_VALUE (column_type))
    {
      FIELD_BL (num_column_heights, 72);
      FIELD_BD (column_width, 44);
      FIELD_BD (gutter, 45);
      FIELD_B (auto_height, 73);
      FIELD_B (flow_reversed, 74);
      if (!FIELD_VALUE (auto_height)
          && FIELD_VALUE (column_type) == 2)
        {
          FIELD_VECTOR (column_heights, BD, num_column_heights, 46);
        }
    }
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (TEXTOBJECTCONTEXTDATA)
  HANDLE_UNKNOWN_BITS;
  AcDbAnnotScaleObjectContextData_fields;
  AcDbTextObjectContextData_fields;
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (BLKREFOBJECTCONTEXTDATA)
  HANDLE_UNKNOWN_BITS;
  AcDbAnnotScaleObjectContextData_fields;
  FIELD_BD (rotation, 50);
  FIELD_3BD (ins_pt, 10);
  FIELD_3BD_1 (scale_factor, 41);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (LEADEROBJECTCONTEXTDATA)
  HANDLE_UNKNOWN_BITS;
  AcDbAnnotScaleObjectContextData_fields;
  // no subclass marker of its own in DXF
  FIELD_BL (num_points, 70); /* 3 */
  FIELD_3DPOINT_VECTOR (points, num_points, 10);
  FIELD_3DPOINT (x_direction, 11);
  FIELD_B (hookline_dir, 290); /* 1 */
  FIELD_3DPOINT (inspt_offset, 12);
  FIELD_3DPOINT (endptproj, 13);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// TOLERANCE
DWG_OBJECT (FCFOBJECTCONTEXTDATA)
  HANDLE_UNKNOWN_BITS;
  AcDbAnnotScaleObjectContextData_fields;
#ifndef IS_DXF
  // AutoCAD writes no AcDbFcfObjectContextData subclass
  SUBCLASS (AcDbFcfObjectContextData);
#endif
  FIELD_3BD (location, 10);
  FIELD_3BD (horiz_dir, 11);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// stable and needed for the NOD
DWG_OBJECT (DETAILVIEWSTYLE)
  SUBCLASS (AcDbModelDocViewStyle);
  FIELD_BS (mdoc_class_version, 70); // 0
  FIELD_T (desc, 3);
  FIELD_B (is_modified_for_recompute, 290);
  SINCE (R_2018) {
    FIELD_T (display_name, 300);
    FIELD_BL (viewstyle_flags, 90);
  }

  SUBCLASS (AcDbDetailViewStyle)
  FIELD_BS (class_version, 70); // 0
  DXF { VALUE_BS (0, 71); }     // version_minor?
  FIELD_BL (flags, 90);
  DXF { VALUE_BS (1, 71); }
  FIELD_HANDLE (identifier_style, 5, 340); // textstyle
  DXF { SINCE (R_2004) {
    FIELD_CMC (identifier_color, 62); // in dxf all colors only r2004+
  }} else {
    FIELD_CMC (identifier_color, 62);
  }
  FIELD_BD (identifier_height, 40); // 5.0
  DXF {
    FIELD_HANDLE (arrow_symbol, 5, 340);
    SINCE (R_2004) {
      FIELD_CMC (arrow_symbol_color, 62);
    }
    FIELD_BD (arrow_symbol_size, 40);
  }
  FIELD_T (identifier_exclude_characters, 300);
  FIELD_BD (identifier_offset, 40);
  FIELD_RC (identifier_placement, 280);
  FIELD_HANDLE (arrow_symbol, 5, 0);
  DXF { SINCE (R_2004) {
    FIELD_CMC (arrow_symbol_color, 0);
  }} else {
    FIELD_CMC (arrow_symbol_color, 0);
  }
  FIELD_BD (arrow_symbol_size, 0);
  DXF { VALUE_BS (2, 71); }
  FIELD_HANDLE (boundary_ltype, 5, 340); // ltype
  FIELD_BLd (boundary_linewt, 90);
  DXF { SINCE (R_2004) {
    FIELD_CMC (boundary_line_color, 62);
  }} else {
    FIELD_CMC (boundary_line_color, 62);
  }
  DXF { VALUE_BS (3, 71); }
  FIELD_HANDLE (viewlabel_text_style, 5, 340); // textstyle
  DXF { SINCE (R_2004) {
    FIELD_CMC (viewlabel_text_color, 62);
  }} else {
    FIELD_CMC (viewlabel_text_color, 62);
  }
  FIELD_BD (viewlabel_text_height, 40);
  FIELD_BL (viewlabel_attachment, 90);
  FIELD_BD (viewlabel_offset, 40);
  FIELD_BL (viewlabel_alignment, 90);
  FIELD_T (viewlabel_pattern, 300);
  DXF { VALUE_BS (4, 71); }
  FIELD_HANDLE (connection_ltype, 5, 340); // ltype
  FIELD_BLd (connection_linewt, 90);
  DXF { SINCE (R_2004) {
    FIELD_CMC (connection_line_color, 62);
  }} else {
    FIELD_CMC (connection_line_color, 62);
  }
  FIELD_HANDLE (borderline_ltype, 5, 340);
  FIELD_BLd (borderline_linewt, 90);
  DXF { SINCE (R_2004) {
    FIELD_CMC (borderline_color, 62);
  }} else {
    FIELD_CMC (borderline_color, 62);
  }
  FIELD_RC (model_edge, 280); // type, origin, direction
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// stable and needed for the NOD
// subclass: VIEWSTYLE_ModelDoc => "AcDbModelDocViewStyle"
DWG_OBJECT (SECTIONVIEWSTYLE)
  SUBCLASS (AcDbModelDocViewStyle);
  FIELD_BS (mdoc_class_version, 70); // 0
  FIELD_T (desc, 3);
  FIELD_B (is_modified_for_recompute, 290);
  SINCE (R_2018) {
    FIELD_T (display_name, 300);
    FIELD_BL (viewstyle_flags, 90);
  }

  SUBCLASS (AcDbSectionViewStyle)
  FIELD_BS (class_version, 70); // 0
  DXF { VALUE_BS (0, 71); }     // version_minor?
  FIELD_BL (flags, 90); // 102
  DXF { VALUE_BS (1, 71); }
  FIELD_HANDLE (identifier_style, 5, 340); // textstyle
  DXF { SINCE (R_2004) {
    FIELD_CMC (identifier_color, 62); // in dxf all colors only r2004+
  }} else {
    FIELD_CMC (identifier_color, 62);
  }
  FIELD_BD (identifier_height, 40); // 5.0
  FIELD_HANDLE (arrow_start_symbol, 5, 340);
  FIELD_HANDLE (arrow_end_symbol, 5, 340);
  DXF { SINCE (R_2004) {
    FIELD_CMC (arrow_symbol_color, 62);
  }} else {
    FIELD_CMC (arrow_symbol_color, 62);
  }
  FIELD_BD (arrow_symbol_size, 40);
  FIELD_T (identifier_exclude_characters, 300); // I, O, Q, S, X, Z
  FIELD_BD (arrow_symbol_extension_length, 40);
  DXF {
    FIELD_BLd (identifier_position, 90);
    FIELD_BD (identifier_offset, 40);
    FIELD_BLd (arrow_position, 90);
    VALUE_BS (2, 71);
  }
  FIELD_HANDLE (plane_ltype, 5, 340); // ltype
  FIELD_BLd (plane_linewt, 90);
  DXF { SINCE (R_2004) {
    FIELD_CMC (plane_line_color, 62);
  }} else {
    FIELD_CMC (plane_line_color, 62);
  }
  FIELD_HANDLE (bend_ltype, 5, 340); // ltype
  FIELD_BLd (bend_linewt, 90);
  DXF { SINCE (R_2004) {
    FIELD_CMC (bend_line_color, 62);
  }} else {
    FIELD_CMC (bend_line_color, 62);
  }
  FIELD_BD (bend_line_length, 40);
  DXF {
    FIELD_BD (end_line_overshoot, 40);
  }
  FIELD_BD (end_line_length, 40);
  DXF { VALUE_BS (3, 71); }
  FIELD_HANDLE (viewlabel_text_style, 5, 340); // textstyle
  DXF { SINCE (R_2004) {
    FIELD_CMC (viewlabel_text_color, 62);
  }} else {
    FIELD_CMC (viewlabel_text_color, 62);
  }
  FIELD_BD (viewlabel_text_height, 40);
  FIELD_BL (viewlabel_attachment, 90);
  FIELD_BD (viewlabel_offset, 40); // 5.0
  FIELD_BL (viewlabel_alignment, 90);
  FIELD_T (viewlabel_pattern, 300);
  DXF { VALUE_BS (4, 71); }
  DXF { SINCE (R_2004) {
    FIELD_CMC (hatch_color, 62);
    FIELD_CMC (hatch_bg_color, 62);
  }} else {
    FIELD_CMC (hatch_color, 62);
    FIELD_CMC (hatch_bg_color, 62);
  }
  FIELD_T (hatch_pattern, 300);
  FIELD_BD (hatch_scale, 40);
  FIELD_BLd (hatch_transparency, 90);
  FIELD_B (unknown_b1, 290);
  FIELD_B (unknown_b2, 290);
  FIELD_BLd (identifier_position, 0); // DXF see above
  FIELD_BD (identifier_offset, 0);
  FIELD_BLd (arrow_position, 0);
  FIELD_BD (end_line_overshoot, 0);
  FIELD_BL (num_hatch_angles, 90);
  FIELD_VECTOR (hatch_angles, BD, num_hatch_angles, 40);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (GRADIENT_BACKGROUND)
  SUBCLASS (AcDbGradientBackground);
  FIELD_BL (class_version, 0); /* 1, not in the DXF */
  // all rgb's with method c2
  FIELD_BLx (color_top, 90);
  FIELD_BLx (color_middle, 91);
  FIELD_BLx (color_bottom, 92);
  FIELD_BD (horizon, 140);
  FIELD_BD (height, 141);
  FIELD_BD (rotation, 142);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// DXF: GRADIENT_BACKGROUND with ODA! (looks like an ODA bug)
DWG_OBJECT (GROUND_PLANE_BACKGROUND)
  SUBCLASS (AcDbGroundPlaneBackground);
  FIELD_BL (class_version, 0); /* 1, not in the DXF */
  // all rgb's with method c2
  FIELD_BLx (color_sky_zenith, 90);
  FIELD_BLx (color_sky_horizon, 91);
  FIELD_BLx (color_underground_horizon, 92);
  FIELD_BLx (color_underground_azimuth, 93);
  FIELD_BLx (color_near, 94);
  FIELD_BLx (color_far, 95);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// DXF: RAPIDRTRENDERENVIRONMENT
DWG_OBJECT (IBL_BACKGROUND)
  SUBCLASS (AcDbIBLBackground);
  FIELD_BL (class_version, 0); /* 2, not in the DXF */
  FIELD_B (enable, 290);
  FIELD_T (name, 1);
  FIELD_BD (rotation, 40);
  FIELD_B (display_image, 291);
  FIELD_HANDLE (secondary_background, 5, 340);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (IMAGE_BACKGROUND)
  SUBCLASS (AcDbImageBackground);
  FIELD_BL (class_version, 0); /* 1, not in the DXF */
  FIELD_T (filename, 300);
  FIELD_B (fit_to_screen, 290);
  FIELD_B (maintain_aspect_ratio, 291);
  FIELD_B (use_tiling, 292);
  FIELD_2BD_1 (offset, 140);
  FIELD_2BD_1 (scale, 142);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (SKYLIGHT_BACKGROUND)
  SUBCLASS (AcDbSkyBackground);
  FIELD_BL (class_version, 90); /* 1 */
  FIELD_HANDLE (sunid, 5, 340);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (SOLID_BACKGROUND)
  SUBCLASS (AcDbSolidBackground);
  FIELD_BL (class_version, 0); /* 1 */
  FIELD_BLx (color, 90);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END


// part of ACAD_RENDER_ENTRIES
DWG_OBJECT (RENDERENTRY)
  SUBCLASS (AcDbRenderEntry);
  FIELD_BL (class_version, 90);
  FIELD_T (image_file_name, 1);
  FIELD_T (preset_name, 1);
  FIELD_T (view_name, 1);
  FIELD_BL (dimension_x, 90);
  FIELD_BL (dimension_y, 90);
  FIELD_BS (start_year, 70);
  FIELD_BS (start_month, 70);
  FIELD_BS (start_day, 70);
  FIELD_BS (start_hour, 70);
  FIELD_BS (start_minute, 70);
  FIELD_BS (start_second, 70);
  FIELD_BS (start_msec, 70);
  FIELD_BS (end_year, 70);
  FIELD_BS (end_month, 70);
  FIELD_BS (end_day, 70);
  FIELD_BS (end_hour, 70);
  FIELD_BS (end_minute, 70);
  FIELD_BS (end_second, 70);
  FIELD_BS (end_msec, 70);
  FIELD_BD (render_time, 40);
  FIELD_BL (memory_amount, 90);
  FIELD_BL (material_count, 90);
  FIELD_BL (light_count, 90);
  FIELD_BL (triangle_count, 90);
  FIELD_BL (display_index, 90);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// officially documented, dbRender.h (ACAD_RENDER_ENVIRONMENT ??)
DWG_OBJECT (RENDERENVIRONMENT)
  SUBCLASS (AcDbRenderEnvironment);
  FIELD_BL (class_version, 90);     /*!< default 1 */
  FIELD_B (fog_enabled, 290);
  FIELD_B (fog_background_enabled, 290);
  FIELD_RC (fog_color_r, 280);
  FIELD_RC (fog_color_g, 280);
  FIELD_RC (fog_color_b, 280);
  FIELD_BD (fog_density_near, 40); /* default 100.0 (opaque fog) */
  FIELD_BD (fog_density_far, 40);
  FIELD_BD (fog_distance_near, 40); /* default 100.0 (at the far clipping plane) */
  FIELD_BD (fog_distance_far, 40);
  FIELD_B (environ_image_enabled, 290);
  FIELD_T (environ_image_filename, 1);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// officially documented, dbRender.h
DWG_OBJECT (RENDERGLOBAL)
  SUBCLASS (AcDbRenderGlobal);
  FIELD_BL (class_version, 90);     /*!< default 2 */
  FIELD_BL (procedure, 90);         /*!< 0 view, 1 crop, 2 selection */
  FIELD_BL (destination, 90);       /*!< 0 window, 1 viewport */
  FIELD_B (save_enabled, 290);
  FIELD_T (save_filename, 1);
  FIELD_BL (image_width, 90);
  FIELD_BL (image_height, 90);
  FIELD_B (predef_presets_first, 290);
  FIELD_B (highlevel_info, 290);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_ENTITY (LAYOUTPRINTCONFIG)
  SUBCLASS (CAcLayoutPrintConfig);
  FIELD_BS (class_version, 0);
  FIELD_BS (flag, 93);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// r2000+ expresstools. command ATEXT
DWG_ENTITY (ARCALIGNEDTEXT)
  SUBCLASS (AcDbArcAlignedText);
  DXF {
    FIELD_T (text_value, 1);
    FIELD_T (font_name, 2);
    FIELD_T (bigfont_name, 3);
    FIELD_T (style, 7); // as name
    FIELD_3BD (center, 10);
    FIELD_BD (radius, 40);
    FIELD_D2T (xscale, 41);
    FIELD_D2T (text_size, 42);
    FIELD_D2T (char_spacing, 43);
    FIELD_D2T (offset_from_arc, 44);
    FIELD_D2T (right_offset, 45);
    FIELD_D2T (left_offset, 46);
    FIELD_BD (start_angle, 50);
    FIELD_BD (end_angle, 51);
    FIELD_BS (is_reverse, 70);
    FIELD_BS (text_direction, 71); // OutwardFromCenter=1, InwardToCenter=2
    FIELD_BS (alignment, 72);
    FIELD_BS (text_position, 73); // side_flag. OnConvexSide=1, OnConcaveSide=2
    FIELD_BS (is_bold, 74);
    FIELD_BS (is_italic, 75);
    FIELD_BS (is_underlined, 76);
    FIELD_BS (character_set, 77);
    FIELD_BS (pitch_and_family, 78);
    FIELD_BS (is_shx, 79);
    FIELD_BL (arc_color, 90);
    FIELD_3BD (extrusion, 210);
    FIELD_B (wizard_flag, 280);
    FIELD_HANDLE (arc_handle, 5, 330);
  } else { // DWG
    FIELD_D2T (text_size, 42);
    FIELD_D2T (xscale, 41);
    FIELD_D2T (char_spacing, 43);
    FIELD_T (style, 7);
    FIELD_T (font_name, 2);
    FIELD_T (bigfont_name, 3);
    FIELD_T (text_value, 1);
    FIELD_D2T (offset_from_arc, 44);
    FIELD_D2T (right_offset, 45);
    FIELD_D2T (left_offset, 46);
    FIELD_3BD (center, 10);
    FIELD_BD (radius, 40);
    FIELD_BD (start_angle, 50);
    FIELD_BD (end_angle, 51);
    FIELD_3BD (extrusion, 210);
    FIELD_BL (arc_color, 90);
    FIELD_BS (character_set, 77);
    FIELD_BS (pitch_and_family, 78);
    FIELD_BS (is_shx, 79);
    FIELD_BS (is_bold, 74);
    FIELD_BS (is_italic, 75);
    FIELD_BS (is_underlined, 76);
    FIELD_BS (alignment, 72);
    FIELD_BS (is_reverse, 70);
    FIELD_BS (wizard_flag, 280);
    FIELD_BS (text_position, 73);
    FIELD_BS (text_direction, 71);
    FIELD_HANDLE (arc_handle, 5, 330);
  }
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

/* AutoCAD Mechanical, AcMeServices (TM_AcMeOE.tx: AcMeScopeImpl,
   AcMeCommandHistoryImpl, AcMeStateMgrImpl::dwgInFields). They have no DXF
   form, AutoCAD and ODA write them as proxies.
   All begin with an AcMeVersion. */
#define AcMeVersion_fields                \
  FIELD_RC (major_version, 0);          \
  FIELD_RC (minor_version, 0);          \
  FIELD_RC (corrective_version, 0);     \
  FIELD_BS (schema_version, 0)

/* A DbRefAcMeValArray: the number of refs, two stored sizes and the
   DbRefs: an RC is_external, the ref (hard-owned or a soft pointer), or
   with is_external a hardpointer to the xref block and the handle string in
   the xref. */
#define AcMeScope_refs(arr, code)                                      \
  FIELD_BL (num_##arr, 0);                                                 \
  FIELD_BL (arr##_alloc, 0);                                               \
  FIELD_BL (arr##_grow, 0);                                                \
  /* each ref has at least the 8 bits of is_external in the data */        \
  DECODER                                                                   \
  {                                                                         \
    if ((int64_t)_obj->num_##arr * 8 > AVAIL_BITS (dat))                    \
      {                                                                     \
        LOG_ERROR ("Invalid %s." #arr " x %u", obj->name,                   \
                   (unsigned)_obj->num_##arr);                              \
        _obj->num_##arr = 0;                                                \
        return DWG_ERR_VALUEOUTOFBOUNDS;                                    \
      }                                                                     \
  }                                                                         \
  REPEAT_C (num_##arr, arr, Dwg_ACMESCOPE_Ref)                              \
  REPEAT_BLOCK                                                              \
      SUB_FIELD_RC (arr[rcount1], is_external, 0);                        \
      if (_obj->arr[rcount1].is_external)                                   \
        {                                                                   \
          SUB_FIELD_HANDLE (arr[rcount1], ref, 4, 0);                     \
          SUB_FIELD_T (arr[rcount1], xref_handle, 0);                       \
        }                                                                   \
      else                                                                  \
        {                                                                   \
          SUB_FIELD_HANDLE (arr[rcount1], ref, code, 0);                  \
        }                                                                   \
      SET_PARENT_OBJ (arr[rcount1]);                                        \
  END_REPEAT_BLOCK                                                          \
  END_REPEAT (arr)

DWG_OBJECT (ACMESCOPE)
  // no SUBCLASS marker in DXF (ODA/BricsCAD write only the object header)
  // SUBCLASS (AcMeScope);
  AcMeVersion_fields;
  FIELD_RC (unknown_18, 0);
  FIELD_RC (unknown_19, 0);
  FIELD_RC (unknown_1a, 0);
  FIELD_RC (unknown_1b, 0);
  FIELD_RC (unknown_1c, 0);
  FIELD_RC (unknown_1d, 0);
  FIELD_RC (unknown_1e, 0);
  FIELD_RC (unknown_1f, 0);
  FIELD_RC (unknown_20, 0);
  FIELD_RC (unknown_21, 0);
  AcMeScope_refs (nodes, 3);
  AcMeScope_refs (owned2, 3);
  AcMeScope_refs (refs3, 5);
  FIELD_BL (refset_flag, 0);
  AcMeScope_refs (refset, 5);
  AcMeScope_refs (owned5, 3);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

/* The commands: an AcMeDBString (a flag and the name if set), and the
   number of AcMeDBString arguments. */
DWG_OBJECT (ACMECOMMANDHISTORY)
  // no SUBCLASS marker in DXF
  // SUBCLASS (AcMeCommandHistory);
  FIELD_BL (num_commands, 0);
  REPEAT (num_commands, commands, Dwg_ACMECOMMANDHISTORY_Command)
  REPEAT_BLOCK
      SUB_FIELD_RC (commands[rcount1], has_name, 0);
      if (_obj->commands[rcount1].has_name)
        {
          SUB_FIELD_T (commands[rcount1], name, 0);
        }
      SUB_FIELD_BL (commands[rcount1], num_args, 0);
      REPEAT2 (commands[rcount1].num_args, commands[rcount1].args,
               Dwg_ACMECOMMANDHISTORY_Arg)
      REPEAT_BLOCK
          SUB_FIELD_RC (commands[rcount1].args[rcount2], has_value, 0);
          if (_obj->commands[rcount1].args[rcount2].has_value)
            {
              SUB_FIELD_T (commands[rcount1].args[rcount2], value, 0);
            }
          SET_PARENT (commands[rcount1].args[rcount2],
                      &_obj->commands[rcount1]);
      END_REPEAT_BLOCK
      END_REPEAT (commands[rcount1].args);
      SET_PARENT_OBJ (commands[rcount1]);
  END_REPEAT_BLOCK
  END_REPEAT (commands);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (ACMESTATEMGR)
  // no SUBCLASS marker in DXF
  // SUBCLASS (AcMeStateMgr);
  AcMeVersion_fields;
  FIELD_BS (state, 0);
  FIELD_BS (unknown_1a, 0);
  FIELD_BS (part_count, 0);
  FIELD_BS (comp_count, 0);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

/* The AcSceneOE camera animation paths, in the ACAD_NAMEDPATH dictionary.
   The paths are hard pointers to a CURVEPATH or POINTPATH. */

// dxfname: ACDBMOTIONPATH
DWG_OBJECT (MOTIONPATH)
  SUBCLASS (AcDbMotionPath);
  FIELD_BL (class_version, 90); // 1
  FIELD_HANDLE (camera_path, 5, 340);
  FIELD_HANDLE (target_path, 5, 340);
  FIELD_HANDLE (view_table_record, 5, 340);
  FIELD_BL (frames, 90);
  FIELD_BL (frame_rate, 90);
  FIELD_B (corner_decel, 290);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

/* AcModelDocObj: the model documentation, drawing views of 3d models.
   The view rep objects and entities. */

// AcDbViewBorder
DWG_ENTITY (DRAWINGVIEW)
  SUBCLASS (AcDbViewBorder);
  FIELD_BS (class_version, 70); // 0 or 1
  FIELD_2RD (min_point, 10);
  FIELD_2RD (max_point, 10);
#ifdef IS_DXF
  // the DXF has the id before, and both reals of the vectors as 40
  FIELD_HANDLE (viewport_id, 4, 330);
  VALUE_RD (_obj->scaled_direction.x, 40);
  VALUE_RD (_obj->scaled_direction.y, 40);
  if (FIELD_VALUE (class_version) >= 1)
    {
      VALUE_RD (_obj->insertion_point.x, 40);
      VALUE_RD (_obj->insertion_point.y, 40);
      FIELD_HANDLE (scale_id, 5, 340);
    }
#else
  FIELD_2RD (scaled_direction, 40); // rotation angle and scale
  if (FIELD_VALUE (class_version) >= 1)
    {
      FIELD_2RD (insertion_point, 40);
    }
  COMMON_ENTITY_HANDLE_DATA;
  FIELD_HANDLE (viewport_id, 4, 330);
  if (FIELD_VALUE (class_version) >= 1)
    {
      NOT_VERSION (R_2013b)
        {
          FIELD_HANDLE (scale_id, 5, 340);
        }
    }
#endif
DWG_ENTITY_END

// dxfname: ACDBVIEWREPIMAGE
DWG_ENTITY (VIEWREPIMAGE)
  SUBCLASS (AcDbViewRepImage);
  FIELD_BS (class_version, 90);
  FIELD_3BD (center_point, 10);
  FIELD_BD (width, 40);
  FIELD_BD (height, 40);
  FIELD_BL (image_size1, 90); // pixels
  FIELD_BL (image_size2, 90); // pixels
  COMMON_ENTITY_HANDLE_DATA;
  FIELD_HANDLE (ref, 4, 330);
DWG_ENTITY_END

// dxfname: ACDBVIEWREPSTANDARD
DWG_OBJECT (VIEWREPSTANDARD)
  SUBCLASS (AcDbViewRepStandard);
  FIELD_BL (dpi_resolution_type, 90);
  FIELD_BL (projection_type, 90);
  FIELD_BL (section_thread_end_display_type, 90);
  FIELD_BL (circular_thread_edge_display_type, 90);
  FIELD_BL (preview_display_type, 90);
  SINCE (R_2013b)
    {
      FIELD_BL (synergy_version, 90);
    }
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// dxfname: ACDBVIEWREPSOURCE
DWG_OBJECT (VIEWREPSOURCE)
  SUBCLASS (AcDbViewRepSource);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// dxfname: ACDBVIEWREPINVENTORSOURCE
DWG_OBJECT (VIEWREPINVENTORSOURCE)
  SUBCLASS (AcDbViewRepSource);
  SUBCLASS (AcDbViewRepInventorSource);
  FIELD_T (path, 1);
  FIELD_T (presentation_view, 1);
  FIELD_T (positional_name, 1);
  FIELD_T (lod, 1);
  FIELD_T (weldment_instance, 1);
  FIELD_T (member_name, 1);
  FIELD_BL (inventor_source_flags, 90);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// dxfname: ACDBVIEWREPFUSIONSOURCE
// its data is in the xrecord ACAD_ROUNDTRIP_2014_VIEWREP_FUSIONSRC
DWG_OBJECT (VIEWREPFUSIONSOURCE)
  SUBCLASS (AcDbViewRepSource);
  SUBCLASS (AcDbViewRepFusionSource);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// a raw handle in the data stream
#define VIEWREPMODELSPACE_DATAHANDLE(o, nam, dxf)                             \
  {                                                                           \
    Bit_Chain *_hdl_dat = hdl_dat;                                            \
    hdl_dat = dat;                                                            \
    SUB_FIELD_HANDLE (o, nam, 0, dxf);                                        \
    hdl_dat = _hdl_dat;                                                       \
  }
#define VIEWREPMODELSPACE_GUID(o, nam)                                        \
  SUB_FIELD_BL (o, nam##_data1, 90);                                          \
  SUB_FIELD_BS (o, nam##_data2, 70);                                          \
  SUB_FIELD_BS (o, nam##_data3, 70);                                          \
  SUB_FIELD_VECTOR_INL (o, nam##_data4, RC, 8, 280)

// dxfname: ACDBVIEWREPMODELSPACESOURCE
DWG_OBJECT (VIEWREPMODELSPACESOURCE)
  SUBCLASS (AcDbViewRepSource);
  SUBCLASS (AcDbViewRepModelSpaceSource);
  FIELD_B (has_body_occ_snapshot, 290);
  if (FIELD_VALUE (has_body_occ_snapshot))
    {
      // AcDbViewRepModelSpaceBodyOccurrenceSnapshot
      FIELD_BS (version_num, 90);
      FIELD_BL (num_occurrences, 90);
      REPEAT (num_occurrences, occurrences,
              Dwg_VIEWREPMODELSPACESOURCE_occurrence)
      REPEAT_BLOCK
          SUB_FIELD_BS (occurrences[rcount1], class_version, 90); // 0
          SUB_FIELD_BS (occurrences[rcount1], path_version, 90);  // 0
          SUB_FIELD_BL (occurrences[rcount1], num_path, 90);
          REPEAT2 (occurrences[rcount1].num_path, occurrences[rcount1].path,
                   Dwg_VIEWREPMODELSPACESOURCE_pathnode)
          REPEAT_BLOCK
              SUB_FIELD_BS (occurrences[rcount1].path[rcount2],
                            class_version, 90); // 1
              VIEWREPMODELSPACE_DATAHANDLE (
                  occurrences[rcount1].path[rcount2], handle, 5);
              PRE (R_2013b)
                {
                  SUB_FIELD_HANDLE (occurrences[rcount1].path[rcount2],
                                    null_id, 4, 330);
                  SUB_FIELD_B (occurrences[rcount1].path[rcount2],
                               has_block_id, 290);
                  SUB_FIELD_HANDLE (occurrences[rcount1].path[rcount2],
                                    block_id, 4, 330);
                  SUB_FIELD_B (occurrences[rcount1].path[rcount2], flag,
                               290); // 0
                }
              LATER_VERSIONS
                {
                  SUB_FIELD_HANDLE (occurrences[rcount1].path[rcount2],
                                    block_id, 4, 330);
                }
              // the object only with a null block
              if (!_obj->occurrences[rcount1].path[rcount2].block_id
                  || !_obj->occurrences[rcount1]
                          .path[rcount2]
                          .block_id->absolute_ref)
                {
                  SUB_FIELD_HANDLE (occurrences[rcount1].path[rcount2],
                                    obj_id, 4, 330);
                }
              SET_PARENT (occurrences[rcount1].path[rcount2],
                          &_obj->occurrences[rcount1]);
          END_REPEAT_BLOCK
          END_REPEAT (occurrences[rcount1].path)
          SUB_FIELD_BL (occurrences[rcount1], body_record_index, 90);
          SUB_FIELD_VECTOR_N (occurrences[rcount1], transform, BD, 16, 40);
          SET_PARENT_OBJ (occurrences[rcount1]);
      END_REPEAT_BLOCK
      END_REPEAT (occurrences)
      FIELD_BL (num_body_records, 90);
      REPEAT (num_body_records, body_records,
              Dwg_VIEWREPMODELSPACESOURCE_bodyrecord)
      REPEAT_BLOCK
          SUB_FIELD_BS (body_records[rcount1], class_version, 90); // 0
          VIEWREPMODELSPACE_DATAHANDLE (body_records[rcount1], body_handle,
                                        5);
          VIEWREPMODELSPACE_GUID (body_records[rcount1], body_ver_guid);
          SUB_FIELD_HANDLE (body_records[rcount1], block_def_obj_id, 4, 330);
          PRE (R_2013b)
            {
              SUB_FIELD_B (body_records[rcount1], has_block_def, 290);
            }
          // the object only with a null block
          if (!_obj->body_records[rcount1].block_def_obj_id
              || !_obj->body_records[rcount1].block_def_obj_id->absolute_ref)
            {
              SUB_FIELD_HANDLE (body_records[rcount1], obj_id, 4, 330);
            }
          SET_PARENT_OBJ (body_records[rcount1]);
      END_REPEAT_BLOCK
      END_REPEAT (body_records)
      FIELD_BL (num_items, 90);
      REPEAT (num_items, items, Dwg_VIEWREPMODELSPACESOURCE_item)
      REPEAT_BLOCK
          SUB_FIELD_BS (items[rcount1], class_version, 90); // 0
          SUB_FIELD_HANDLE (items[rcount1], ref, 4, 330);
          SUB_FIELD_T (items[rcount1], text, 1);
          VIEWREPMODELSPACE_GUID (items[rcount1], guid);
          SET_PARENT_OBJ (items[rcount1]);
      END_REPEAT_BLOCK
      END_REPEAT (items)
    }
  SINCE (R_2013b)
    {
      FIELD_BL (num_sel_sets, 90);
      HANDLE_VECTOR (sel_sets, num_sel_sets, 2, 350);
    }
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// dxfname: ACDBVIEWREPSOURCEMGR
// the fusion sources are in the xrecords ACAD_ROUNDTRIP_2014_VIEWREP_SOURCEMGR
// and ACAD_ROUNDTRIP_2016_VIEWREP_SOURCEMGR
DWG_OBJECT (VIEWREPSOURCEMGR)
  SUBCLASS (AcDbViewRepSourceMgr);
  FIELD_B (has_model_space_source, 290);
#ifdef IS_DXF
  // the DXF has it before the count
  if (FIELD_VALUE (has_model_space_source))
    {
      FIELD_HANDLE (model_space_source_id, 2, 350);
    }
#endif
  FIELD_BL (num_inventor_source_ids, 90);
  START_OBJECT_HANDLE_STREAM;
#ifndef IS_DXF
  if (FIELD_VALUE (has_model_space_source))
    {
      FIELD_HANDLE (model_space_source_id, 2, 350);
    }
#endif
  HANDLE_VECTOR (inventor_source_ids, num_inventor_source_ids, 2, 350);
DWG_OBJECT_END

// dxfname: ACDBVIEWREPORIENTATION
DWG_OBJECT (VIEWREPORIENTATION)
  SUBCLASS (AcDbViewRepOrientation);
  FIELD_3BD (eye, 10);
  FIELD_3BD (target, 10);
  FIELD_3BD (up_vector, 210);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// dxfname: ACDBVIEWREPORIENTATIONDEF
DWG_OBJECT (VIEWREPORIENTATIONDEF)
  SUBCLASS (AcDbViewRepOrientationDef);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// dxfname: ACDBVIEWREPPROJECTIONDEF
DWG_OBJECT (VIEWREPPROJECTIONDEF)
  SUBCLASS (AcDbViewRepOrientationDef);
  SUBCLASS (AcDbViewRepProjectionDef);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// dxfname: ACDBVIEWREPMODELPLANEDEF
DWG_OBJECT (VIEWREPMODELPLANEDEF)
  SUBCLASS (AcDbViewRepOrientationDef);
  SUBCLASS (AcDbViewRepModelPlaneDef);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// dxfname: ACDBVIEWREPCUTDEFINITION
DWG_OBJECT (VIEWREPCUTDEFINITION)
  SUBCLASS (AcDbViewRepCutDefinition);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// dxfname: ACDBVIEWREPSECTIONDEFINITION
DWG_OBJECT (VIEWREPSECTIONDEFINITION)
  SUBCLASS (AcDbViewRepCutDefinition);
  SUBCLASS (AcDbViewRepSectionDefinition);
  FIELD_BL (flags, 90); // 2
  FIELD_BD (depth, 40);
  FIELD_BL (participation, 90);
  FIELD_BL (constrain_to, 90);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// dxfname: ACDBVIEWREPDETAILDEFINITION
DWG_OBJECT (VIEWREPDETAILDEFINITION)
  SUBCLASS (AcDbViewRepCutDefinition);
  SUBCLASS (AcDbViewRepDetailDefinition);
  FIELD_BL (edge_type, 90);
  FIELD_BL (boundary_type, 90);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// dxfname: ACDBSYMODELSPACEVIEWSELSET
DWG_OBJECT (SYMODELSPACEVIEWSELSET)
  SUBCLASS (AcDbViewRepModelSpaceViewSelSet);
  FIELD_BS (class_version, 90);
  FIELD_BL (num_selected_obj_ids, 90);
  START_OBJECT_HANDLE_STREAM;
  HANDLE_VECTOR (selected_obj_ids, num_selected_obj_ids, 4, 330);
DWG_OBJECT_END

// dxfname: ACDBCURVEPATH. AcDbNamedPath files nothing.
DWG_OBJECT (CURVEPATH)
  SUBCLASS (AcDbCurvePath);
  FIELD_BL (class_version, 90); // 1
  FIELD_HANDLE (entity, 5, 340);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// dxfname: ACDBPOINTPATH. AcDbNamedPath files nothing.
DWG_OBJECT (POINTPATH)
  SUBCLASS (AcDbPointPath);
  FIELD_BL (class_version, 90); // 1
  FIELD_3BD (geometry, 10);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

#if defined (DEBUG_CLASSES) || defined (IS_FREE)

//not in dxf
DWG_OBJECT (TVDEVICEPROPERTIES)
  FIELD_BLx (flags, 0); // bitmask
  FIELD_BS (max_regen_threads, 0);
  FIELD_BL (use_lut_palette, 0);
  FIELD_BLL (alt_hlt, 0);
  FIELD_BLL (alt_hltcolor, 0);
  FIELD_BLL (geom_shader_usage, 0);
  // ver > 3
  FIELD_BL (blending_mode, 0);
  //ver 2 or >4:
  FIELD_BD (antialiasing_level, 0);
  FIELD_BD (reserved_double, 0);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END



#if 0
DWG_ENTITY (BLOCKANGULARCONSTRAINTPARAMETERENTITY)
  HANDLE_UNKNOWN_BITS;
  AcDbBlockConstraintParameter_fields;
  SUBCLASS (AcDbBlockAngularConstraintParameterEntity);
  FIELD_3BD (center_pt, 0);
  FIELD_3BD (label_pt, 0);
  FIELD_T (expr_name, 305); // A copy of the EvalExpr.name.
  FIELD_T (expr_description, 306);
  DXF {
    FIELD_3BD (center_pt, 1011);
    FIELD_3BD (label_pt, 1012);
  }
  FIELD_BD (angle, 140); // offset is the result
  FIELD_B (orientation_on_both_grips, 280);
  // 0x60,0x8d,0xaf,0x133
  AcDbBlockParamValueSet_fields (value_set,96,128,175,307);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END
#endif

#endif /* DEBUG_CLASSES || IS_FREE */

// CDocDataContainer of the CSAPP application (DERU003_CSAPP), as of
// AutoCAD Raster Design: the document options as a binary property stream
// ("R2VSetup", "parameters", then name, type and value pairs).
// No SUBCLASS marker and no fields in DXF.
DWG_OBJECT (CSACDOCUMENTOPTIONS)
#ifndef IS_JSON
  FIELD_BL (data_size, 0);
#endif
  DECODER {
    if (FIELD_VALUE (data_size) > dat->size)
      {
        LOG_ERROR ("CSACDOCUMENTOPTIONS.data_size " FORMAT_BL
                   " > size %" PRIuSIZE ", invalid",
                   FIELD_VALUE (data_size), dat->size);
        FIELD_VALUE (data_size) = 0;
        return DWG_ERR_VALUEOUTOFBOUNDS;
      }
  }
  // 310 only for the JSON hex importer: as AutoCAD, not written to DXF
#ifdef IS_DXF
  FIELD_BINARY (data, FIELD_VALUE (data_size), 0);
#else
  FIELD_BINARY (data, FIELD_VALUE (data_size), 310);
#endif
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// Block editor parameter and grip entities (OdDbBlockElementEntity).
// DWG only: the AcDbBlock*Parameter or *Grip element as soft pointer, grips
// add a B. No DXF subclass group, ODA and BricsCAD write only AcDbEntity.
#define AcDbBlockElementEntity_fields                                        \
  COMMON_ENTITY_HANDLE_DATA;                                                 \
  FIELD_HANDLE (element, 4, 0)

// grip is at the default position of its parameter. ODA default 1
#define AcDbBlockGripEntity_fields                                           \
  FIELD_B (default_position, 0)

DWG_ENTITY (ALIGNMENTPARAMETERENTITY)
  HANDLE_UNKNOWN_BITS;
  AcDbBlockElementEntity_fields;
DWG_ENTITY_END

DWG_ENTITY (BASEPOINTPARAMETERENTITY)
  HANDLE_UNKNOWN_BITS;
  AcDbBlockElementEntity_fields;
DWG_ENTITY_END

DWG_ENTITY (FLIPPARAMETERENTITY)
  HANDLE_UNKNOWN_BITS;
  AcDbBlockElementEntity_fields;
DWG_ENTITY_END

DWG_ENTITY (LINEARPARAMETERENTITY)
  HANDLE_UNKNOWN_BITS;
  AcDbBlockElementEntity_fields;
DWG_ENTITY_END

DWG_ENTITY (POINTPARAMETERENTITY)
  HANDLE_UNKNOWN_BITS;
  AcDbBlockElementEntity_fields;
DWG_ENTITY_END

DWG_ENTITY (ROTATIONPARAMETERENTITY)
  HANDLE_UNKNOWN_BITS;
  AcDbBlockElementEntity_fields;
DWG_ENTITY_END

DWG_ENTITY (VISIBILITYPARAMETERENTITY)
  HANDLE_UNKNOWN_BITS;
  AcDbBlockElementEntity_fields;
DWG_ENTITY_END

DWG_ENTITY (FLIPGRIPENTITY)
  HANDLE_UNKNOWN_BITS;
  AcDbBlockGripEntity_fields;
  AcDbBlockElementEntity_fields;
DWG_ENTITY_END

// ASME_PIPE_BLOCK, Civil_Slope_Marker_Imperial, Odkaz_sour_YX_situace
DWG_ENTITY (LINEARGRIPENTITY)
  HANDLE_UNKNOWN_BITS;
  AcDbBlockGripEntity_fields;
  AcDbBlockElementEntity_fields;
DWG_ENTITY_END

DWG_ENTITY (POLARGRIPENTITY)
  HANDLE_UNKNOWN_BITS;
  AcDbBlockGripEntity_fields;
  AcDbBlockElementEntity_fields;
DWG_ENTITY_END

DWG_ENTITY (ROTATIONGRIPENTITY)
  HANDLE_UNKNOWN_BITS;
  AcDbBlockGripEntity_fields;
  AcDbBlockElementEntity_fields;
DWG_ENTITY_END

DWG_ENTITY (VISIBILITYGRIPENTITY)
  HANDLE_UNKNOWN_BITS;
  AcDbBlockGripEntity_fields;
  AcDbBlockElementEntity_fields;
DWG_ENTITY_END

DWG_ENTITY (XYGRIPENTITY)
  HANDLE_UNKNOWN_BITS;
  AcDbBlockGripEntity_fields;
  AcDbBlockElementEntity_fields;
DWG_ENTITY_END

DWG_ENTITY (XYPARAMETERENTITY)
  HANDLE_UNKNOWN_BITS;
  AcDbBlockElementEntity_fields;
DWG_ENTITY_END

// r2000+ expresstools. Remote Text. Checked with RText.arx and ODA r2000-r2018
DWG_ENTITY (RTEXT)
  HANDLE_UNKNOWN_BITS;
  SUBCLASS (RText);
  FIELD_3BD (pt, 10);
  DXF  {
    FIELD_BE (extrusion, 210);
  }
  else { FIELD_3DPOINT (extrusion, 210); }
  FIELD_BD (rotation, 50);
  FIELD_BD (height, 40);
  DXF {
    FIELD_HANDLE (style, 5, 7);
  }
  FIELD_BS (flags, 70); // 1: a DIESEL expression, else a file name. 2: MTEXT sequences
  FIELD_T (text_value, 1);
  COMMON_ENTITY_HANDLE_DATA;
  FIELD_HANDLE (style, 5, 0);
DWG_ENTITY_END

// dxf: ACDB_DYNAMICBLOCKPROXYNODE
// subclass only?
DWG_OBJECT (DYNAMICBLOCKPROXYNODE)
  HANDLE_UNKNOWN_BITS;
  AcDbEvalExpr_fields;
  //SUBCLASS (AcDbDynamicBlockProxyNode);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

/*=============================================================================*/

DWG_ENTITY (POINTCLOUD)
  HANDLE_UNKNOWN_BITS;
  SUBCLASS (AcDbPointCloud);
  FIELD_BS (class_version, 70);
  FIELD_3BD (origin, 10);
  FIELD_T (saved_filename, 1);
  FIELD_BL (num_source_files, 90);
  // the source files follow their count, the rest is always there
  FIELD_VECTOR_T (source_files, T, num_source_files, 2);
  FIELD_3BD (extents_min, 11);
  FIELD_3BD (extents_max, 12);
#ifdef IS_DXF
  if (dat->version < R_2010)
    {
      VALUE_RL ((BITCODE_RL)(FIELD_VALUE (numpoints) >> 32), 91);
      VALUE_RL ((BITCODE_RL)(FIELD_VALUE (numpoints) & 0xFFFFFFFF), 92);
    }
  else
    {
      FIELD_RLL (numpoints, 160);
    }
#else
  FIELD_RLL (numpoints, 160);
#endif
  FIELD_T (ucs_name, 3);
  FIELD_3BD (ucs_origin, 13);
  FIELD_3BD (ucs_x_dir, 210);
  FIELD_3BD (ucs_y_dir, 211);
  FIELD_3BD (ucs_z_dir, 212);
  // written with class_version 2 since r2013
  if (FIELD_VALUE (class_version) > 1)
    {
      {
        FIELD_HANDLE (pointclouddef, 5, 340);
        FIELD_HANDLE (reactor, 3, 360);
        FIELD_B (show_intensity, 290);
        FIELD_BS (intensity_scheme, 71);
        SUB_FIELD_BD (intensity_style, min_intensity, 40);
        SUB_FIELD_BD (intensity_style, max_intensity, 41);
        SUB_FIELD_BD (intensity_style, intensity_low_treshold, 42);
        SUB_FIELD_BD (intensity_style, intensity_high_treshold, 43);
        FIELD_B (show_clipping, 291);
        FIELD_BL (num_clippings, 93);
        REPEAT (num_clippings, clippings, Dwg_POINTCLOUD_Clippings)
        REPEAT_BLOCK
          SUB_FIELD_B (clippings[rcount1], is_inverted, 0);
          // a box or rect clipping has exactly 2 verts in the file; the
          // decoder reads them without a count. The encoder, the dxf writer
          // and the json writer write a non-polygon clipping with any other
          // count as a polygon with that count, so the written file reads
          // back as imported
          ENCODER {
            if (_obj->clippings[rcount1].type != 3
                && _obj->clippings[rcount1].num_vertices != 2)
              {
                LOG_WARN ("POINTCLOUD: a clipping has " FORMAT_BL
                          " verts, written as a polygon",
                          _obj->clippings[rcount1].num_vertices);
                _obj->clippings[rcount1].type = 3;
              }
          }
          DXF {
            if (_obj->clippings[rcount1].type != 3
                && _obj->clippings[rcount1].num_vertices != 2)
              {
                LOG_WARN ("POINTCLOUD: a clipping has " FORMAT_BL
                          " verts, written as a polygon",
                          _obj->clippings[rcount1].num_vertices);
                _obj->clippings[rcount1].type = 3;
              }
          }
          JSON {
            if (_obj->clippings[rcount1].type != 3
                && _obj->clippings[rcount1].num_vertices != 2)
              {
                LOG_WARN ("POINTCLOUD: a clipping has " FORMAT_BL
                          " verts, written as a polygon",
                          _obj->clippings[rcount1].num_vertices);
                _obj->clippings[rcount1].type = 3;
              }
          }
          // in the DXF with the codes 72, 94 and 14 plus the index
          SUB_FIELD_BS (clippings[rcount1], type, 72 + rcount1);
          if (_obj->clippings[rcount1].type == 3) // polygon
            {
              SUB_FIELD_BL (clippings[rcount1], num_vertices, 94 + rcount1);
            }
          else // box or rectangle
            _obj->clippings[rcount1].num_vertices = 2;
          SUB_FIELD_2RD_VECTOR (clippings[rcount1], vertices, num_vertices,
                                14 + rcount1);
          if (_obj->clippings[rcount1].type == 1) // box
            {
              SUB_FIELD_BD (clippings[rcount1], z_min, 0);
              SUB_FIELD_BD (clippings[rcount1], z_max, 0);
            }
          SET_PARENT_OBJ (clippings[rcount1]);
        END_REPEAT_BLOCK
        END_REPEAT (clippings)
      }
    }
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

DWG_ENTITY (POINTCLOUDEX)
  HANDLE_UNKNOWN_BITS;
  SUBCLASS (AcDbPointCloudEx);
  FIELD_BS (class_version, 70); // 1
  FIELD_3BD (extents_min, 10);
  FIELD_3BD (extents_max, 11);
  FIELD_3BD (ucs_origin, 12);
  FIELD_3BD (ucs_x_dir, 210);
  FIELD_3BD (ucs_y_dir, 211);
  FIELD_3BD (ucs_z_dir, 212);

  FIELD_B (is_locked, 290);
  FIELD_HANDLE (pointclouddefex, 5, 340);
  FIELD_HANDLE (reactor, 3, 360);
  FIELD_T (name, 1);
  FIELD_B (geolocate, 291);
  if (FIELD_VALUE (geolocate))
    {
      FIELD_T (geo_coordsys_id, 1);
    }

  // The layout of the object enabler AcDbPointCloudObj.dbx
  #define POINTCLOUDEX_croppings                                              \
    REPEAT (num_croppings, croppings, Dwg_POINTCLOUDEX_Croppings)             \
    REPEAT_BLOCK                                                              \
        SUB_FIELD_RC (croppings[rcount1], type, 280);                         \
        SUB_FIELD_B (croppings[rcount1], is_inside, 290);                     \
        SUB_FIELD_B (croppings[rcount1], is_inverted, 290);                   \
        SUB_FIELD_3BD (croppings[rcount1], crop_plane, 13);                   \
        SUB_FIELD_3BD (croppings[rcount1], crop_x_dir, 213);                  \
        SUB_FIELD_3BD (croppings[rcount1], crop_y_dir, 213);                  \
        SUB_FIELD_BL (croppings[rcount1], num_pts, 93);                       \
        SUB_FIELD_3BD_VECTOR (croppings[rcount1], pts, num_pts, 13);          \
        SET_PARENT_OBJ (croppings[rcount1]);                                  \
    END_REPEAT_BLOCK                                                          \
    END_REPEAT (croppings)
  // the scans and regions which are switched off
  #define POINTCLOUDEX_invisible                                              \
    FIELD_BL (num_invisible_scans, 93);                                       \
    FIELD_VECTOR_TS (invisible_scans, T, num_invisible_scans, 1);             \
    FIELD_BL (num_invisible_regions, 93);                                     \
    FIELD_VECTOR (invisible_regions, BL, num_invisible_regions, 93)

  DXF {
    FIELD_BS (stylization_type, 71);
    FIELD_T (intensity_colorscheme, 1);
    FIELD_T (cur_colorscheme, 1);
    FIELD_T (classification_colorscheme, 1);
    FIELD_BD (elevation_min, 40);
    FIELD_BD (elevation_max, 41);
    FIELD_BL (intensity_min, 90);
    FIELD_BL (intensity_max, 91);
    FIELD_BS (intensity_out_of_range_behavior, 71);
    FIELD_BS (elevation_out_of_range_behavior, 72);
    FIELD_B (elevation_apply_to_fixed_range, 292);
    FIELD_B (intensity_as_gradient, 293);
    FIELD_B (elevation_as_gradient, 294);
    FIELD_B (show_cropping, 295);
    FIELD_BL (num_croppings, 92);
    POINTCLOUDEX_croppings;
    POINTCLOUDEX_invisible;
  }
  else { // DWG
    FIELD_B (show_cropping, 295);
    FIELD_BL (num_croppings, 92);
    POINTCLOUDEX_croppings;
    POINTCLOUDEX_invisible;
    FIELD_BS (stylization_type, 71);
    FIELD_T (intensity_colorscheme, 1);
    FIELD_T (cur_colorscheme, 1);
    FIELD_T (classification_colorscheme, 1);
    FIELD_BD (elevation_min, 40);
    FIELD_BD (elevation_max, 41);
    FIELD_BL (intensity_min, 90);
    FIELD_BL (intensity_max, 91);
    FIELD_BS (intensity_out_of_range_behavior, 71);
    FIELD_BS (elevation_out_of_range_behavior, 72);
    FIELD_B (elevation_apply_to_fixed_range, 292);
    FIELD_B (intensity_as_gradient, 293);
    FIELD_B (elevation_as_gradient, 294);
  }
  #undef POINTCLOUDEX_croppings
  #undef POINTCLOUDEX_invisible
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

/* (none/5) pre r2.1 only */
DWG_ENTITY (REPEAT)
  //COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

/* (none/6) pre r2.1 only */
DWG_ENTITY (ENDREP)
  FIELD_RS (numcols, 70);
  FIELD_RS (numrows, 71);
  FIELD_RD (colspacing, 40);
  FIELD_RD (rowspacing, 41);
  //COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

/* (none/10) pre r2.0 only */
DWG_ENTITY (LOAD)
  FIELD_TV (file_name, 1);
  //COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

/* (none/18) R_2_20b-R_13b1 */
DWG_ENTITY (JUMP)
  FIELD_RLx (jump_address_raw, 0);
  DECODER {
    size_t len;
    BITCODE_TF trailing;
    _obj->jump_address = _obj->jump_address_raw;
    _obj->jump_entity_section = DWG_ENTITY_SECTION;
    if (_obj->jump_address_raw > 0xffffff)
      {
        _obj->jump_address &= 0xffffff;
        switch ((_obj->jump_address_raw & 0xff000000) >> 24)
          {
          case 0:
            break;
          case 0x40:
            _obj->jump_entity_section = DWG_BLOCKS_SECTION;
            break;
          case 0x80:
            _obj->jump_entity_section = DWG_EXTRA_SECTION;
            break;
          default:
            LOG_ERROR ("Invalid jump_entity_section %x ignored",
                       (_obj->jump_address_raw & 0xff000000) >> 24);
          }
      }
    LOG_TRACE ("jump_entity_section: ");
    switch (_obj->jump_entity_section)
      {
      case DWG_ENTITY_SECTION:
        LOG_TRACE ("DWG_ENTITY_SECTION");
        break;
      case DWG_BLOCKS_SECTION:
        LOG_TRACE ("DWG_BLOCKS_SECTION");
        break;
      case DWG_EXTRA_SECTION:
        LOG_TRACE ("DWG_EXTRA_SECTION");
        break;
      default:
        LOG_ERROR ("Unknown entity section");
      }
    LOG_TRACE ("\n");
    LOG_TRACE ("jump_address: " FORMAT_RLx "\n", _obj->jump_address);

    /* crc16 in jump entity is before the end of entity often */
    if (dat->version >= R_11b1)
      {
        if (!bit_check_CRC (dat, obj->address, 0xC0C1))
          error |= DWG_ERR_WRONGCRC;
      }

#ifdef IS_DECODER
    /* rest: TODO separate unknown_bits from unknown_rest */
    if (dat->byte < obj->address + obj->size)
      {
        len = obj->address + obj->size - dat->byte;
        obj->num_unknown_bits = (BITCODE_BL)(len * 8);
        obj->unknown_bits = bit_read_TF (dat, len);
        LOG_TRACE ("unknown_bits (%" PRIuSIZE "): ", len);
        LOG_TRACE_TF (obj->unknown_bits, len);
      }
#endif
  }
DWG_ENTITY_END

/* Stored in ACAD_POINTCLOUD_DICT dictionary */
DWG_OBJECT (POINTCLOUDDEF)
  HANDLE_UNKNOWN_BITS;
  SUBCLASS (AcDbPointCloudDef);
  FIELD_BL (class_version, 90);
  FIELD_T (source_filename, 1); /* .pcg or .isd */
  FIELD_B (is_loaded, 280);
  DXF {
    // the DXF of any version has the hi and lo parts, as ODA writes it
    VALUE_RL ((BITCODE_RL)(_obj->numpoints >> 32), 91);
    VALUE_RL ((BITCODE_RL)(_obj->numpoints & 0xffffffff), 92);
  }
  else {
    FIELD_RLL (numpoints, 160);
  }
  FIELD_3BD (extents_min, 10);
  FIELD_3BD (extents_max, 11);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

/* Stored in ACAD_POINTCLOUD_DICT dictionary */
DWG_OBJECT (POINTCLOUDDEFEX)
  HANDLE_UNKNOWN_BITS;
  SUBCLASS (AcDbPointCloudDefEx);
  FIELD_BL (class_version, 90);
  FIELD_T (source_filename, 1); /* .pcg or .isd */
  FIELD_B (is_loaded, 280);
  FIELD_RLL (numpoints, 160);
  FIELD_3BD (extents_min, 10);
  FIELD_3BD (extents_max, 11);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (POINTCLOUDDEF_REACTOR)
  HANDLE_UNKNOWN_BITS;
  SUBCLASS (AcDbPointCloudDefReactor);
  FIELD_BL (class_version, 90);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (POINTCLOUDDEF_REACTOR_EX)
  HANDLE_UNKNOWN_BITS;
  SUBCLASS (AcDbPointCloudDefReactorEx);
  FIELD_BL (class_version, 90);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (POINTCLOUDCOLORMAP)
  HANDLE_UNKNOWN_BITS;
  SUBCLASS (AcDbPointCloudColorMap);
  FIELD_BS (class_version, 70);
  FIELD_T (def_intensity_colorscheme, 1);
  FIELD_T (def_elevation_colorscheme, 1);
  FIELD_T (def_classification_colorscheme, 1);

  FIELD_BL (num_colorramps, 90);
  REPEAT (num_colorramps, colorramps, Dwg_POINTCLOUDCOLORMAP_Ramp)
  REPEAT_BLOCK
    #define ramp colorramps[rcount1]
    /* the free frees what the importer set, for any class_version */
    if (_obj->class_version >= 4 || IF_IS_FREE)
      {
        SUB_FIELD_T (ramp, guid, 1);
      }
    SUB_FIELD_BS (ramp, class_version, 70);
    SUB_FIELD_BL (ramp, num_ramps, 90);
    REPEAT2 (ramp.num_ramps, ramp.ramps, Dwg_ColorRamp)
    REPEAT_BLOCK
      if (_obj->class_version >= 4)
        {
          SUB_FIELD_BL (ramp.ramps[rcount2], color, 91);
          SUB_FIELD_B (ramp.ramps[rcount2], visibility, 290);
        }
      else
        {
          SUB_FIELD_T (ramp.ramps[rcount2], colorscheme, 1);
        }
      FREE { SUB_FIELD_T (ramp.ramps[rcount2], colorscheme, 1); }
      SET_PARENT (ramp.ramps[rcount2], &_obj->ramp);
    END_REPEAT_BLOCK
    END_REPEAT (ramp.ramps)
    if (_obj->class_version >= 4 || IF_IS_FREE)
      {
        SUB_FIELD_T (ramp, name, 1);
      }
    SET_PARENT_OBJ (ramp);
    #undef ramp
  END_REPEAT_BLOCK
  END_REPEAT (colorramps)

  FIELD_BL (num_classification_colorramps, 90);
  REPEAT (num_classification_colorramps, classification_colorramps, Dwg_POINTCLOUDCOLORMAP_Ramp)
  REPEAT_BLOCK
    #define ramp classification_colorramps[rcount1]
    if (_obj->class_version >= 4 || IF_IS_FREE)
      {
        SUB_FIELD_T (ramp, guid, 1);
      }
    SUB_FIELD_BS (ramp, class_version, 70);
    SUB_FIELD_BL (ramp, num_ramps, 90);
    REPEAT2 (ramp.num_ramps, ramp.ramps, Dwg_ColorRamp)
    REPEAT_BLOCK
      if (_obj->class_version >= 4)
        {
          SUB_FIELD_BL (ramp.ramps[rcount2], color, 91);
          SUB_FIELD_B (ramp.ramps[rcount2], visibility, 290);
        }
      else
        {
          SUB_FIELD_T (ramp.ramps[rcount2], colorscheme, 1);
        }
      FREE { SUB_FIELD_T (ramp.ramps[rcount2], colorscheme, 1); }
      SET_PARENT (ramp.ramps[rcount2], &_obj->ramp);
    END_REPEAT_BLOCK
    END_REPEAT (ramp.ramps)
    if (_obj->class_version >= 4 || IF_IS_FREE)
      {
        SUB_FIELD_T (ramp, name, 1);
      }
    SET_PARENT_OBJ (ramp);
    #undef ramp
  END_REPEAT_BLOCK
  END_REPEAT (classification_colorramps)
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END


#define AcConstraintGroupNode_fields(node)                       \
  PRE (R_2013b) {                                                \
    DXF { VALUE_HANDLE (obj->tio.object->ownerhandle, xx, 4, 330); } \
  }                                                              \
  SUB_FIELD_BLd (node,nodeid, 90);                               \
  PRE (R_2013b) {                                                \
    SUB_FIELD_RC (node,status, 70);                              \
  }                                                              \
  SUB_FIELD_BL (node,num_connections, 90);                       \
  FIELD_VECTOR (node.connections, BL, node.num_connections, 90); \
  SINCE (R_2013b) {                                              \
    SUB_FIELD_RC (node,status, 70);                              \
  }

#define AcGeomConstraint_fields(node)          \
  AcConstraintGroupNode_fields (node);         \
  SUBCLASS (AcGeomConstraint);                 \
  FIELD_BL (ownerid, 90);                      \
  FIELD_B (is_implied, 290);                   \
  FIELD_B (is_active, 290)

#define AcConstraintGeometry_fields(node)      \
  AcConstraintGroupNode_fields (node);         \
  SUBCLASS (AcConstraintGeometry);             \
  FIELD_HANDLE (geom_dep, 4, 330);             \
  FIELD_BL (nodeid, 90)

#define AcConstraintPoint_fields(node)         \
  AcGeomConstraint_fields (node);              \
  SUBCLASS (AcConstraintPoint);                \
  if (FIELD_VALUE (geom_dep))                  \
    FIELD_3BD (point, 10)

#define AcConstraintImplicitPoint_fields(node) \
  AcConstraintPoint_fields (node);             \
  /*SUBCLASS (AcConstraintImplicitPoint);*/    \
  FIELD_RC (point_type, 280);                  \
  FIELD_BLd (point_idx, 90); /* default: -1 */ \
  FIELD_BLd (curve_id, 90) /* default: 0 */

#define AcExplicitConstraint_fields(node)       \
  AcGeomConstraint_fields (node);               \
  SUBCLASS (AcExplicitConstraint)               \
  FIELD_HANDLE (value_dep, 3, 340);             \
  FIELD_HANDLE (dim_dep, 3, 340)

#define AcAngleConstraint_fields(node)          \
  AcExplicitConstraint_fields (node);           \
  SUBCLASS (AcAngleConstraint);                 \
  FIELD_RC (sector_type, 280)

#define AcParallelConstraint_fields(node)       \
  AcGeomConstraint_fields (node);               \
  SUBCLASS (AcParallelConstraint);              \
  FIELD_BLd (datum_line_idx, 90)

#define AcDistanceConstraint_fields(node)       \
  AcExplicitConstraint_fields (node);           \
  SUBCLASS (AcDistanceConstraint);              \
  FIELD_RC (dir_type, 280)                      \
  if (FIELD_VALUE (dir_type))                   \
    FIELD_3BD (distance, 10)

#define AcConstrainedEllipse_fields(node)       \
  AcGeomConstraint_fields (node);               \
  FIELD_3BD (center_pt, 10);                    \
  FIELD_3BD (sm_axis, 11);                      \
  FIELD_BD (axis_ratio, 40)

#define AcConstrainedBoundedEllipse_fields(node)\
  AcConstrainedEllipse_fields (node);           \
  FIELD_3BD (start_pt, 10);                     \
  FIELD_3BD (end_pt, 11)

#define AcConstrainedSpline_fields(node)        \
  AcConstraintGeometry_fields (node);           \
  FIELD_B (b70_1, 70);                          \
  FIELD_B (b70_2, 70);                          \
  FIELD_BL (bl90, 90);                          \
  FIELD_BD (bd40, 40); /* default 1e-10 */      \
  FIELD_BL (num_logical_knots, 90);             \
  FIELD_BL (num_physical_knots, 90);            \
  FIELD_BL (knots_grow_length, 90);             \
  FIELD_VECTOR (knots, BD, num_knots, 40);      \
  FIELD_BL (num_logical_knots, 90);             \
  FIELD_BL (num_physical_knots, 90);            \
  FIELD_BL (knots_grow_length, 90);             \
  FIELD_VECTOR (knots, BD, num_knots, 40);      \
  /* ... */

// Class AcDbAssoc2dConstraintGroup
// see https://help.autodesk.com/view/OARX/2018/ENU/?guid=OREF-AcDbAssoc2dConstraintGroup
DWG_OBJECT (ASSOC2DCONSTRAINTGROUP)
  HANDLE_UNKNOWN_BITS;
  AcDbAssocAction_fields;
  FIELD_BL (version, 90);       // 2
  FIELD_B (b1, 70);             // 0
  FIELD_3BD (workplane[0], 10); // 0,0,0
  FIELD_3BD (workplane[1], 10); // 1,0,0
  FIELD_3BD (workplane[2], 10); // 0,1,0
  FIELD_HANDLE (h1, 4, 360);
  FIELD_BL (num_actions, 90); // 2
  VALUEOUTOFBOUNDS (num_actions, 100);
  HANDLE_VECTOR (actions, num_actions, 4, 360);

  FIELD_BL (next_node_id, 90); // 9
  SINCE (R_2013) {
    FIELD_BL (root_id, 90);
    FIELD_BL (num_root_connections, 90);
    VALUEOUTOFBOUNDS (num_root_connections, 1000);
    FIELD_VECTOR (root_connections, BL, num_root_connections, 90);
    FIELD_B (root_status, 70);
    FIELD_BL (num_class_types, 90);
    VALUEOUTOFBOUNDS (num_class_types, 100);
    REPEAT (num_class_types, class_types, Dwg_CONSTRAINTGROUP_ClassType)
    REPEAT_BLOCK
        SUB_FIELD_T (class_types[rcount1], name, 1);
        SET_PARENT_OBJ (class_types[rcount1]);
    END_REPEAT_BLOCK
    END_REPEAT (class_types)
    FIELD_BL (num_registered, 90);
    VALUEOUTOFBOUNDS (num_registered, 10000);
    REPEAT (num_registered, registered, Dwg_CONSTRAINTGROUP_Registered)
    REPEAT_BLOCK
        SUB_FIELD_B (registered[rcount1], flag, 290);
        SUB_FIELD_BL (registered[rcount1], class_index, 90);
        SUB_FIELD_BL (registered[rcount1], nodeid, 90);
        SET_PARENT_OBJ (registered[rcount1]);
    END_REPEAT_BLOCK
    END_REPEAT (registered)
  }
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (ASSOCVARIABLE)
  HANDLE_UNKNOWN_BITS;
  AcDbAssocAction_fields;
  SUBCLASS (AcDbAssocVariable);
  FIELD_BL (av_class_version, 90); /* 2 */
  FIELD_T (name, 1);
  FIELD_T (expression, 1);
  FIELD_T (evaluator, 1);
  FIELD_T (desc, 1);
  AcDbEvalVariant_fields(value); // lgtm[cpp/use-after-free] codeql[cpp/use-after-free]
  FIELD_B (has_cached_value, 290);
  if (FIELD_VALUE (has_cached_value))
    FIELD_T (cached_value, 1);
  FIELD_B (flag, 290);
  FIELD_BL (num_var_deps, 90);
  VALUEOUTOFBOUNDS (num_var_deps, 1000);
  REPEAT (num_var_deps, var_deps, Dwg_ASSOCVARIABLE_Dep)
  REPEAT_BLOCK
      SUB_FIELD_HANDLE (var_deps[rcount1], dependency, 4, 330);
      SUB_FIELD_BL (var_deps[rcount1], flags, 90);
      SET_PARENT_OBJ (var_deps[rcount1]);
  END_REPEAT_BLOCK
  END_REPEAT (var_deps)
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (ASSOCACTIONPARAM)
  HANDLE_UNKNOWN_BITS;
  AcDbAssocActionParam_fields;
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

#define AcDbAssocCompoundActionParam_fields \
  SUBCLASS (AcDbAssocCompoundActionParam); \
  FIELD_BS (acap_version, 90); \
  FIELD_BS (bs1, 90); \
  FIELD_BL (num_params, 90); \
  HANDLE_VECTOR (params, num_params, 4, 360)

/* The child parameter block exists only for the AcDbAssocPointRefActionParam
   and AcDbAssocOsnapPointRefActionParam subclasses (has_child = 1). */
#define AcDbAssocCompoundActionParamChild_fields  \
  FIELD_BS (child_status, 90); \
  FIELD_BL (child_id, 90); \
  FIELD_HANDLE (child_param, 3, 330); \
  if (FIELD_VALUE (child_id)) \
    { \
      FIELD_HANDLE (h330_2, 3, 330); \
      FIELD_BL (bl2, 90); \
      FIELD_HANDLE (h330_3, 3, 330); \
    }

#define AcDbCompoundObjectId_fields                                           \
    SUBCLASS (AcDbCompoundObjectId)                                           \
    FIELD_B (has_object, 290);                                                \
    if (FIELD_VALUE (has_object))                                             \
      {                                                                       \
        FIELD_T (name, 1);                                                    \
        CALL_SUBENT (_obj->object, 0)                                         \
      }

DWG_OBJECT (ASSOCCOMPOUNDACTIONPARAM)
  HANDLE_UNKNOWN_BITS;
  AcDbAssocActionParam_fields;
  AcDbAssocCompoundActionParam_fields;
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (ASSOCOSNAPPOINTREFACTIONPARAM)
  HANDLE_UNKNOWN_BITS;
  AcDbAssocActionParam_fields;
  AcDbAssocCompoundActionParam_fields;
  AcDbAssocCompoundActionParamChild_fields;
  SUBCLASS (ACDBASSOCOSNAPPOINTREFACTIONPARAM);
  FIELD_BS (status, 90);
  FIELD_RC (osnap_mode, 90);
  FIELD_BD (param, 40);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// yet unused. we use a SUBCLASS
#define AcDbAssocPathActionParam_fields(pap)              \
  SUBCLASS (AcDbAssocPathActionParam);                    \
  SUB_FIELD_BL (pap,status, 90);                          \
  SUB_FIELD_BS (pap,class_version, 90);                   \
  SUB_FIELD_BS (pap,bs1, 90);                             \
  SUB_FIELD_BL (pap,num_params, 90);                      \
  SUB_HANDLE_VECTOR (pap, params, num_params, 4, 360);    \
  if (FIELD_VALUE (pap.has_child)) {                      \
    SUB_FIELD_BS (pap,child_status, 90);                  \
    SUB_FIELD_BL (pap,child_id, 90);                      \
    SUB_FIELD_HANDLE (pap,child_param, 3, 330);           \
    }                                                     \
  if (FIELD_VALUE (pap.child_id)) {                       \
    SUB_FIELD_HANDLE (pap,h330_2, 3, 330);                \
    SUB_FIELD_BL (pap,bl2, 90);                           \
    SUB_FIELD_HANDLE (pap,h330_3, 3, 330);                \
  }

// not enough coverage
DWG_OBJECT (ASSOCPOINTREFACTIONPARAM)
  HANDLE_UNKNOWN_BITS;
  AcDbAssocActionParam_fields;
  AcDbAssocCompoundActionParam_fields;
  AcDbAssocCompoundActionParamChild_fields;
  SUBCLASS (AcDbAssocPointRefActionParam);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// not enough coverage
DWG_OBJECT (ASSOCOBJECTACTIONPARAM)
  HANDLE_UNKNOWN_BITS;
  AcDbAssocActionParam_fields;
  SUBCLASS (AcDbAssocSingleDependencyActionParam);
  FIELD_BL (asdap_class_version, 90);
  FIELD_HANDLE (dep, 4, 330);
  SUBCLASS (AcDbAssocObjectActionParam);
  FIELD_BS (class_version, 90);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (ASSOCPATHACTIONPARAM)
  HANDLE_UNKNOWN_BITS;
  AcDbAssocActionParam_fields;
  AcDbAssocCompoundActionParam_fields;
  SUBCLASS (AcDbAssocPathActionParam);
  FIELD_BL (apap_version, 90);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// not enough coverage
DWG_OBJECT (BLOCKPOLARPARAMETER)
  AcDbBlock2PtParameter_fields; // lgtm[cpp/use-after-free] codeql[cpp/use-after-free]
  SUBCLASS (AcDbBlockPolarParameter);
  FIELD_T (distance_name, 305);
  FIELD_T (distance_desc, 306);
  FIELD_T (angle_name, 307);
  FIELD_T (angle_desc, 308);
  FIELD_BD (offset, 140);
  AcDbBlockParamValueSet_fields (distance_value_set,96,141,175,309);
  AcDbBlockParamValueSet_fields (angle_value_set,97,145,176,410);
  //FIELD_3BD (base_angle_pt, 0);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (BLOCKPOLARGRIP)
  AcDbBlockGrip_fields; // lgtm[cpp/use-after-free] codeql[cpp/use-after-free]
  SUBCLASS (AcDbBlockPolarGrip);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (ASSOCDIMDEPENDENCYBODY)
  HANDLE_UNKNOWN_BITS;
  SUBCLASS (AcDbAssocDependencyBody);
  FIELD_BS (adb_version, 90); // always 1
  SUBCLASS (AcDbImpAssocDimDependencyBodyBase);
  FIELD_BS (dimbase_version, 90); // always 1
  FIELD_T (name, 1);
  SUBCLASS (AcDbAssocDimDependencyBody);
  FIELD_BS (class_version, 90); // 1
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (BLOCKARRAYACTION)
  HANDLE_UNKNOWN_BITS;
  AcDbBlockAction_fields; // lgtm[cpp/use-after-free] codeql[cpp/use-after-free]
  SUBCLASS (AcDbBlockArrayAction);
  BlockAction_ConnectionPts (conn_pts, 0, 4, 92, 301);
  FIELD_BD (column_offset, 140);
  FIELD_BD (row_offset, 141);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (BLOCKANGULARCONSTRAINTPARAMETER)
  HANDLE_UNKNOWN_BITS;
  AcDbBlockConstraintParameter_fields; // lgtm[cpp/use-after-free] codeql[cpp/use-after-free]
  SUBCLASS (AcDbBlockAngularConstraintParameter);
  FIELD_3BD (center_pt, 0);
  FIELD_3BD (end_pt, 0);
  FIELD_T (expr_name, 305); // A copy of the EvalExpr.name
  FIELD_T (expr_description, 306);
  DXF {
    FIELD_3BD (center_pt, 1011);
    FIELD_3BD (end_pt, 1012);
  }
  FIELD_BD (angle, 140); // offset is the result
  FIELD_B (orientation_on_both_grips, 280);
  // 0x60,0x8d,0xaf,0x133
  AcDbBlockParamValueSet_fields (value_set,96,141,175,307);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// unused
#define AssocFaceActionParam_fields(fap)                  \
  AcDbAssocActionParam_fields;                            \
  SUBCLASS (AcDbAssocSingleDependencyActionParam);        \
  SUB_FIELD_BL (fap,asdap_class_version, 90);             \
  SUB_FIELD_HANDLE (fap, dep, 4, 330);                    \
  SUBCLASS (AcDbAssocFaceActionParam);                    \
  SUB_FIELD_BL (fap,class_version, 90);                   \
  SUB_FIELD_BL (fap,status, 90)

DWG_OBJECT (ASSOCFACEACTIONPARAM)
  HANDLE_UNKNOWN_BITS;
  AcDbAssocActionParam_fields;
  SUBCLASS (AcDbAssocSingleDependencyActionParam);
  FIELD_BL (asdap_class_version, 90);
  FIELD_HANDLE (dep, 4, 330);
  SUBCLASS (AcDbAssocFaceActionParam);
  FIELD_BL (class_version, 90);
  FIELD_BL (index, 90);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (ASSOCVERTEXACTIONPARAM)
  HANDLE_UNKNOWN_BITS;
  AcDbAssocActionParam_fields;
  SUBCLASS (AcDbAssocSingleDependencyActionParam);
  FIELD_BL (asdap_class_version, 90);
  FIELD_HANDLE (dep, 4, 330);
  SUBCLASS (AcDbAssocVertexActionParam);
  FIELD_BL (class_version, 90);
  FIELD_3BD (pt, 10);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (ASSOCASMBODYACTIONPARAM)
  HANDLE_UNKNOWN_BITS;
  AcDbAssocActionParam_fields;
  SUBCLASS (AcDbAssocSingleDependencyActionParam);
  FIELD_BL (asdap_class_version, 90);
  FIELD_HANDLE (dep, 4, 330);
  SUBCLASS (AcDbAssocAsmbodyActionParam);
  FIELD_BL (class_version, 90);
  DXF {
    if (FIELD_VALUE (version) >= 2 && FIELD_VALUE (acis_data)
        && FIELD_VALUE (sab_size))
      {
        FIELD_BL (sab_size, 160);
        FIELD_BINARY (acis_data, FIELD_VALUE (sab_size), 310);
      }
  }
  ACTION_3DSOLID;
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// An AcDbAssocFaceActionParam, with the level of the
// AcDbAssocAsmBodyActionParam before it. The body of that level is not yet
// known, only seen without.
DWG_OBJECT (ASSOCTRIMMINGBODYACTIONPARAM)
  HANDLE_UNKNOWN_BITS;
  AcDbAssocActionParam_fields;
  SUBCLASS (AcDbAssocSingleDependencyActionParam);
  FIELD_BL (asdap_class_version, 90);
  FIELD_HANDLE (dep, 4, 330);
  SUBCLASS (AcDbAssocAsmBodyActionParam);
  FIELD_BS (abap_class_version, 90);
  FIELD_B (has_body, 290);
#ifdef IS_DECODER
  if (FIELD_VALUE (has_body))
    {
      LOG_ERROR ("%s.has_body not yet supported", SAFEDXFNAME);
      return DWG_ERR_NOTYETSUPPORTED;
    }
#endif
  SUBCLASS (AcDbAssocFaceActionParam);
  FIELD_BS (afap_class_version, 90);
  FIELD_BL (index, 90);
  SUBCLASS (AcDbAssocTrimmingBodyActionParam);
  FIELD_BS (class_version, 90);
  FIELD_RC (relation, 280);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// An AcDbAssocPathActionParam
DWG_OBJECT (ASSOCTRIMMINGPATHACTIONPARAM)
  HANDLE_UNKNOWN_BITS;
  AcDbAssocActionParam_fields;
  AcDbAssocCompoundActionParam_fields;
  SUBCLASS (AcDbAssocPathActionParam);
  FIELD_BL (apap_version, 90);
  SUBCLASS (AcDbAssocTrimmingPathActionParam);
  FIELD_BS (class_version, 90);
  FIELD_3BD (proj_vector, 10);
  FIELD_RC (relation, 90);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// An AcDbAssocCompoundActionParam. The three coordinate systems are only
// stored when they are not the identity matrix, and are not in the DXF.
DWG_OBJECT (ASSOCCOORDSYSTEMACTIONPARAM)
  HANDLE_UNKNOWN_BITS;
  AcDbAssocActionParam_fields;
  AcDbAssocCompoundActionParam_fields;
  SUBCLASS (AcDbAssocCoordSystemActionParam);
  FIELD_BS (class_version, 90);
  FIELD_B (has_coord_system, 0);
  if (FIELD_VALUE (has_coord_system))
    {
      FIELD_VECTOR_N (coord_system, BD, 16, 0);
    }
  FIELD_B (has_evaluated_coord_system, 0);
  if (FIELD_VALUE (has_evaluated_coord_system))
    {
      FIELD_VECTOR_N (evaluated_coord_system, BD, 16, 0);
    }
  FIELD_B (has_object_coord_system, 0);
  if (FIELD_VALUE (has_object_coord_system))
    {
      FIELD_VECTOR_N (object_coord_system, BD, 16, 0);
    }
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// The two counts are the sizes of the two operand sets of the dependencies
// of the action.
DWG_OBJECT (ASSOCBOOLOPERACTIONBODY)
  HANDLE_UNKNOWN_BITS;
  AcDbAssocActionBody_fields;
  SUBCLASS (AcDbAssocBoolOperActionBody);
  FIELD_BS (class_version, 90);
  FIELD_BL (bool_oper_type, 90);
  FIELD_BL (num_set0, 90);
  FIELD_BL (num_set1, 90);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// Its own level has no subclass marker and no groups in the DXF
DWG_OBJECT (ASSOCPOSITIONENTITYACTIONBODY)
  HANDLE_UNKNOWN_BITS;
  AcDbAssocActionBody_fields;
  FIELD_BS (class_version, 0);
  FIELD_BL (num_positioned_entity_deps, 0);
  FIELD_B (is_mirror, 0);
  START_OBJECT_HANDLE_STREAM;
  HANDLE_VECTOR (positioned_entity_deps, num_positioned_entity_deps, 4, 0);
DWG_OBJECT_END

// The level of the AcDbAssocPositionEntityActionBody, then its own. Both
// have no subclass marker and no groups in the DXF.
DWG_OBJECT (ASSOCCLONEANDPOSITIONENTITYACTIONBODY)
  HANDLE_UNKNOWN_BITS;
  AcDbAssocActionBody_fields;
  FIELD_BS (position_version, 0);
  FIELD_BL (num_positioned_entity_deps, 0);
  FIELD_B (is_mirror, 0);
  FIELD_BS (class_version, 0);
  FIELD_BL (num_source_entity_deps, 0);
  START_OBJECT_HANDLE_STREAM;
  HANDLE_VECTOR (positioned_entity_deps, num_positioned_entity_deps, 4, 0);
  HANDLE_VECTOR (source_entity_deps, num_source_entity_deps, 4, 0);
DWG_OBJECT_END

// dxfname: ACDBASSOCIMPLIEDSURFACEORSOLIACTIONBODY, without the D
DWG_OBJECT (ASSOCIMPLIEDSURFACEORSOLIDACTIONBODY)
  HANDLE_UNKNOWN_BITS;
  AcDbAssocActionBody_fields;
  SUBCLASS (AcDbAssocImpliedSurfaceOrSolidActionBody);
  FIELD_BS (class_version, 90);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

#define AcDbAssocArrayActionBody_fields                     \
  AcDbAssocActionBody_fields;                               \
  AcDbAssocParamBasedActionBody_fields (pab);               \
  SUBCLASS (AcDbAssocArrayActionBody);                      \
  FIELD_BL (aaab_version, 90);                              \
  /* The version 0 has a BL count of pairs of soft pointers \
     instead of the aap_version, and no transmatrix. */     \
  DECODER {                                                 \
    if (FIELD_VALUE (aaab_version) != 1)                    \
      {                                                     \
        LOG_ERROR ("Unsupported %s.aaab_version " FORMAT_BL, \
                   obj->name, FIELD_VALUE (aaab_version));  \
        return DWG_ERR_NOTYETSUPPORTED;                     \
      }                                                     \
  }                                                         \
  FIELD_T (paramblock, 1);                                  \
  FIELD_BL (aap_version, 90);                               \
  FIELD_BL (num_arrayitems, 90);                            \
  if (FIELD_VALUE (num_arrayitems))                         \
    {                                                       \
      FIELD_T (arrayitem_class, 1); /* AcDbAssocArrayItem */ \
    }                                                       \
  REPEAT (num_arrayitems, arrayitems, Dwg_ASSOCARRAYITEM)   \
  REPEAT_BLOCK                                              \
      SUBCLASS (AcDbAssocArrayItem)                         \
      AcDbAssocArrayItem_fields (arrayitems[rcount1]);      \
  END_REPEAT_BLOCK                                          \
  END_REPEAT (arrayitems)                                   \
  ENCODER { ASSOCARRAY_IDENTITY (transmatrix); }            \
  FIELD_VECTOR_N (transmatrix, BD, 16, 40)

/* The encoder needs a matrix of a DXF without it */
#define ASSOCARRAY_IDENTITY(m)                                   \
  if (!_obj->m)                                                  \
    {                                                            \
      _obj->m = (BITCODE_BD *)calloc (16, sizeof (BITCODE_BD));  \
      if (!_obj->m)                                              \
        return DWG_ERR_OUTOFMEM;                                 \
      _obj->m[0] = _obj->m[5] = _obj->m[10] = _obj->m[15] = 1.0; \
    }

/* The DWG has the transmatrix with flags 4, else the x_dir. The DXF has the
   x_dir also for a transmatrix of just the x axis. The h1 with flags 8. */
#define AcDbAssocArrayItem_fields(item)                          \
  SUB_FIELD_BL (item, class_version, 90);                        \
  SUB_FIELD_VECTOR_INL (item, itemloc, BL, 3, 90);               \
  SUB_FIELD_BLx (item, flags, 90);                               \
  DXF {                                                          \
    ASSOCARRAYITEM_X_DIR (&_obj->item);                          \
    if (!FIELD_VALUE (item.transmatrix))                         \
      FIELD_VALUE (item.is_default_transmatrix) = 1;             \
  }                                                              \
  if (IF_IS_DXF ? FIELD_VALUE (item.is_default_transmatrix)      \
                : !(FIELD_VALUE (item.flags) & 4))               \
    {                                                            \
      SUB_FIELD_3BD (item, x_dir, 11);                           \
    }                                                            \
  else                                                           \
    {                                                            \
      ENCODER { ASSOCARRAY_IDENTITY (item.transmatrix); }        \
      SUB_FIELD_VECTOR_N (item, transmatrix, BD, 16, 40);        \
    }                                                            \
  if (FIELD_VALUE (item.flags) & 2)                              \
    {                                                            \
      ENCODER { ASSOCARRAY_IDENTITY (item.rel_transform); }      \
      SUB_FIELD_VECTOR_N (item, rel_transform, BD, 16, 40);      \
    }                                                            \
  if ((FIELD_VALUE (item.flags) & 8)                             \
      || (IF_IS_DXF && FIELD_VALUE (item.h1)))                   \
    SUB_FIELD_HANDLE (item, h1, 4, 330);                         \
  if (FIELD_VALUE (item.flags) & 0x10)                           \
    SUB_FIELD_HANDLE (item, h2, 4, 330);                         \
  /* the DXF importer has the transmatrix with the x_dir also */ \
  FREE {                                                         \
    SUB_FIELD_VECTOR_N (item, transmatrix, BD, 16, 40);          \
    SUB_FIELD_VECTOR_N (item, rel_transform, BD, 16, 40);        \
  }

#define AcDbAssocArrayParameters_fields                          \
  FIELD_BL (aap_version, 90);                                    \
  FIELD_BL (num_items, 90);                                      \
  /* _obj->classname = "AcDbAssocArrayItem"; */                  \
  FIELD_T (classname, 1);                                        \
  REPEAT (num_items, items, Dwg_ASSOCARRAYITEM)                  \
  REPEAT_BLOCK                                                   \
      AcDbAssocArrayItem_fields (items[rcount1]);                \
      SET_PARENT (items[rcount1], (Dwg_Object_ASSOCARRAYPARAMETERS*)_obj); \
  END_REPEAT_BLOCK                                               \
  END_REPEAT (items)

#define AcDbAssocArrayCommonParameters_fields                    \
  SUBCLASS (AcDbAssocArrayParameters)                            \
  AcDbAssocArrayParameters_fields;                               \
  SUBCLASS (AcDbAssocArrayCommonParameters)                      \
  FIELD_BL (numitems, 90);                                       \
  FIELD_BL (numrows, 90);                                        \
  FIELD_BL (numlevels, 90)

DWG_OBJECT (ASSOCARRAYMODIFYPARAMETERS)
  HANDLE_UNKNOWN_BITS;
  AcDbAssocArrayCommonParameters_fields;
  SUBCLASS (AcDbAssocArrayModifyParameters);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (ASSOCARRAYPATHPARAMETERS)
  HANDLE_UNKNOWN_BITS;
  AcDbAssocArrayCommonParameters_fields;
  SUBCLASS (AcDbAssocArrayPathParameters);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (ASSOCARRAYPOLARPARAMETERS)
  HANDLE_UNKNOWN_BITS;
  AcDbAssocArrayCommonParameters_fields;
  SUBCLASS (AcDbAssocArrayPolarParameters);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (ASSOCARRAYRECTANGULARPARAMETERS)
  HANDLE_UNKNOWN_BITS;
  AcDbAssocArrayCommonParameters_fields;
  SUBCLASS (AcDbAssocArrayRectangularParameters);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// subclasses only
#define AcDbAssocAsmBasedEntityPersSubentId_fields

DWG_OBJECT (BLOCKPARAMDEPENDENCYBODY)
  HANDLE_UNKNOWN_BITS;
  SUBCLASS (AcDbAssocDependencyBody);
  FIELD_BS (adb_version, 90); // always 1
  SUBCLASS (AcDbImpAssocDimDependencyBodyBase);
  FIELD_BS (dimbase_version, 90); // always 1
  FIELD_T (name, 1);
  SUBCLASS (AcDbBlockParameterDependencyBody);
  FIELD_BS (class_version, 90); // 0
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (BLOCKDIAMETRICCONSTRAINTPARAMETER)
  HANDLE_UNKNOWN_BITS;
  AcDbBlockConstraintParameter_fields; // lgtm[cpp/use-after-free] codeql[cpp/use-after-free]
  SUBCLASS (AcDbBlockDiametricConstraintParameter);
  FIELD_T (expr_name, 305); // A copy of the EvalExpr.name. expr being distance
  FIELD_T (expr_description, 306);
  FIELD_BD (distance, 140); /* -1.0 */
  AcDbBlockParamValueSet_fields (value_set,96,141,175,307);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (BLOCKRADIALCONSTRAINTPARAMETER)
  HANDLE_UNKNOWN_BITS;
  AcDbBlockConstraintParameter_fields; // lgtm[cpp/use-after-free] codeql[cpp/use-after-free]
  SUBCLASS (AcDbBlockRadialConstraintParameter);
  FIELD_T (expr_name, 305); // A copy of the EvalExpr.name. expr being distance
  FIELD_T (expr_description, 306);
  FIELD_BD (distance, 140);
  AcDbBlockParamValueSet_fields (value_set,96,141,175,307);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (BLOCKALIGNEDCONSTRAINTPARAMETER)
  AcDbBlockLinearConstraintParameter_fields; // lgtm[cpp/use-after-free] codeql[cpp/use-after-free]
  SUBCLASS (AcDbBlockAlignedConstraintParameter);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (BLOCKLINEARCONSTRAINTPARAMETER)
  AcDbBlockLinearConstraintParameter_fields; // lgtm[cpp/use-after-free] codeql[cpp/use-after-free]
  //SUBCLASS (AcDbBlockLinearConstraintParameter);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (BLOCKHORIZONTALCONSTRAINTPARAMETER)
  AcDbBlockLinearConstraintParameter_fields; // lgtm[cpp/use-after-free] codeql[cpp/use-after-free]
  SUBCLASS (AcDbBlockHorizontalConstraintParameter)
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (BLOCKVERTICALCONSTRAINTPARAMETER)
  AcDbBlockLinearConstraintParameter_fields; // lgtm[cpp/use-after-free] codeql[cpp/use-after-free]
  SUBCLASS (AcDbBlockVerticalConstraintParameter)
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (BLOCKLOOKUPACTION)
  HANDLE_UNKNOWN_BITS;
  AcDbBlockAction_fields; // lgtm[cpp/use-after-free] codeql[cpp/use-after-free]
  SUBCLASS (AcDbBlockLookupAction)
  ENCODER {
    FIELD_VALUE (numelems) = _obj->numrows * _obj->numcols;
  }
  FIELD_BL (numrows, 92);
  FIELD_BL (numcols, 93);
  DECODER {
    FIELD_VALUE (numelems) = _obj->numrows * _obj->numcols;
  }
  DXF { VALUE_TFF ("", 301); }
  FIELD_VECTOR_TS (exprs, T, numelems, 302)
  // one per column
  REPEAT (numcols, lut, Dwg_BLOCKLOOKUPACTION_lut)
  REPEAT_BLOCK
    JSON {
      JSON_CONNECTIONPTS (lut[rcount1].conn_pts, 3);
      SUB_FIELD_B (lut[rcount1], b282, 282);
      SUB_FIELD_B (lut[rcount1], b281, 281);
    } else {
      DXF { VALUE_TFF ("", 303); }
      SUB_FIELD_BL (lut[rcount1], conn_pts[0].code, 94);
      SUB_FIELD_BL (lut[rcount1], conn_pts[1].code, 95);
      SUB_FIELD_BL (lut[rcount1], conn_pts[2].code, 96);
      SUB_FIELD_B (lut[rcount1], b282, 282);
      SUB_FIELD_T (lut[rcount1], conn_pts[2].name, 305);
      SUB_FIELD_B (lut[rcount1], b281, 281);
      SUB_FIELD_T (lut[rcount1], conn_pts[1].name, 304);
    }
    SET_PARENT_OBJ (lut[rcount1]);
  END_REPEAT_BLOCK
  END_REPEAT (lut)
  FIELD_B (b280, 280);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (BLOCKLOOKUPPARAMETER)
  AcDbBlock1PtParameter_fields; // lgtm[cpp/use-after-free] codeql[cpp/use-after-free]
  // AcDbBlockLookUpParameter with "LookUp", as AutoCAD writes this marker
  // (the CLASSES section has "Lookup")
  SUBCLASS (AcDbBlockLookUpParameter)
  FIELD_BL (index, 0);
  FIELD_T (lookup_name, 303);
  FIELD_T (lookup_desc, 304);
  DXF { FIELD_BL (index, 94); }
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// DWG and DXF cov ok
DWG_OBJECT (BLOCKPOINTPARAMETER)
  AcDbBlock1PtParameter_fields; // lgtm[cpp/use-after-free] codeql[cpp/use-after-free]
  SUBCLASS (AcDbBlockPointParameter)
  FIELD_T (position_name, 303);
  FIELD_T (position_desc, 304);
  FIELD_3BD (def_label_pt, 1011);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// DXF wrong
DWG_OBJECT (BLOCKSTRETCHACTION)
  HANDLE_UNKNOWN_BITS;
  AcDbBlockAction_fields; // lgtm[cpp/use-after-free] codeql[cpp/use-after-free]
  SUBCLASS (AcDbBlockStretchAction)
  JSON { JSON_CONNECTIONPTS (conn_pts, 2); }
  else {
    BlockAction_ConnectionPt (conn_pts[0], 92, 301);
    BlockAction_ConnectionPt (conn_pts[1], 93, 302);
  }
  FIELD_BL (num_pts, 72);
  FIELD_2RD_VECTOR (pts, num_pts, 1011);
  FIELD_BL (num_hdls, 73);
  REPEAT (num_hdls, hdls, Dwg_BLOCKSTRETCHACTION_handles)
  REPEAT_BLOCK
    SUB_FIELD_HANDLE (hdls[rcount1], hdl, 0, 331);
    SUB_FIELD_BS (hdls[rcount1], num_indexes, 74);
    SUB_FIELD_VECTOR (hdls[rcount1], indexes, BL, num_indexes, 94);
    SET_PARENT_OBJ (hdls[rcount1]);
  END_REPEAT_BLOCK
  END_REPEAT (hdls)
  FIELD_BL (num_codes, 75);
  REPEAT (num_codes, codes, Dwg_BLOCKSTRETCHACTION_codes)
  REPEAT_BLOCK
    SUB_FIELD_BL (codes[rcount1], bl95, 95);
    SUB_FIELD_BS (codes[rcount1], num_indexes, 76);
    SUB_FIELD_VECTOR (codes[rcount1], indexes, BL, num_indexes, 94);
    SET_PARENT_OBJ (codes[rcount1]);
  END_REPEAT_BLOCK
  END_REPEAT (codes)
  AcDbBlockAction_doubles_fields;
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (BLOCKPOLARSTRETCHACTION)
  HANDLE_UNKNOWN_BITS;
  AcDbBlockAction_fields; // lgtm[cpp/use-after-free] codeql[cpp/use-after-free]
  SUBCLASS (AcDbBlockPolarStretchAction)
  BlockAction_ConnectionPts (conn_pts, 0, 6, 92, 301);
  FIELD_BL (num_pts, 73);
  FIELD_2RD_VECTOR (pts, num_pts, 1011);
  FIELD_BL (num_rotate_hdls, 72);
  HANDLE_VECTOR (rotate_hdls, num_rotate_hdls, 0, 331);
  FIELD_BL (num_hdls, 74);
  REPEAT (num_hdls, hdls, Dwg_BLOCKPOLARSTRETCHACTION_handles)
  REPEAT_BLOCK
    SUB_FIELD_HANDLE (hdls[rcount1], hdl, 0, 332);
    SUB_FIELD_BS (hdls[rcount1], num_indexes, 75);
    SUB_FIELD_VECTOR (hdls[rcount1], indexes, BL, num_indexes, 76);
    SET_PARENT_OBJ (hdls[rcount1]);
  END_REPEAT_BLOCK
  END_REPEAT (hdls)
  FIELD_BL (bl78, 78);
  FIELD_BD (distance_multiplier, 141);
  FIELD_BD (angle_offset, 140);
  FIELD_BL (bl77, 77);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (ASSOCARRAYACTIONBODY)
  HANDLE_UNKNOWN_BITS;
  AcDbAssocArrayActionBody_fields; // lgtm[cpp/use-after-free] codeql[cpp/use-after-free]
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

#if defined (DEBUG_CLASSES) || defined (IS_FREE)
// The locators (item, row, level) of the modified items. ODA drops it.
DWG_OBJECT (ASSOCARRAYMODIFYACTIONBODY)
  AcDbAssocArrayActionBody_fields;
  SUBCLASS (AcDbAssocArrayModifyActionBody)
  FIELD_BL (class_version, 90);
  FIELD_BL (num_items, 90);
  VALUEOUTOFBOUNDS (num_items, 100000)
  REPEAT (num_items, items, Dwg_ARRAYITEMLOCATOR)
  REPEAT_BLOCK
      SUB_FIELD_VECTOR_INL (items[rcount1], itemloc, BL, 3, 90);
      SET_PARENT_OBJ (items[rcount1]);
  END_REPEAT_BLOCK
  END_REPEAT (items)
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END
#endif

// a 64bit id: before r2010 as high and low part
#define MODELDOC_ID64(nam)                                                    \
  PRE (R_2010b)                                                               \
  {                                                                           \
    DECODER                                                                   \
    {                                                                         \
      _obj->nam = (BITCODE_BLL)bit_read_BL (dat) << 32;                       \
      _obj->nam |= (BITCODE_BLL)bit_read_BL (dat);                            \
      LOG_TRACE (#nam ": " FORMAT_BLL " [2BL 91,92]\n", _obj->nam);           \
    }                                                                         \
    ENCODER                                                                   \
    {                                                                         \
      bit_write_BL (dat, (BITCODE_BL)(_obj->nam >> 32));                      \
      bit_write_BL (dat, (BITCODE_BL)(_obj->nam & 0xffffffff));               \
    }                                                                         \
    DXF                                                                       \
    {                                                                         \
      VALUE_BL ((BITCODE_BL)(_obj->nam >> 32), 91);                           \
      VALUE_BL ((BITCODE_BL)(_obj->nam & 0xffffffff), 92);                    \
    }                                                                         \
    JSON { FIELD_BLL (nam, 0); }                                              \
  }                                                                           \
  LATER_VERSIONS { FIELD_BLL (nam, 160); }

// dxfname: ACDBASSOCINVENTORPERSSUBENTIDMANAGER
// AcModelDocObj. Without the level of its parent
// AcDbAssocExternalPersSubentIdManager.
DWG_OBJECT (ASSOCINVENTORPERSSUBENTIDMANAGER)
  SUBCLASS (AcDbAssocInventorPersSubentIdManager);
  FIELD_BS (class_version, 90);
#ifdef IS_DXF
  // the DXF has it before the body_id
  FIELD_HANDLE (view_rep_id, 4, 330);
#endif
  MODELDOC_ID64 (body_id);
  START_OBJECT_HANDLE_STREAM;
#ifndef IS_DXF
  FIELD_HANDLE (view_rep_id, 4, 330);
#endif
DWG_OBJECT_END

// dxfname: ACDBIDWSTREAM
// AcDbIdwStream, a stream of the storage of the drawing. As the ACIDSTREAM
DWG_OBJECT (IDWSTREAM)
  SUBCLASS (AcDbIdwStream);
  FIELD_BL (class_version, 90);
  FIELD_BL (data_size, 90);
  FIELD_BINARY (data, FIELD_VALUE (data_size), 310);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// dxfname: ACDBIDWVERSION
// AcDbIdwVersion, the SY_IDW_VERSION of the NOD. As the ACIDVERSION
DWG_OBJECT (IDWVERSION)
  SUBCLASS (AcDbIdwVersion);
  FIELD_BL (version, 90);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// dxfname: AcDbGeoMapDef
// The definition of a GEOMAPIMAGE. An AcDbRasterImageDef, but without the
// level of the IMAGEDEF.
DWG_OBJECT (GEOMAPDEF)
  SUBCLASS (AcDbGeoMapDef);
  FIELD_BS (class_version, 70);
  START_OBJECT_HANDLE_STREAM;
  FIELD_HANDLE (geomap, 4, 330);
DWG_OBJECT_END

/* The assoc classes and helper objects of AcModelDocObj, the model
   documentation (drawing views of 3d models). From the filers, not yet seen
   in a drawing. */

// a 64bit id: before r2010 as high and low part
#define MODELDOC_ASSOC_SUB_ID64(o, nam)                                       \
  PRE (R_2010b)                                                               \
  {                                                                           \
    DECODER                                                                   \
    {                                                                         \
      _obj->o.nam = (BITCODE_BLL)bit_read_BL (dat) << 32;                     \
      _obj->o.nam |= (BITCODE_BLL)bit_read_BL (dat);                          \
      LOG_TRACE (#o "." #nam ": " FORMAT_BLL " [2BL 91,92]\n", _obj->o.nam);  \
    }                                                                         \
    ENCODER                                                                   \
    {                                                                         \
      bit_write_BL (dat, (BITCODE_BL)(_obj->o.nam >> 32));                    \
      bit_write_BL (dat, (BITCODE_BL)(_obj->o.nam & 0xffffffff));             \
    }                                                                         \
    DXF                                                                       \
    {                                                                         \
      VALUE_BL ((BITCODE_BL)(_obj->o.nam >> 32), 91);                         \
      VALUE_BL ((BITCODE_BL)(_obj->o.nam & 0xffffffff), 92);                  \
    }                                                                         \
    JSON { SUB_FIELD_BLL (o, nam, 0); }                                       \
  }                                                                           \
  LATER_VERSIONS { SUB_FIELD_BLL (o, nam, 160); }

// as ASSOCOBJECTACTIONPARAM, for its subclasses
#define AcDbAssocObjectActionParam_fields                                     \
  AcDbAssocActionParam_fields;                                                \
  SUBCLASS (AcDbAssocSingleDependencyActionParam);                            \
  FIELD_BL (asdap_class_version, 90);                                         \
  FIELD_HANDLE (dep, 4, 330);                                                 \
  SUBCLASS (AcDbAssocObjectActionParam);                                      \
  FIELD_BS (oap_class_version, 90)

// The param based level without the l5 and assocdep of a value dependency,
// and only before r2013 as by ODA.
DWG_OBJECT (ASSOCVIEWREPACTIONBODY)
  HANDLE_UNKNOWN_BITS;
  AcDbAssocActionBody_fields;
  AcDbAssocParamBasedActionBody_fields_dep (pab, 0);
  SUBCLASS (AcDbAssocViewRepActionBody);
  FIELD_BS (class_version, 70);
  DXF { FIELD_HANDLE (view_rep_id, 3, 360); }
  if (FIELD_VALUE (class_version) == 0)
    {
      // 0: sets bit 4 of flag, 1: angle 0, 2: angle pi/2
      FIELD_BL (alignment_type, 90);
      FIELD_BL (flags, 90);
    }
  else
    {
      FIELD_BL (flags, 90);
      FIELD_BD (alignment_angle, 40);
    }
  START_OBJECT_HANDLE_STREAM;
#ifndef IS_DXF
  FIELD_HANDLE (view_rep_id, 3, 360);
#endif
DWG_OBJECT_END

// the DWG layout is the one of the ASSOCVIEWBORDERACTIONPARAM, by its DXF
DWG_OBJECT (ASSOCVIEWREPACTIONPARAM)
  HANDLE_UNKNOWN_BITS;
  AcDbAssocObjectActionParam_fields;
  SUBCLASS (AcDbAssocViewRepActionParam);
  FIELD_BS (class_version, 70);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (ASSOCVIEWBORDERACTIONPARAM)
  HANDLE_UNKNOWN_BITS;
  AcDbAssocObjectActionParam_fields;
  SUBCLASS (AcDbAssocViewBorderActionParam);
  FIELD_BS (class_version, 70);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (ASSOCVIEWSYMBOLACTIONPARAM)
  HANDLE_UNKNOWN_BITS;
  AcDbAssocObjectActionParam_fields;
  SUBCLASS (AcDbAssocViewSymbolActionParam);
  FIELD_BS (class_version, 70);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (ASSOCVIEWSTYLEACTIONPARAM)
  HANDLE_UNKNOWN_BITS;
  AcDbAssocObjectActionParam_fields;
  SUBCLASS (AcDbAssocViewStyleActionParam);
  FIELD_BS (class_version, 70);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (ASSOCVIEWLABELACTIONPARAM)
  HANDLE_UNKNOWN_BITS;
  AcDbAssocObjectActionParam_fields;
  SUBCLASS (AcDbAssocViewLabelActionParam);
  FIELD_BS (class_version, 70);
  FIELD_BS (attachment_point_override, 70);
  FIELD_2RD (label_offset, 210);
  FIELD_RC (attachment_point, 280);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (ASSOCVIEWREPHATCHACTIONPARAM)
  HANDLE_UNKNOWN_BITS;
  AcDbAssocObjectActionParam_fields;
  SUBCLASS (AcDbAssocViewRepHatchActionParam);
  FIELD_BS (class_version, 70);
  FIELD_3BD (normal, 210);
  FIELD_BL (property_overrides, 90);
  FIELD_BL (hatch_index, 90);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (ASSOCVIEWREPHATCHMANAGER)
  HANDLE_UNKNOWN_BITS;
  AcDbAssocActionParam_fields;
  AcDbAssocCompoundActionParam_fields;
  SUBCLASS (AcDbAssocViewRepHatchManager);
  FIELD_BS (class_version, 70);
  FIELD_BL (num_view_rep_hatches, 90);
  REPEAT (num_view_rep_hatches, view_rep_hatches, Dwg_ASSOCVIEWREPHATCHMANAGER_hatch)
  REPEAT_BLOCK
      MODELDOC_ASSOC_SUB_ID64 (view_rep_hatches[rcount1], key);
      MODELDOC_ASSOC_SUB_ID64 (view_rep_hatches[rcount1], id);
      SUB_FIELD_BL (view_rep_hatches[rcount1], num_hatches, 90);
      SUB_HANDLE_VECTOR (view_rep_hatches[rcount1], hatches, num_hatches, 4, 330);
      SET_PARENT_OBJ (view_rep_hatches[rcount1]);
  END_REPEAT_BLOCK
  END_REPEAT (view_rep_hatches);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

#if defined (DEBUG_CLASSES) || defined (IS_FREE)

// no DXF groups
DWG_OBJECT (ASSOCBALLOONACTIONBODY)
  HANDLE_UNKNOWN_BITS;
  AcDbAssocActionBody_fields;
  SUBCLASS (AcDbAssocBalloonActionBody);
  FIELD_BS (class_version, 0);
  FIELD_BLL (num_ids, 0);
  FIELD_VECTOR (ids, BLL, num_ids, 0);
  START_OBJECT_HANDLE_STREAM;
  FIELD_HANDLE (mleader, 4, 0);
DWG_OBJECT_END

// no DXF groups
#define AcDbAssocFdMLeaderActionBody_fields                                   \
  AcDbAssocActionBody_fields;                                                 \
  SUBCLASS (AcDbAssocFdMLeaderActionBody);                                    \
  FIELD_BS (class_version, 0);                                                \
  FIELD_BLL (num_ids, 0);                                                     \
  FIELD_VECTOR (ids, BLL, num_ids, 0);                                        \
  FIELD_T (bind_tag, 0);                                                      \
  START_OBJECT_HANDLE_STREAM;                                                 \
  FIELD_HANDLE (mleader, 4, 0)

DWG_OBJECT (ASSOCFDMLEADERACTIONBODY)
  HANDLE_UNKNOWN_BITS;
  AcDbAssocFdMLeaderActionBody_fields;
DWG_OBJECT_END

// no fields of its own
DWG_OBJECT (ASSOCBENDIDACTIONBODY)
  HANDLE_UNKNOWN_BITS;
  AcDbAssocFdMLeaderActionBody_fields;
DWG_OBJECT_END

// no fields of its own
DWG_OBJECT (ASSOCBENDNODEACTIONBODY)
  HANDLE_UNKNOWN_BITS;
  AcDbAssocFdMLeaderActionBody_fields;
DWG_OBJECT_END

#define AcDbAssocRefTableActionBody_fields                                    \
  AcDbAssocActionBody_fields;                                                 \
  SUBCLASS (AcDbAssocRefTableActionBody);                                     \
  FIELD_BS (class_version, 70);                                               \
  FIELD_T (name, 1);                                                          \
  START_OBJECT_HANDLE_STREAM;                                                 \
  FIELD_HANDLE (table, 4, 330)

DWG_OBJECT (ASSOCREFTABLEACTIONBODY)
  HANDLE_UNKNOWN_BITS;
  AcDbAssocRefTableActionBody_fields;
DWG_OBJECT_END

// no fields of its own
DWG_OBJECT (ASSOCBENDTABLEACTIONBODY)
  HANDLE_UNKNOWN_BITS;
  AcDbAssocRefTableActionBody_fields;
DWG_OBJECT_END

// no fields of its own
DWG_OBJECT (ASSOCPARTSLISTACTIONBODY)
  HANDLE_UNKNOWN_BITS;
  AcDbAssocRefTableActionBody_fields;
DWG_OBJECT_END

#endif /* DEBUG_CLASSES || IS_FREE */

/* The SY_MAPPINGS of the NOD. Not as ACIDMAPPINGS */
DWG_OBJECT (SYNERGYMAPPINGS)
  SUBCLASS (AcDbSynergyMappings);
  FIELD_BL (num_sheet_mappings, 90);
  REPEAT (num_sheet_mappings, sheet_mappings, Dwg_SYNERGYMAPPINGS_sheet)
  REPEAT_BLOCK
      SUB_FIELD_BL (sheet_mappings[rcount1], idw_sheet_id, 90);
      SUB_FIELD_HANDLE (sheet_mappings[rcount1], layout_id, 4, 330);
      SUB_FIELD_BL (sheet_mappings[rcount1], num_view_mappings, 90);
      REPEAT2 (sheet_mappings[rcount1].num_view_mappings, sheet_mappings[rcount1].view_mappings, Dwg_SYNERGYMAPPINGS_view)
      REPEAT_BLOCK
          MODELDOC_ASSOC_SUB_ID64 (sheet_mappings[rcount1].view_mappings[rcount2], idw_view_id);
          SUB_FIELD_HANDLE (sheet_mappings[rcount1].view_mappings[rcount2], viewport_id, 4, 330);
          SUB_FIELD_HANDLE (sheet_mappings[rcount1].view_mappings[rcount2], view_rep_id, 4, 330);
          SET_PARENT_OBJ (sheet_mappings[rcount1].view_mappings[rcount2]);
      END_REPEAT_BLOCK
      END_REPEAT (sheet_mappings[rcount1].view_mappings);
      SET_PARENT_OBJ (sheet_mappings[rcount1]);
  END_REPEAT_BLOCK
  END_REPEAT (sheet_mappings);
  FIELD_BL (num_layer_mappings, 90);
  REPEAT (num_layer_mappings, layer_mappings, Dwg_SYNERGYMAPPINGS_layer)
  REPEAT_BLOCK
      SUB_FIELD_BS (layer_mappings[rcount1], key, 90);
      SUB_FIELD_HANDLE (layer_mappings[rcount1], layer_id, 4, 330);
      SET_PARENT_OBJ (layer_mappings[rcount1]);
  END_REPEAT_BLOCK
  END_REPEAT (layer_mappings);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

/* The SY_NOTETEMPLATEDATA of the NOD */
DWG_OBJECT (NOTETEMPLATEDATA)
  SUBCLASS (AcDbNoteTemplateData);
  FIELD_BL (unknown_28, 90);
  FIELD_BL (num_templates, 90);
  REPEAT (num_templates, templates, Dwg_NOTETEMPLATEDATA_template)
  REPEAT_BLOCK
      SUB_FIELD_HANDLE (templates[rcount1], key, 4, 330);
      SUB_FIELD_BL (templates[rcount1], num_groups, 90);
      REPEAT2 (templates[rcount1].num_groups, templates[rcount1].groups, Dwg_NOTETEMPLATEDATA_group)
      REPEAT_BLOCK
          SUB_FIELD_BL (templates[rcount1].groups[rcount2], key, 90);
          SUB_FIELD_BL (templates[rcount1].groups[rcount2], num_texts, 90);
          REPEAT3 (templates[rcount1].groups[rcount2].num_texts, templates[rcount1].groups[rcount2].texts, Dwg_NOTETEMPLATEDATA_text)
          REPEAT_BLOCK
              SUB_FIELD_BL (templates[rcount1].groups[rcount2].texts[rcount3], template_type, 90);
              SUB_FIELD_T (templates[rcount1].groups[rcount2].texts[rcount3], text, 1);
              SET_PARENT_OBJ (templates[rcount1].groups[rcount2].texts[rcount3]);
          END_REPEAT_BLOCK
          END_REPEAT (templates[rcount1].groups[rcount2].texts);
          SET_PARENT_OBJ (templates[rcount1].groups[rcount2]);
      END_REPEAT_BLOCK
      END_REPEAT (templates[rcount1].groups);
      SET_PARENT_OBJ (templates[rcount1]);
  END_REPEAT_BLOCK
  END_REPEAT (templates);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

/* The SY_REDIRECTIONSSTREAM of the NOD. The DXF has the length of the text
   as 90 before, and the text in chunks of 127 chars. */
DWG_OBJECT (REDIRECTIONSSTREAM)
  SUBCLASS (AcDbRedirectionsStream);
  FIELD_BS (class_version, 70);
  FIELD_T (text, 1);
  FIELD_B (flag, 290);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

/* The SY_REFERENCEDATA of the NOD */
DWG_OBJECT (REFERENCEDATA)
  SUBCLASS (AcDbReferenceData);
  FIELD_T (name, 1);
  FIELD_BLL (value, 160);
  FIELD_BLL (num_tables, 160);
  REPEAT (num_tables, tables, Dwg_REFERENCEDATA_table)
  REPEAT_BLOCK
      SUB_FIELD_T (tables[rcount1], key, 1);
      SUB_FIELD_BLL (tables[rcount1], num_rows, 160);
      REPEAT2 (tables[rcount1].num_rows, tables[rcount1].rows, Dwg_REFERENCEDATA_row)
      REPEAT_BLOCK
          SUB_FIELD_T (tables[rcount1].rows[rcount2], text1, 1);
          SUB_FIELD_T (tables[rcount1].rows[rcount2], text2, 1);
          SUB_FIELD_T (tables[rcount1].rows[rcount2], text3, 1);
          SET_PARENT_OBJ (tables[rcount1].rows[rcount2]);
      END_REPEAT_BLOCK
      END_REPEAT (tables[rcount1].rows);
      SET_PARENT_OBJ (tables[rcount1]);
  END_REPEAT_BLOCK
  END_REPEAT (tables);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// without any data
DWG_OBJECT (FUSIONBULLETIN)
  SUBCLASS (AcDbFusionBulletin);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// without any data
DWG_OBJECT (SYNERGYBULLETIN)
  SUBCLASS (AcDbSynergyBulletin);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

#if defined (DEBUG_CLASSES) || defined (IS_FREE)

/* The view rep of AcModelDocObj, with its entities and the holders of the
   pers subent ids. */

// the parts which are not yet known
#ifdef IS_DECODER
#  define VIEWREP_UNKNOWN(what)                                               \
    {                                                                         \
      LOG_ERROR ("%s: " what " not yet supported", SAFEDXFNAME);              \
      return DWG_ERR_NOTYETSUPPORTED;                                         \
    }
#  define VIEWREP_UNKNOWN_REST(what)                                          \
    LOG_WARN ("%s: TODO " what, SAFEDXFNAME);                                 \
    error |= DWG_ERR_NOTYETSUPPORTED
#else
#  define VIEWREP_UNKNOWN(what)
#  define VIEWREP_UNKNOWN_REST(what)
#endif

// an occurrence path, a list of 64bit ids: before r2010 as high and low
// parts
#ifdef IS_DECODER
#  define VIEWREP_OCCPATH_R2007(o)                                            \
    if (_obj->o.num_occ_path)                                                 \
      {                                                                       \
        if ((int64_t)_obj->o.num_occ_path * 4 > AVAIL_BITS (dat))             \
          {                                                                   \
            LOG_ERROR ("Invalid %s.num_occ_path %lu", SAFEDXFNAME,            \
                       (unsigned long)_obj->o.num_occ_path);                  \
            _obj->o.num_occ_path = 0;                                         \
            return DWG_ERR_VALUEOUTOFBOUNDS;                                  \
          }                                                                   \
        _obj->o.occ_path = (BITCODE_BLL *)calloc (_obj->o.num_occ_path,       \
                                                  sizeof (BITCODE_BLL));      \
        if (!_obj->o.occ_path)                                                \
          return DWG_ERR_OUTOFMEM;                                            \
        for (vcount = 0; vcount < _obj->o.num_occ_path; vcount++)             \
          {                                                                   \
            _obj->o.occ_path[vcount] = (BITCODE_BLL)bit_read_BL (dat) << 32;  \
            _obj->o.occ_path[vcount] |= (BITCODE_BLL)bit_read_BL (dat);       \
            LOG_TRACE ("occ_path[%u]: " FORMAT_BLL " [2BL 91,92]\n",          \
                       (unsigned)vcount, _obj->o.occ_path[vcount]);           \
          }                                                                   \
      }
#elif defined(IS_ENCODER)
#  define VIEWREP_OCCPATH_R2007(o)                                            \
    if (_obj->o.occ_path)                                                     \
      {                                                                       \
        for (vcount = 0; vcount < _obj->o.num_occ_path; vcount++)             \
          {                                                                   \
            bit_write_BL (dat, (BITCODE_BL)(_obj->o.occ_path[vcount] >> 32)); \
            bit_write_BL (dat, (BITCODE_BL)(_obj->o.occ_path[vcount]          \
                                            & 0xffffffff));                   \
          }                                                                   \
      }
#else
#  define VIEWREP_OCCPATH_R2007(o)                                            \
    SUB_FIELD_VECTOR (o, occ_path, BLL, num_occ_path, 160)
#endif
#define VIEWREP_OCCPATH(o)                                                    \
  SUB_FIELD_BL (o, num_occ_path, 90);                                         \
  PRE (R_2010b) { VIEWREP_OCCPATH_R2007 (o); }                                \
  LATER_VERSIONS { SUB_FIELD_VECTOR (o, occ_path, BLL, num_occ_path, 160); }

#define vr_body body_instance_reps[rcount1]
#define vr_feat vr_body.feature_reps[rcount2]
#define vr_edge vr_feat.edge_reps[rcount3]

// dxfname: ACDBVIEWREP
// The handles are in the order of the filer, in between the data, as in the
// DXF: so only since r2007. The full curve of an edge rep, the logical of
// the class_version 0 and the object of a compound object id are not yet
// known.
DWG_OBJECT (VIEWREP)
  SUBCLASS (AcDbViewRep);
  FIELD_BS (class_version, 90); // 0 or 1
  FIELD_BL (view_type, 90);
  FIELD_BL (inherit_view_style, 90);
  FIELD_BL (reference_edge_line_type, 90);
  FIELD_BL (automatic_scale, 90);
  FIELD_T (label, 1);
  FIELD_BL (dpi_resolution_type, 90);
  FIELD_BL (projection_type, 90);
  FIELD_T (design_view, 1);
  MODELDOC_ID64 (inventor_drawing_view_id);
  FIELD_B (has_logical, 290);
  if (FIELD_VALUE (has_logical))
    {
      // AcDbViewRepLogical
      if (FIELD_VALUE (class_version) < 1)
        {
          VIEWREP_UNKNOWN ("logical of class_version 0");
        }
      FIELD_BL (num_body_instance_reps, 90);
      REPEAT (num_body_instance_reps, body_instance_reps,
              Dwg_VIEWREP_bodyinstancerep)
      REPEAT_BLOCK
          MODELDOC_ASSOC_SUB_ID64 (vr_body, id);
          VIEWREPMODELSPACE_GUID (vr_body, guid);
          SUB_FIELD_RC (vr_body, flags, 280);
          SUB_FIELD_VECTOR_N (vr_body, transform, BD, 16, 40);
          VIEWREP_OCCPATH (vr_body);
          SUB_FIELD_BL (vr_body, num_feature_reps, 90);
          REPEAT2 (vr_body.num_feature_reps, vr_body.feature_reps,
                   Dwg_VIEWREP_featurerep)
          REPEAT_BLOCK
              SUB_FIELD_BL (vr_feat, id, 90);
              SUB_FIELD_BL (vr_feat, num_edge_reps, 90);
              REPEAT3 (vr_feat.num_edge_reps, vr_feat.edge_reps,
                       Dwg_VIEWREP_edgerep)
              REPEAT_BLOCK
                  SUB_FIELD_BL (vr_edge, id, 90);
                  SUB_FIELD_BL (vr_edge, edge_type, 90);
                  SUB_FIELD_BL (vr_edge, num_view_entities, 90);
                  REPEAT4 (vr_edge.num_view_entities, vr_edge.view_entities,
                           Dwg_VIEWREP_edgeentity)
                  REPEAT_BLOCK
                      SUB_FIELD_HANDLE (vr_edge.view_entities[rcount4],
                                        entity, 4, 330);
                      SUB_FIELD_B (vr_edge.view_entities[rcount4], flag,
                                   290);
                      SET_PARENT (vr_edge.view_entities[rcount4],
                                  &_obj->vr_edge);
                  END_REPEAT_BLOCK
                  END_REPEAT (vr_edge.view_entities)
                  SUB_FIELD_BL (vr_edge, edge_feature_type, 90);
                  SUB_FIELD_B (vr_edge, has_full_edge_curve, 290);
                  if (_obj->vr_edge.has_full_edge_curve)
                    {
                      VIEWREP_UNKNOWN ("full edge curve");
                    }
                  SUB_FIELD_B (vr_edge, has_thread_info, 290);
                  if (_obj->vr_edge.has_thread_info)
                    {
                      // ThreadInfo
                      SUB_FIELD_BL (vr_edge, thread_id, 90);
                      SUB_FIELD_BL (vr_edge, num_thread_pairs, 90);
                      REPEAT4 (vr_edge.num_thread_pairs, vr_edge.thread_pairs,
                               Dwg_VIEWREP_threadpair)
                      REPEAT_BLOCK
                          SUB_FIELD_BL (vr_edge.thread_pairs[rcount4], first,
                                        90);
                          SUB_FIELD_BL (vr_edge.thread_pairs[rcount4], second,
                                        90);
                          SET_PARENT (vr_edge.thread_pairs[rcount4],
                                      &_obj->vr_edge);
                      END_REPEAT_BLOCK
                      END_REPEAT (vr_edge.thread_pairs)
                      SUB_FIELD_3BD (vr_edge, thread_point, 10);
                      SUB_FIELD_3BD (vr_edge, thread_direction, 10);
                    }
                  SET_PARENT (vr_edge, &_obj->vr_feat);
              END_REPEAT_BLOCK
              END_REPEAT (vr_feat.edge_reps)
              SET_PARENT (vr_feat, &_obj->vr_body);
          END_REPEAT_BLOCK
          END_REPEAT (vr_body.feature_reps)
          SET_PARENT_OBJ (vr_body);
      END_REPEAT_BLOCK
      END_REPEAT (body_instance_reps)
    }
  FIELD_HANDLE (view_block_reference, 4, 330);
  FIELD_HANDLE (view_border_id, 4, 330);
  FIELD_HANDLE (source_id, 5, 340);
  FIELD_HANDLE (orientation_id, 3, 360);
  FIELD_HANDLE (orientation_def_id, 3, 360);
  FIELD_HANDLE (image_entity_id, 4, 330);
  FIELD_HANDLE (image_viewport_id, 4, 330);
  FIELD_2RD (local_view_base_point, 10);
  FIELD_BD (local_rotation_angle, 40);
  if (FIELD_VALUE (class_version) >= 1)
    {
      FIELD_HANDLE (sel_set_obj_id, 5, 340);
      FIELD_B (has_sketch_manager, 290);
      if (FIELD_VALUE (has_sketch_manager))
        {
          // AcRxSketchManager
          FIELD_BS (last_sketch_tag, 70);
          FIELD_HANDLE (sketch_owning_view_rep, 4, 330);
          FIELD_HANDLE (sketch_block_reference, 4, 330);
          FIELD_BL (num_sketches, 90);
          REPEAT (num_sketches, sketches, Dwg_VIEWREP_sketch)
          REPEAT_BLOCK
              SUB_FIELD_T (sketches[rcount1], classname, 1);
              SUB_FIELD_BS (sketches[rcount1], sketch_tag, 70);
              // the AcRxSymbolSketch children: AcRxSectionSketch and
              // AcRxDetailSketch
              if (_obj->sketches[rcount1].classname
                  && !bit_eq_T (_obj->sketches[rcount1].classname,
                                "AcRxFreeSketch"))
                {
                  SUB_FIELD_HANDLE (sketches[rcount1], symbol_obj_id, 4,
                                    330);
                  SUB_FIELD_HANDLE (sketches[rcount1], child_view_id, 4,
                                    330);
                  SUB_FIELD_HANDLE (sketches[rcount1], definition_entity_id,
                                    4, 330);
                }
              SET_PARENT_OBJ (sketches[rcount1]);
          END_REPEAT_BLOCK
          END_REPEAT (sketches)
        }
      FIELD_BL (num_cut_definitions, 90);
      HANDLE_VECTOR (cut_definitions, num_cut_definitions, 3, 360);
      FIELD_B (has_body_manager, 290);
      if (FIELD_VALUE (has_body_manager))
        {
          // AcDbViewRepBodyManager
          FIELD_HANDLE (body_manager_id, 4, 330);
          FIELD_BL (num_bodies, 90);
          REPEAT (num_bodies, bodies, Dwg_VIEWREP_bodyref)
          REPEAT_BLOCK
              MODELDOC_ASSOC_SUB_ID64 (bodies[rcount1], id);
              SUB_FIELD_HANDLE (bodies[rcount1], ref, 4, 330);
              SET_PARENT_OBJ (bodies[rcount1]);
          END_REPEAT_BLOCK
          END_REPEAT (bodies)
          FIELD_BL (num_body_overrides, 90);
          REPEAT (num_body_overrides, body_overrides,
                  Dwg_VIEWREP_bodyoverride)
          REPEAT_BLOCK
              MODELDOC_ASSOC_SUB_ID64 (body_overrides[rcount1], id);
              SUB_FIELD_BL (body_overrides[rcount1], flags, 90);
              VIEWREP_OCCPATH (body_overrides[rcount1]);
              // AcDbCompoundObjectId
              SUB_FIELD_B (body_overrides[rcount1], has_object, 290);
              if (_obj->body_overrides[rcount1].has_object)
                {
                  VIEWREP_UNKNOWN ("compound object id");
                }
              SET_PARENT_OBJ (body_overrides[rcount1]);
          END_REPEAT_BLOCK
          END_REPEAT (body_overrides)
        }
      FIELD_HANDLE (view_style_id, 5, 340);
    }
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

#undef vr_body
#undef vr_feat
#undef vr_edge

#endif /* DEBUG_CLASSES || IS_FREE */

/* The assoc classes of AeccvBase.dbx, AeccLand.dbx and AeccRoadway.dbx.
   Their readers call the one of the core class, then read the version of the
   vertical (DXF 170) and the fields of the class. Their DXF has only the
   subclass markers and the version, not the fields of the class. */
DWG_OBJECT (AECC_ASSOC_ACTION)
  AcDbAssocAction_fields;
  SUBCLASS (AeccDbAssocAction);
  FIELD_BS (c3d_version, 170);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (AECC_ASSOC_DEPENDENCY)
  AcDbAssocDependency_fields;
  SUBCLASS (AeccDbAssocDependency);
  FIELD_BS (c3d_version, 170);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (AECC_ASSOC_DEPENDENCY_BODY)
  SUBCLASS (AcDbAssocDependencyBody);
  FIELD_BS (adb_version, 90); // always 1
  SUBCLASS (AeccDbAssocDependencyBody);
  FIELD_BS (c3d_version, 170);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccRoadway.dbx: a soft pointer to the intersection
DWG_OBJECT (AECC_ASSOC_INTERSECTION_ACTION_BODY)
  AcDbAssocActionBody_fields;
  SUBCLASS (AeccDbAssocActionBody);
  FIELD_BS (c3d_version, 170);
  SUBCLASS (AeccDbAssocIntersection);
  FIELD_HANDLE (intersection, 5, 0);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccLand.dbx: three groups of three values and a flag
DWG_OBJECT (AECC_ASSOC_PVILOCKING_ALIGNALIGNINTER_ACTION_BODY)
  AcDbAssocActionBody_fields;
  SUBCLASS (AeccDbAssocActionBody);
  FIELD_BS (c3d_version, 170);
  SUBCLASS (AeccDbAssocPviLocking);
  FIELD_HANDLE (profile, 5, 0);
  FIELD_HANDLE (intersection, 5, 0);
  FIELD_B (unknown_28, 0);
  FIELD_B (unknown_29, 0);
  SUBCLASS (AeccDbAssocPviLockingAlignAlignInter);
  FIELD_HANDLE (alignment, 5, 0);
  FIELD_HANDLE (alignment_profile, 5, 0);
  FIELD_BL (unknown_88, 0);
  FIELD_BL (unknown_8c, 0);
  FIELD_BL (unknown_90, 0);
  FIELD_B (unknown_94, 0);
  FIELD_BL (unknown_98, 0);
  FIELD_BL (unknown_9c, 0);
  FIELD_BL (unknown_a0, 0);
  FIELD_B (unknown_a4, 0);
  FIELD_BL (unknown_a8, 0);
  FIELD_BL (unknown_ac, 0);
  FIELD_BL (unknown_b0, 0);
  FIELD_B (unknown_b4, 0);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// dxfname: ACDBVIEWREPBLOCKREFERENCE
// An AcDbBlockReference, with the layout of an INSERT, and the viewport of
// its view rep as last handle, the owner_viewport_id. As the
// ACIDBLOCKREFERENCE.
DWG_ENTITY (VIEWREPBLOCKREFERENCE)
  #include "insert.spec"
  SUBCLASS (AcDbViewRepBlockReference);
  SINCE (R_13b1) {
    FIELD_HANDLE (viewport, 4, 330);
  }
DWG_ENTITY_END

// the abstract parent of the SECTIONLINE and DETAILBOUNDARY. Its handles
// are symbol_style_id and owning_view_rep.
#define AcDbViewSymbol_fields                                                 \
  SUBCLASS (AcDbViewSymbol)                                                   \
  FIELD_BS (vs_class_version, 70);                                            \
  DXF { FIELD_HANDLE (symbol_style_id, 5, 340); }                             \
  FIELD_BD (scale, 40);                                                       \
  DXF { FIELD_HANDLE (owning_view_rep, 4, 330); }                             \
  FIELD_BS (sketch_tag, 70)

// AcDbSectionSymbol, with an AcDbSectionLineVertexData per section point
DWG_ENTITY (SECTIONLINE)
  AcDbViewSymbol_fields;
  SUBCLASS (AcDbSectionSymbol);
  FIELD_BS (class_version, 70);
  FIELD_BL (flags, 90); // 1: half section, 2: view direction left
  FIELD_BL (unknown_54, 90);
  FIELD_BL (num_section_points, 90);
  REPEAT (num_section_points, section_points, Dwg_SECTIONLINE_vertex)
  REPEAT_BLOCK
      SUB_FIELD_3BD (section_points[rcount1], position, 10);
      SUB_FIELD_BD (section_points[rcount1], bulge, 40);
      SUB_FIELD_T (section_points[rcount1], label, 1);
      SUB_FIELD_3BD (section_points[rcount1], label_offset, 11);
      SUB_FIELD_RC (section_points[rcount1], flags, 280);
      SET_PARENT_OBJ (section_points[rcount1]);
  END_REPEAT_BLOCK
  END_REPEAT (section_points);
  COMMON_ENTITY_HANDLE_DATA;
#ifndef IS_DXF
  FIELD_HANDLE (symbol_style_id, 5, 340);
  FIELD_HANDLE (owning_view_rep, 4, 330);
#endif
DWG_ENTITY_END

// AcDbDetailSymbol, with an AcDbSymbolVertexData per vertex
DWG_ENTITY (DETAILBOUNDARY)
  AcDbViewSymbol_fields;
  SUBCLASS (AcDbDetailSymbol);
  FIELD_BS (class_version, 70); // 0 or 1
  FIELD_RC (model_edge_type, 280);
  FIELD_RC (boundary_type, 280);
  FIELD_3BD (origin, 10);
  FIELD_2RD (boundary_size, 10);
  FIELD_T (identifier, 1);
  FIELD_BL (overridden_properties, 90);
  FIELD_3BD (model_edge_origin, 10);
  FIELD_BD (detail_view_scale, 40);
  FIELD_BD (owning_view_scale, 40);
  FIELD_3BD (unknown_50, 10);
  FIELD_3BD (model_edge_direction, 10);
  if (FIELD_VALUE (class_version) >= 1)
    {
      FIELD_BL (num_vertices, 90);
      REPEAT (num_vertices, vertices, Dwg_DETAILBOUNDARY_vertex)
      REPEAT_BLOCK
          SUB_FIELD_3BD (vertices[rcount1], position, 10);
          SUB_FIELD_BD (vertices[rcount1], bulge, 40);
          SET_PARENT_OBJ (vertices[rcount1]);
      END_REPEAT_BLOCK
      END_REPEAT (vertices);
    }
  COMMON_ENTITY_HANDLE_DATA;
#ifndef IS_DXF
  FIELD_HANDLE (symbol_style_id, 5, 340);
  FIELD_HANDLE (owning_view_rep, 4, 330);
#endif
DWG_ENTITY_END

#if defined (DEBUG_CLASSES) || defined (IS_FREE)

// dxfname: ACDBASSOCVIEWREPPROVISIONALPERSSUBENTIDMANAGER
// An entity. As the ASSOCINVENTORPERSSUBENTIDMANAGER, and an
// AcDbRevisionGuid, which is unchecked.
DWG_ENTITY (ASSOCVIEWREPPROVISIONALPERSSUBENTIDMANAGER)
  SUBCLASS (AcDbAssocViewRepProvisionalPersSubentIdManager);
  FIELD_BS (class_version, 90);
#ifdef IS_DXF
  FIELD_HANDLE (ref, 4, 330);
#endif
  MODELDOC_ID64 (id);
  FIELD_BL (revision_guid_data1, 90);
  FIELD_BS (revision_guid_data2, 70);
  FIELD_BS (revision_guid_data3, 70);
  FIELD_VECTOR_INL (revision_guid_data4, RC, 8, 280);
  COMMON_ENTITY_HANDLE_DATA;
#ifndef IS_DXF
  FIELD_HANDLE (ref, 4, 330);
#endif
DWG_ENTITY_END

// dxfname: ACDBASSOCPROJECTEDENTITYPERSSUBENTIDHOLDER
// The sources are not yet known: an id, an AcDbCompoundObjectId, an
// AcDbRevisionGuid and an optional matrix each. Also not the trailing graph
// of the pers subent ids. The AcDbRevisionGuid is unchecked.
DWG_ENTITY (ASSOCPROJECTEDENTITYPERSSUBENTIDHOLDER)
  SUBCLASS (AcDbAssocProjectedEntityPersSubentIdHolder);
  FIELD_BS (class_version, 90); // 0 or 1
  FIELD_BL (num_sources, 90);
  if (FIELD_VALUE (num_sources))
    {
      VIEWREP_UNKNOWN_REST ("sources");
    }
  else
    {
      FIELD_BL (current_source_id, 90);
      DXF { FIELD_HANDLE (projection_provider, 4, 330); }
      FIELD_BL (revision_guid_data1, 90);
      FIELD_BS (revision_guid_data2, 70);
      FIELD_BS (revision_guid_data3, 70);
      FIELD_VECTOR_INL (revision_guid_data4, RC, 8, 280);
      FIELD_B (has_transform3d, 290);
      if (FIELD_VALUE (has_transform3d))
        {
          FIELD_VECTOR_N (transform3d, BD, 16, 40);
        }
      FIELD_B (has_transform, 290);
      if (FIELD_VALUE (has_transform))
        {
          FIELD_VECTOR_N (transform, BD, 16, 40);
        }
      VIEWREP_UNKNOWN_REST ("pers_subent_id_table");
    }
  COMMON_ENTITY_HANDLE_DATA;
#ifndef IS_DXF
  FIELD_HANDLE (projection_provider, 4, 330);
#endif
DWG_ENTITY_END

// dxfname: ACDBASSOCEXTERNALPERSSUBENTIDHOLDER
// The trailing AcDbAssocSubentIdTable, a graph, is not yet known. The
// AcDbRevisionGuid is unchecked.
DWG_ENTITY (ASSOCEXTERNALPERSSUBENTIDHOLDER)
  SUBCLASS (AcDbAssocExternalPersSubentIdHolder);
  FIELD_BS (class_version, 90);
  DXF { FIELD_HANDLE (manager, 3, 360); }
  FIELD_BL (revision_guid_data1, 90);
  FIELD_BS (revision_guid_data2, 70);
  FIELD_BS (revision_guid_data3, 70);
  FIELD_VECTOR_INL (revision_guid_data4, RC, 8, 280);
  FIELD_B (has_transform, 290);
  if (FIELD_VALUE (has_transform))
    {
      FIELD_VECTOR_N (transform, BD, 16, 40);
    }
  VIEWREP_UNKNOWN_REST ("subent_id_table");
  COMMON_ENTITY_HANDLE_DATA;
#ifndef IS_DXF
  FIELD_HANDLE (manager, 3, 360);
#endif
DWG_ENTITY_END

#undef VIEWREP_UNKNOWN
#undef VIEWREP_UNKNOWN_REST
#undef VIEWREP_OCCPATH
#undef VIEWREP_OCCPATH_R2007

#endif

/* AcDbBPTColumnData and AcDbBPTRowData values: an AcDbEvalVariant with only
   the types 1 (string), 40 (double), 70 (int16) and 90 (int32), others
   without value. In the DXF the type has 170, the value 300, 140, 171 or
   90. The field names are passed separately, so that the two values of a
   column get distinct JSON keys. */
#define BPT_EvalVariant(o, code, text, bd, bs, bl)                            \
  DXF { VALUE_BSd ((BITCODE_BSd)FIELD_VALUE (o.code), 170); }                 \
  else { SUB_FIELD_BSd (o, code, 170); }                                      \
  switch (FIELD_VALUE (o.code))                                               \
    {                                                                         \
    case 1:                                                                   \
      SUB_FIELD_T (o, text, 300);                                             \
      break;                                                                  \
    case 40:                                                                  \
      SUB_FIELD_BD (o, bd, 140);                                              \
      break;                                                                  \
    case 70:                                                                  \
      SUB_FIELD_BS (o, bs, 171);                                              \
      break;                                                                  \
    case 90:                                                                  \
      SUB_FIELD_BL (o, bl, 90);                                               \
      break;                                                                  \
    default:                                                                  \
      break;                                                                  \
    }

// with its columns and rows
DWG_OBJECT (BLOCKPROPERTIESTABLE)
  HANDLE_UNKNOWN_BITS;
  AcDbBlock1PtParameter_fields; // lgtm[cpp/use-after-free] codeql[cpp/use-after-free]
  SUBCLASS (AcDbBlockPropertiesTable)
  FIELD_BL (class_version, 90); /* 2 */
  VALUEOUTOFBOUNDS (class_version, 10);
  if (FIELD_VALUE (class_version) > 1)
    {
      FIELD_T (table_name, 300);
      FIELD_T (table_desc, 301);
    }
  FIELD_BL (num_cols, 91);
  REPEAT (num_cols, cols, Dwg_BLOCKPROPERTIESTABLE_column)
  REPEAT_BLOCK
    SUB_FIELD_HANDLE (cols[rcount1], param, 5, 340);
    SUB_FIELD_BS (cols[rcount1], param_id, 170);
    if (FIELD_VALUE (class_version))
      {
        SUB_FIELD_BSd (cols[rcount1], key_value, 171);
      }
    SUB_FIELD_T (cols[rcount1], connection, 300);
    SUB_FIELD_T (cols[rcount1], prop_name, 301);
    SUB_FIELD_BL (cols[rcount1], nodeid, 90);
    BPT_EvalVariant (cols[rcount1], default_value.code, default_value.u.text,
                     default_value.u.bd, default_value.u.bs,
                     default_value.u.bl);
    BPT_EvalVariant (cols[rcount1], unmatched_value.code,
                     unmatched_value.u.text, unmatched_value.u.bd,
                     unmatched_value.u.bs, unmatched_value.u.bl);
    SUB_FIELD_B (cols[rcount1], constant, 290);
    SUB_FIELD_B (cols[rcount1], editable, 291);
    SUB_FIELD_B (cols[rcount1], removable, 292);
    SUB_FIELD_B (cols[rcount1], is_angular, 293);
    SUB_FIELD_B (cols[rcount1], is_attribute, 294);
    SUB_FIELD_T (cols[rcount1], format, 302);
    SUB_FIELD_HANDLE (cols[rcount1], custom_properties, 3, 340);
    SET_PARENT_OBJ (cols[rcount1]);
  END_REPEAT_BLOCK
  END_REPEAT (cols)
  FIELD_BL (num_rows, 92);
  REPEAT (num_rows, rows, Dwg_BLOCKPROPERTIESTABLE_row)
  REPEAT_BLOCK
    SUB_FIELD_BL (rows[rcount1], id, 90);
    // one value per column
    REPEAT2 (num_cols, rows[rcount1].values, Dwg_EvalVariant)
    REPEAT_BLOCK
      BPT_EvalVariant (rows[rcount1].values[rcount2], code, u.text, u.bd,
                       u.bs, u.bl);
    END_REPEAT_BLOCK
    END_REPEAT (rows[rcount1].values)
    SET_PARENT_OBJ (rows[rcount1]);
  END_REPEAT_BLOCK
  END_REPEAT (rows)
  FIELD_BL (next_row_id, 93);
  FIELD_B (must_match, 290);
  FIELD_B (runtime_params_only, 291);
  FIELD_B (disabled_in_editor, 292);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

#undef BPT_EvalVariant

// No own fields, as AcDbImpBlockPropertiesTableGrip in acdb23.dll
DWG_OBJECT (BLOCKPROPERTIESTABLEGRIP)
  HANDLE_UNKNOWN_BITS;
  AcDbBlockGrip_fields;
  SUBCLASS (AcDbBlockPropertiesTableGrip)
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// not enough coverage
DWG_OBJECT (BLOCKUSERPARAMETER)
  HANDLE_UNKNOWN_BITS;
  AcDbBlock1PtParameter_fields; // lgtm[cpp/use-after-free] codeql[cpp/use-after-free]
  SUBCLASS (AcDbBlockUserParameter)
  FIELD_BS (flag, 90);
  FIELD_HANDLE (assocvariable, 5, 330);
  FIELD_T (expr, 301);
  //FIELD_T (name, 302);
  //FIELD_T (desc, 303);
  AcDbEvalVariant_fields (value); // lgtm[cpp/use-after-free] codeql[cpp/use-after-free]
  FIELD_BS (type, 170);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (BLOCKXYGRIP)
  HANDLE_UNKNOWN_BITS;
  AcDbBlockGrip_fields; // lgtm[cpp/use-after-free] codeql[cpp/use-after-free]
  SUBCLASS (AcDbBlockXYGrip)
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

//DWG_OBJECT (PARTIAL_VIEWING_FILTER)
//  SUBCLASS (AcDbFilter)
//  START_OBJECT_HANDLE_STREAM;
//DWG_OBJECT_END

// no DXF fields, hence no DXF coverage
DWG_OBJECT (PARTIAL_VIEWING_INDEX)
  FIELD_BL (num_entries, 0);
  if (FIELD_VALUE (num_entries))
    FIELD_B (has_entries, 0);
  REPEAT (num_entries, entries, Dwg_PARTIAL_VIEWING_INDEX_Entry)
  REPEAT_BLOCK
    SUB_FIELD_3BD (entries[rcount1], extents_min, 0);
    SUB_FIELD_3BD (entries[rcount1], extents_max, 0);
    SUB_FIELD_HANDLE (entries[rcount1], object, 5, 0);
    SET_PARENT_OBJ (entries[rcount1]);
  END_REPEAT_BLOCK
  END_REPEAT (entries)
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// (varies) UNSTABLE
// The pointrefs are embedded AcDbBreakPointRef. In the DWG their ids are in
// the handle stream after the dimref.
DWG_OBJECT (BREAKDATA)
  SUBCLASS (AcDbBreakData)
  FIELD_BS (flag, 70);
  DXF { FIELD_HANDLE (dimref, 4, 330); }
  FIELD_BL (num_pointrefs, 90);
  REPEAT (num_pointrefs, pointrefs, Dwg_BREAKDATA_pointref)
  REPEAT_BLOCK
      DXF { SUBCLASS (AcDbBreakPointRef) }
      SUB_FIELD_BL (pointrefs[rcount1], class_version, 0);
      SUB_FIELD_BL (pointrefs[rcount1], minor_version, 0);
      SUB_FIELD_BS (pointrefs[rcount1], point_type, 71);
      SUB_FIELD_BS (pointrefs[rcount1], unknown72, 72);
      SUB_FIELD_BLd (pointrefs[rcount1], line_index, 91);
      SUB_FIELD_3BD (pointrefs[rcount1], break_point, 10);
      SUB_FIELD_3BD (pointrefs[rcount1], break_point2, 11);
      SUB_FIELD_BL (pointrefs[rcount1], num_ids, 0);
#if !defined(IS_DECODER) && !defined(IS_ENCODER)
      SUB_FIELD_HANDLE (pointrefs[rcount1], unknown_ref, 4, 0);
      SUB_HANDLE_VECTOR (pointrefs[rcount1], ids, num_ids, 4, 331);
#endif
      if (_obj->pointrefs[rcount1].num_ids)
        {
          SUB_FIELD_BL (pointrefs[rcount1], subent_type, 73);
          SUB_FIELD_BL (pointrefs[rcount1], subent_index, 92);
          SUB_FIELD_BL (pointrefs[rcount1], unknown3, 0);
        }
      SET_PARENT_OBJ (pointrefs[rcount1]);
  END_REPEAT_BLOCK
#if defined(IS_DECODER) || defined(IS_ENCODER)
  START_OBJECT_HANDLE_STREAM;
  FIELD_HANDLE (dimref, 4, 0);
  for (rcount1 = 0; rcount1 < _obj->num_pointrefs; rcount1++)
    {
      SUB_FIELD_HANDLE (pointrefs[rcount1], unknown_ref, 4, 0);
      SUB_HANDLE_VECTOR (pointrefs[rcount1], ids, num_ids, 4, 0);
    }
  END_REPEAT (pointrefs);
#else
  END_REPEAT (pointrefs);
  START_OBJECT_HANDLE_STREAM;
  FIELD_HANDLE (dimref, 4, 0);
#endif
DWG_OBJECT_END

// (varies) UNSTABLE
DWG_OBJECT (BREAKPOINTREF)
  SUBCLASS (AcDbBreakPointRef)
  // as the pointrefs embedded in BREAKDATA, but without their 2 leading BLs
  FIELD_BS (point_type, 71);
  FIELD_BS (unknown72, 72);
  FIELD_BLd (line_index, 91);
  FIELD_3BD (break_point, 10);
  FIELD_3BD (break_point2, 11);
  FIELD_BL (num_ids, 0);
#if !defined(IS_DECODER) && !defined(IS_ENCODER)
  HANDLE_VECTOR (ids, num_ids, 4, 331);
#endif
  if (FIELD_VALUE (num_ids))
    {
      FIELD_BL (subent_type, 73);
      FIELD_BL (subent_index, 92);
      FIELD_BL (unknown3, 0);
    }
  START_OBJECT_HANDLE_STREAM;
#if defined(IS_DECODER) || defined(IS_ENCODER)
  HANDLE_VECTOR (ids, num_ids, 4, 0);
#endif
DWG_OBJECT_END

/* Those undocumented objects are also stored as raw UNKNOWN_OBJ */

#if 0

/* Missing DXF names:
  ARRAY ATTBLOCKREF ATTDYNBLOCKREF BLOCKREF DYNBLOCKREF XREF
  CENTERMARK CENTERLINE
*/

// EXACXREFPANELOBJECT. Class only, as NPOCOLLECTION: num_instances 0 in
// all DWG and DXF samples.
DWG_OBJECT (XREFPANELOBJECT)
  HANDLE_UNKNOWN_BITS;
  SUBCLASS(ExAcXREFPanelObject);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// FIXME Class only, not an object.
DWG_OBJECT (NPOCOLLECTION)
  HANDLE_UNKNOWN_BITS;
  SUBCLASS(AcDbImpNonPersistentObjectsCollection);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// NanoSPDS License Parser (flexlm) or nanoCAD SPDS.
// Probably used by 3rd party extensions or
// AEC/MAP/MECH to mark or protect their objects.
// Entity Wall PtDbWall
// Entity Format mcsDbObjectFormat
// Entity NOTEPOSITION mcsDbObjectNotePosition
// Entity mcsDbObject mcsDbObject
// Entity spdsLevelMark mcsDbObjectLevelMark
// Entity McDbContainer2 McDbContainer2
// Entity spdsRelationMark mcsDbObjectRelationMark
// Entity McDbMarker McDbMarker

DWG_OBJECT (ACDSRECORD)
  HANDLE_UNKNOWN_BITS;
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (ACDSSCHEMA)
  HANDLE_UNKNOWN_BITS;
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

#endif

/* The classes of the verticals, when they are not in plugins. Also in a
   release, as many of them are unstable. */
#ifndef USE_PLUGINS
/* In a release the debugging classes are not used */
#  ifndef DEBUG_CLASSES
GCC46_DIAG_IGNORE (-Wunused-function)
#  endif
/* the AECC classes extend the AEC classes */
#  define AEC_WITH_AECC
#  include "aec.c"
#  include "aecc.c"
#  include "am.c"
#  include "acid.c"
#  ifndef DEBUG_CLASSES
GCC46_DIAG_RESTORE
#  endif
#endif
