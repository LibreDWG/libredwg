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
  UNTIL (R_2007) // r2009, class_version 1 really
    {
      // 1 for r2009, 2 for r2010 (default), 3 for r2013 (same as r2010)
      ENCODER {
        _obj->class_version = 1;
        _obj->scale_vec.x = _obj->scale_vec.y = _obj->scale_vec.z = 1.0;
      }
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
      // TODO compute if downgrading
      FIELD_BD (north_dir_angle_deg, 52);
      FIELD_3BD_1 (scale_vec, 43); // always 1,1,1

      FIELD_T (coord_system_def, 301); // & 303 if too long
      FIELD_T (geo_rss_tag, 302);
      FIELD_BD (unit_scale_horiz, 46); // hor_unit_scale
      FIELD_T (coord_system_datum, 303); //obsolete, ""
      FIELD_T (coord_system_wkt, 304);   //obsolete, ""
    }
  else // r2010+
    {
      IF_ENCODE_FROM_EARLIER {
        _obj->class_version = dat->version >= R_2013 ? 3 : 2;
      }
      FIELD_BL (class_version, 90); // TODO set by dwgversion 2 or 3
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
      // TODO compute if upgrading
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
  VALUEOUTOFBOUNDS (num_geomesh_pts, 50000)
  REPEAT_N (FIELD_VALUE (num_geomesh_pts), geomesh_pts, Dwg_GEODATA_meshpt)
  REPEAT_BLOCK
      SUB_FIELD_2RD (geomesh_pts[rcount1],source_pt, 13);
      SUB_FIELD_2RD (geomesh_pts[rcount1],dest_pt, 14);
  END_REPEAT_BLOCK
  END_REPEAT (geomesh_pts);
  FIELD_BL (num_geomesh_faces, 96);
  VALUEOUTOFBOUNDS (num_geomesh_faces, 50000)
  REPEAT_N (FIELD_VALUE (num_geomesh_faces), geomesh_faces, Dwg_GEODATA_meshface)
  REPEAT_BLOCK
      SUB_FIELD_BL (geomesh_faces[rcount1],face1, 97);
      SUB_FIELD_BL (geomesh_faces[rcount1],face2, 98);
      SUB_FIELD_BL (geomesh_faces[rcount1],face3, 99);
  END_REPEAT_BLOCK
  END_REPEAT (geomesh_faces);

  UNTIL (R_2007) // r2009, class_version 1
    {
      ENCODER {
        _obj->ref_pt2d.x = _obj->ref_pt.y; _obj->ref_pt2d.y = _obj->ref_pt.x;
      }
      DXF { VALUE_TFF ("CIVIL3D_DATA_BEGIN", 3); }
      FIELD_B (has_civil_data, 0); // 1
      FIELD_B (obsolete_false, 292); // 0
      FIELD_2RD (ref_pt2d, 14);     // (y, x)
      FIELD_2RD (ref_pt2d, 15);
      FIELD_BL (unknown1, 93); // always 0
      FIELD_BL (unknown2, 94); // always 0
      FIELD_B (unknown_b, 293); // 0
      FIELD_2RD (zero1, 16);   // always origin (0,0)
      FIELD_2RD (zero2, 17);
      FIELD_B (unknown_b, 0); // 0
      FIELD_BD (north_dir_angle_deg, 54);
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
  VALUEOUTOFBOUNDS (num_clip_verts, 10000)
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
  // as AutoCAD: the bounding box, the tree, but not the binary_data
  VALUE_RD (_obj->maxx_minx.x, 40);
  VALUE_RD (_obj->maxx_minx.y, 40);
  VALUE_RD (_obj->maxy_miny.x, 40);
  VALUE_RD (_obj->maxy_miny.y, 40);
  VALUE_RD (_obj->maxz_minz.x, 40);
  VALUE_RD (_obj->maxz_minz.y, 40);
  FIELD_BL (num_hdls, 90);
  HANDLE_VECTOR (hdls, num_hdls, 5, 330);
  FIELD_BL (tree_size, 90);
  FIELD_BINARY (tree_data, FIELD_VALUE (tree_size), 310);
  VALUE_TFF ("END ACDBSPATIALINDEX BINARY DATA", 1);
#else
  // the bounding box of the index, each axis as (max, min)
  FIELD_2BD (maxx_minx, 0);
  FIELD_2BD (maxy_miny, 0);
  FIELD_2BD (maxz_minz, 0);
  FIELD_BL (tree_size, 90);
  FIELD_BINARY (tree_data, FIELD_VALUE (tree_size), 310);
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
    VALUEOUTOFBOUNDS (num_cols, 5000)
    FIELD_BL (num_rows, 91);
    VALUEOUTOFBOUNDS (num_rows, 5000)
    FIELD_VECTOR (col_widths, BD, num_cols, 142);
    FIELD_VECTOR (row_heights, BD, num_rows, 141);
    FIELD_VALUE (num_cells) = (unsigned long)FIELD_VALUE (num_rows) * FIELD_VALUE (num_cols);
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
            SUB_FIELD_HANDLE0 (cell,text_style, 3, 344);
            // TODO: <r2007 and empty style and shorter than 250, single dxf 1 line
            // else split into mult. text lines
            // R2007+ DXF has the text only in the CELL_VALUE
            SUB_FIELD_T (cell,text_value, (dat->version < R_2007 ? 1 : 0));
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
  SINCE (R_2010b)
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
        FIELD_VALUE (rs.format_string)                                        \
            = (BITCODE_TU)calloc (1, sizeof (DWGCHAR));                       \
    }                                                                         \
    FIELD_TU (rs.format_string, 1);                                           \
  }

// See TABLE and p20.4.101
// Added with r2005. unstable for r2010+
// TABLESTYLE only contains the Table (R24), _Title, _Header and _Data cell style.
DWG_OBJECT (TABLESTYLE)
  HANDLE_UNKNOWN_BITS;
  SUBCLASS (AcDbTableStyle)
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
  VALUEOUTOFBOUNDS (numrows, 5000)
  FIELD_BL (numcols, 91);
  VALUEOUTOFBOUNDS (numcols, 5000)
  FIELD_BL (num_cells, 92);
  VALUEOUTOFBOUNDS (num_cells, 10000)
  REPEAT (num_cells, cells, Dwg_TABLEGEOMETRY_Cell)
  REPEAT_BLOCK
      #define cell cells[rcount1]
      SUB_FIELD_BL (cell,geom_data_flag, 93);
      SUB_FIELD_BD (cell,width_w_gap, 40);
      SUB_FIELD_BD (cell,height_w_gap, 41);
      SUB_FIELD_HANDLE (cell,tablegeometry, 4, 330);
      SUB_FIELD_BL (cell,num_geometry, 94);
      VALUEOUTOFBOUNDS (cell.num_geometry, 10000)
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
  VALUEOUTOFBOUNDS (num_objid_handles, 10000)
#ifndef IS_FREE
  FIELD_TRACE (num_objid_handles, BL);
#endif
#ifndef IS_DECODER
  HANDLE_VECTOR (objid_handles, num_objid_handles, 4, 0);
#endif
#ifdef IS_DXF
  if (FIELD_VALUE (objid_handles)) {
    REPEAT (num_objid_handles, objid_handles, T)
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
  FIELD_B (is_changed, 295);
  FIELD_B (is_annotative, 296);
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
  FIELD_3DPOINT (pt0, 10);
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
  VALUEOUTOFBOUNDS (num_clip_verts, 5000)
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
  VALUEOUTOFBOUNDS (num_clip_verts, 5000)                               \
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
  FIELD_HANDLE (section_settings, 5, 360);
DWG_ENTITY_END

DWG_OBJECT (SECTION_MANAGER)
  //HANDLE_UNKNOWN_BITS
  SUBCLASS (AcDbSectionManager)
  FIELD_B (is_live, 70);
  FIELD_BS (num_sections, 90);
  START_OBJECT_HANDLE_STREAM;
  HANDLE_VECTOR (sections, num_sections, 5, 330);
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
          SUB_FIELD_BL (types[rcount1].geom[rcount2], num_geoms, 90);
          SUB_FIELD_BL (types[rcount1].geom[rcount2], hexindex, 91);
          SUB_FIELD_BL (types[rcount1].geom[rcount2], flags, 92);
          SUB_FIELD_CMC (types[rcount1].geom[rcount2], color, 62);
          SUB_FIELD_T (types[rcount1].geom[rcount2], layer, 8);
          SUB_FIELD_T (types[rcount1].geom[rcount2], ltype, 6);
          SUB_FIELD_BD (types[rcount1].geom[rcount2], ltype_scale, 40);
          SUB_FIELD_T (types[rcount1].geom[rcount2], plotstyle, 1);
          SINCE (R_2000b)
            {
#ifdef IS_DXF
              VALUE_RSd ((BITCODE_BSd)_obj->types[rcount1].geom[rcount2].linewt, 370);
#else
              SUB_FIELD_BLd (types[rcount1].geom[rcount2], linewt, 370);
#endif
            }
          SUB_FIELD_BS (types[rcount1].geom[rcount2], face_transparency, 70);
          SUB_FIELD_BS (types[rcount1].geom[rcount2], edge_transparency, 71);
          SUB_FIELD_BS (types[rcount1].geom[rcount2], hatch_type, 72);
          ENCODER {
            if (bit_empty_T (dat, _obj->types[rcount1].geom[rcount2].hatch_pattern))
              _obj->types[rcount1].geom[rcount2].hatch_pattern = bit_set_T (dat, "SOLID");
          }
          SUB_FIELD_T (types[rcount1].geom[rcount2], hatch_pattern, 2);
          DECODER {
            if (bit_empty_T (dat, _obj->types[rcount1].geom[rcount2].hatch_pattern))
              {
                free (_obj->types[rcount1].geom[rcount2].hatch_pattern);
                _obj->types[rcount1].geom[rcount2].hatch_pattern = bit_set_T (dat, "SOLID");
              }
          }
          SUB_FIELD_BD (types[rcount1].geom[rcount2], hatch_angle, 41);
          SUB_FIELD_BD (types[rcount1].geom[rcount2], hatch_spacing, 42);
          SUB_FIELD_BD (types[rcount1].geom[rcount2], hatch_scale, 43);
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

// abstract subclass. as field value
#define AcDbEvalVariant_fields(value)                                         \
  {                                                                           \
    int dxf;                                                                  \
    SUB_FIELD_BSd (value, code, 70);                                          \
    dxf = FIELD_VALUE (value.code);                                           \
    if (dxf)                                                                  \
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
        case DWG_VT_BINARY:                                                   \
        case DWG_VT_OBJECTID:                                                 \
        case DWG_VT_POINT3D:                                                  \
        case DWG_VT_INVALID:                                                  \
        case DWG_VT_INT64:                                                    \
        case DWG_VT_BOOL:                                                     \
        default:                                                              \
          LOG_ERROR ("Invalid EvalVariant.value.type %d", _obj->value.code);  \
          break;                                                              \
        }                                                                     \
    else /* dxf */                                                            \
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

// embedded struct, not inlined
#define AcDbAssocParamBasedActionBody_fields(pab)           \
  AcDbAssocParamBasedActionBody_fields_dep (pab, 1)

// the surface action bodies have no l5 and assocdep without values, as the
// ODA DXF of ASSOCPLANESURFACEACTIONBODY and the DWG of AutoCAD
#define AcDbAssocParamBasedActionBody_fields_dep(pab, has_dep) \
  PRE (R_2013b) {                                           \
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

#define AcDbAssocSurfaceActionBody_fields(sab)              \
  SUBCLASS (AcDbAssocSurfaceActionBody)                     \
  SUB_FIELD_BL (sab,version, 90);                           \
  SUB_FIELD_HANDLE (sab,assocdep, 5, 330);                  \
  SUB_FIELD_B  (sab,is_semi_assoc, 290);                    \
  SUB_FIELD_BL (sab,l2, 90);                                \
  SUB_FIELD_B  (sab,is_semi_ovr, 290);                      \
  SUB_FIELD_BS (sab,grip_status, 70)

#define AcDbAssocPathBasedSurfaceActionBody_fields          \
  AcDbAssocActionBody_fields;                               \
  AcDbAssocParamBasedActionBody_fields_dep (pab, 0);        \
  AcDbAssocSurfaceActionBody_fields (sab);                  \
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
  DXF { FIELD_BL (class_version, 90); }
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// (varies) UNSTABLE
DWG_OBJECT (ASSOCOFFSETSURFACEACTIONBODY)
  HANDLE_UNKNOWN_BITS;
  AcDbAssocPathBasedSurfaceActionBody_fields; // lgtm[cpp/use-after-free] codeql[cpp/use-after-free]
  SUBCLASS (AcDbAssocOffsetSurfaceActionBody)
  FIELD_BL (class_version, 90);
  FIELD_B (b1, 290);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// (varies) UNSTABLE
// See AcDbAssocActionBody.h and ASSOCPLANESURFACEACTIONBODY
DWG_OBJECT (ASSOCREVOLVEDSURFACEACTIONBODY)
  HANDLE_UNKNOWN_BITS;
  AcDbAssocPathBasedSurfaceActionBody_fields; // lgtm[cpp/use-after-free] codeql[cpp/use-after-free]
  SUBCLASS (AcDbAssocRevolvedSurfaceActionBody)
  FIELD_BL (class_version, 90);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// (varies) UNSTABLE
DWG_OBJECT (ASSOCTRIMSURFACEACTIONBODY)
  HANDLE_UNKNOWN_BITS;
  AcDbAssocPathBasedSurfaceActionBody_fields; // lgtm[cpp/use-after-free] codeql[cpp/use-after-free]
  SUBCLASS (AcDbAssocTrimSurfaceActionBody)
  FIELD_BL (class_version, 90);
  FIELD_B (b1, 290);
  FIELD_B (b2, 290);
  FIELD_BD (distance, 40);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// (varies) UNSTABLE
DWG_OBJECT (ASSOCBLENDSURFACEACTIONBODY)
  HANDLE_UNKNOWN_BITS;
  AcDbAssocPathBasedSurfaceActionBody_fields; // lgtm[cpp/use-after-free] codeql[cpp/use-after-free]
  SUBCLASS (AcDbAssocBlendSurfaceActionBody)
  FIELD_BL (class_version, 90);
  FIELD_B (b1, 290);
  FIELD_B (b2, 291);
  FIELD_B (b3, 292);
  FIELD_BS (blend_options, 72);
  FIELD_B (b4, 293);
  FIELD_B (b5, 294);
  FIELD_BS (bs2, 73);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// (varies) UNSTABLE
// See AcDbAssocActionBody.h and ASSOCPLANESURFACEACTIONBODY
DWG_OBJECT (ASSOCPATCHSURFACEACTIONBODY)
  HANDLE_UNKNOWN_BITS;
  AcDbAssocPathBasedSurfaceActionBody_fields; // lgtm[cpp/use-after-free] codeql[cpp/use-after-free]
  SUBCLASS (AcDbAssocPatchSurfaceActionBody)
  DXF { FIELD_BL (class_version, 90); }
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// (varies) UNSTABLE
DWG_OBJECT (ASSOCFILLETSURFACEACTIONBODY)
  HANDLE_UNKNOWN_BITS;
  AcDbAssocPathBasedSurfaceActionBody_fields; // lgtm[cpp/use-after-free] codeql[cpp/use-after-free]
  SUBCLASS (AcDbAssocFilletSurfaceActionBody)
  FIELD_BL (class_version, 90);
  FIELD_BS (status, 70);
  FIELD_2RD (pt1, 10);
  FIELD_2RD (pt2, 10);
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
    if (!_obj->ext_lighting_model) {
      DXF { _obj->ext_lighting_model = dat->version < R_2013 ? 2 : 3; }
      ENCODER { _obj->ext_lighting_model = 2; }
    }
    FIELD_BS (ext_lighting_model, 177);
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
      FIELD_B (b_prop1f, 290);                FIELD_BS (b_prop1f_int, 0);
      FIELD_B (b_prop20, 290);                FIELD_BS (b_prop20_int, 176);
      FIELD_B (b_prop21, 290);                FIELD_BS (b_prop21_int, 0);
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
    char *value = dwg_variable_dict (dwg, "LIGHTINGUNITS");
    LOG_TRACE ("vardict.LIGHTINGUNITS: %s\n", value);
    if (value && strEQ (value, "2")) /* PHOTOMETRIC */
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
    if (FIELD_VALUE (splineflags) & 1)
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
        (FIELD_VALUE (rational) << 2) + /* 4 */
        (FIELD_VALUE (weighted) << 4);  /* 16 */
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

#define AcDbAssocAnnotationActionBody_fields      \
  UNTIL (R_2010) {                                \
    AcDbAssocActionBody_fields;                   \
    AcDbAssocParamBasedActionBody_fields (pab);   \
  }                                               \
  LATER_VERSIONS {                                \
    DXF { SUBCLASS (AcDbAssocActionBody); }       \
    FIELD_BS (aaab_version, 90);                  \
    DXF { VALUE_BL (0, 90); }                     \
    FIELD_HANDLE (assoc_dep, 5, 330);             \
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
  FIELD_B (unknown_b1, 0);
  FIELD_B (unknown_b2, 0);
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
        Dwg_Handle _h = { 0, 0, 0UL, 0 };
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
    FIELD_B (fog_enabled, 290);                                               \
    FIELD_B (fog_background_enabled, 290);                                    \
    FIELD_B (backfaces_enabled, 290);                                         \
    FIELD_B (environ_image_enabled, 290);                                     \
    FIELD_T (environ_image_filename, 1);                                      \
    FIELD_T (description, 1);                                                 \
    FIELD_BL (display_index, 90);

DWG_OBJECT (RENDERSETTINGS)
  AcDbRenderSettings_fields;
  SINCE (R_2013) {
    FIELD_B (has_predefined, 290);
  }
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (MENTALRAYRENDERSETTINGS)
  AcDbRenderSettings_fields;
  SUBCLASS (AcDbMentalRayRenderSettings);
  FIELD_BL (mr_version, 90); /* = 2 */
  FIELD_BL (sampling_min, 90);
  FIELD_BL (sampling_max, 90);
  FIELD_BS (sampling_mr_filter, 70);
  FIELD_BD (sampling_filter1, 40);
  FIELD_BD (sampling_filter2, 40);
  FIELD_BD (sampling_contrast_color1, 40);
  FIELD_BD (sampling_contrast_color2, 40);
  FIELD_BD (sampling_contrast_color3, 40);
  FIELD_BD (sampling_contrast_color4, 40);
  FIELD_BS (shadow_mode, 70);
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
  FIELD_BS (diagnostics_mode, 70);
  FIELD_BS (diagnostics_grid_mode, 70);
  FIELD_BD (diagnostics_grid_float, 40);
  FIELD_BS (diagnostics_photon_mode, 70);
  FIELD_BS (diagnostics_bsp_mode, 70);
  FIELD_B  (export_mi_enabled, 290);
  FIELD_T  (mr_description, 1);
  FIELD_BL (tile_size, 90);
  FIELD_BS (tile_order, 70);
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
  FIELD_B (has_predefined, 290);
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
            LOG_WARN ("recursive MATERIAL.gentextures");                      \
            CALL_SUBCLASS (_obj->gentextures[rcount1].material, MATERIAL,     \
                           Texture_diffusemap);                               \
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
    MAT_TEXTURE (map, 0)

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
  FIELD_BL (num_endsetbacks, 97);
  FIELD_VECTOR (endsetbacks, BD, num_endsetbacks, 43)
  FIELD_VECTOR (startsetbacks, BD, num_startsetbacks, 42)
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
    DXF { SUB_FIELD_T (var, desc, t_code); }                                  \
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
  FIELD_BL (bl96, 96);
  FIELD_T (tooltip, 309);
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
  FIELD_T (x_label, 305);
  FIELD_T (x_label_desc, 306);
  FIELD_T (y_label, 307);
  FIELD_T (y_label_desc, 308);
  FIELD_BD (x_value, 142);
  FIELD_BD (y_value, 141);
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
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// ACAD_ENHANCEDBLOCK?
DWG_OBJECT (BLOCKVISIBILITYPARAMETER)
  AcDbBlock1PtParameter_fields; // lgtm[cpp/use-after-free] codeql[cpp/use-after-free]
  SUBCLASS (AcDbBlockVisibilityParameter);
  FIELD_B (is_initialized, 281);
  FIELD_T (blockvisi_name, 301);
  FIELD_T (blockvisi_desc, 302);
  FIELD_B (unknown_bool, 91); // history_compression, history_required or is_visible?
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
  DXF { FIELD_HANDLE (dimension.block, 5, 2); }         \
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

      /* An _End last-point reference without any xrefs has no main subent. */
      if (FIELD_VALUE (ref[rcount1].osnap_type) != 0
          && FIELD_VALUE (ref[rcount1].num_xrefs) > 0)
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

  FIELD_BL (unknown_bl1, 90);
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
  SUBCLASS (AcDbMTextAttributeObjectContextData);
  FIELD_B (enable_context, 290);
  // if scale is not 1:1
  if (FIELD_VALUE (enable_context))
    {
      /*
      DECODER {
        dwg_add_object (dwg);
        _obj->context = &dwg->object[dwg->num_objects - 1];
        dwg_setup_SCALE (_obj->context);
      } */
      DXF { VALUE_TFF ( "Embedded Object", 101 ); }
      //CALL_SUBCLASS (_obj->context, SCALE, AcDbScale);
      SUBCLASS (AcDbScale);
      SUB_FIELD_BS (context, flag, 70); // always 0
      SUB_FIELD_T (context, name, 300);
      SUB_FIELD_BD (context, paper_units, 140);
      SUB_FIELD_BD (context, drawing_units, 141);
      SUB_FIELD_B (context, is_unit_scale, 290);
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
// The sweep profile: method (class version), the size in bits, the data.
// The method 37 has no profile, but an ACIS (the 3DSOLID header acis_empty,
// unknown, version, and the SAB, or the SAT in the DXF) instead. A second
// profile is only there with a 93 (the path).
#define ACSH_SWEEP_profile_fields \
  FIELD_BL (method, 92); /* 77, 18 or 37 */ \
  if (FIELD_VALUE (method) == 37) \
    { \
      ACSH_DECODE_ACIS; \
      ACSH_ENCODE_ACIS; \
      ACSH_DXF_ACIS; \
      FIELD_BL (shsw_bl93, 93); \
    } \
  else \
    { \
      FIELD_BL (shsw_text_size, 90); /* 744 */ \
      VALUEOUTOFBOUNDS (shsw_text_size, 8 * 65536); \
      SurfaceBits (shsw_text, shsw_text_size); \
      FIELD_BL (shsw_bl93, 93); /* 77 */ \
      if (FIELD_VALUE (shsw_bl93)) \
        { \
          FIELD_BL (shsw_text2_size, 90); /* 480 */ \
          VALUEOUTOFBOUNDS (shsw_text2_size, 8 * 65536); \
          SurfaceBits (shsw_text2, shsw_text2_size); \
        } \
    }
#define ACSH_SWEEP_free_acis \
  FREE { \
    if (_obj->shsw_encr_sat_data) \
      { \
        BITCODE_BL _i; \
        for (_i = 0; _i <= _obj->shsw_num_blocks; _i++) \
          free (_obj->shsw_encr_sat_data[_i]); \
        free (_obj->shsw_encr_sat_data); \
      } \
    free (_obj->shsw_block_size); \
    free (_obj->shsw_acis_data); \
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
  FIELD_B (has_align_start, 290); /* 1 */ \
  FIELD_B (bank, 292); /* 1 */ \
  FIELD_B (check_intersections, 293); /* 0 */ \
  FIELD_B (shsw_b294, 294); /* 1 */ \
  FIELD_B (shsw_b295, 295); /* 1 */ \
  FIELD_B (shsw_b296, 296); /* 1 */ \
  FIELD_3BD (pt2, 11) /* 0,0,0 */
// and in the DWG order, as with the SWEPTSURFACE (verified with
// example_2010.dwg and JW.dwg), with the profile last
#define ACSH_SWEEP_dwg_fields \
  FIELD_BD (draft_angle, 42); /* 0.0 */ \
  FIELD_BD (start_draft_dist, 43); /* 0.0 */ \
  FIELD_BD (end_draft_dist, 44); /* 0.0 */ \
  FIELD_BD (twist_angle, 45); /* 0.0 */ \
  FIELD_BD (scale_factor, 48); /* 1.0 */ \
  FIELD_BD (align_angle, 49); /* 0.0 */ \
  FIELD_B (has_align_start, 290); /* 1 */ \
  FIELD_BS (align_option, 70); /* 2 */ \
  FIELD_BS (miter_option, 71); /* 2 */ \
  FIELD_B (bank, 292); /* 1 */ \
  FIELD_B (check_intersections, 293); /* 0 */ \
  FIELD_B (shsw_b294, 294); /* 1 */ \
  FIELD_3BD (pt2, 11); /* 0,0,0 */ \
  FIELD_B (shsw_b295, 295); /* 1 */ \
  FIELD_B (shsw_b296, 296); /* 1 */ \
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
  FIELD_BL (shlf_bl98, 98);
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
  FIELD_B (unknown_b1, 0);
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

/* In work area:
   The following entities/objects are only stored as raw UNKNOWN_ENT/OBJ,
   unless enabled via --enable-debug/-DDEBUG_CLASSES */

#if defined (DEBUG_CLASSES) || defined (IS_FREE)

DWG_OBJECT (ASSOCEDGECHAMFERACTIONBODY)
  HANDLE_UNKNOWN_BITS;
  AcDbAssocPathBasedSurfaceActionBody_fields;
  SUBCLASS (AcDbAssocEdgeChamferActionBody);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (ASSOCEDGEFILLETACTIONBODY)
  HANDLE_UNKNOWN_BITS;
  AcDbAssocPathBasedSurfaceActionBody_fields;
  SUBCLASS (AcDbAssocEdgeFilletActionBody);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (ASSOCRESTOREENTITYSTATEACTIONBODY)
  HANDLE_UNKNOWN_BITS;
  AcDbAssocActionBody_fields;
  SUBCLASS (AcDbAssocRestoreEntityStateActionBody);
  FIELD_BL (class_version, 90);
  FIELD_HANDLE (entity, 5, 330); // hardptr
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (ASSOCMLEADERACTIONBODY)
  HANDLE_UNKNOWN_BITS;
  AcDbAssocAnnotationActionBody_fields;
  SUBCLASS (AcDbAssocMLeaderActionBody);
  FIELD_BL (class_version, 90);
  FIELD_BL (num_actions, 90);
  VALUEOUTOFBOUNDS (num_actions, 100)
  REPEAT (num_actions, actions, Dwg_ASSOCACTIONBODY_action)
  REPEAT_BLOCK
    SUB_FIELD_BL (actions[rcount1], depid, 0);
    SUB_FIELD_HANDLE (actions[rcount1], dep, 5, 330); // hardptr
  END_REPEAT_BLOCK
  END_REPEAT (actions);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (ASSOCORDINATEDIMACTIONBODY)
  HANDLE_UNKNOWN_BITS;
  AcDbAssocAnnotationActionBody_fields;
  SUBCLASS (AssocOrdinatedDimActionBody);
  FIELD_BL (class_version, 90);
  START_OBJECT_HANDLE_STREAM;
  FIELD_HANDLE (read_node, 5, 330);
  FIELD_HANDLE (dimension_node, 5, 330);
DWG_OBJECT_END

DWG_OBJECT (ASSOCROTATEDDIMACTIONBODY)
  HANDLE_UNKNOWN_BITS;
  AcDbAssocAnnotationActionBody_fields;
  SUBCLASS (AssocRotatedDimActionBody);
  FIELD_BS (class_version, 90);
  START_OBJECT_HANDLE_STREAM;
  FIELD_HANDLE (read_node, 5, 330);
  FIELD_HANDLE (dimension_node, 5, 330);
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
      FIELD_B (use_subset, 290);
      FIELD_T (sheet_set_name, 3);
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
  FIELD_BL (num_hours, 91);
  VALUEOUTOFBOUNDS (num_hours, 10000)
  FIELD_VECTOR (hours, B, num_hours, 290);

  FIELD_BL (shade_plot_type, 74);
  FIELD_BL (numvports, 75);
  FIELD_BL (numrows, 76);
  FIELD_BL (numcols, 77);
  FIELD_BD (spacing, 40);
  FIELD_B (lock_viewports, 293);
  FIELD_B (label_viewports, 294);

  START_OBJECT_HANDLE_STREAM;
  FIELD_HANDLE (page_setup_wizard, 5, 340);
  FIELD_HANDLE (view, 5, 341);
  FIELD_HANDLE (visualstyle, 2, 342);
  FIELD_HANDLE (text_style, 2, 343);

DWG_OBJECT_END

DWG_ENT_SUBCLASS_DECL (GEOPOSITIONMARKER, AcDbMTextObjectEmbedded);

// (varies) UNSTABLE
// in DXF as POSITIONMARKER (rename?, no), command: GEOMARKPOSITION, GEOMARKPOINT
// r2014+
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
  if (FIELD_VALUE (enable_frame_text)) {
    DXF { FIELD_VALUE (ins_pt) = FIELD_VALUE (position); }
    CALL_SUBCLASS (_obj, GEOPOSITIONMARKER, AcDbMTextObjectEmbedded);
  }
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

DWG_ENT_SUBCLASS (GEOPOSITIONMARKER, AcDbMTextObjectEmbedded)

#endif /* DEBUG_CLASSES || IS_FREE */

// See AcDbAssocPersSubentIdPE.h
// The dynamic variant
DWG_OBJECT (ASSOCPERSSUBENTMANAGER)
  HANDLE_UNKNOWN_BITS;
  SUBCLASS (AcDbAssocPersSubentManager);
  FIELD_BL (class_version, 90); //1 or 2 (r2013+)
  FIELD_BL (unknown_3, 90); //3
  FIELD_BL (unknown_0, 90); //0
  FIELD_BL (unknown_2, 90); //2

  FIELD_BL (unknown_bl1, 90); // numassocsteps?
  FIELD_BL (unknown_bl2, 90); // numassocsubents?
  FIELD_BL (num_steps, 90);
  FIELD_VECTOR (steps, BL, num_steps, 90);
  FIELD_BL (num_subents, 90);
  FIELD_VECTOR (subents, BL, num_subents, 90);
  if (FIELD_VALUE (class_version) == 2) {
    FIELD_BL (unknown_bl3, 90); //0
    FIELD_B  (unknown_b4, 290); //0
  }

  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

#if defined (DEBUG_CLASSES) || defined (IS_FREE)
#define AcDbShSubentMaterial_fields                                           \
    SUBCLASS (AcDbShSubentMaterial)                                           \
    FIELD_BL (material.major, 90);                                            \
    FIELD_BL (material.minor, 91);                                            \
    FIELD_BL (material.reflectance, 92);                                      \
    FIELD_BL (material.displacement, 93);                                     \
    FIELD_HANDLE (material.material, 5, 331)

#define AcDbShSubentColor_fields                                              \
    SUBCLASS (AcDbShSubentColor)                                              \
    FIELD_BL (color.major, 90); /* 33 */                                      \
    FIELD_BL (color.minor, 91); /* 1 */                                       \
    FIELD_BL (color.transparency, 92);                                        \
    FIELD_BL (color.bl93, 93);                                                \
    FIELD_BL (color.is_face_variable, 290);                                   \
    FIELD_CMC (color.color,62)

#define CLASS_HAS(x) 1


// called COORDINATION_MODEL in the DXF docs
// also called NAVISWORKSREFERENCE
DWG_ENTITY (NAVISWORKSMODEL)
  HANDLE_UNKNOWN_BITS;
  SUBCLASS (AcDbNavisworksModel);
  FIELD_BS (flags, 70);
  FIELD_HANDLE (definition, 2, 340);
  FIELD_VECTOR_N (transmatrix, BD, 16, 40);
  FIELD_BD (unitfactor, 40);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// (varies)
// Stored in ACAD_BIM_DEFINITIONS dictionary
DWG_OBJECT (NAVISWORKSMODELDEF)
  HANDLE_UNKNOWN_BITS;
  SUBCLASS (AcDbNavisworksModelDef);
  FIELD_BS (flags, 70);
  FIELD_T (path, 1);
  FIELD_B (status, 290);
  FIELD_3BD (min_extent, 10);
  FIELD_3BD (max_extent, 11);
  FIELD_B (host_drawing_visibility, 290); // DWG_model_item_visible
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// LiveMap raster image underlay r2015+
DWG_OBJECT (GEOMAPIMAGE)
  HANDLE_UNKNOWN_BITS;

  //SUBCLASS (AcDbImage);
  //SUBCLASS (AcDbRasterImage);
  SUBCLASS (AcDbGeomapImage);
  FIELD_BL (class_version, 90);
  VALUEOUTOFBOUNDS (class_version, 10);
  FIELD_3DPOINT (pt0, 10);
  //FIELD_3DPOINT (uvec, 11);
  //FIELD_3DPOINT (vvec, 12);
  FIELD_2RD (image_size, 13);
  FIELD_BS (display_props, 70);
  FIELD_B (clipping, 280); // i.e. clipping_enabled
  FIELD_RC (brightness, 281);
  FIELD_RC (contrast, 282);
  FIELD_RC (fade, 283);

/* VBA props:
origin
  FIELD_BD (rotation, 0);
image_width
image_height
name
image_file
image_visibility
transparency
height
width
  FIELD_B (show_rotation, 0);
  FIELD_BD (scale_factor, 0);
geoimage_brightness
geoimage_contrast
geoimage_fade
geoimage_position
geoimage_width
geoimage_height
*/
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (ANNOTSCALEOBJECTCONTEXTDATA)
  HANDLE_UNKNOWN_BITS;
  AcDbAnnotScaleObjectContextData_fields;
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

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

DWG_OBJECT (RADIMLGOBJECTCONTEXTDATA)
  HANDLE_UNKNOWN_BITS;
  AcDbAnnotScaleObjectContextData_fields;
  AcDbDimensionObjectContextData_fields;
  SUBCLASS (AcDbRadialDimensionLargeObjectContextData);
  FIELD_3BD (ovr_center, 12);
  FIELD_3BD (jog_point, 13);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

#endif /* DEBUG_CLASS || IS_FREE */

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
  FIELD_BL (bl94, 94); // 0
  DXF {
    FIELD_HANDLE (hardowner, DWG_HDL_HARDOWN, 360);
    VALUE_TFF ("CUSTOMDATA", 305);
    VALUE_TFF ("DATAMAP_BEGIN", 1);
  }
  FIELD_BL (num_customdata, 90);
  REPEAT (num_customdata, customdata, Dwg_DATALINK_customdata)
  REPEAT_BLOCK
      // ACEXCEL_UPDATEOPTIONS, ACEXCEL_CONNECTION_STRING, ACEXCEL_SOURCEDATE
      SUB_FIELD_T (customdata[rcount1], key, 300);
      DXF { VALUE_TFF ("DATAMAP_VALUE", 301); }
      SUB_FIELD_BL (customdata[rcount1], type, 90);
      switch (_obj->customdata[rcount1].type)
        {
        case 1:
          SUB_FIELD_BL (customdata[rcount1], value_bl, 91);
          break;
        case 4:
          SUB_FIELD_T (customdata[rcount1], text, 1);
          break;
        case 8:
          SUB_FIELD_BL (customdata[rcount1], data_size, 92);
          SUB_FIELD_TF (customdata[rcount1], data, data_size, 310);
          break;
        default:
          LOG_ERROR ("Unhandled DATALINK.customdata[%d].type %u", (int)rcount1,
                     _obj->customdata[rcount1].type);
          DEBUG_HERE_OBJ
          return DWG_ERR_VALUEOUTOFBOUNDS;
        }
      SET_PARENT_OBJ (customdata[rcount1]);
  END_REPEAT_BLOCK
  END_REPEAT (customdata)
  DXF { VALUE_TFF ("DATAMAP_END", 309); }
  else {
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
  FIELD_B (b290, 290); /* 1 */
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

#if defined (DEBUG_CLASSES) || defined (IS_FREE)

// AutoCAD Mechanical
DWG_OBJECT (ACMESCOPE)
  HANDLE_UNKNOWN_BITS;
  SUBCLASS (AcMeScope);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (ACMECOMMANDHISTORY)
  HANDLE_UNKNOWN_BITS;
  SUBCLASS (AcMeCommandHistory);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (ACMESTATEMGR)
  HANDLE_UNKNOWN_BITS;
  SUBCLASS (AcMeStateMgr);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (MOTIONPATH)
  FIELD_BL (class_version, 90);
  FIELD_HANDLE (camera_path, 5, 340);
  FIELD_HANDLE (target_path, 5, 340);
  FIELD_HANDLE (viewtable, 5, 340);
  FIELD_BS (frames, 90);
  FIELD_BS (frame_rate, 90);
  FIELD_B (corner_decel, 290);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// dxfname: ACDBCURVEPATH
DWG_OBJECT (CURVEPATH)
  //SUBCLASS (AcDbNamedPath);
  SUBCLASS (AcDbCurvePath);
  FIELD_BL (class_version, 90);
  FIELD_HANDLE (entity, 5, 340);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (POINTPATH)
  //SUBCLASS (AcDbNamedPath);
  SUBCLASS (AcDbPointPath);
  FIELD_BS (class_version, 90);
  FIELD_3BD (point, 10);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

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

// r2000+ expresstools. Remote Text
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
  FIELD_BS (flags, 70);
  FIELD_T (text_value, 1); // TODO can be split into mult. remote text src or diesel expr
  COMMON_ENTITY_HANDLE_DATA;
  FIELD_HANDLE (style, 5, 0);
DWG_ENTITY_END



DWG_ENTITY (ALIGNMENTPARAMETERENTITY)
  HANDLE_UNKNOWN_BITS;
  SUBCLASS (AcDbBlockAlignmentParameterEntity);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

DWG_ENTITY (BASEPOINTPARAMETERENTITY)
  HANDLE_UNKNOWN_BITS;
  SUBCLASS (AcDbBlockBasepointParameterEntity);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

DWG_ENTITY (FLIPPARAMETERENTITY)
  HANDLE_UNKNOWN_BITS;
  SUBCLASS (AcDbBlockFlipParameterEntity);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

DWG_ENTITY (LINEARPARAMETERENTITY)
  HANDLE_UNKNOWN_BITS;
  SUBCLASS (AcDbBlockLinearParameterEntity);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

DWG_ENTITY (POINTPARAMETERENTITY)
  HANDLE_UNKNOWN_BITS;
  SUBCLASS (AcDbBlockPointParameterEntity);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

DWG_ENTITY (ROTATIONPARAMETERENTITY)
  HANDLE_UNKNOWN_BITS;
  SUBCLASS (AcDbBlockRotationParameterEntity);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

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

DWG_ENTITY (VISIBILITYPARAMETERENTITY)
  HANDLE_UNKNOWN_BITS;
  SUBCLASS (AcDbBlockVisibilityParameterEntity);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

DWG_ENTITY (FLIPGRIPENTITY)
  HANDLE_UNKNOWN_BITS;
  //BLOCKGRIP_fields
  SUBCLASS (AcDbBlockFlipGripEntity);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// ASME_PIPE_BLOCK, Civil_Slope_Marker_Imperial, Odkaz_sour_YX_situace
DWG_ENTITY (LINEARGRIPENTITY)
  HANDLE_UNKNOWN_BITS;
  //BLOCKGRIP_fields
  SUBCLASS (AcDbBlockLinearGripEntity);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

DWG_ENTITY (POLARGRIPENTITY)
  HANDLE_UNKNOWN_BITS;
  //BLOCKGRIP_fields
  SUBCLASS (AcDbBlockPolarGripEntity);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

DWG_ENTITY (ROTATIONGRIPENTITY)
  HANDLE_UNKNOWN_BITS;
  //BLOCKGRIP_fields
  SUBCLASS (AcDbBlockRotationGripEntity);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

DWG_ENTITY (VISIBILITYGRIPENTITY)
  HANDLE_UNKNOWN_BITS;
  //BLOCKGRIP_fields
  SUBCLASS (AcDbBlockVisibilityGripEntity);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

DWG_ENTITY (XYGRIPENTITY)
  HANDLE_UNKNOWN_BITS;
  //BLOCKGRIP_fields
  SUBCLASS (AcDbBlockXYGripEntity);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

DWG_ENTITY (XYPARAMETERENTITY)
  HANDLE_UNKNOWN_BITS;
  SUBCLASS (AcDbBlockXYParameterEntity);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// CDocDataContainer
DWG_OBJECT (CSACDOCUMENTOPTIONS)
  HANDLE_UNKNOWN_BITS;
  //size 161
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

#endif /* DEBUG_CLASSES || IS_FREE */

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
  if (!FIELD_VALUE (num_source_files))
    {
      FIELD_3BD (extents_min, 11);
      FIELD_3BD (extents_max, 12);
      FIELD_RLL (numpoints, 92);
      FIELD_T (ucs_name, 3);
      FIELD_3BD (ucs_origin, 13);
      FIELD_3BD (ucs_x_dir, 210);
      FIELD_3BD (ucs_y_dir, 211);
      FIELD_3BD (ucs_z_dir, 212);
      SINCE (R_2013b) {
        FIELD_HANDLE (pointclouddef, 5, 330);
        FIELD_HANDLE (reactor, 3, 360);
        FIELD_B (show_intensity, 290);
        FIELD_BS (intensity_scheme, 71);
        SUB_FIELD_BD (intensity_style, min_intensity, 40);
        SUB_FIELD_BD (intensity_style, max_intensity, 41);
        SUB_FIELD_BD (intensity_style, intensity_low_treshold, 42);
        SUB_FIELD_BD (intensity_style, intensity_high_treshold, 43);
        FIELD_B (show_clipping, 0);
        FIELD_BL (num_clippings, 0);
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
          SUB_FIELD_BS (clippings[rcount1], type, 0);
          if (_obj->clippings[rcount1].type == 3) // polygon
            {
              SUB_FIELD_BL (clippings[rcount1], num_vertices, 0);
            }
          else // box or rectangle
            _obj->clippings[rcount1].num_vertices = 2;
          SUB_FIELD_2RD_VECTOR (clippings[rcount1], vertices, num_vertices, 0);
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
  FIELD_VECTOR_T (source_files, T, num_source_files, 2);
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
  FIELD_B (show_intensity, 291);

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
    if (!_obj->num_croppings)
      {
        FIELD_BL (unknown_bl0, 93);
        FIELD_BL (unknown_bl1, 93);
      }
  }
  else { // DWG
    FIELD_B (show_cropping, 295);
    FIELD_BL (num_croppings, 92);
    if (!_obj->num_croppings)
      {
        FIELD_BL (unknown_bl0, 93);
        FIELD_BL (unknown_bl1, 93);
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
  }
  REPEAT (num_croppings, croppings, Dwg_POINTCLOUDEX_Croppings)
  REPEAT_BLOCK
      SUB_FIELD_BS (croppings[rcount1], type, 280);
      SUB_FIELD_B (croppings[rcount1], is_inside, 290);
      SUB_FIELD_B (croppings[rcount1], is_inverted, 290);
      SUB_FIELD_3BD (croppings[rcount1], crop_plane, 13);
      SUB_FIELD_3BD (croppings[rcount1], crop_x_dir, 213);
      SUB_FIELD_3BD (croppings[rcount1], crop_y_dir, 213);
      SUB_FIELD_BL (croppings[rcount1], num_pts, 93);
      SUB_FIELD_3BD_VECTOR (croppings[rcount1], pts, num_pts, 13);
      SET_PARENT_OBJ (croppings[rcount1]);
  END_REPEAT_BLOCK
  END_REPEAT (croppings)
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
    if (_obj->class_version >= 4)
      {
        SUB_FIELD_T (ramp, guid, 1);
      }
    SUB_FIELD_BS (ramp, class_version, 70);
    SUB_FIELD_BL (ramp, num_ramps, 90);
    REPEAT2 (ramp.num_ramps, ramp.ramps, Dwg_ColorRamp)
    REPEAT_BLOCK
      if (_obj->class_version >= 4)
        {
          SUB_FIELD_BL (ramp.ramps[rcount2], unknown_bl, 91);
          SUB_FIELD_B (ramp.ramps[rcount2], unknown_b, 290);
        }
      else
        {
          SUB_FIELD_T (ramp.ramps[rcount2], colorscheme, 1);
        }
      SET_PARENT (ramp.ramps[rcount2], &_obj->ramp);
    END_REPEAT_BLOCK
    END_REPEAT (ramp.ramps)
    if (_obj->class_version >= 4)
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
    if (_obj->class_version >= 4)
      {
        SUB_FIELD_T (ramp, guid, 1);
      }
    SUB_FIELD_BS (ramp, class_version, 70);
    SUB_FIELD_BL (ramp, num_ramps, 90);
    REPEAT2 (ramp.num_ramps, ramp.ramps, Dwg_ColorRamp)
    REPEAT_BLOCK
      if (_obj->class_version >= 4)
        {
          SUB_FIELD_BL (ramp.ramps[rcount2], unknown_bl, 91);
          SUB_FIELD_B (ramp.ramps[rcount2], unknown_b, 290);
        }
      else
        {
          SUB_FIELD_T (ramp.ramps[rcount2], colorscheme, 1);
        }
      SET_PARENT (ramp.ramps[rcount2], &_obj->ramp);
    END_REPEAT_BLOCK
    END_REPEAT (ramp.ramps)
    if (_obj->class_version >= 4)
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
  FIELD_T (angle_name, 305);
  FIELD_T (angle_desc, 306);
  FIELD_T (distance_name, 307);
  FIELD_T (distance_desc, 308);
  FIELD_BD (offset, 140);
  AcDbBlockParamValueSet_fields (angle_value_set,96,142,175,410);
  AcDbBlockParamValueSet_fields (distance_value_set,97,146,176,309);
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

#define AcDbAssocArrayActionBody_fields                     \
  AcDbAssocActionBody_fields;                               \
  AcDbAssocParamBasedActionBody_fields (pab);               \
  SUBCLASS (AcDbAssocArrayActionBody);                      \
  FIELD_BL (aaab_version, 90);                              \
  FIELD_T (paramblock, 1);                                  \
  FIELD_VECTOR_N (transmatrix, BD, 16, 40)

#define AcDbAssocArrayItem_fields(item)                          \
  SUB_FIELD_BL (item, class_version, 90);                        \
  SUB_FIELD_VECTOR_INL (items[rcount1], itemloc, BL, 3, 90);     \
  SUB_FIELD_BLx (item, flags, 90);                               \
  /* The DXF has the x_dir for a transmatrix of just the x axis. */  \
  DXF { ASSOCARRAYITEM_X_DIR (&_obj->item); }                   \
  if (FIELD_VALUE (item.is_default_transmatrix))                 \
    {                                                            \
      SUB_FIELD_3BD (item, x_dir, 11);                           \
    }                                                            \
  else                                                           \
    {                                                            \
      SUB_FIELD_VECTOR_N (item, transmatrix, BD, 16, 40);        \
    }                                                            \
  if (FIELD_VALUE (item.flags) & 2)                              \
    {                                                            \
      SUB_FIELD_VECTOR_N (item, rel_transform, BD, 16, 40);      \
    }                                                            \
  if (FIELD_VALUE (item.has_h1))                                 \
    SUB_FIELD_HANDLE (item, h1, 4, 330);                         \
  if (FIELD_VALUE (item.flags) & 0x10)                           \
    SUB_FIELD_HANDLE (item, h2, 4, 330)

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
  FIELD_BD (bd141, 141);
  FIELD_BD (bd140, 140);
  FIELD_BL (bl77, 77);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (ASSOCARRAYACTIONBODY)
  HANDLE_UNKNOWN_BITS;
  AcDbAssocArrayActionBody_fields; // lgtm[cpp/use-after-free] codeql[cpp/use-after-free]
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

#if defined (DEBUG_CLASSES) || defined (IS_FREE)

// no coverage yet
DWG_OBJECT (ASSOCARRAYMODIFYACTIONBODY)
  HANDLE_UNKNOWN_BITS;
  AcDbAssocArrayActionBody_fields;
  SUBCLASS (AcDbAssocArrayModifyActionBody)
  FIELD_BS (status, 70);
  FIELD_BL (num_items, 90);
  REPEAT (num_items, items, Dwg_ARRAYITEMLOCATOR)
  REPEAT_BLOCK
      SUB_FIELD_VECTOR_INL (items[rcount1], itemloc, BL, 3, 90);
      SET_PARENT_OBJ (items[rcount1]);
  END_REPEAT_BLOCK
  END_REPEAT (items)
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (BLOCKPROPERTIESTABLE)
  HANDLE_UNKNOWN_BITS;
  SUBCLASS (AcDbBlockPropertiesTable)
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

DWG_OBJECT (BLOCKPROPERTIESTABLEGRIP)
  HANDLE_UNKNOWN_BITS;
  AcDbBlockGrip_fields;
  SUBCLASS (AcDbBlockPropertiesTableGrip)
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

#endif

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

// EXACXREFPANELOBJECT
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

/* Start of the AEC classes */
/*==========================================================================*/
/* AEC: AutoCAD Architecture (ADT, ACA) objects and entities.

   An AecDb object writes a version, its implementation object (AecImp...)
   and an optional extension array. Every class level then adds its own
   version and fields, the base class first. Owned sub-objects are
   polymorphic: they start with the registered imp class id, or the class
   name.

   The layouts are from the ODA Architecture modules, which write version
   80 (0x50). Older versions are read where the ODA reader shows them, else
   the object stays incomplete.
   The class ids, layouts, names and DXF codes are from the dwgOutFieldsEx,
   dwgInFieldsEx, dxfOutFields and accessor methods of these modules.
 */

#if defined (DEBUG_CLASSES) || defined (IS_FREE)

/* the last read class version, as AECDbDwgFiler::adtVersion() */
static BITCODE_BS aec_version = 0;
/* the registered class id of the innermost owned object */
static BITCODE_BS aec_leaf_class = 0;
#ifdef IS_DECODER
static unsigned aec_depth = 0;
#  define AEC_MAX_DEPTH 64
#  define AEC_RESET_DEPTH aec_depth = 0
#else
#  define AEC_RESET_DEPTH
#endif

#define DWG_AEC_DECL(name)                                                    \
  static int DWG_PRIVATE_N (ACTION, name) (                                   \
      Dwg_##name *restrict _obj, Bit_Chain *dat, Bit_Chain *hdl_dat,          \
      Bit_Chain *str_dat, Dwg_Object *restrict obj)
#define DWG_AEC_CLASS(name)                                                   \
  DWG_AEC_DECL (name)                                                         \
  {                                                                           \
    BITCODE_BL vcount = 0;                                                    \
    Dwg_Data *dwg = obj->parent;                                              \
    int error = 0;                                                            \
    (void)vcount;                                                             \
    (void)dwg;
#define DWG_AEC_CLASS_END                                                     \
    return error;                                                             \
  }

/* Only the decoder stops at the first unknown part. The object is then
   kept incomplete. */
#ifdef IS_DECODER
#  define AEC_CHECK                                                           \
    if (error & (DWG_ERR_UNHANDLEDCLASS | DWG_ERR_VALUEOUTOFBOUNDS)           \
        || error >= DWG_ERR_CRITICAL)                                         \
      return error
#  define AEC_UNSUPPORTED(cls, reason)                                        \
    LOG_WARN ("Unsupported AEC class " #cls ": " reason);                     \
    return error | DWG_ERR_UNHANDLEDCLASS
#  define AEC_VERSION(cls, minver)                                            \
    FIELD_BS (version, 170);                                                  \
    aec_version = _obj->version;                                              \
    if (_obj->version < minver || _obj->version > 80)                         \
      {                                                                       \
        LOG_WARN ("Unsupported AEC class " #cls " version %u",                \
                  (unsigned)_obj->version);                                   \
        return error | DWG_ERR_UNHANDLEDCLASS;                                \
      }
#else
#  define AEC_CHECK
#  define AEC_UNSUPPORTED(cls, reason)
#  define AEC_VERSION(cls, minver)                                            \
    FIELD_BS (version, 170);                                                  \
    aec_version = _obj->version
#endif

#ifdef IS_JSON
#  define AEC_ARRAY(name)                                                     \
    KEY (name);                                                               \
    ARRAY
#  define AEC_ENDARRAY ENDARRAY
#  define AEC_ITEM FIRSTPREFIX HASH
#  define AEC_ENDITEM ENDHASH
#else
#  define AEC_ARRAY(name)
#  define AEC_ENDARRAY
#  define AEC_ITEM
#  define AEC_ENDITEM
#endif

/* a null id */
#define AEC_ISNULL(hdl) (!(hdl) || !(hdl)->absolute_ref)

#define AEC_CALL(type, ptr)                                                   \
  error |= DWG_PRIVATE_N (ACTION, type) (ptr, dat, hdl_dat, str_dat, (Dwg_Object *)obj);    \
  AEC_CHECK
/* the base class */
#define AEC_BASE(type)                                                        \
  RECORD (base);                                                              \
  error |= DWG_PRIVATE_N (ACTION, type) (&_obj->base, dat, hdl_dat, str_dat,  \
                                         (Dwg_Object *)obj);                                \
  ENDRECORD ();                                                               \
  AEC_CHECK
/* an embedded member */
#define AEC_SUB(name, type)                                                   \
  RECORD (name);                                                              \
  error |= DWG_PRIVATE_N (ACTION, type) (&_obj->name, dat, hdl_dat, str_dat,  \
                                         (Dwg_Object *)obj);                                \
  ENDRECORD ();                                                               \
  AEC_CHECK
/* an owned object of any class */
#define AEC_OBJ(name)                                                         \
  RECORD (name);                                                              \
  error |= DWG_PRIVATE_N (ACTION, AEC_ImpObj) (                               \
      &_obj->name, dat, hdl_dat, str_dat, (Dwg_Object *)obj, DWG_AEC_TYPE_NONE);            \
  ENDRECORD ();                                                               \
  AEC_CHECK
/* an owned object of a fixed class */
#define AEC_TOBJ(name, type)                                                  \
  RECORD (name);                                                              \
  error |= DWG_PRIVATE_N (ACTION, AEC_ImpObj) (                               \
      &_obj->name, dat, hdl_dat, str_dat, (Dwg_Object *)obj, DWG_AEC_TYPE_##type);          \
  ENDRECORD ();                                                               \
  AEC_CHECK
/* the class chain of the object itself */
#define AEC_TOP(type)                                                         \
  aec_version = 0;                                                            \
  aec_leaf_class = 0;                                                         \
  AEC_RESET_DEPTH;                                                            \
  error |= DWG_PRIVATE_N (ACTION, type) (&_obj->aec, dat, hdl_dat, str_dat,   \
                                         (Dwg_Object *)obj)

#ifdef IS_DECODER
#  define AEC_ALLOC(name, n, type)                                            \
    if ((int64_t)(n) > AVAIL_BITS (dat))                                      \
      {                                                                       \
        LOG_ERROR ("Invalid AEC " #name " count %u", (unsigned)(n));          \
        return error | DWG_ERR_VALUEOUTOFBOUNDS;                              \
      }                                                                       \
    _obj->name = (n) ? (type *)calloc ((n), sizeof (type)) : NULL;            \
    if ((n) && !_obj->name)                                                   \
      return error | DWG_ERR_OUTOFMEM
#else
#  define AEC_ALLOC(name, n, type)
#endif
#ifdef IS_FREE
#  define AEC_FREE(name)                                                      \
    free (_obj->name);                                                        \
    _obj->name = NULL
#else
#  define AEC_FREE(name)
#endif

/* count owned objects of any class */
#define AEC_OBJVEC(name, count, idx)                                          \
  {                                                                           \
    BITCODE_BL idx;                                                           \
    AEC_ALLOC (name, _obj->count, Dwg_AEC_ImpObj);                            \
    AEC_ARRAY (name);                                                         \
    if (_obj->name)                                                           \
      for (idx = 0; idx < (BITCODE_BL)_obj->count; idx++)                     \
        {                                                                     \
          AEC_ITEM;                                                           \
          error |= DWG_PRIVATE_N (ACTION, AEC_ImpObj) (                       \
              &_obj->name[idx], dat, hdl_dat, str_dat, (Dwg_Object *)obj,                   \
              DWG_AEC_TYPE_NONE);                                             \
          AEC_ENDITEM;                                                        \
          AEC_CHECK;                                                          \
        }                                                                     \
    AEC_ENDARRAY;                                                             \
    AEC_FREE (name);                                                          \
  }
/* a repeated group of fields */
#define AEC_REPEAT(count, name, type, idx)                                    \
  {                                                                           \
    BITCODE_BL idx;                                                           \
    const BITCODE_BL idx##_n = (BITCODE_BL)(count);                           \
    AEC_ALLOC (name, idx##_n, type);                                          \
    AEC_ARRAY (name);                                                         \
    if (_obj->name)                                                           \
      for (idx = 0; idx < idx##_n; idx++)                                     \
        {                                                                     \
          AEC_ITEM;
#define AEC_END_REPEAT(name)                                                  \
          AEC_ENDITEM;                                                        \
        }                                                                     \
    AEC_ENDARRAY;                                                             \
    AEC_FREE (name);                                                          \
  }

#if defined (IS_DECODER)
#  define AEC_PT_VECTOR(name, type, size, dxf)                                \
    if (_obj->size > 0)                                                       \
      {                                                                       \
        VECTOR_CHKCOUNT_LV (name, type, _obj->size, dat)                      \
        _obj->name                                                            \
            = (BITCODE_##type *)calloc (_obj->size, sizeof (BITCODE_##type)); \
        if (!_obj->name)                                                      \
          return DWG_ERR_OUTOFMEM;                                            \
        for (vcount = 0; vcount < (BITCODE_BL)_obj->size; vcount++)           \
          {                                                                   \
            FIELD_##type (name[vcount], dxf);                                 \
          }                                                                   \
      }
#  define AEC_2RD_VECTOR(name, size, dxf) AEC_PT_VECTOR (name, 2RD, size, dxf)
#  define AEC_2BD_VECTOR(name, size, dxf) AEC_PT_VECTOR (name, 2BD, size, dxf)
#  define AEC_3BD_VECTOR(name, size, dxf) AEC_PT_VECTOR (name, 3BD, size, dxf)
#  define AEC_T_VECTOR(name, size, dxf)                                       \
    if (_obj->size > 0)                                                       \
      {                                                                       \
        if ((int64_t)_obj->size > AVAIL_BITS (dat))                           \
          return error | DWG_ERR_VALUEOUTOFBOUNDS;                            \
        _obj->name = (BITCODE_T *)calloc (_obj->size, sizeof (BITCODE_T));    \
        if (!_obj->name)                                                      \
          return DWG_ERR_OUTOFMEM;                                            \
        for (vcount = 0; vcount < (BITCODE_BL)_obj->size; vcount++)           \
          {                                                                   \
            FIELD_T (name[vcount], dxf);                                      \
          }                                                                   \
      }
#elif defined (IS_ENCODER)
#  define AEC_PT_VECTOR(name, type, size, dxf)                                \
    if (_obj->name)                                                           \
      for (vcount = 0; vcount < (BITCODE_BL)_obj->size; vcount++)             \
        {                                                                     \
          FIELD_##type (name[vcount], dxf);                                   \
        }
#  define AEC_2RD_VECTOR(name, size, dxf) AEC_PT_VECTOR (name, 2RD, size, dxf)
#  define AEC_2BD_VECTOR(name, size, dxf) AEC_PT_VECTOR (name, 2BD, size, dxf)
#  define AEC_3BD_VECTOR(name, size, dxf) AEC_PT_VECTOR (name, 3BD, size, dxf)
#  define AEC_T_VECTOR(name, size, dxf)                                       \
    if (_obj->name)                                                           \
      for (vcount = 0; vcount < (BITCODE_BL)_obj->size; vcount++)             \
        {                                                                     \
          FIELD_T (name[vcount], dxf);                                        \
        }
#else
#  define AEC_2RD_VECTOR(name, size, dxf) FIELD_2RD_VECTOR (name, size, dxf)
#  define AEC_2BD_VECTOR(name, size, dxf) FIELD_2RD_VECTOR (name, size, dxf)
#  define AEC_3BD_VECTOR(name, size, dxf)                                     \
    FIELD_3DPOINT_VECTOR (name, size, dxf)
#  define AEC_T_VECTOR(name, size, dxf) FIELD_VECTOR_T (name, T, size, dxf)
#endif

/* AECECS, OdGeMatrix3d */
#define AEC_ECS(name)                                                         \
  FIELD_3BD (name.origin, 0);                                                 \
  FIELD_3BD (name.xdir, 0);                                                   \
  FIELD_3BD (name.ydir, 0);                                                   \
  FIELD_3BD (name.zdir, 0)
/* OdGePlane */
#define AEC_PLANE(name)                                                       \
  FIELD_B (name.flag, 0);                                                     \
  FIELD_3BD (name.origin, 0);                                                 \
  FIELD_3BD (name.uaxis, 0);                                                  \
  FIELD_3BD (name.vaxis, 0)
/* AECQueryInfo */
#define AEC_QUERYINFO(name)                                                   \
  FIELD_T (name.classname, 0);                                                \
  FIELD_T (name.queryname, 0);                                                \
  FIELD_BL (name.index, 0);                                                   \
  FIELD_T (name.propertyname, 0)

/* The header of an owned object: is it set, and its class.
   The decoder creates the object. */
#ifdef IS_DECODER
#  define AEC_IMPOBJ_CREATE                                                   \
    if (!fixed)                                                               \
      {                                                                       \
        if (_obj->has_classid)                                                \
          _obj->type = aec_type_of_classid (_obj->classid);                   \
        else if (_obj->classname)                                             \
          {                                                                   \
            char *_name = _obj->classname;                                    \
            if (IS_FROM_TU (dat))                                             \
              _name = bit_convert_TU ((BITCODE_TU)_obj->classname);           \
            for (vcount = 0; _name && vcount < ARRAY_SIZE (aec_classnames);   \
                 vcount++)                                                    \
              {                                                               \
                if (strEQ (_name, aec_classnames[vcount].name))               \
                  {                                                           \
                    _obj->type = aec_classnames[vcount].type;                 \
                    break;                                                    \
                  }                                                           \
              }                                                               \
            if (IS_FROM_TU (dat))                                             \
              free (_name);                                                   \
          }                                                                   \
      }                                                                       \
    else                                                                      \
      _obj->type = fixed;                                                     \
    if (_obj->type == DWG_AEC_TYPE_NONE)                                      \
      {                                                                       \
        LOG_WARN ("Unknown AEC class %u", (unsigned)_obj->classid);           \
        return error | DWG_ERR_UNHANDLEDCLASS;                                \
      }                                                                       \
    if (aec_depth >= AEC_MAX_DEPTH)                                           \
      {                                                                       \
        LOG_ERROR ("AEC objects nested too deep");                            \
        return error | DWG_ERR_VALUEOUTOFBOUNDS;                              \
      }                                                                       \
    _obj->obj = calloc (1, aec_sizeof (_obj->type));                          \
    if (!_obj->obj)                                                           \
      return error | DWG_ERR_OUTOFMEM;                                        \
    aec_depth++;
#else
#  define AEC_IMPOBJ_CREATE
#endif

#define AEC_IMPOBJ_HEADER                                                     \
  FIELD_B (is_set, 0);                                                        \
  if (!_obj->is_set)                                                          \
    return error;                                                             \
  if (!fixed)                                                                 \
    {                                                                         \
      FIELD_B (has_classid, 0);                                               \
      if (_obj->has_classid)                                                  \
        {                                                                     \
          FIELD_BS (classid, 0);                                              \
        }                                                                     \
      else                                                                    \
        {                                                                     \
          FIELD_T (classname, 0);                                             \
        }                                                                     \
    }                                                                         \
  AEC_IMPOBJ_CREATE                                                           \
  if (!_obj->obj)                                                             \
    return error;

#define AEC_DISPATCH(type)                                                    \
  error |= DWG_PRIVATE_N (ACTION, type) ((Dwg_##type *)_obj->obj, dat,        \
                                         hdl_dat, str_dat, (Dwg_Object *)obj)
#if defined (IS_FREE)
#  define AEC_IMPOBJ_END                                                      \
    free (_obj->obj);                                                         \
    _obj->obj = NULL;
#elif defined (IS_DECODER)
#  define AEC_IMPOBJ_END aec_depth--;
#else
#  define AEC_IMPOBJ_END
#endif


DWG_AEC_DECL (ACAECBinRecord);
DWG_AEC_DECL (AECImpObj);
DWG_AEC_DECL (AEC2dSectionHatchRegion);
DWG_AEC_DECL (AECImpArray);
DWG_AEC_DECL (AEC2dSectionSegmentGroup);
DWG_AEC_DECL (AECAbstractTreeNode);
DWG_AEC_DECL (AECAbstractTreeNodeSpace);
DWG_AEC_DECL (AECAnchorToCurveX);
DWG_AEC_DECL (AECAnchorToCurveY);
DWG_AEC_DECL (AECAnchorToCurveZ);
DWG_AEC_DECL (AECImpAreaGroupDefNode);
DWG_AEC_DECL (AECAreaGroupDefNode);
DWG_AEC_DECL (AECAttribute);
DWG_AEC_DECL (AECAttributeAecId);
DWG_AEC_DECL (AECAttributeUnknown1);
DWG_AEC_DECL (AECRailingVerticalComponent);
DWG_AEC_DECL (AECBaluster);
DWG_AEC_DECL (AECBrepFacets);
DWG_AEC_DECL (AECDbEntity);
DWG_AEC_DECL (AECDbGeo);
DWG_AEC_DECL (AECCDbContour);
DWG_AEC_DECL (AECDbObject);
DWG_AEC_DECL (AECDbDictRecord);
DWG_AEC_DECL (AECCDbContourStyle);
DWG_AEC_DECL (AECCDbPoint);
DWG_AEC_DECL (AECDbDispRep);
DWG_AEC_DECL (AECCDbViewContour);
DWG_AEC_DECL (AECCDbViewPoint);
DWG_AEC_DECL (AECGeometryVersionContainer);
DWG_AEC_DECL (AECImpEnt);
DWG_AEC_DECL (AECImpGeo);
DWG_AEC_DECL (AECCImpContour);
DWG_AEC_DECL (AECImpDictRecord);
DWG_AEC_DECL (AECCImpContourStyle);
DWG_AEC_DECL (AECCImpPoint);
DWG_AEC_DECL (AECCViewGrade);
DWG_AEC_DECL (AECClassificationArray);
DWG_AEC_DECL (AECImpTree);
DWG_AEC_DECL (AECClassificationTree);
DWG_AEC_DECL (AECContentBlock);
DWG_AEC_DECL (AECDispComp);
DWG_AEC_DECL (AECDispCompEnt);
DWG_AEC_DECL (AECCustomOpeningBlock);
DWG_AEC_DECL (AECCustomDoorBlock);
DWG_AEC_DECL (AECLayoutNode);
DWG_AEC_DECL (AECCustomGridNode);
DWG_AEC_DECL (AECCustomMemberBlock);
DWG_AEC_DECL (AECCustomOpenFillerBlock);
DWG_AEC_DECL (AECCustomRailingRepresentation);
DWG_AEC_DECL (AECCustomRailingBlock);
DWG_AEC_DECL (AECCustomRailingProfile);
DWG_AEC_DECL (AECCustomWindowBlock);
DWG_AEC_DECL (AECDb2dSection);
DWG_AEC_DECL (AECDb2dSectionStyle);
DWG_AEC_DECL (AECDbAnchor);
DWG_AEC_DECL (AECDbAnchorToRef);
DWG_AEC_DECL (AECDbAnchorEntToLayoutNode);
DWG_AEC_DECL (AECDbAnchorLeadEntToNode);
DWG_AEC_DECL (AECDbAnchorBubToColumnGrid);
DWG_AEC_DECL (AECDbAnchorEntToCurve);
DWG_AEC_DECL (AECDbAnchorEntToEnt);
DWG_AEC_DECL (AECDbAnchorEntToGridAssembly);
DWG_AEC_DECL (AECDbAnchorEntToLayoutCell);
DWG_AEC_DECL (AECDbAnchorEntToLayoutVolume);
DWG_AEC_DECL (AECDbAnchorEntToStairLanding);
DWG_AEC_DECL (AECDbAnchorEntToWall);
DWG_AEC_DECL (AECDbAnchorTagToEnt);
DWG_AEC_DECL (AECDbAnchorExtendedTagToEnt);
DWG_AEC_DECL (AECDbAnchorRailing);
DWG_AEC_DECL (AECDbAnchorFreeRailingToStair);
DWG_AEC_DECL (AECDbAnchorMVBToUCS);
DWG_AEC_DECL (AECDbAnchorOpeningBaseToWall);
DWG_AEC_DECL (AECDbAnchorPointToEnt);
DWG_AEC_DECL (AECDbAnchorRailingToObjects);
DWG_AEC_DECL (AECDbAnchorRailingToStair);
DWG_AEC_DECL (AECDbAnchorToNRef);
DWG_AEC_DECL (AECDbAnchorToRefFreeTrans);
DWG_AEC_DECL (AECDbAnchorToRefFreeTransOpening);
DWG_AEC_DECL (AECDbAnchorToSpaceBoundary);
DWG_AEC_DECL (AECDbAnchorWinAssemblyToWall);
DWG_AEC_DECL (AECDbArea);
DWG_AEC_DECL (AECDbAreaGroup);
DWG_AEC_DECL (AECDbAreaGroupDef);
DWG_AEC_DECL (AECDbAreaGroupStyle);
DWG_AEC_DECL (AECDbAreaModifier);
DWG_AEC_DECL (AECDbAreaProposalNames);
DWG_AEC_DECL (AECDbAreaStyle);
DWG_AEC_DECL (AECDbLayoutTool);
DWG_AEC_DECL (AECDbClipVol);
DWG_AEC_DECL (AECDbBdgElevLine);
DWG_AEC_DECL (AECDbClipVolRes);
DWG_AEC_DECL (AECDbBdgSection);
DWG_AEC_DECL (AECDbBdgSectionLine);
DWG_AEC_DECL (AECDbBlockRef);
DWG_AEC_DECL (AECDbBlockRefPath);
DWG_AEC_DECL (AECDbBlockRefPathDictRec);
DWG_AEC_DECL (AECDbCamera);
DWG_AEC_DECL (AECDbCellLayoutTool);
DWG_AEC_DECL (AECDbLayoutGrid2d);
DWG_AEC_DECL (AECDbCeilingGrid);
DWG_AEC_DECL (AECDbClassificationDef);
DWG_AEC_DECL (AECDbClassificationSystemDef);
DWG_AEC_DECL (AECDbCleanupGroupDef);
DWG_AEC_DECL (AECDbColumnGrid);
DWG_AEC_DECL (AECDbContour);
DWG_AEC_DECL (AECDbGridAssembly);
DWG_AEC_DECL (AECDbCurtainWallLayout);
DWG_AEC_DECL (AECDbGridAssemblyStyle);
DWG_AEC_DECL (AECDbCurtainWallLayoutStyle);
DWG_AEC_DECL (AECDbCurtainWallUnit);
DWG_AEC_DECL (AECDbCurtainWallUnitStyle);
DWG_AEC_DECL (AECDbDcContent);
DWG_AEC_DECL (AECDbDimensionGroup);
DWG_AEC_DECL (AECDbDimensionGroupOverride);
DWG_AEC_DECL (AECDbDimensionStyle);
DWG_AEC_DECL (AECDbDispProps);
DWG_AEC_DECL (AECDbDispProps2dSection);
DWG_AEC_DECL (AECDbDispPropsProfileBased);
DWG_AEC_DECL (AECDbDispPropsArea);
DWG_AEC_DECL (AECDbDispPropsAreaDecomposed);
DWG_AEC_DECL (AECDbDispPropsAreaGroup);
DWG_AEC_DECL (AECDbDispPropsCamera);
DWG_AEC_DECL (AECDbDispPropsClipVol);
DWG_AEC_DECL (AECDbDispPropsClipVolResSubDiv);
DWG_AEC_DECL (AECDbDispPropsDimGroup);
DWG_AEC_DECL (AECDbDispPropsDisplayTheme);
DWG_AEC_DECL (AECDbDispPropsOpeningBase);
DWG_AEC_DECL (AECDbDispPropsDoor);
DWG_AEC_DECL (AECDbDispPropsDoorNominal);
DWG_AEC_DECL (AECDbDispPropsDoorPlanGer);
DWG_AEC_DECL (AECDbDispPropsDoorPlan100);
DWG_AEC_DECL (AECDbDispPropsDoorPlan50);
DWG_AEC_DECL (AECDbDispPropsDoorThresholdPlan);
DWG_AEC_DECL (AECDbDispPropsDoorThresholdSymbolPlan);
DWG_AEC_DECL (AECDbDispPropsEditInPlaceProfile);
DWG_AEC_DECL (AECDbDispPropsEnt);
DWG_AEC_DECL (AECDbDispPropsEntRef);
DWG_AEC_DECL (AECDbDispPropsGridAssemblyModel);
DWG_AEC_DECL (AECDbDispPropsGridAssemblyPlan);
DWG_AEC_DECL (AECDbDispPropsLayoutCurve);
DWG_AEC_DECL (AECDbDispPropsLayoutGrid2d);
DWG_AEC_DECL (AECDbDispPropsLayoutGrid3d);
DWG_AEC_DECL (AECDbDispPropsMaskBlock);
DWG_AEC_DECL (AECDbDispPropsMassElem);
DWG_AEC_DECL (AECDbDispPropsMassElemPlanCommon);
DWG_AEC_DECL (AECDbDispPropsMassGroup);
DWG_AEC_DECL (AECDbDispPropsMassGroupPlanCommon);
DWG_AEC_DECL (AECDbDispPropsMaterial);
DWG_AEC_DECL (AECDbDispPropsOpening);
DWG_AEC_DECL (AECDbDispPropsOpeningPlanCommon);
DWG_AEC_DECL (AECDbDispPropsOpeningPlanCommonHatched);
DWG_AEC_DECL (AECDbDispPropsOpeningSillPlan);
DWG_AEC_DECL (AECDbDispPropsPolygonModel);
DWG_AEC_DECL (AECDbDispPropsPolygonTrueColour);
DWG_AEC_DECL (AECDbDispPropsRailingModel);
DWG_AEC_DECL (AECDbDispPropsRailingPlan);
DWG_AEC_DECL (AECDbDispPropsRailingPlanCommon);
DWG_AEC_DECL (AECDbDispPropsRailingPlan100);
DWG_AEC_DECL (AECDbDispPropsRailingPlan50);
DWG_AEC_DECL (AECDbDispPropsRoof);
DWG_AEC_DECL (AECDbDispPropsSlab);
DWG_AEC_DECL (AECDbDispPropsRoofSlab);
DWG_AEC_DECL (AECDbDispPropsSlabPlan);
DWG_AEC_DECL (AECDbDispPropsRoofSlabPlan);
DWG_AEC_DECL (AECDbDispPropsScheduleTable);
DWG_AEC_DECL (AECDbDispPropsSlice);
DWG_AEC_DECL (AECDbDispPropsSpaceBoundary);
DWG_AEC_DECL (AECDbDispPropsSpaceDecomposed);
DWG_AEC_DECL (AECDbDispPropsSpaceModel);
DWG_AEC_DECL (AECDbDispPropsSpacePlan);
DWG_AEC_DECL (AECDbDispPropsStairModel);
DWG_AEC_DECL (AECDbDispPropsStairPlan);
DWG_AEC_DECL (AECDbDispPropsStairPlanCommon);
DWG_AEC_DECL (AECDbDispPropsStairPlan100);
DWG_AEC_DECL (AECDbDispPropsStairPlan50);
DWG_AEC_DECL (AECDbDispPropsStairPlanOverlapping);
DWG_AEC_DECL (AECDbDispPropsWall);
DWG_AEC_DECL (AECDbDispPropsWallGraph);
DWG_AEC_DECL (AECDbDispPropsWallModel);
DWG_AEC_DECL (AECDbDispPropsWallPlan);
DWG_AEC_DECL (AECDbDispPropsWallSchem);
DWG_AEC_DECL (AECDbDispPropsXSectionCmn);
DWG_AEC_DECL (AECDbDispPropsWallXSection);
DWG_AEC_DECL (AECDbDispPropsWindow);
DWG_AEC_DECL (AECDbDispPropsWindowAssemblySillPlan);
DWG_AEC_DECL (AECDbDispPropsWindowNominal);
DWG_AEC_DECL (AECDbDispPropsWindowPlan100);
DWG_AEC_DECL (AECDbDispPropsWindowPlan50);
DWG_AEC_DECL (AECDbDispPropsWindowSillPlan);
DWG_AEC_DECL (AECDbDispPropsZone);
DWG_AEC_DECL (AECDbDispRep2dSection);
DWG_AEC_DECL (AECDbDispRepAnchor);
DWG_AEC_DECL (AECDbDispRepAnchorEntToNode);
DWG_AEC_DECL (AECDbDispRepAnchorBubToGrid);
DWG_AEC_DECL (AECDbDispRepAnchorBubToGridMdl);
DWG_AEC_DECL (AECDbDispRepAnchorBubToGridRcp);
DWG_AEC_DECL (AECDbDispRepAnchorTagToEnt);
DWG_AEC_DECL (AECDbDispRepAnchorExtendedTagToEnt);
DWG_AEC_DECL (AECDbDispRepProfileBased);
DWG_AEC_DECL (AECDbDispRepArea);
DWG_AEC_DECL (AECDbDispRepArea100);
DWG_AEC_DECL (AECDbDispRepArea50);
DWG_AEC_DECL (AECDbDispRepAreaDecomposed);
DWG_AEC_DECL (AECDbDispRepAreaGroup);
DWG_AEC_DECL (AECDbDispRepAreaGroup100);
DWG_AEC_DECL (AECDbDispRepAreaGroup50);
DWG_AEC_DECL (AECDbDispRepClipVol);
DWG_AEC_DECL (AECDbDispRepClipVolModel);
DWG_AEC_DECL (AECDbDispRepBdgElevLineModel);
DWG_AEC_DECL (AECDbDispRepBdgElevLinePlan);
DWG_AEC_DECL (AECDbDispRepBdgElevLinePlan100);
DWG_AEC_DECL (AECDbDispRepBdgElevLinePlan50);
DWG_AEC_DECL (AECDbDispRepBdgElevLineRcp);
DWG_AEC_DECL (AECDbDispRepBdgSectionLineModel);
DWG_AEC_DECL (AECDbDispRepBdgSectionLinePlan);
DWG_AEC_DECL (AECDbDispRepBdgSectionLinePlan100);
DWG_AEC_DECL (AECDbDispRepBdgSectionLinePlan50);
DWG_AEC_DECL (AECDbDispRepBdgSectionLineRcp);
DWG_AEC_DECL (AECDbDispRepClipVolResult);
DWG_AEC_DECL (AECDbDispRepBdgSectionModel);
DWG_AEC_DECL (AECDbDispRepClipVolResSubDiv);
DWG_AEC_DECL (AECDbDispRepBdgSectionSubDiv);
DWG_AEC_DECL (AECDbDispRepCamera);
DWG_AEC_DECL (AECDbDispRepLayoutGrid2d);
DWG_AEC_DECL (AECDbDispRepCeilingGrid);
DWG_AEC_DECL (AECDbDispRepCeilingGridModel);
DWG_AEC_DECL (AECDbDispRepCeilingGridPlan100);
DWG_AEC_DECL (AECDbDispRepCeilingGridPlan50);
DWG_AEC_DECL (AECDbDispRepCeilingGridRcp);
DWG_AEC_DECL (AECDbDispRepClipVolPlan);
DWG_AEC_DECL (AECDbDispRepColumnGrid);
DWG_AEC_DECL (AECDbDispRepColumnGridModel);
DWG_AEC_DECL (AECDbDispRepColumnGridPlan100);
DWG_AEC_DECL (AECDbDispRepColumnGridPlan50);
DWG_AEC_DECL (AECDbDispRepColumnGridRcp);
DWG_AEC_DECL (AECDbDispRepConfig);
DWG_AEC_DECL (AECDbDispRepGridAssembly);
DWG_AEC_DECL (AECDbDispRepCurtainWallLayout);
DWG_AEC_DECL (AECDbDispRepCurtainWallLayoutModel);
DWG_AEC_DECL (AECDbDispRepCurtainWallLayoutPlan);
DWG_AEC_DECL (AECDbDispRepCurtainWallLayoutPlan100);
DWG_AEC_DECL (AECDbDispRepCurtainWallLayoutPlan50);
DWG_AEC_DECL (AECDbDispRepCurtainWallLayoutXSection);
DWG_AEC_DECL (AECDbDispRepCurtainWallUnit);
DWG_AEC_DECL (AECDbDispRepCurtainWallUnitModel);
DWG_AEC_DECL (AECDbDispRepCurtainWallUnitPlan);
DWG_AEC_DECL (AECDbDispRepCurtainWallUnitPlan100);
DWG_AEC_DECL (AECDbDispRepCurtainWallUnitPlan50);
DWG_AEC_DECL (AECDbDispRepCurtainWallUnitXSection);
DWG_AEC_DECL (AECDbDispRepDimGroup);
DWG_AEC_DECL (AECDbDispRepDimGroupPlan);
DWG_AEC_DECL (AECDbDispRepDimGroupPlan100);
DWG_AEC_DECL (AECDbDispRepDimGroupPlan50);
DWG_AEC_DECL (AECDbDispRepDisplayTheme);
DWG_AEC_DECL (AECDbDispRepOpeningBase);
DWG_AEC_DECL (AECDbDispRepDoor);
DWG_AEC_DECL (AECDbDispRepDoorModel);
DWG_AEC_DECL (AECDbDispRepDoorElev);
DWG_AEC_DECL (AECDbDispRepDoorPlan);
DWG_AEC_DECL (AECDbDispRepDoorNominal);
DWG_AEC_DECL (AECDbDispRepDoorPlan50);
DWG_AEC_DECL (AECDbDispRepDoorPlanHekto);
DWG_AEC_DECL (AECDbDispRepDoorRcp);
DWG_AEC_DECL (AECDbDispRepDoorThresholdPlan);
DWG_AEC_DECL (AECDbDispRepDoorThresholdSymbolPlan);
DWG_AEC_DECL (AECDbDispRepDoorXSection);
DWG_AEC_DECL (AECDbDispRepEditInPlaceProfile);
DWG_AEC_DECL (AECDbDispRepEntRef);
DWG_AEC_DECL (AECDbDispRepLayoutCurve);
DWG_AEC_DECL (AECDbDispRepLayoutGrid3d);
DWG_AEC_DECL (AECDbDispRepMaskBlockRef);
DWG_AEC_DECL (AECDbDispRepMaskBlockRefRcp);
DWG_AEC_DECL (AECDbDispRepMassElem);
DWG_AEC_DECL (AECDbDispRepMassElemModel);
DWG_AEC_DECL (AECDbDispRepMassElemPlanCommon);
DWG_AEC_DECL (AECDbDispRepMassElemPlan100);
DWG_AEC_DECL (AECDbDispRepMassElemPlan50);
DWG_AEC_DECL (AECDbDispRepMassElemSchem);
DWG_AEC_DECL (AECDbDispRepMassElemRcp);
DWG_AEC_DECL (AECDbDispRepMassElemXSection);
DWG_AEC_DECL (AECDbDispRepMassGroup);
DWG_AEC_DECL (AECDbDispRepMassGroupModel);
DWG_AEC_DECL (AECDbDispRepMassGroupPlan);
DWG_AEC_DECL (AECDbDispRepMassGroupPlan100);
DWG_AEC_DECL (AECDbDispRepMassGroupPlan50);
DWG_AEC_DECL (AECDbDispRepMassGroupPlanRcp);
DWG_AEC_DECL (AECDbDispRepMassGroupRcp);
DWG_AEC_DECL (AECDbDispRepMassGroupXSection);
DWG_AEC_DECL (AECDbDispRepMaterial);
DWG_AEC_DECL (AECSDbDispRepMember);
DWG_AEC_DECL (AECDbDispRepMemberXSection);
DWG_AEC_DECL (AECDbDispRepMvBlockRef);
DWG_AEC_DECL (AECDbDispRepMvBlockRefModel);
DWG_AEC_DECL (AECDbDispRepMvBlockRefPlan100);
DWG_AEC_DECL (AECDbDispRepMvBlockRefPlan50);
DWG_AEC_DECL (AECDbDispRepMvBlockRefRcp);
DWG_AEC_DECL (AECDbDispRepOpening);
DWG_AEC_DECL (AECDbDispRepOpeningModel);
DWG_AEC_DECL (AECDbDispRepOpeningPlanCommon);
DWG_AEC_DECL (AECDbDispRepOpeningPlanCommonHatched);
DWG_AEC_DECL (AECDbDispRepOpeningPlan100);
DWG_AEC_DECL (AECDbDispRepOpeningPlan50);
DWG_AEC_DECL (AECDbDispRepOpeningPlanReflected);
DWG_AEC_DECL (AECDbDispRepOpeningSillPlan);
DWG_AEC_DECL (AECDbDispRepPolygon);
DWG_AEC_DECL (AECDbDispRepPolygonModel);
DWG_AEC_DECL (AECDbDispRepPolygonTrueColour);
DWG_AEC_DECL (AECDbDispRepRailing);
DWG_AEC_DECL (AECDbDispRepRailingModel);
DWG_AEC_DECL (AECDbDispRepRailingPlan);
DWG_AEC_DECL (AECDbDispRepRailingPlanCommon);
DWG_AEC_DECL (AECDbDispRepRailingPlan100);
DWG_AEC_DECL (AECDbDispRepRailingPlan50);
DWG_AEC_DECL (AECDbDispRepRailingXSection);
DWG_AEC_DECL (AECDbDispRepRoof);
DWG_AEC_DECL (AECDbDispRepRoofModel);
DWG_AEC_DECL (AECDbDispRepRoofPlan);
DWG_AEC_DECL (AECDbDispRepRoofPlan100);
DWG_AEC_DECL (AECDbDispRepRoofPlan50);
DWG_AEC_DECL (AECDbDispRepRoofPlanRcp);
DWG_AEC_DECL (AECDbDispRepRoofRcp);
DWG_AEC_DECL (AECDbDispRepSlab);
DWG_AEC_DECL (AECDbDispRepRoofSlab);
DWG_AEC_DECL (AECDbDispRepSlabModel);
DWG_AEC_DECL (AECDbDispRepRoofSlabModel);
DWG_AEC_DECL (AECDbDispRepSlabPlan);
DWG_AEC_DECL (AECDbDispRepRoofSlabPlan);
DWG_AEC_DECL (AECDbDispRepRoofSlabPlan100);
DWG_AEC_DECL (AECDbDispRepRoofSlabPlan50);
DWG_AEC_DECL (AECDbDispRepRoofSlabXSection);
DWG_AEC_DECL (AECDbDispRepRoofXSection);
DWG_AEC_DECL (AECDbDispRepScheduleTable);
DWG_AEC_DECL (AECDbDispRepSet);
DWG_AEC_DECL (AECDbDispRepSlabPlan100);
DWG_AEC_DECL (AECDbDispRepSlabPlan50);
DWG_AEC_DECL (AECDbDispRepSlabXSection);
DWG_AEC_DECL (AECDbDispRepSlice);
DWG_AEC_DECL (AECDbDispRepSpace);
DWG_AEC_DECL (AECDbDispRepSpaceBoundary);
DWG_AEC_DECL (AECDbDispRepSpaceBoundaryDgrm);
DWG_AEC_DECL (AECDbDispRepSpaceBoundaryModel);
DWG_AEC_DECL (AECDbDispRepSpaceBoundaryPlan);
DWG_AEC_DECL (AECDbDispRepSpaceBoundaryPlan100);
DWG_AEC_DECL (AECDbDispRepSpaceBoundaryPlan50);
DWG_AEC_DECL (AECDbDispRepSpaceBoundarySketch);
DWG_AEC_DECL (AECDbDispRepSpaceBoundaryXSection);
DWG_AEC_DECL (AECDbDispRepSpaceDecomposed);
DWG_AEC_DECL (AECDbDispRepSpaceModel);
DWG_AEC_DECL (AECDbDispRepSpacePlan);
DWG_AEC_DECL (AECDbDispRepSpacePlan100);
DWG_AEC_DECL (AECDbDispRepSpacePlan50);
DWG_AEC_DECL (AECDbDispRepSpaceRcp);
DWG_AEC_DECL (AECDbDispRepSpaceVolume);
DWG_AEC_DECL (AECDbDispRepSpaceXSection);
DWG_AEC_DECL (AECDbDispRepStair);
DWG_AEC_DECL (AECDbDispRepStairModel);
DWG_AEC_DECL (AECDbDispRepStairPlan);
DWG_AEC_DECL (AECDbDispRepStairPlanCommon);
DWG_AEC_DECL (AECDbDispRepStairPlan100);
DWG_AEC_DECL (AECDbDispRepStairPlan50);
DWG_AEC_DECL (AECDbDispRepStairPlanOverlapping);
DWG_AEC_DECL (AECDbDispRepStairRcp);
DWG_AEC_DECL (AECDbDispRepStairXSection);
DWG_AEC_DECL (AECDbDispRepWall);
DWG_AEC_DECL (AECDbDispRepWallGraph);
DWG_AEC_DECL (AECDbDispRepWallModel);
DWG_AEC_DECL (AECDbDispRepWallPlan);
DWG_AEC_DECL (AECDbDispRepWallPlan100);
DWG_AEC_DECL (AECDbDispRepWallPlan50);
DWG_AEC_DECL (AECDbDispRepWallRcp);
DWG_AEC_DECL (AECDbDispRepWallSchem);
DWG_AEC_DECL (AECDbDispRepWallXSection);
DWG_AEC_DECL (AECDbDispRepWindow);
DWG_AEC_DECL (AECDbDispRepWindowAssembly);
DWG_AEC_DECL (AECDbDispRepWindowAssemblyModel);
DWG_AEC_DECL (AECDbDispRepWindowAssemblyPlan);
DWG_AEC_DECL (AECDbDispRepWindowAssemblyPlan100);
DWG_AEC_DECL (AECDbDispRepWindowAssemblyPlan50);
DWG_AEC_DECL (AECDbDispRepWindowAssemblySillPlan);
DWG_AEC_DECL (AECDbDispRepWindowAssemblyXSection);
DWG_AEC_DECL (AECDbDispRepWindowModel);
DWG_AEC_DECL (AECDbDispRepWindowElev);
DWG_AEC_DECL (AECDbDispRepWindowPlan);
DWG_AEC_DECL (AECDbDispRepWindowNominal);
DWG_AEC_DECL (AECDbDispRepWindowPlan100);
DWG_AEC_DECL (AECDbDispRepWindowPlan50);
DWG_AEC_DECL (AECDbDispRepWindowRcp);
DWG_AEC_DECL (AECDbDispRepWindowSillPlan);
DWG_AEC_DECL (AECDbDispRepWindowXSection);
DWG_AEC_DECL (AECDbDispRepZone);
DWG_AEC_DECL (AECDbDispRepZonePlan100);
DWG_AEC_DECL (AECDbDispRepZonePlan50);
DWG_AEC_DECL (AECDbDisplayTheme);
DWG_AEC_DECL (AECDbDisplayThemeStyle);
DWG_AEC_DECL (AECDbOpeningBase);
DWG_AEC_DECL (AECDbOpenFiller);
DWG_AEC_DECL (AECDbDoor);
DWG_AEC_DECL (AECDbDoorStyle);
DWG_AEC_DECL (AECDbEndcapStyle);
DWG_AEC_DECL (AECDbEntRef);
DWG_AEC_DECL (AECDbLayerKeyStyle);
DWG_AEC_DECL (AECDbLayoutCurve);
DWG_AEC_DECL (AECDbVolumeLayoutTool);
DWG_AEC_DECL (AECDbLayoutGrid3d);
DWG_AEC_DECL (AECDbListDefinition);
DWG_AEC_DECL (AECDbListItem);
DWG_AEC_DECL (AECDbMaskBlockDef);
DWG_AEC_DECL (AECDbMaskBlockRef);
DWG_AEC_DECL (AECDbMassElem);
DWG_AEC_DECL (AECDbMassElemStyle);
DWG_AEC_DECL (AECDbMassGroup);
DWG_AEC_DECL (AECDbMaterialDef);
DWG_AEC_DECL (AECDbMvBlockDef);
DWG_AEC_DECL (AECDbMvBlockRef);
DWG_AEC_DECL (AECDbMvBlockRefAnnoScaleContextData);
DWG_AEC_DECL (AECDbObjectGeometryVersionContainer);
DWG_AEC_DECL (AECDbObjectIdNotificationData);
DWG_AEC_DECL (AECDbOpening);
DWG_AEC_DECL (AECDbOpeningEndcapStyle);
DWG_AEC_DECL (AECDbPoint);
DWG_AEC_DECL (AECDbPolygon);
DWG_AEC_DECL (AECDbPolygonStyle);
DWG_AEC_DECL (AECDbProfileDef);
DWG_AEC_DECL (AECDbPropSetOverrideContainer);
DWG_AEC_DECL (AECDbPropertySet);
DWG_AEC_DECL (AECDbPropertySetDef);
DWG_AEC_DECL (AECDbRailing);
DWG_AEC_DECL (AECDbRailingStyle);
DWG_AEC_DECL (AECDbRefDoc);
DWG_AEC_DECL (AECDbRoof);
DWG_AEC_DECL (AECDbSlabBase);
DWG_AEC_DECL (AECDbRoofSlab);
DWG_AEC_DECL (AECDbSlabEdgeStyle);
DWG_AEC_DECL (AECDbRoofSlabEdgeStyle);
DWG_AEC_DECL (AECDbSlabStyle);
DWG_AEC_DECL (AECDbRoofSlabStyle);
DWG_AEC_DECL (AECDbScheduleDataFormat);
DWG_AEC_DECL (AECDbScheduleTable);
DWG_AEC_DECL (AECDbScheduleTableStyle);
DWG_AEC_DECL (AECDbSlab);
DWG_AEC_DECL (AECDbSlice);
DWG_AEC_DECL (AECDbSpace);
DWG_AEC_DECL (AECDbSpaceBoundary);
DWG_AEC_DECL (AECDbSpaceModifier);
DWG_AEC_DECL (AECDbSpaceStyle);
DWG_AEC_DECL (AECDbStair);
DWG_AEC_DECL (AECDbStairStyle);
DWG_AEC_DECL (AECDbStairWinderStyle);
DWG_AEC_DECL (AECDbStairWinderType);
DWG_AEC_DECL (AECDbStairWinderTypeBalanced);
DWG_AEC_DECL (AECDbStairWinderTypeManual);
DWG_AEC_DECL (AECDbStairWinderTypeSinglePoint);
DWG_AEC_DECL (AECDbStdSizeOpeningList);
DWG_AEC_DECL (AECDbTextNote);
DWG_AEC_DECL (AECDbVars);
DWG_AEC_DECL (AECDbVarsArchBase);
DWG_AEC_DECL (AECDbVarsDwgSetup);
DWG_AEC_DECL (AECDbVarsMunich);
DWG_AEC_DECL (AECDbWall);
DWG_AEC_DECL (AECDbWallModStyle);
DWG_AEC_DECL (AECDbWallStyle);
DWG_AEC_DECL (AECDbWindow);
DWG_AEC_DECL (AECDbWindowAssembly);
DWG_AEC_DECL (AECDbWindowAssemblyStyle);
DWG_AEC_DECL (AECDbWindowStyle);
DWG_AEC_DECL (AECDbZone);
DWG_AEC_DECL (AECDbZoneDef);
DWG_AEC_DECL (AECDbZoneStyle);
DWG_AEC_DECL (AECDimensionOverride);
DWG_AEC_DECL (AECDimensionOverrideData);
DWG_AEC_DECL (AECDimensionOverrideDataOffset);
DWG_AEC_DECL (AECDimensionOverrideDataTargetExtLinePositions);
DWG_AEC_DECL (AECDimensionOverrideDataText);
DWG_AEC_DECL (AECDimensionOverrideDataVisibility);
DWG_AEC_DECL (AECDimensionOverrideDimTarget);
DWG_AEC_DECL (AECDimensionOverrideExtLine);
DWG_AEC_DECL (AECDimensionOverrideKeyLogical);
DWG_AEC_DECL (AECDimensionOverrideKeyDimTarget);
DWG_AEC_DECL (AECDimensionOverrideKeyDimTargetComponents);
DWG_AEC_DECL (AECDimensionOverrideKeyExtensionLine);
DWG_AEC_DECL (AECDimensionOverrideKeySegment);
DWG_AEC_DECL (AECDimensionOverrideKeySegmentAtIndex);
DWG_AEC_DECL (AECDimensionOverrideSegment);
DWG_AEC_DECL (AECDispComp2dSection);
DWG_AEC_DECL (AECDispCompGaCustom);
DWG_AEC_DECL (AECDispCompHatch);
DWG_AEC_DECL (AECDisplayThemeCellFormat);
DWG_AEC_DECL (AECDisplayThemeComponentBase);
DWG_AEC_DECL (AECDisplayThemeRuleBase);
DWG_AEC_DECL (AECDisplayThemeScheduleDataRule);
DWG_AEC_DECL (AECMuntinsBlock);
DWG_AEC_DECL (AECDoorMuntinsBlock);
DWG_AEC_DECL (AECEdgeJointConnection);
DWG_AEC_DECL (AECFormulaData);
DWG_AEC_DECL (AECFormulaDataProp);
DWG_AEC_DECL (AECFormulaDataQuantity);
DWG_AEC_DECL (AECSpaceSurfaceData);
DWG_AEC_DECL (AECGeProfile);
DWG_AEC_DECL (AECFreeformSpaceSurface);
DWG_AEC_DECL (AECSpaceSurfaceComponent);
DWG_AEC_DECL (AECFreeformSpaceSurfaceComponent);
DWG_AEC_DECL (AECFreeformSpaceSurfaceCurved);
DWG_AEC_DECL (AECFreeformSpaceSurfaceCylinder);
DWG_AEC_DECL (AECFreeformSpaceSurfacePlane);
DWG_AEC_DECL (AECGaCleanup);
DWG_AEC_DECL (AECGaCleanupButt);
DWG_AEC_DECL (AECGaCleanupMitreDouble);
DWG_AEC_DECL (AECGaCleanupMitreSingle);
DWG_AEC_DECL (AECGaComponentSet);
DWG_AEC_DECL (AECGaCustomBlock);
DWG_AEC_DECL (AECGaInterference);
DWG_AEC_DECL (AECGeCompCurve2d);
DWG_AEC_DECL (AECGeSegment2d);
DWG_AEC_DECL (AECGeCompSegment);
DWG_AEC_DECL (AECGeGridAssemblyDef);
DWG_AEC_DECL (AECGeCustomAssemblyDef);
DWG_AEC_DECL (AECGeCustomGrid);
DWG_AEC_DECL (AECGeCustomGridSegment);
DWG_AEC_DECL (AECGeGridUV);
DWG_AEC_DECL (AECGeGridUVRadial);
DWG_AEC_DECL (AECGeGridUVRect);
DWG_AEC_DECL (AECGeGridUVW);
DWG_AEC_DECL (AECGeGridUVWRect);
DWG_AEC_DECL (AECGeNestedGridDef);
DWG_AEC_DECL (AECGeNestedGridDivision);
DWG_AEC_DECL (AECGeNestedGridDivisionByBaseHeights);
DWG_AEC_DECL (AECGeNestedGridDivisionByRise);
DWG_AEC_DECL (AECGeNestedGridDivisionDivideBy);
DWG_AEC_DECL (AECGeNestedGridDivisionManual);
DWG_AEC_DECL (AECGeNestedGridDivisionManualEdgeDef);
DWG_AEC_DECL (AECGeNestedGridDivisionPline);
DWG_AEC_DECL (AECGeNestedGridDivisionRepeat);
DWG_AEC_DECL (AECGeNestedGridEdgeDef);
DWG_AEC_DECL (AECGeNestedGridInfillDef);
DWG_AEC_DECL (AECGeNestedGridInfillArch);
DWG_AEC_DECL (AECGeNestedGridSegment);
DWG_AEC_DECL (AECGeNgCellAssignment);
DWG_AEC_DECL (AECGeNgCellMergeData);
DWG_AEC_DECL (AECGeNgCellOverride);
DWG_AEC_DECL (AECGeNgDivisionOverride);
DWG_AEC_DECL (AECGeNgEdgeAssignment);
DWG_AEC_DECL (AECGeNgEdgeOverride);
DWG_AEC_DECL (AECGeNgEdgeProfileOverride);
DWG_AEC_DECL (AECGePolyline2d);
DWG_AEC_DECL (AECGeRing);
DWG_AEC_DECL (AECGeRoofBody);
DWG_AEC_DECL (AECGeRoofFace);
DWG_AEC_DECL (AECGeRoofLine);
DWG_AEC_DECL (AECGeRoofProfile);
DWG_AEC_DECL (AECGeRoofSegment);
DWG_AEC_DECL (AECGeRoofSolution);
DWG_AEC_DECL (AECGeSlabEdge);
DWG_AEC_DECL (AECGeSlabFace);
DWG_AEC_DECL (AECGeSlabLoop);
DWG_AEC_DECL (AECGraphicsStorage);
DWG_AEC_DECL (AECLayoutCell);
DWG_AEC_DECL (AECGridAssemblyCell);
DWG_AEC_DECL (AEC_OdGeCurve2d);
DWG_AEC_DECL (AECGridAssemblyEdge);
DWG_AEC_DECL (AECImp2dSection);
DWG_AEC_DECL (AECImp2dSectionStyle);
DWG_AEC_DECL (AECImp2dSectionUnkSubObj);
DWG_AEC_DECL (AECImpAnchor);
DWG_AEC_DECL (AECImpAnchorToRef);
DWG_AEC_DECL (AECImpAnchorEntToLayoutNode);
DWG_AEC_DECL (AECImpAnchorLeadEntToNode);
DWG_AEC_DECL (AECImpAnchorBubToColumnGrid);
DWG_AEC_DECL (AECImpAnchorEntToCurve);
DWG_AEC_DECL (AECImpAnchorEntToEnt);
DWG_AEC_DECL (AECImpAnchorEntToGridAssembly);
DWG_AEC_DECL (AECImpAnchorEntToLayoutCell);
DWG_AEC_DECL (AECImpAnchorEntToLayoutVolume);
DWG_AEC_DECL (AECImpAnchorEntToSpaceBoundary);
DWG_AEC_DECL (AECImpAnchorEntToStairLanding);
DWG_AEC_DECL (AECImpAnchorEntToWall);
DWG_AEC_DECL (AECImpAnchorTagToEnt);
DWG_AEC_DECL (AECImpAnchorExtendedTagToEnt);
DWG_AEC_DECL (AECImpAnchorRailing);
DWG_AEC_DECL (AECImpAnchorFreeRailingToStair);
DWG_AEC_DECL (AECImpAnchorMVBToUCS);
DWG_AEC_DECL (AECImpAnchorOpeningBaseToWall);
DWG_AEC_DECL (AECImpAnchorPointToEnt);
DWG_AEC_DECL (AECImpAnchorRailingToObjects);
DWG_AEC_DECL (AECImpAnchorRailingToStair);
DWG_AEC_DECL (AECImpAnchorToNRef);
DWG_AEC_DECL (AECImpAnchorWinAssemblyToWall);
DWG_AEC_DECL (AECImpArea);
DWG_AEC_DECL (AECImpAreaGroup);
DWG_AEC_DECL (AECImpAreaGroupDef);
DWG_AEC_DECL (AECImpAreaGroupStyle);
DWG_AEC_DECL (AECImpAreaModifier);
DWG_AEC_DECL (AECImpAreaProposalNames);
DWG_AEC_DECL (AECImpAreaStyle);
DWG_AEC_DECL (AECImpDimensionChain);
DWG_AEC_DECL (AECImpAssociativeDimensionChain);
DWG_AEC_DECL (AECImpBlockRef);
DWG_AEC_DECL (AECImpBlockRefPathDictRec);
DWG_AEC_DECL (AECImpBody);
DWG_AEC_DECL (AECImpCamera);
DWG_AEC_DECL (AECImpLayoutTool);
DWG_AEC_DECL (AECImpCellLayoutTool);
DWG_AEC_DECL (AECImpClassificationDef);
DWG_AEC_DECL (AECImpClassificationSystemDef);
DWG_AEC_DECL (AECImpCleanupGroupDef);
DWG_AEC_DECL (AECImpClipVol);
DWG_AEC_DECL (AECImpClipVolRes);
DWG_AEC_DECL (AECImpGridAssembly);
DWG_AEC_DECL (AECImpCurtainWallLayout);
DWG_AEC_DECL (AECImpGridAssemblyStyle);
DWG_AEC_DECL (AECImpCurtainWallLayoutStyle);
DWG_AEC_DECL (AECImpCurtainWallUnit);
DWG_AEC_DECL (AECImpCurtainWallUnitStyle);
DWG_AEC_DECL (AECImpDcContent);
DWG_AEC_DECL (AECImpDimensionGroup);
DWG_AEC_DECL (AECImpDimensionStyle);
DWG_AEC_DECL (AECImpDispRepConfig);
DWG_AEC_DECL (AECImpDispRepSet);
DWG_AEC_DECL (AECImpDisplayTheme);
DWG_AEC_DECL (AECImpDisplayThemeStyle);
DWG_AEC_DECL (AECImpOpeningBase);
DWG_AEC_DECL (AECImpOpenFiller);
DWG_AEC_DECL (AECImpDoor);
DWG_AEC_DECL (AECImpDoorStyle);
DWG_AEC_DECL (AECImpEndcapStyle);
DWG_AEC_DECL (AECImpEntRef);
DWG_AEC_DECL (AECImpLayerKeyStyle);
DWG_AEC_DECL (AECImpLayoutCurve);
DWG_AEC_DECL (AECImpLayoutGrid2d);
DWG_AEC_DECL (AECImpVolumeLayoutTool);
DWG_AEC_DECL (AECImpLayoutGrid3d);
DWG_AEC_DECL (AECImpListDefinition);
DWG_AEC_DECL (AECImpMaskBlockDef);
DWG_AEC_DECL (AECImpMaskBlockRef);
DWG_AEC_DECL (AECImpMassElem);
DWG_AEC_DECL (AECImpMassElemArch);
DWG_AEC_DECL (AECImpMassElemBRep);
DWG_AEC_DECL (AECImpMassElemBarrelVault);
DWG_AEC_DECL (AECImpMassElemBox);
DWG_AEC_DECL (AECImpMassElemCone);
DWG_AEC_DECL (AECImpMassElemCylinder);
DWG_AEC_DECL (AECImpMassElemDome);
DWG_AEC_DECL (AECImpMassElemDoric);
DWG_AEC_DECL (AECImpMassElemExtrusion);
DWG_AEC_DECL (AECImpMassElemGable);
DWG_AEC_DECL (AECImpMassElemIsoc);
DWG_AEC_DECL (AECImpMassElemPyramid);
DWG_AEC_DECL (AECImpMassElemRevolution);
DWG_AEC_DECL (AECImpMassElemRightTriangle);
DWG_AEC_DECL (AECImpMassElemSphere);
DWG_AEC_DECL (AECImpMassElemStyle);
DWG_AEC_DECL (AECImpMassGroup);
DWG_AEC_DECL (AECImpMaterialDef);
DWG_AEC_DECL (AECImpMvBlockDef);
DWG_AEC_DECL (AECImpMvBlockRef);
DWG_AEC_DECL (AECImpOpening);
DWG_AEC_DECL (AECImpOpeningEndcapStyle);
DWG_AEC_DECL (AECImpPoint);
DWG_AEC_DECL (AECImpPolygon);
DWG_AEC_DECL (AECImpPolygonStyle);
DWG_AEC_DECL (AECImpProfileDef);
DWG_AEC_DECL (AECImpPropSetOverrideContainer);
DWG_AEC_DECL (AECImpPropertySet);
DWG_AEC_DECL (AECImpPropertySetDef);
DWG_AEC_DECL (AECImpRail);
DWG_AEC_DECL (AECImpRailing);
DWG_AEC_DECL (AECImpRailingPostDef);
DWG_AEC_DECL (AECImpRailingStyle);
DWG_AEC_DECL (AECImpRailingVerticalComponent);
DWG_AEC_DECL (AECImpRailingVerticalCompMassing);
DWG_AEC_DECL (AECImpRoof);
DWG_AEC_DECL (AECUnitType);
DWG_AEC_DECL (AECImpScheduleDataFormat);
DWG_AEC_DECL (AECImpScheduleTable);
DWG_AEC_DECL (AECImpScheduleTableStyle);
DWG_AEC_DECL (AECImpSlab);
DWG_AEC_DECL (AECImpSlabEdgeStyle);
DWG_AEC_DECL (AECImpSlabStyle);
DWG_AEC_DECL (AECImpSlice);
DWG_AEC_DECL (AECImpSpace);
DWG_AEC_DECL (AECImpSpaceProfileBased);
DWG_AEC_DECL (AECImpSpace2d);
DWG_AEC_DECL (AECSpaceGraph);
DWG_AEC_DECL (AECImpSpaceBoundary);
DWG_AEC_DECL (AECImpSpaceExtrusion);
DWG_AEC_DECL (AECImpSpaceFreeform);
DWG_AEC_DECL (AECImpSpaceModifier);
DWG_AEC_DECL (AECImpSpaceStyle);
DWG_AEC_DECL (AECImpStair);
DWG_AEC_DECL (AECImpStairCalculatorData);
DWG_AEC_DECL (AECImpStairCalculatorLimits);
DWG_AEC_DECL (AECImpStairComponent);
DWG_AEC_DECL (AECImpStairCustomComponent);
DWG_AEC_DECL (AECImpStairFlight);
DWG_AEC_DECL (AECImpStairFlightArc);
DWG_AEC_DECL (AECImpStairFlightLinear);
DWG_AEC_DECL (AECImpStairStyle);
DWG_AEC_DECL (AECImpStairTurn);
DWG_AEC_DECL (AECImpStdSizeOpeningList);
DWG_AEC_DECL (AECImpWall);
DWG_AEC_DECL (AECImpWallArc);
DWG_AEC_DECL (AECImpWallLinear);
DWG_AEC_DECL (AECImpWallModStyle);
DWG_AEC_DECL (AECImpWallStyle);
DWG_AEC_DECL (AECImpWindow);
DWG_AEC_DECL (AECImpWindowAssembly);
DWG_AEC_DECL (AECImpWindowAssemblyStyle);
DWG_AEC_DECL (AECImpWindowStyle);
DWG_AEC_DECL (AECImpZone);
DWG_AEC_DECL (AECImpZoneDefNode);
DWG_AEC_DECL (AECZoneDefNode);
DWG_AEC_DECL (AECImpZoneDef);
DWG_AEC_DECL (AECImpZoneStyle);
DWG_AEC_DECL (AECIndexSpecifier);
DWG_AEC_DECL (AECIndexSpecifierBoundaryEdge);
DWG_AEC_DECL (AECIndexSpecifierExplicit);
DWG_AEC_DECL (AECIndexSpecifierLocation);
DWG_AEC_DECL (AECInstanceBasedValue);
DWG_AEC_DECL (AECInterferenceEntityData);
DWG_AEC_DECL (AECInterferenceEntityProfileData);
DWG_AEC_DECL (AECLayerKeyDefinition);
DWG_AEC_DECL (AECLayoutCurveNode);
DWG_AEC_DECL (AECLayoutGrid2dCell);
DWG_AEC_DECL (AECLayoutGrid2dNode);
DWG_AEC_DECL (AECLayoutGrid3dCell);
DWG_AEC_DECL (AECLayoutGrid3dNode);
DWG_AEC_DECL (AECLayoutVolume);
DWG_AEC_DECL (AECLayoutGrid3dVolume);
DWG_AEC_DECL (AECLineWorkComponent);
DWG_AEC_DECL (AECLineWorkRule);
DWG_AEC_DECL (AECMvBlockAttribute);
DWG_AEC_DECL (AECMvBlockDispRepDef);
DWG_AEC_DECL (AECMvBlockViewDefinition);
DWG_AEC_DECL (AECMvBlockViewInstance);
DWG_AEC_DECL (AECOverride);
DWG_AEC_DECL (AECOverrideCalculationModifier);
DWG_AEC_DECL (AECOverrideCanBoundSpaces);
DWG_AEC_DECL (AECOverrideDispProps);
DWG_AEC_DECL (AECOverrideHatchAlignment);
DWG_AEC_DECL (AECOverrideMask);
DWG_AEC_DECL (AECOverrideMaterialAssignment);
DWG_AEC_DECL (AECOverrideScheduleDataLocation);
DWG_AEC_DECL (AECProperty);
DWG_AEC_DECL (AECPropertyDef);
DWG_AEC_DECL (AECPropertyDefAnchor);
DWG_AEC_DECL (AECPropertyDefClassification);
DWG_AEC_DECL (AECPropertyDefFormula);
DWG_AEC_DECL (AECPropertyDefGraphic);
DWG_AEC_DECL (AECPropertyDefLocation);
DWG_AEC_DECL (AECPropertyDefMaterial);
DWG_AEC_DECL (AECPropertyDefProject);
DWG_AEC_DECL (AECRailing);
DWG_AEC_DECL (AECRailingHeightInfo);
DWG_AEC_DECL (AECRailingLowerProfile);
DWG_AEC_DECL (AECRailingPost);
DWG_AEC_DECL (AECRoofComp);
DWG_AEC_DECL (AECSDbDispPropsMember);
DWG_AEC_DECL (AECSDbDispPropsMemberLogical);
DWG_AEC_DECL (AECSDbDispPropsMemberProjected);
DWG_AEC_DECL (AECSDbDispPropsMemberPlan);
DWG_AEC_DECL (AECSDbDispPropsMemberPlanSketch);
DWG_AEC_DECL (AECSDbDispRepMemberProjected);
DWG_AEC_DECL (AECSDbDispRepMemberElevationDesign);
DWG_AEC_DECL (AECSDbDispRepMemberElevationDetail);
DWG_AEC_DECL (AECSDbDispRepMemberLogical);
DWG_AEC_DECL (AECSDbDispRepMemberModel);
DWG_AEC_DECL (AECSDbDispRepMemberModelDesign);
DWG_AEC_DECL (AECSDbDispRepMemberModelDetail);
DWG_AEC_DECL (AECSDbDispRepMemberPlan);
DWG_AEC_DECL (AECSDbDispRepMemberPlan100);
DWG_AEC_DECL (AECSDbDispRepMemberPlan50);
DWG_AEC_DECL (AECSDbDispRepMemberPlanDesign);
DWG_AEC_DECL (AECSDbDispRepMemberPlanDetail);
DWG_AEC_DECL (AECSDbDispRepMemberPlanSketch);
DWG_AEC_DECL (AECSDbMember);
DWG_AEC_DECL (AECSDbMemberNodeShape);
DWG_AEC_DECL (AECSDbMemberStyle);
DWG_AEC_DECL (AECSDbVarsStructureBase);
DWG_AEC_DECL (AECSImpMember);
DWG_AEC_DECL (AECSImpMemberNodeShape);
DWG_AEC_DECL (AECSImpMemberStyle);
DWG_AEC_DECL (AECSMemberBodyModifier);
DWG_AEC_DECL (AECSMemberComponent);
DWG_AEC_DECL (AECSMemberInterference);
DWG_AEC_DECL (AECSMemberNodeComponent);
DWG_AEC_DECL (AECSMemberNodeId);
DWG_AEC_DECL (AECSMemberNodeShapeDef);
DWG_AEC_DECL (AECSTrimPlane);
DWG_AEC_DECL (AECScheduleTableCellFormat);
DWG_AEC_DECL (AECScheduleTableCellFormatOverride);
DWG_AEC_DECL (AECScheduleTableSorting);
DWG_AEC_DECL (AECScheduleTableStyleHeaderNode);
DWG_AEC_DECL (AECScheduleTableStyleColumn);
DWG_AEC_DECL (AECScheduleTableStyleHeaderTreeNode);
DWG_AEC_DECL (AECScheduleTableStyleHeaderTree);
DWG_AEC_DECL (AECSectionSegment);
DWG_AEC_DECL (AECSectionVertex);
DWG_AEC_DECL (AECSlabCustomGeometry);
DWG_AEC_DECL (AECSlabCustomGeometryBody);
DWG_AEC_DECL (AECSlabInterference);
DWG_AEC_DECL (AECSlabStyleComp);
DWG_AEC_DECL (AECSlabStyleCompInstanceBasedValue);
DWG_AEC_DECL (AECSlabStyleCompPos);
DWG_AEC_DECL (AECSpaceEdge);
DWG_AEC_DECL (AECSpaceJoint);
DWG_AEC_DECL (AECSpaceObject);
DWG_AEC_DECL (AECSpaceOverrideCalculationModifier);
DWG_AEC_DECL (AECSpaceSurface);
DWG_AEC_DECL (AECStairBodyModifier);
DWG_AEC_DECL (AECStairCalculatorData);
DWG_AEC_DECL (AECStairCalculatorLimits);
DWG_AEC_DECL (AECStairCompDef);
DWG_AEC_DECL (AECStairComponent);
DWG_AEC_DECL (AECStairCreator);
DWG_AEC_DECL (AECStairCreatorCustom);
DWG_AEC_DECL (AECStairCreatorMultiLanding);
DWG_AEC_DECL (AECStairCreatorSpiral);
DWG_AEC_DECL (AECStairCreatorUShaped);
DWG_AEC_DECL (AECStairCustomComponent);
DWG_AEC_DECL (AECStairCustomTreadDef);
DWG_AEC_DECL (AECStairFlight);
DWG_AEC_DECL (AECStairFlightSpan);
DWG_AEC_DECL (AECStairInterference);
DWG_AEC_DECL (AECStairStringerCompDef);
DWG_AEC_DECL (AECStairTurn);
DWG_AEC_DECL (AECStdSizeOpening);
DWG_AEC_DECL (AEC_OdGeCurve3d);
DWG_AEC_DECL (AECStorageArc);
DWG_AEC_DECL (AECStorageFace);
DWG_AEC_DECL (AECStorageHatch);
DWG_AEC_DECL (AECStoragePline);
DWG_AEC_DECL (AECStoragePoint);
DWG_AEC_DECL (AECStorageShell);
DWG_AEC_DECL (AECSubObj);
DWG_AEC_DECL (AECUnitVar);
DWG_AEC_DECL (AECViewRelatedOverride);
DWG_AEC_DECL (AECWallStyleOverride);
DWG_AEC_DECL (AECWallCleanupRadiusOverride);
DWG_AEC_DECL (AECWallCompOverride);
DWG_AEC_DECL (AECWallCustomGeometry);
DWG_AEC_DECL (AECWallCustomGeometryBody);
DWG_AEC_DECL (AECWallCustomGeometrySweep);
DWG_AEC_DECL (AECWallCutLine);
DWG_AEC_DECL (AECWallCutLineAnchor);
DWG_AEC_DECL (AECWallElev);
DWG_AEC_DECL (AECWallInterference);
DWG_AEC_DECL (AECWallMergeInfo);
DWG_AEC_DECL (AECWallModifier);
DWG_AEC_DECL (AECWallStyleComp);
DWG_AEC_DECL (AECWallStyleCompPos);
DWG_AEC_DECL (AECWallStyleEndcapOverride);
DWG_AEC_DECL (AECWallStylePriorityOverride);
DWG_AEC_DECL (AECWindowMuntinsBlock);
DWG_AEC_DECL (AECZoneInterferenceData);
DWG_AEC_DECL (AecCvViewSection);

#ifdef IS_DECODER
/* the class of a registered imp class id */
static Dwg_AEC_Type
aec_type_of_classid (const BITCODE_BS classid)
{
  switch (classid)
    {
    case 0:
      return DWG_AEC_TYPE_AECAnchorToCurveX;
    case 1:
      return DWG_AEC_TYPE_AECAnchorToCurveY;
    case 2:
      return DWG_AEC_TYPE_AECAnchorToCurveZ;
    case 3:
      return DWG_AEC_TYPE_AECBrepFacets;
    case 7:
      return DWG_AEC_TYPE_AECCustomGridNode;
    case 9:
      return DWG_AEC_TYPE_AECDispCompEnt;
    case 10:
      return DWG_AEC_TYPE_AECDispCompHatch;
    case 11:
      return DWG_AEC_TYPE_AECGeCompCurve2d;
    case 12:
      return DWG_AEC_TYPE_AECGeCustomGrid;
    case 13:
      return DWG_AEC_TYPE_AECGeCustomGridSegment;
    case 16:
      return DWG_AEC_TYPE_AECGeGridUVRadial;
    case 17:
      return DWG_AEC_TYPE_AECGeGridUVRect;
    case 19:
      return DWG_AEC_TYPE_AECGeGridUVWRect;
    case 20:
      return DWG_AEC_TYPE_AECGeNgCellAssignment;
    case 21:
      return DWG_AEC_TYPE_AECGeNestedGridDef;
    case 23:
      return DWG_AEC_TYPE_AECGeNestedGridDivisionDivideBy;
    case 24:
      return DWG_AEC_TYPE_AECGeNestedGridDivisionManual;
    case 25:
      return DWG_AEC_TYPE_AECGeNestedGridDivisionManualEdgeDef;
    case 26:
      return DWG_AEC_TYPE_AECGeNestedGridDivisionRepeat;
    case 27:
      return DWG_AEC_TYPE_AECGeNestedGridEdgeDef;
    case 28:
      return DWG_AEC_TYPE_AECGeNestedGridSegment;
    case 29:
      return DWG_AEC_TYPE_AECGeNgCellMergeData;
    case 30:
      return DWG_AEC_TYPE_AECGePolyline2d;
    case 31:
      return DWG_AEC_TYPE_AECGeProfile;
    case 32:
      return DWG_AEC_TYPE_AECGeRing;
    case 33:
      return DWG_AEC_TYPE_AECGeSegment2d;
    case 35:
      return DWG_AEC_TYPE_AECGridAssemblyCell;
    case 36:
      return DWG_AEC_TYPE_AECGridAssemblyEdge;
    case 37:
      return DWG_AEC_TYPE_AECImpAnchor;
    case 38:
      return DWG_AEC_TYPE_AECImpAnchorEntToCurve;
    case 39:
      return DWG_AEC_TYPE_AECImpAnchorEntToGridAssembly;
    case 40:
      return DWG_AEC_TYPE_AECImpAnchorEntToLayoutCell;
    case 41:
      return DWG_AEC_TYPE_AECImpAnchorEntToLayoutNode;
    case 42:
      return DWG_AEC_TYPE_AECImpAnchorEntToLayoutVolume;
    case 43:
      return DWG_AEC_TYPE_AECImpAnchorLeadEntToNode;
    case 44:
      return DWG_AEC_TYPE_AECImpAnchorToRef;
    case 45:
      return DWG_AEC_TYPE_AECImpArray;
    case 48:
      return DWG_AEC_TYPE_AECImpCamera;
    case 50:
      return DWG_AEC_TYPE_AECImpClipVol;
    case 51:
      return DWG_AEC_TYPE_AECImpClipVolRes;
    case 52:
      return DWG_AEC_TYPE_AECImpDictRecord;
    case 53:
      return DWG_AEC_TYPE_AECImpDispRepConfig;
    case 54:
      return DWG_AEC_TYPE_AECImpDispRepSet;
    case 56:
      return DWG_AEC_TYPE_AECImpEntRef;
    case 60:
      return DWG_AEC_TYPE_AECImpGridAssemblyStyle;
    case 61:
      return DWG_AEC_TYPE_AECImpLayerKeyStyle;
    case 62:
      return DWG_AEC_TYPE_AECImpLayoutCurve;
    case 63:
      return DWG_AEC_TYPE_AECImpLayoutGrid2d;
    case 64:
      return DWG_AEC_TYPE_AECImpLayoutGrid3d;
    case 66:
      return DWG_AEC_TYPE_AECImpMaskBlockDef;
    case 67:
      return DWG_AEC_TYPE_AECImpMaskBlockRef;
    case 70:
      return DWG_AEC_TYPE_AECImpMassElemArch;
    case 71:
      return DWG_AEC_TYPE_AECImpMassElemBarrelVault;
    case 72:
      return DWG_AEC_TYPE_AECImpMassElemBox;
    case 73:
      return DWG_AEC_TYPE_AECImpMassElemBRep;
    case 74:
      return DWG_AEC_TYPE_AECImpMassElemCone;
    case 75:
      return DWG_AEC_TYPE_AECImpMassElemCylinder;
    case 76:
      return DWG_AEC_TYPE_AECImpMassElemDome;
    case 77:
      return DWG_AEC_TYPE_AECImpMassElemDoric;
    case 78:
      return DWG_AEC_TYPE_AECImpMassElemExtrusion;
    case 79:
      return DWG_AEC_TYPE_AECImpMassElemGable;
    case 80:
      return DWG_AEC_TYPE_AECImpMassElemIsoc;
    case 81:
      return DWG_AEC_TYPE_AECImpMassElemPyramid;
    case 82:
      return DWG_AEC_TYPE_AECImpMassElemRevolution;
    case 83:
      return DWG_AEC_TYPE_AECImpMassElemRightTriangle;
    case 84:
      return DWG_AEC_TYPE_AECImpMassElemSphere;
    case 85:
      return DWG_AEC_TYPE_AECImpMassGroup;
    case 86:
      return DWG_AEC_TYPE_AECImpMvBlockDef;
    case 87:
      return DWG_AEC_TYPE_AECImpMvBlockRef;
    case 88:
      return DWG_AEC_TYPE_AECImpObj;
    case 89:
      return DWG_AEC_TYPE_AECImpPolygon;
    case 90:
      return DWG_AEC_TYPE_AECImpPolygonStyle;
    case 91:
      return DWG_AEC_TYPE_AECImpProfileDef;
    case 92:
      return DWG_AEC_TYPE_AECImpSlice;
    case 96:
      return DWG_AEC_TYPE_AECIndexSpecifierBoundaryEdge;
    case 97:
      return DWG_AEC_TYPE_AECIndexSpecifierExplicit;
    case 98:
      return DWG_AEC_TYPE_AECIndexSpecifierLocation;
    case 99:
      return DWG_AEC_TYPE_AECLayerKeyDefinition;
    case 101:
      return DWG_AEC_TYPE_AECLayoutCurveNode;
    case 102:
      return DWG_AEC_TYPE_AECLayoutGrid2dCell;
    case 103:
      return DWG_AEC_TYPE_AECLayoutGrid2dNode;
    case 104:
      return DWG_AEC_TYPE_AECLayoutGrid3dCell;
    case 105:
      return DWG_AEC_TYPE_AECLayoutGrid3dNode;
    case 106:
      return DWG_AEC_TYPE_AECLayoutGrid3dVolume;
    case 109:
      return DWG_AEC_TYPE_AECMvBlockAttribute;
    case 110:
      return DWG_AEC_TYPE_AECMvBlockDispRepDef;
    case 111:
      return DWG_AEC_TYPE_AECMvBlockViewDefinition;
    case 112:
      return DWG_AEC_TYPE_AECMvBlockViewInstance;
    case 114:
      return DWG_AEC_TYPE_AECOverrideDispProps;
    case 115:
      return DWG_AEC_TYPE_AECOverrideMask;
    case 116:
      return DWG_AEC_TYPE_AECStorageArc;
    case 117:
      return DWG_AEC_TYPE_AECStorageFace;
    case 118:
      return DWG_AEC_TYPE_AECStoragePline;
    case 119:
      return DWG_AEC_TYPE_AECStorageShell;
    case 122:
      return DWG_AEC_TYPE_AECSectionSegment;
    case 123:
      return DWG_AEC_TYPE_AECSectionVertex;
    case 124:
      return DWG_AEC_TYPE_AECImpAnchorMVBToUCS;
    case 125:
      return DWG_AEC_TYPE_AECDispComp2dSection;
    case 127:
      return DWG_AEC_TYPE_AECGaCleanupButt;
    case 128:
      return DWG_AEC_TYPE_AECGaCleanupMitreDouble;
    case 129:
      return DWG_AEC_TYPE_AECGaCleanupMitreSingle;
    case 130:
      return DWG_AEC_TYPE_AECGaComponentSet;
    case 131:
      return DWG_AEC_TYPE_AECGaInterference;
    case 132:
      return DWG_AEC_TYPE_AECGeCustomAssemblyDef;
    case 134:
      return DWG_AEC_TYPE_AECGeNgCellOverride;
    case 135:
      return DWG_AEC_TYPE_AECGeNgEdgeAssignment;
    case 136:
      return DWG_AEC_TYPE_AECGeNgEdgeOverride;
    case 137:
      return DWG_AEC_TYPE_AECGeNgEdgeProfileOverride;
    case 138:
      return DWG_AEC_TYPE_AECImp2dSection;
    case 139:
      return DWG_AEC_TYPE_AECImp2dSectionStyle;
    case 140:
      return DWG_AEC_TYPE_AECLineWorkComponent;
    case 141:
      return DWG_AEC_TYPE_AECLineWorkRule;
    case 147:
      return DWG_AEC_TYPE_AECImpBlockRefPathDictRec;
    case 148:
      return DWG_AEC_TYPE_AEC2dSectionHatchRegion;
    case 149:
      return DWG_AEC_TYPE_AEC2dSectionSegmentGroup;
    case 150:
      return DWG_AEC_TYPE_AECGeNgDivisionOverride;
    case 155:
      return DWG_AEC_TYPE_AECImpClassificationDef;
    case 156:
      return DWG_AEC_TYPE_AECImpClassificationSystemDef;
    case 163:
      return DWG_AEC_TYPE_AECImpMassElemStyle;
    case 164:
      return DWG_AEC_TYPE_AECImpMaterialDef;
    case 171:
      return DWG_AEC_TYPE_AECOverrideHatchAlignment;
    case 172:
      return DWG_AEC_TYPE_AECOverrideMaterialAssignment;
    case 174:
      return DWG_AEC_TYPE_AECStorageHatch;
    case 179:
      return DWG_AEC_TYPE_AECImpAnchorEntToEnt;
    case 180:
      return DWG_AEC_TYPE_AECInterferenceEntityData;
    case 181:
      return DWG_AEC_TYPE_AECImpPoint;
    case 183:
      return DWG_AEC_TYPE_AECAttributeAecId;
    case 184:
      return DWG_AEC_TYPE_AECImp2dSectionUnkSubObj;
    case 187:
      return DWG_AEC_TYPE_AECClassificationTree;
    case 188:
      return DWG_AEC_TYPE_AECImpListDefinition;
    case 189:
      return DWG_AEC_TYPE_AECDbObjectIdNotificationData;
    case 190:
      return DWG_AEC_TYPE_AECDisplayThemeCellFormat;
    case 191:
      return DWG_AEC_TYPE_AECDisplayThemeComponentBase;
    case 193:
      return DWG_AEC_TYPE_AECImpDisplayTheme;
    case 194:
      return DWG_AEC_TYPE_AECImpDisplayThemeStyle;
    case 196:
      return DWG_AEC_TYPE_AECOverrideCanBoundSpaces;
    case 197:
      return DWG_AEC_TYPE_AECAttributeUnknown1;
    case 198:
      return DWG_AEC_TYPE_AECGeometryVersionContainer;
    case 500:
      return DWG_AEC_TYPE_AECCustomOpeningBlock;
    case 501:
      return DWG_AEC_TYPE_AECCustomOpenFillerBlock;
    case 502:
      return DWG_AEC_TYPE_AECCustomDoorBlock;
    case 503:
      return DWG_AEC_TYPE_AECCustomWindowBlock;
    case 504:
      return DWG_AEC_TYPE_AECWindowMuntinsBlock;
    case 505:
      return DWG_AEC_TYPE_AECContentBlock;
    case 506:
      return DWG_AEC_TYPE_AECEdgeJointConnection;
    case 513:
      return DWG_AEC_TYPE_AECGeSlabLoop;
    case 514:
      return DWG_AEC_TYPE_AECGeNestedGridInfillArch;
    case 515:
      return DWG_AEC_TYPE_AECGeNestedGridDivisionByRise;
    case 516:
      return DWG_AEC_TYPE_AECGeNestedGridDivisionByBaseHeights;
    case 517:
      return DWG_AEC_TYPE_AECGeRoofProfile;
    case 518:
      return DWG_AEC_TYPE_AECGeRoofBody;
    case 519:
      return DWG_AEC_TYPE_AECGeRoofFace;
    case 520:
      return DWG_AEC_TYPE_AECGeRoofLine;
    case 522:
      return DWG_AEC_TYPE_AECGeCompSegment;
    case 523:
      return DWG_AEC_TYPE_AECGeRoofSegment;
    case 524:
      return DWG_AEC_TYPE_AECGeSlabEdge;
    case 525:
      return DWG_AEC_TYPE_AECGeSlabFace;
    case 526:
      return DWG_AEC_TYPE_AECImpAnchorEntToSpaceBoundary;
    case 527:
      return DWG_AEC_TYPE_AECImpAnchorEntToWall;
    case 528:
      return DWG_AEC_TYPE_AECImpAnchorOpeningBaseToWall;
    case 529:
      return DWG_AEC_TYPE_AECImpAnchorWinAssemblyToWall;
    case 530:
      return DWG_AEC_TYPE_AECImpAnchorBubToColumnGrid;
    case 533:
      return DWG_AEC_TYPE_AECImpAnchorRailingToStair;
    case 534:
      return DWG_AEC_TYPE_AECImpAnchorFreeRailingToStair;
    case 536:
      return DWG_AEC_TYPE_AECImpCleanupGroupDef;
    case 537:
      return DWG_AEC_TYPE_AECImpDoorStyle;
    case 538:
      return DWG_AEC_TYPE_AECImpEndcapStyle;
    case 539:
      return DWG_AEC_TYPE_AECImpCurtainWallLayoutStyle;
    case 540:
      return DWG_AEC_TYPE_AECImpCurtainWallUnitStyle;
    case 541:
      return DWG_AEC_TYPE_AECImpWindowAssemblyStyle;
    case 542:
      return DWG_AEC_TYPE_AECImpSpaceStyle;
    case 543:
      return DWG_AEC_TYPE_AECImpStairStyle;
    case 544:
      return DWG_AEC_TYPE_AECImpRailingStyle;
    case 545:
      return DWG_AEC_TYPE_AECImpStdSizeOpeningList;
    case 546:
      return DWG_AEC_TYPE_AECImpWallModStyle;
    case 547:
      return DWG_AEC_TYPE_AECImpWallStyle;
    case 548:
      return DWG_AEC_TYPE_AECImpWindowStyle;
    case 549:
      return DWG_AEC_TYPE_AECImpDcContent;
    case 550:
      return DWG_AEC_TYPE_AECImpSlabStyle;
    case 551:
      return DWG_AEC_TYPE_AECImpSlabEdgeStyle;
    case 552:
      return DWG_AEC_TYPE_AECImpCurtainWallLayout;
    case 553:
      return DWG_AEC_TYPE_AECImpCurtainWallUnit;
    case 554:
      return DWG_AEC_TYPE_AECImpWindowAssembly;
    case 555:
      return DWG_AEC_TYPE_AECImpSpace;
    case 558:
      return DWG_AEC_TYPE_AECImpDoor;
    case 559:
      return DWG_AEC_TYPE_AECImpWindow;
    case 560:
      return DWG_AEC_TYPE_AECImpOpening;
    case 561:
      return DWG_AEC_TYPE_AECImpRailing;
    case 562:
      return DWG_AEC_TYPE_AECImpRoof;
    case 563:
      return DWG_AEC_TYPE_AECImpSlab;
    case 565:
      return DWG_AEC_TYPE_AECImpSpaceBoundary;
    case 566:
      return DWG_AEC_TYPE_AECImpStair;
    case 568:
      return DWG_AEC_TYPE_AECImpWallArc;
    case 569:
      return DWG_AEC_TYPE_AECImpWallLinear;
    case 570:
      return DWG_AEC_TYPE_AECImpRail;
    case 572:
      return DWG_AEC_TYPE_AECImpRailingVerticalCompMassing;
    case 574:
      return DWG_AEC_TYPE_AECCustomRailingBlock;
    case 575:
      return DWG_AEC_TYPE_AECCustomRailingProfile;
    case 576:
      return DWG_AEC_TYPE_AECImpStairCalculatorData;
    case 577:
      return DWG_AEC_TYPE_AECImpStairCalculatorLimits;
    case 582:
      return DWG_AEC_TYPE_AECRailing;
    case 583:
      return DWG_AEC_TYPE_AECRailingLowerProfile;
    case 585:
      return DWG_AEC_TYPE_AECBaluster;
    case 586:
      return DWG_AEC_TYPE_AECRailingPost;
    case 587:
      return DWG_AEC_TYPE_AECImpRailingPostDef;
    case 588:
      return DWG_AEC_TYPE_AECRoofComp;
    case 589:
      return DWG_AEC_TYPE_AECSpaceEdge;
    case 591:
      return DWG_AEC_TYPE_AECSpaceJoint;
    case 592:
      return DWG_AEC_TYPE_AECSpaceObject;
    case 593:
      return DWG_AEC_TYPE_AECStairCalculatorData;
    case 594:
      return DWG_AEC_TYPE_AECStairCalculatorLimits;
    case 596:
      return DWG_AEC_TYPE_AECStairStringerCompDef;
    case 598:
      return DWG_AEC_TYPE_AECStairCreatorMultiLanding;
    case 599:
      return DWG_AEC_TYPE_AECStairCreatorSpiral;
    case 600:
      return DWG_AEC_TYPE_AECStairCreatorUShaped;
    case 635:
      return DWG_AEC_TYPE_AECStairFlight;
    case 636:
      return DWG_AEC_TYPE_AECStairTurn;
    case 639:
      return DWG_AEC_TYPE_AECImpStairFlightLinear;
    case 640:
      return DWG_AEC_TYPE_AECImpStairFlightArc;
    case 641:
      return DWG_AEC_TYPE_AECImpStairTurn;
    case 642:
      return DWG_AEC_TYPE_AECStdSizeOpening;
    case 644:
      return DWG_AEC_TYPE_AECWallCustomGeometryBody;
    case 645:
      return DWG_AEC_TYPE_AECWallCustomGeometrySweep;
    case 646:
      return DWG_AEC_TYPE_AECWallCutLine;
    case 647:
      return DWG_AEC_TYPE_AECWallCutLineAnchor;
    case 648:
      return DWG_AEC_TYPE_AECWallElev;
    case 649:
      return DWG_AEC_TYPE_AECWallMergeInfo;
    case 650:
      return DWG_AEC_TYPE_AECWallInterference;
    case 651:
      return DWG_AEC_TYPE_AECWallModifier;
    case 652:
      return DWG_AEC_TYPE_AECWallStyleComp;
    case 653:
      return DWG_AEC_TYPE_AECWallStyleCompPos;
    case 655:
      return DWG_AEC_TYPE_AECWallStyleEndcapOverride;
    case 656:
      return DWG_AEC_TYPE_AECWallStylePriorityOverride;
    case 657:
      return DWG_AEC_TYPE_AECWallCleanupRadiusOverride;
    case 658:
      return DWG_AEC_TYPE_AECSlabStyleComp;
    case 659:
      return DWG_AEC_TYPE_AECSlabInterference;
    case 660:
      return DWG_AEC_TYPE_AECDispCompGaCustom;
    case 661:
      return DWG_AEC_TYPE_AECGaCustomBlock;
    case 662:
      return DWG_AEC_TYPE_AECGeNestedGridDivisionPline;
    case 664:
      return DWG_AEC_TYPE_AECDoorMuntinsBlock;
    case 670:
      return DWG_AEC_TYPE_AECImpAnchorEntToStairLanding;
    case 671:
      return DWG_AEC_TYPE_AECImpAnchorRailingToObjects;
    case 674:
      return DWG_AEC_TYPE_AECImpOpeningEndcapStyle;
    case 689:
      return DWG_AEC_TYPE_AECStairFlightSpan;
    case 696:
      return DWG_AEC_TYPE_AECStairCreatorCustom;
    case 697:
      return DWG_AEC_TYPE_AECImpStairCustomComponent;
    case 698:
      return DWG_AEC_TYPE_AECStairCustomTreadDef;
    case 699:
      return DWG_AEC_TYPE_AECSlabStyleCompPos;
    case 702:
      return DWG_AEC_TYPE_AECSlabCustomGeometryBody;
    case 703:
      return DWG_AEC_TYPE_AECSpaceSurface;
    case 704:
      return DWG_AEC_TYPE_AECSpaceSurfaceComponent;
    case 705:
      return DWG_AEC_TYPE_AECStairCustomComponent;
    case 707:
      return DWG_AEC_TYPE_AECImpSpaceModifier;
    case 708:
      return DWG_AEC_TYPE_AECImpZone;
    case 709:
      return DWG_AEC_TYPE_AECImpZoneDef;
    case 711:
      return DWG_AEC_TYPE_AECImpZoneStyle;
    case 712:
      return DWG_AEC_TYPE_AECSpaceOverrideCalculationModifier;
    case 713:
      return DWG_AEC_TYPE_AECZoneDefNode;
    case 716:
      return DWG_AEC_TYPE_AECWallCompOverride;
    case 720:
      return DWG_AEC_TYPE_AECImpSpaceFreeform;
    case 722:
      return DWG_AEC_TYPE_AECImpSpaceExtrusion;
    case 723:
      return DWG_AEC_TYPE_AECImpSpace2d;
    case 1000:
      return DWG_AEC_TYPE_AECImpAnchorTagToEnt;
    case 1001:
      return DWG_AEC_TYPE_AECImpPropertySet;
    case 1002:
      return DWG_AEC_TYPE_AECImpPropertySetDef;
    case 1003:
      return DWG_AEC_TYPE_AECImpScheduleDataFormat;
    case 1006:
      return DWG_AEC_TYPE_AECProperty;
    case 1007:
      return DWG_AEC_TYPE_AECPropertyDef;
    case 1008:
      return DWG_AEC_TYPE_AECImpPropSetOverrideContainer;
    case 1009:
      return DWG_AEC_TYPE_AECOverrideScheduleDataLocation;
    case 1010:
      return DWG_AEC_TYPE_AECPropertyDefClassification;
    case 1011:
      return DWG_AEC_TYPE_AECPropertyDefFormula;
    case 1012:
      return DWG_AEC_TYPE_AECPropertyDefLocation;
    case 1013:
      return DWG_AEC_TYPE_AECPropertyDefMaterial;
    case 1014:
      return DWG_AEC_TYPE_AECPropertyDefProject;
    case 1015:
      return DWG_AEC_TYPE_AECFormulaDataProp;
    case 1016:
      return DWG_AEC_TYPE_AECFormulaDataQuantity;
    case 1018:
      return DWG_AEC_TYPE_AECDisplayThemeScheduleDataRule;
    case 1019:
      return DWG_AEC_TYPE_AECImpAnchorExtendedTagToEnt;
    case 1020:
      return DWG_AEC_TYPE_AECPropertyDefAnchor;
    case 1021:
      return DWG_AEC_TYPE_AECPropertyDefGraphic;
    case 1500:
      return DWG_AEC_TYPE_AECImpScheduleTable;
    case 1501:
      return DWG_AEC_TYPE_AECImpScheduleTableStyle;
    case 1502:
      return DWG_AEC_TYPE_AECScheduleTableCellFormat;
    case 1503:
      return DWG_AEC_TYPE_AECScheduleTableCellFormatOverride;
    case 1504:
      return DWG_AEC_TYPE_AECScheduleTableSorting;
    case 1505:
      return DWG_AEC_TYPE_AECScheduleTableStyleColumn;
    case 1507:
      return DWG_AEC_TYPE_AECScheduleTableStyleHeaderTree;
    case 1508:
      return DWG_AEC_TYPE_AECScheduleTableStyleHeaderTreeNode;
    case 2502:
      return DWG_AEC_TYPE_AECStairInterference;
    case 2503:
      return DWG_AEC_TYPE_AECStairBodyModifier;
    case 5000:
      return DWG_AEC_TYPE_AECImpDimensionGroup;
    case 5002:
      return DWG_AEC_TYPE_AECImpDimensionStyle;
    case 5003:
      return DWG_AEC_TYPE_AECImpAssociativeDimensionChain;
    case 5004:
      return DWG_AEC_TYPE_AECImpAnchorToNRef;
    case 5005:
      return DWG_AEC_TYPE_AECViewRelatedOverride;
    case 5006:
      return DWG_AEC_TYPE_AECDimensionOverrideExtLine;
    case 5007:
      return DWG_AEC_TYPE_AECDimensionOverrideSegment;
    case 5008:
      return DWG_AEC_TYPE_AECDimensionOverrideDataOffset;
    case 5009:
      return DWG_AEC_TYPE_AECDimensionOverrideDataText;
    case 5010:
      return DWG_AEC_TYPE_AECDimensionOverrideDataVisibility;
    case 5011:
      return DWG_AEC_TYPE_AECDimensionOverrideKeyExtensionLine;
    case 5012:
      return DWG_AEC_TYPE_AECDimensionOverrideKeySegment;
    case 5013:
      return DWG_AEC_TYPE_AECDimensionOverrideKeySegmentAtIndex;
    case 5014:
      return DWG_AEC_TYPE_AECDimensionOverrideDimTarget;
    case 5015:
      return DWG_AEC_TYPE_AECDimensionOverrideDataTargetExtLinePositions;
    case 5017:
      return DWG_AEC_TYPE_AECDimensionOverrideKeyDimTargetComponents;
    case 5021:
      return DWG_AEC_TYPE_AECImpAnchorPointToEnt;
    case 5500:
      return DWG_AEC_TYPE_AECImpAreaGroupDef;
    case 5501:
      return DWG_AEC_TYPE_AECImpArea;
    case 5502:
      return DWG_AEC_TYPE_AECImpAreaStyle;
    case 5503:
      return DWG_AEC_TYPE_AECImpAreaProposalNames;
    case 5504:
      return DWG_AEC_TYPE_AECImpAreaModifier;
    case 5505:
      return DWG_AEC_TYPE_AECImpAreaGroupStyle;
    case 5506:
      return DWG_AEC_TYPE_AECImpAreaGroup;
    case 5508:
      return DWG_AEC_TYPE_AECAreaGroupDefNode;
    case 5510:
      return DWG_AEC_TYPE_AECOverrideCalculationModifier;
    case 20003:
      return DWG_AEC_TYPE_AECCustomMemberBlock;
    case 20015:
      return DWG_AEC_TYPE_AECSImpMember;
    case 20016:
      return DWG_AEC_TYPE_AECSImpMemberNodeShape;
    case 20017:
      return DWG_AEC_TYPE_AECSImpMemberStyle;
    case 20022:
      return DWG_AEC_TYPE_AECSMemberComponent;
    case 20023:
      return DWG_AEC_TYPE_AECSMemberNodeComponent;
    case 20024:
      return DWG_AEC_TYPE_AECSMemberNodeId;
    case 20025:
      return DWG_AEC_TYPE_AECSMemberNodeShapeDef;
    case 20026:
      return DWG_AEC_TYPE_AECSTrimPlane;
    case 20027:
      return DWG_AEC_TYPE_AECSMemberBodyModifier;
    case 20028:
      return DWG_AEC_TYPE_AECSMemberInterference;
    default:
      return DWG_AEC_TYPE_NONE;
    }
}

static const struct aec_classname
{
  const char *const name;
  const Dwg_AEC_Type type;
} aec_classnames[] = {
  { "AECAttributeUnknown1", DWG_AEC_TYPE_AECAttributeUnknown1 },
  { "AECDimensionOverrideDimTarget", DWG_AEC_TYPE_AECDimensionOverrideDimTarget },
  { "AECDimensionOverrideKeyDimTarget", DWG_AEC_TYPE_AECDimensionOverrideKeyDimTarget },
  { "AECDimensionOverrideKeyDimTargetComponents", DWG_AEC_TYPE_AECDimensionOverrideKeyDimTargetComponents },
  { "AECImp2dSectionUnkSubObj", DWG_AEC_TYPE_AECImp2dSectionUnkSubObj },
  { "AECImpObj", DWG_AEC_TYPE_AECSpaceSurfaceData },
  { "Aec2dSectionHatchRegion", DWG_AEC_TYPE_AEC2dSectionHatchRegion },
  { "Aec2dSectionSegmentGroup", DWG_AEC_TYPE_AEC2dSectionSegmentGroup },
  { "AecAbstractTreeNodeSpace", DWG_AEC_TYPE_AECAbstractTreeNodeSpace },
  { "AecAnchorToCurveX", DWG_AEC_TYPE_AECAnchorToCurveX },
  { "AecAnchorToCurveY", DWG_AEC_TYPE_AECAnchorToCurveY },
  { "AecAnchorToCurveZ", DWG_AEC_TYPE_AECAnchorToCurveZ },
  { "AecAreaGroupDefNode", DWG_AEC_TYPE_AECAreaGroupDefNode },
  { "AecAttribute", DWG_AEC_TYPE_AECAttribute },
  { "AecAttributeAecId", DWG_AEC_TYPE_AECAttributeAecId },
  { "AecBaluster", DWG_AEC_TYPE_AECBaluster },
  { "AecBrepFacets", DWG_AEC_TYPE_AECBrepFacets },
  { "AecClassificationArray", DWG_AEC_TYPE_AECClassificationArray },
  { "AecClassificationTree", DWG_AEC_TYPE_AECClassificationTree },
  { "AecContentBlock", DWG_AEC_TYPE_AECContentBlock },
  { "AecCustomDoorBlock", DWG_AEC_TYPE_AECCustomDoorBlock },
  { "AecCustomGridNode", DWG_AEC_TYPE_AECCustomGridNode },
  { "AecCustomMemberBlock", DWG_AEC_TYPE_AECCustomMemberBlock },
  { "AecCustomOpenFillerBlock", DWG_AEC_TYPE_AECCustomOpenFillerBlock },
  { "AecCustomOpeningBlock", DWG_AEC_TYPE_AECCustomOpeningBlock },
  { "AecCustomRailingBlock", DWG_AEC_TYPE_AECCustomRailingBlock },
  { "AecCustomRailingProfile", DWG_AEC_TYPE_AECCustomRailingProfile },
  { "AecCustomRailingRepresentation", DWG_AEC_TYPE_AECCustomRailingRepresentation },
  { "AecCustomWindowBlock", DWG_AEC_TYPE_AECCustomWindowBlock },
  { "AecDbObjectIdNotificationData", DWG_AEC_TYPE_AECDbObjectIdNotificationData },
  { "AecDimensionOverride", DWG_AEC_TYPE_AECDimensionOverride },
  { "AecDimensionOverrideData", DWG_AEC_TYPE_AECDimensionOverrideData },
  { "AecDimensionOverrideDataOffset", DWG_AEC_TYPE_AECDimensionOverrideDataOffset },
  { "AecDimensionOverrideDataTargetExtLinePositions", DWG_AEC_TYPE_AECDimensionOverrideDataTargetExtLinePositions },
  { "AecDimensionOverrideDataText", DWG_AEC_TYPE_AECDimensionOverrideDataText },
  { "AecDimensionOverrideDataVisibility", DWG_AEC_TYPE_AECDimensionOverrideDataVisibility },
  { "AecDimensionOverrideExtLine", DWG_AEC_TYPE_AECDimensionOverrideExtLine },
  { "AecDimensionOverrideKeyExtensionLine", DWG_AEC_TYPE_AECDimensionOverrideKeyExtensionLine },
  { "AecDimensionOverrideKeyLogical", DWG_AEC_TYPE_AECDimensionOverrideKeyLogical },
  { "AecDimensionOverrideKeySegment", DWG_AEC_TYPE_AECDimensionOverrideKeySegment },
  { "AecDimensionOverrideKeySegmentAtIndex", DWG_AEC_TYPE_AECDimensionOverrideKeySegmentAtIndex },
  { "AecDimensionOverrideSegment", DWG_AEC_TYPE_AECDimensionOverrideSegment },
  { "AecDispComp", DWG_AEC_TYPE_AECDispComp },
  { "AecDispComp2dSection", DWG_AEC_TYPE_AECDispComp2dSection },
  { "AecDispCompEnt", DWG_AEC_TYPE_AECDispCompEnt },
  { "AecDispCompGaCustom", DWG_AEC_TYPE_AECDispCompGaCustom },
  { "AecDispCompHatch", DWG_AEC_TYPE_AECDispCompHatch },
  { "AecDisplayThemeCellFormat", DWG_AEC_TYPE_AECDisplayThemeCellFormat },
  { "AecDisplayThemeComponentBase", DWG_AEC_TYPE_AECDisplayThemeComponentBase },
  { "AecDisplayThemeRuleBase", DWG_AEC_TYPE_AECDisplayThemeRuleBase },
  { "AecDisplayThemeScheduleDataRule", DWG_AEC_TYPE_AECDisplayThemeScheduleDataRule },
  { "AecDoorMuntinsBlock", DWG_AEC_TYPE_AECDoorMuntinsBlock },
  { "AecEdgeJointConnection", DWG_AEC_TYPE_AECEdgeJointConnection },
  { "AecFormulaDataProp", DWG_AEC_TYPE_AECFormulaDataProp },
  { "AecFormulaDataQuantity", DWG_AEC_TYPE_AECFormulaDataQuantity },
  { "AecFreeformSpaceSurface", DWG_AEC_TYPE_AECFreeformSpaceSurface },
  { "AecFreeformSpaceSurfaceComponent", DWG_AEC_TYPE_AECFreeformSpaceSurfaceComponent },
  { "AecFreeformSpaceSurfaceCurved", DWG_AEC_TYPE_AECFreeformSpaceSurfaceCurved },
  { "AecFreeformSpaceSurfaceCylinder", DWG_AEC_TYPE_AECFreeformSpaceSurfaceCylinder },
  { "AecFreeformSpaceSurfacePlane", DWG_AEC_TYPE_AECFreeformSpaceSurfacePlane },
  { "AecGaCleanup", DWG_AEC_TYPE_AECGaCleanup },
  { "AecGaCleanupButt", DWG_AEC_TYPE_AECGaCleanupButt },
  { "AecGaCleanupMitreDouble", DWG_AEC_TYPE_AECGaCleanupMitreDouble },
  { "AecGaCleanupMitreSingle", DWG_AEC_TYPE_AECGaCleanupMitreSingle },
  { "AecGaComponentSet", DWG_AEC_TYPE_AECGaComponentSet },
  { "AecGaCustomBlock", DWG_AEC_TYPE_AECGaCustomBlock },
  { "AecGaInterference", DWG_AEC_TYPE_AECGaInterference },
  { "AecGeCompCurve2d", DWG_AEC_TYPE_AECGeCompCurve2d },
  { "AecGeCompSegment", DWG_AEC_TYPE_AECGeCompSegment },
  { "AecGeCustomAssemblyDef", DWG_AEC_TYPE_AECGeCustomAssemblyDef },
  { "AecGeCustomGrid", DWG_AEC_TYPE_AECGeCustomGrid },
  { "AecGeCustomGridSegment", DWG_AEC_TYPE_AECGeCustomGridSegment },
  { "AecGeGridAssemblyDef", DWG_AEC_TYPE_AECGeGridAssemblyDef },
  { "AecGeGridUV", DWG_AEC_TYPE_AECGeGridUV },
  { "AecGeGridUVRadial", DWG_AEC_TYPE_AECGeGridUVRadial },
  { "AecGeGridUVRect", DWG_AEC_TYPE_AECGeGridUVRect },
  { "AecGeGridUVW", DWG_AEC_TYPE_AECGeGridUVW },
  { "AecGeGridUVWRect", DWG_AEC_TYPE_AECGeGridUVWRect },
  { "AecGeNestedGridDef", DWG_AEC_TYPE_AECGeNestedGridDef },
  { "AecGeNestedGridDivision", DWG_AEC_TYPE_AECGeNestedGridDivision },
  { "AecGeNestedGridDivisionByBaseHeights", DWG_AEC_TYPE_AECGeNestedGridDivisionByBaseHeights },
  { "AecGeNestedGridDivisionByRise", DWG_AEC_TYPE_AECGeNestedGridDivisionByRise },
  { "AecGeNestedGridDivisionDivideBy", DWG_AEC_TYPE_AECGeNestedGridDivisionDivideBy },
  { "AecGeNestedGridDivisionManual", DWG_AEC_TYPE_AECGeNestedGridDivisionManual },
  { "AecGeNestedGridDivisionManualEdgeDef", DWG_AEC_TYPE_AECGeNestedGridDivisionManualEdgeDef },
  { "AecGeNestedGridDivisionPline", DWG_AEC_TYPE_AECGeNestedGridDivisionPline },
  { "AecGeNestedGridDivisionRepeat", DWG_AEC_TYPE_AECGeNestedGridDivisionRepeat },
  { "AecGeNestedGridEdgeDef", DWG_AEC_TYPE_AECGeNestedGridEdgeDef },
  { "AecGeNestedGridInfillArch", DWG_AEC_TYPE_AECGeNestedGridInfillArch },
  { "AecGeNestedGridInfillDef", DWG_AEC_TYPE_AECGeNestedGridInfillDef },
  { "AecGeNestedGridSegment", DWG_AEC_TYPE_AECGeNestedGridSegment },
  { "AecGeNgCellAssignment", DWG_AEC_TYPE_AECGeNgCellAssignment },
  { "AecGeNgCellMergeData", DWG_AEC_TYPE_AECGeNgCellMergeData },
  { "AecGeNgCellOverride", DWG_AEC_TYPE_AECGeNgCellOverride },
  { "AecGeNgDivisionOverride", DWG_AEC_TYPE_AECGeNgDivisionOverride },
  { "AecGeNgEdgeAssignment", DWG_AEC_TYPE_AECGeNgEdgeAssignment },
  { "AecGeNgEdgeOverride", DWG_AEC_TYPE_AECGeNgEdgeOverride },
  { "AecGeNgEdgeProfileOverride", DWG_AEC_TYPE_AECGeNgEdgeProfileOverride },
  { "AecGePolyline2d", DWG_AEC_TYPE_AECGePolyline2d },
  { "AecGeProfile", DWG_AEC_TYPE_AECGeProfile },
  { "AecGeRing", DWG_AEC_TYPE_AECGeRing },
  { "AecGeRoofBody", DWG_AEC_TYPE_AECGeRoofBody },
  { "AecGeRoofFace", DWG_AEC_TYPE_AECGeRoofFace },
  { "AecGeRoofLine", DWG_AEC_TYPE_AECGeRoofLine },
  { "AecGeRoofProfile", DWG_AEC_TYPE_AECGeRoofProfile },
  { "AecGeRoofSegment", DWG_AEC_TYPE_AECGeRoofSegment },
  { "AecGeRoofSolution", DWG_AEC_TYPE_AECGeRoofSolution },
  { "AecGeSegment2d", DWG_AEC_TYPE_AECGeSegment2d },
  { "AecGeSlabEdge", DWG_AEC_TYPE_AECGeSlabEdge },
  { "AecGeSlabFace", DWG_AEC_TYPE_AECGeSlabFace },
  { "AecGeSlabLoop", DWG_AEC_TYPE_AECGeSlabLoop },
  { "AecGeometryVersionContainer", DWG_AEC_TYPE_AECGeometryVersionContainer },
  { "AecGraphicsStorage", DWG_AEC_TYPE_AECGraphicsStorage },
  { "AecGridAssemblyCell", DWG_AEC_TYPE_AECGridAssemblyCell },
  { "AecGridAssemblyEdge", DWG_AEC_TYPE_AECGridAssemblyEdge },
  { "AecImp2dSection", DWG_AEC_TYPE_AECImp2dSection },
  { "AecImp2dSectionStyle", DWG_AEC_TYPE_AECImp2dSectionStyle },
  { "AecImpAnchor", DWG_AEC_TYPE_AECImpAnchor },
  { "AecImpAnchorBubToColumnGrid", DWG_AEC_TYPE_AECImpAnchorBubToColumnGrid },
  { "AecImpAnchorEntToCurve", DWG_AEC_TYPE_AECImpAnchorEntToCurve },
  { "AecImpAnchorEntToEnt", DWG_AEC_TYPE_AECImpAnchorEntToEnt },
  { "AecImpAnchorEntToGridAssembly", DWG_AEC_TYPE_AECImpAnchorEntToGridAssembly },
  { "AecImpAnchorEntToLayoutCell", DWG_AEC_TYPE_AECImpAnchorEntToLayoutCell },
  { "AecImpAnchorEntToLayoutNode", DWG_AEC_TYPE_AECImpAnchorEntToLayoutNode },
  { "AecImpAnchorEntToLayoutVolume", DWG_AEC_TYPE_AECImpAnchorEntToLayoutVolume },
  { "AecImpAnchorEntToSpaceBoundary", DWG_AEC_TYPE_AECImpAnchorEntToSpaceBoundary },
  { "AecImpAnchorEntToStairLanding", DWG_AEC_TYPE_AECImpAnchorEntToStairLanding },
  { "AecImpAnchorEntToWall", DWG_AEC_TYPE_AECImpAnchorEntToWall },
  { "AecImpAnchorExtendedTagToEnt", DWG_AEC_TYPE_AECImpAnchorExtendedTagToEnt },
  { "AecImpAnchorFreeRailingToStair", DWG_AEC_TYPE_AECImpAnchorFreeRailingToStair },
  { "AecImpAnchorLeadEntToNode", DWG_AEC_TYPE_AECImpAnchorLeadEntToNode },
  { "AecImpAnchorMVBToUCS", DWG_AEC_TYPE_AECImpAnchorMVBToUCS },
  { "AecImpAnchorOpeningBaseToWall", DWG_AEC_TYPE_AECImpAnchorOpeningBaseToWall },
  { "AecImpAnchorPointToEnt", DWG_AEC_TYPE_AECImpAnchorPointToEnt },
  { "AecImpAnchorRailing", DWG_AEC_TYPE_AECImpAnchorRailing },
  { "AecImpAnchorRailingToObjects", DWG_AEC_TYPE_AECImpAnchorRailingToObjects },
  { "AecImpAnchorRailingToStair", DWG_AEC_TYPE_AECImpAnchorRailingToStair },
  { "AecImpAnchorTagToEnt", DWG_AEC_TYPE_AECImpAnchorTagToEnt },
  { "AecImpAnchorToNRef", DWG_AEC_TYPE_AECImpAnchorToNRef },
  { "AecImpAnchorToRef", DWG_AEC_TYPE_AECImpAnchorToRef },
  { "AecImpAnchorWinAssemblyToWall", DWG_AEC_TYPE_AECImpAnchorWinAssemblyToWall },
  { "AecImpArea", DWG_AEC_TYPE_AECImpArea },
  { "AecImpAreaGroup", DWG_AEC_TYPE_AECImpAreaGroup },
  { "AecImpAreaGroupDef", DWG_AEC_TYPE_AECImpAreaGroupDef },
  { "AecImpAreaGroupStyle", DWG_AEC_TYPE_AECImpAreaGroupStyle },
  { "AecImpAreaModifier", DWG_AEC_TYPE_AECImpAreaModifier },
  { "AecImpAreaProposalNames", DWG_AEC_TYPE_AECImpAreaProposalNames },
  { "AecImpAreaStyle", DWG_AEC_TYPE_AECImpAreaStyle },
  { "AecImpArray", DWG_AEC_TYPE_AECImpArray },
  { "AecImpAssociativeDimensionChain", DWG_AEC_TYPE_AECImpAssociativeDimensionChain },
  { "AecImpBlockRef", DWG_AEC_TYPE_AECImpBlockRef },
  { "AecImpBlockRefPathDictRec", DWG_AEC_TYPE_AECImpBlockRefPathDictRec },
  { "AecImpBody", DWG_AEC_TYPE_AECImpBody },
  { "AecImpCamera", DWG_AEC_TYPE_AECImpCamera },
  { "AecImpCellLayoutTool", DWG_AEC_TYPE_AECImpCellLayoutTool },
  { "AecImpClassificationDef", DWG_AEC_TYPE_AECImpClassificationDef },
  { "AecImpClassificationSystemDef", DWG_AEC_TYPE_AECImpClassificationSystemDef },
  { "AecImpCleanupGroupDef", DWG_AEC_TYPE_AECImpCleanupGroupDef },
  { "AecImpClipVol", DWG_AEC_TYPE_AECImpClipVol },
  { "AecImpClipVolRes", DWG_AEC_TYPE_AECImpClipVolRes },
  { "AecImpCurtainWallLayout", DWG_AEC_TYPE_AECImpCurtainWallLayout },
  { "AecImpCurtainWallLayoutStyle", DWG_AEC_TYPE_AECImpCurtainWallLayoutStyle },
  { "AecImpCurtainWallUnit", DWG_AEC_TYPE_AECImpCurtainWallUnit },
  { "AecImpCurtainWallUnitStyle", DWG_AEC_TYPE_AECImpCurtainWallUnitStyle },
  { "AecImpDcContent", DWG_AEC_TYPE_AECImpDcContent },
  { "AecImpDictRecord", DWG_AEC_TYPE_AECImpDictRecord },
  { "AecImpDimensionChain", DWG_AEC_TYPE_AECImpDimensionChain },
  { "AecImpDimensionGroup", DWG_AEC_TYPE_AECImpDimensionGroup },
  { "AecImpDimensionStyle", DWG_AEC_TYPE_AECImpDimensionStyle },
  { "AecImpDispRepConfig", DWG_AEC_TYPE_AECImpDispRepConfig },
  { "AecImpDispRepSet", DWG_AEC_TYPE_AECImpDispRepSet },
  { "AecImpDisplayTheme", DWG_AEC_TYPE_AECImpDisplayTheme },
  { "AecImpDisplayThemeStyle", DWG_AEC_TYPE_AECImpDisplayThemeStyle },
  { "AecImpDoor", DWG_AEC_TYPE_AECImpDoor },
  { "AecImpDoorStyle", DWG_AEC_TYPE_AECImpDoorStyle },
  { "AecImpEndcapStyle", DWG_AEC_TYPE_AECImpEndcapStyle },
  { "AecImpEnt", DWG_AEC_TYPE_AECImpEnt },
  { "AecImpEntRef", DWG_AEC_TYPE_AECImpEntRef },
  { "AecImpGeo", DWG_AEC_TYPE_AECImpGeo },
  { "AecImpGridAssembly", DWG_AEC_TYPE_AECImpGridAssembly },
  { "AecImpGridAssemblyStyle", DWG_AEC_TYPE_AECImpGridAssemblyStyle },
  { "AecImpLayerKeyStyle", DWG_AEC_TYPE_AECImpLayerKeyStyle },
  { "AecImpLayoutCurve", DWG_AEC_TYPE_AECImpLayoutCurve },
  { "AecImpLayoutGrid2d", DWG_AEC_TYPE_AECImpLayoutGrid2d },
  { "AecImpLayoutGrid3d", DWG_AEC_TYPE_AECImpLayoutGrid3d },
  { "AecImpLayoutTool", DWG_AEC_TYPE_AECImpLayoutTool },
  { "AecImpListDefinition", DWG_AEC_TYPE_AECImpListDefinition },
  { "AecImpMaskBlockDef", DWG_AEC_TYPE_AECImpMaskBlockDef },
  { "AecImpMaskBlockRef", DWG_AEC_TYPE_AECImpMaskBlockRef },
  { "AecImpMassElem", DWG_AEC_TYPE_AECImpMassElem },
  { "AecImpMassElemArch", DWG_AEC_TYPE_AECImpMassElemArch },
  { "AecImpMassElemBRep", DWG_AEC_TYPE_AECImpMassElemBRep },
  { "AecImpMassElemBarrelVault", DWG_AEC_TYPE_AECImpMassElemBarrelVault },
  { "AecImpMassElemBox", DWG_AEC_TYPE_AECImpMassElemBox },
  { "AecImpMassElemCone", DWG_AEC_TYPE_AECImpMassElemCone },
  { "AecImpMassElemCylinder", DWG_AEC_TYPE_AECImpMassElemCylinder },
  { "AecImpMassElemDome", DWG_AEC_TYPE_AECImpMassElemDome },
  { "AecImpMassElemDoric", DWG_AEC_TYPE_AECImpMassElemDoric },
  { "AecImpMassElemExtrusion", DWG_AEC_TYPE_AECImpMassElemExtrusion },
  { "AecImpMassElemGable", DWG_AEC_TYPE_AECImpMassElemGable },
  { "AecImpMassElemIsoc", DWG_AEC_TYPE_AECImpMassElemIsoc },
  { "AecImpMassElemPyramid", DWG_AEC_TYPE_AECImpMassElemPyramid },
  { "AecImpMassElemRevolution", DWG_AEC_TYPE_AECImpMassElemRevolution },
  { "AecImpMassElemRightTriangle", DWG_AEC_TYPE_AECImpMassElemRightTriangle },
  { "AecImpMassElemSphere", DWG_AEC_TYPE_AECImpMassElemSphere },
  { "AecImpMassElemStyle", DWG_AEC_TYPE_AECImpMassElemStyle },
  { "AecImpMassGroup", DWG_AEC_TYPE_AECImpMassGroup },
  { "AecImpMaterialDef", DWG_AEC_TYPE_AECImpMaterialDef },
  { "AecImpMvBlockDef", DWG_AEC_TYPE_AECImpMvBlockDef },
  { "AecImpMvBlockRef", DWG_AEC_TYPE_AECImpMvBlockRef },
  { "AecImpObj", DWG_AEC_TYPE_AECImpObj },
  { "AecImpOpenFiller", DWG_AEC_TYPE_AECImpOpenFiller },
  { "AecImpOpening", DWG_AEC_TYPE_AECImpOpening },
  { "AecImpOpeningBase", DWG_AEC_TYPE_AECImpOpeningBase },
  { "AecImpOpeningEndcapStyle", DWG_AEC_TYPE_AECImpOpeningEndcapStyle },
  { "AecImpPoint", DWG_AEC_TYPE_AECImpPoint },
  { "AecImpPolygon", DWG_AEC_TYPE_AECImpPolygon },
  { "AecImpPolygonStyle", DWG_AEC_TYPE_AECImpPolygonStyle },
  { "AecImpProfileDef", DWG_AEC_TYPE_AECImpProfileDef },
  { "AecImpPropSetOverrideContainer", DWG_AEC_TYPE_AECImpPropSetOverrideContainer },
  { "AecImpPropertySet", DWG_AEC_TYPE_AECImpPropertySet },
  { "AecImpPropertySetDef", DWG_AEC_TYPE_AECImpPropertySetDef },
  { "AecImpRail", DWG_AEC_TYPE_AECImpRail },
  { "AecImpRailing", DWG_AEC_TYPE_AECImpRailing },
  { "AecImpRailingPostDef", DWG_AEC_TYPE_AECImpRailingPostDef },
  { "AecImpRailingStyle", DWG_AEC_TYPE_AECImpRailingStyle },
  { "AecImpRailingVerticalCompMassing", DWG_AEC_TYPE_AECImpRailingVerticalCompMassing },
  { "AecImpRailingVerticalComponent", DWG_AEC_TYPE_AECImpRailingVerticalComponent },
  { "AecImpRoof", DWG_AEC_TYPE_AECImpRoof },
  { "AecImpScheduleDataFormat", DWG_AEC_TYPE_AECImpScheduleDataFormat },
  { "AecImpScheduleTable", DWG_AEC_TYPE_AECImpScheduleTable },
  { "AecImpScheduleTableStyle", DWG_AEC_TYPE_AECImpScheduleTableStyle },
  { "AecImpSlab", DWG_AEC_TYPE_AECImpSlab },
  { "AecImpSlabEdgeStyle", DWG_AEC_TYPE_AECImpSlabEdgeStyle },
  { "AecImpSlabStyle", DWG_AEC_TYPE_AECImpSlabStyle },
  { "AecImpSlice", DWG_AEC_TYPE_AECImpSlice },
  { "AecImpSpace", DWG_AEC_TYPE_AECImpSpace },
  { "AecImpSpace2d", DWG_AEC_TYPE_AECImpSpace2d },
  { "AecImpSpaceBoundary", DWG_AEC_TYPE_AECImpSpaceBoundary },
  { "AecImpSpaceExtrusion", DWG_AEC_TYPE_AECImpSpaceExtrusion },
  { "AecImpSpaceFreeform", DWG_AEC_TYPE_AECImpSpaceFreeform },
  { "AecImpSpaceModifier", DWG_AEC_TYPE_AECImpSpaceModifier },
  { "AecImpSpaceProfileBased", DWG_AEC_TYPE_AECImpSpaceProfileBased },
  { "AecImpSpaceStyle", DWG_AEC_TYPE_AECImpSpaceStyle },
  { "AecImpStair", DWG_AEC_TYPE_AECImpStair },
  { "AecImpStairCalculatorData", DWG_AEC_TYPE_AECImpStairCalculatorData },
  { "AecImpStairCalculatorLimits", DWG_AEC_TYPE_AECImpStairCalculatorLimits },
  { "AecImpStairComponent", DWG_AEC_TYPE_AECImpStairComponent },
  { "AecImpStairCustomComponent", DWG_AEC_TYPE_AECImpStairCustomComponent },
  { "AecImpStairFlight", DWG_AEC_TYPE_AECImpStairFlight },
  { "AecImpStairFlightArc", DWG_AEC_TYPE_AECImpStairFlightArc },
  { "AecImpStairFlightLinear", DWG_AEC_TYPE_AECImpStairFlightLinear },
  { "AecImpStairStyle", DWG_AEC_TYPE_AECImpStairStyle },
  { "AecImpStairTurn", DWG_AEC_TYPE_AECImpStairTurn },
  { "AecImpStdSizeOpeningList", DWG_AEC_TYPE_AECImpStdSizeOpeningList },
  { "AecImpTree", DWG_AEC_TYPE_AECImpTree },
  { "AecImpVolumeLayoutTool", DWG_AEC_TYPE_AECImpVolumeLayoutTool },
  { "AecImpWall", DWG_AEC_TYPE_AECImpWall },
  { "AecImpWallArc", DWG_AEC_TYPE_AECImpWallArc },
  { "AecImpWallCompOverride", DWG_AEC_TYPE_AECWallCompOverride },
  { "AecImpWallLinear", DWG_AEC_TYPE_AECImpWallLinear },
  { "AecImpWallModStyle", DWG_AEC_TYPE_AECImpWallModStyle },
  { "AecImpWallStyle", DWG_AEC_TYPE_AECImpWallStyle },
  { "AecImpWindow", DWG_AEC_TYPE_AECImpWindow },
  { "AecImpWindowAssembly", DWG_AEC_TYPE_AECImpWindowAssembly },
  { "AecImpWindowAssemblyStyle", DWG_AEC_TYPE_AECImpWindowAssemblyStyle },
  { "AecImpWindowStyle", DWG_AEC_TYPE_AECImpWindowStyle },
  { "AecImpZone", DWG_AEC_TYPE_AECImpZone },
  { "AecImpZoneDef", DWG_AEC_TYPE_AECImpZoneDef },
  { "AecImpZoneDefNode", DWG_AEC_TYPE_AECImpZoneDefNode },
  { "AecImpZoneStyle", DWG_AEC_TYPE_AECImpZoneStyle },
  { "AecIndexSpecifier", DWG_AEC_TYPE_AECIndexSpecifier },
  { "AecIndexSpecifierBoundaryEdge", DWG_AEC_TYPE_AECIndexSpecifierBoundaryEdge },
  { "AecIndexSpecifierExplicit", DWG_AEC_TYPE_AECIndexSpecifierExplicit },
  { "AecIndexSpecifierLocation", DWG_AEC_TYPE_AECIndexSpecifierLocation },
  { "AecInstanceBasedValue", DWG_AEC_TYPE_AECInstanceBasedValue },
  { "AecInterferenceEntityData", DWG_AEC_TYPE_AECInterferenceEntityData },
  { "AecInterferenceEntityProfileData", DWG_AEC_TYPE_AECInterferenceEntityProfileData },
  { "AecLayerKeyDefinition", DWG_AEC_TYPE_AECLayerKeyDefinition },
  { "AecLayoutCell", DWG_AEC_TYPE_AECLayoutCell },
  { "AecLayoutCurveNode", DWG_AEC_TYPE_AECLayoutCurveNode },
  { "AecLayoutGrid2dCell", DWG_AEC_TYPE_AECLayoutGrid2dCell },
  { "AecLayoutGrid2dNode", DWG_AEC_TYPE_AECLayoutGrid2dNode },
  { "AecLayoutGrid3dCell", DWG_AEC_TYPE_AECLayoutGrid3dCell },
  { "AecLayoutGrid3dNode", DWG_AEC_TYPE_AECLayoutGrid3dNode },
  { "AecLayoutGrid3dVolume", DWG_AEC_TYPE_AECLayoutGrid3dVolume },
  { "AecLayoutNode", DWG_AEC_TYPE_AECLayoutNode },
  { "AecLayoutVolume", DWG_AEC_TYPE_AECLayoutVolume },
  { "AecLineWorkComponent", DWG_AEC_TYPE_AECLineWorkComponent },
  { "AecLineWorkRule", DWG_AEC_TYPE_AECLineWorkRule },
  { "AecMuntinsBlock", DWG_AEC_TYPE_AECMuntinsBlock },
  { "AecMvBlockAttribute", DWG_AEC_TYPE_AECMvBlockAttribute },
  { "AecMvBlockDispRepDef", DWG_AEC_TYPE_AECMvBlockDispRepDef },
  { "AecMvBlockViewDefinition", DWG_AEC_TYPE_AECMvBlockViewDefinition },
  { "AecMvBlockViewInstance", DWG_AEC_TYPE_AECMvBlockViewInstance },
  { "AecOverride", DWG_AEC_TYPE_AECOverride },
  { "AecOverrideCalculationModifier", DWG_AEC_TYPE_AECOverrideCalculationModifier },
  { "AecOverrideCanBoundSpaces", DWG_AEC_TYPE_AECOverrideCanBoundSpaces },
  { "AecOverrideDispProps", DWG_AEC_TYPE_AECOverrideDispProps },
  { "AecOverrideHatchAlignment", DWG_AEC_TYPE_AECOverrideHatchAlignment },
  { "AecOverrideMask", DWG_AEC_TYPE_AECOverrideMask },
  { "AecOverrideMaterialAssignment", DWG_AEC_TYPE_AECOverrideMaterialAssignment },
  { "AecOverrideScheduleDataLocation", DWG_AEC_TYPE_AECOverrideScheduleDataLocation },
  { "AecProperty", DWG_AEC_TYPE_AECProperty },
  { "AecPropertyDef", DWG_AEC_TYPE_AECPropertyDef },
  { "AecPropertyDefAnchor", DWG_AEC_TYPE_AECPropertyDefAnchor },
  { "AecPropertyDefClassification", DWG_AEC_TYPE_AECPropertyDefClassification },
  { "AecPropertyDefFormula", DWG_AEC_TYPE_AECPropertyDefFormula },
  { "AecPropertyDefGraphic", DWG_AEC_TYPE_AECPropertyDefGraphic },
  { "AecPropertyDefLocation", DWG_AEC_TYPE_AECPropertyDefLocation },
  { "AecPropertyDefMaterial", DWG_AEC_TYPE_AECPropertyDefMaterial },
  { "AecPropertyDefProject", DWG_AEC_TYPE_AECPropertyDefProject },
  { "AecRailing", DWG_AEC_TYPE_AECRailing },
  { "AecRailingHeightInfo", DWG_AEC_TYPE_AECRailingHeightInfo },
  { "AecRailingLowerProfile", DWG_AEC_TYPE_AECRailingLowerProfile },
  { "AecRailingPost", DWG_AEC_TYPE_AECRailingPost },
  { "AecRailingVerticalComponent", DWG_AEC_TYPE_AECRailingVerticalComponent },
  { "AecRoofComp", DWG_AEC_TYPE_AECRoofComp },
  { "AecScheduleTableCellFormat", DWG_AEC_TYPE_AECScheduleTableCellFormat },
  { "AecScheduleTableCellFormatOverride", DWG_AEC_TYPE_AECScheduleTableCellFormatOverride },
  { "AecScheduleTableSorting", DWG_AEC_TYPE_AECScheduleTableSorting },
  { "AecScheduleTableStyleColumn", DWG_AEC_TYPE_AECScheduleTableStyleColumn },
  { "AecScheduleTableStyleHeaderTree", DWG_AEC_TYPE_AECScheduleTableStyleHeaderTree },
  { "AecScheduleTableStyleHeaderTreeNode", DWG_AEC_TYPE_AECScheduleTableStyleHeaderTreeNode },
  { "AecSectionSegment", DWG_AEC_TYPE_AECSectionSegment },
  { "AecSectionVertex", DWG_AEC_TYPE_AECSectionVertex },
  { "AecSlabCustomGeometry", DWG_AEC_TYPE_AECSlabCustomGeometry },
  { "AecSlabCustomGeometryBody", DWG_AEC_TYPE_AECSlabCustomGeometryBody },
  { "AecSlabInterference", DWG_AEC_TYPE_AECSlabInterference },
  { "AecSlabStyleComp", DWG_AEC_TYPE_AECSlabStyleComp },
  { "AecSlabStyleCompInstanceBasedValue", DWG_AEC_TYPE_AECSlabStyleCompInstanceBasedValue },
  { "AecSlabStyleCompPos", DWG_AEC_TYPE_AECSlabStyleCompPos },
  { "AecSpaceEdge", DWG_AEC_TYPE_AECSpaceEdge },
  { "AecSpaceGraph", DWG_AEC_TYPE_AECSpaceGraph },
  { "AecSpaceJoint", DWG_AEC_TYPE_AECSpaceJoint },
  { "AecSpaceObject", DWG_AEC_TYPE_AECSpaceObject },
  { "AecSpaceOverrideCalculationModifier", DWG_AEC_TYPE_AECSpaceOverrideCalculationModifier },
  { "AecSpaceSurface", DWG_AEC_TYPE_AECSpaceSurface },
  { "AecSpaceSurfaceComponent", DWG_AEC_TYPE_AECSpaceSurfaceComponent },
  { "AecStairBodyModifier", DWG_AEC_TYPE_AECStairBodyModifier },
  { "AecStairCalculatorData", DWG_AEC_TYPE_AECStairCalculatorData },
  { "AecStairCalculatorLimits", DWG_AEC_TYPE_AECStairCalculatorLimits },
  { "AecStairCompDef", DWG_AEC_TYPE_AECStairCompDef },
  { "AecStairComponent", DWG_AEC_TYPE_AECStairComponent },
  { "AecStairCreator", DWG_AEC_TYPE_AECStairCreator },
  { "AecStairCreatorCustom", DWG_AEC_TYPE_AECStairCreatorCustom },
  { "AecStairCreatorMultiLanding", DWG_AEC_TYPE_AECStairCreatorMultiLanding },
  { "AecStairCreatorSpiral", DWG_AEC_TYPE_AECStairCreatorSpiral },
  { "AecStairCreatorUShaped", DWG_AEC_TYPE_AECStairCreatorUShaped },
  { "AecStairCustomComponent", DWG_AEC_TYPE_AECStairCustomComponent },
  { "AecStairCustomTreadDef", DWG_AEC_TYPE_AECStairCustomTreadDef },
  { "AecStairFlight", DWG_AEC_TYPE_AECStairFlight },
  { "AecStairFlightSpan", DWG_AEC_TYPE_AECStairFlightSpan },
  { "AecStairInterference", DWG_AEC_TYPE_AECStairInterference },
  { "AecStairStringerCompDef", DWG_AEC_TYPE_AECStairStringerCompDef },
  { "AecStairTurn", DWG_AEC_TYPE_AECStairTurn },
  { "AecStdSizeOpening", DWG_AEC_TYPE_AECStdSizeOpening },
  { "AecStorageArc", DWG_AEC_TYPE_AECStorageArc },
  { "AecStorageFace", DWG_AEC_TYPE_AECStorageFace },
  { "AecStorageHatch", DWG_AEC_TYPE_AECStorageHatch },
  { "AecStoragePline", DWG_AEC_TYPE_AECStoragePline },
  { "AecStoragePoint", DWG_AEC_TYPE_AECStoragePoint },
  { "AecStorageShell", DWG_AEC_TYPE_AECStorageShell },
  { "AecUnitType", DWG_AEC_TYPE_AECUnitType },
  { "AecUnitVar", DWG_AEC_TYPE_AECUnitVar },
  { "AecViewRelatedOverride", DWG_AEC_TYPE_AECViewRelatedOverride },
  { "AecWallCleanupRadiusOverride", DWG_AEC_TYPE_AECWallCleanupRadiusOverride },
  { "AecWallCustomGeometry", DWG_AEC_TYPE_AECWallCustomGeometry },
  { "AecWallCustomGeometryBody", DWG_AEC_TYPE_AECWallCustomGeometryBody },
  { "AecWallCustomGeometrySweep", DWG_AEC_TYPE_AECWallCustomGeometrySweep },
  { "AecWallCutLine", DWG_AEC_TYPE_AECWallCutLine },
  { "AecWallCutLineAnchor", DWG_AEC_TYPE_AECWallCutLineAnchor },
  { "AecWallElev", DWG_AEC_TYPE_AECWallElev },
  { "AecWallInterference", DWG_AEC_TYPE_AECWallInterference },
  { "AecWallMergeInfo", DWG_AEC_TYPE_AECWallMergeInfo },
  { "AecWallModifier", DWG_AEC_TYPE_AECWallModifier },
  { "AecWallStyleComp", DWG_AEC_TYPE_AECWallStyleComp },
  { "AecWallStyleCompPos", DWG_AEC_TYPE_AECWallStyleCompPos },
  { "AecWallStyleEndcapOverride", DWG_AEC_TYPE_AECWallStyleEndcapOverride },
  { "AecWallStyleOverride", DWG_AEC_TYPE_AECWallStyleOverride },
  { "AecWallStylePriorityOverride", DWG_AEC_TYPE_AECWallStylePriorityOverride },
  { "AecWindowMuntinsBlock", DWG_AEC_TYPE_AECWindowMuntinsBlock },
  { "AecZoneDefNode", DWG_AEC_TYPE_AECZoneDefNode },
  { "AecZoneInterferenceData", DWG_AEC_TYPE_AECZoneInterferenceData },
  { "AecsImpMember", DWG_AEC_TYPE_AECSImpMember },
  { "AecsImpMemberNodeShape", DWG_AEC_TYPE_AECSImpMemberNodeShape },
  { "AecsImpMemberStyle", DWG_AEC_TYPE_AECSImpMemberStyle },
  { "AecsMemberBodyModifier", DWG_AEC_TYPE_AECSMemberBodyModifier },
  { "AecsMemberComponent", DWG_AEC_TYPE_AECSMemberComponent },
  { "AecsMemberInterference", DWG_AEC_TYPE_AECSMemberInterference },
  { "AecsMemberNodeComponent", DWG_AEC_TYPE_AECSMemberNodeComponent },
  { "AecsMemberNodeId", DWG_AEC_TYPE_AECSMemberNodeId },
  { "AecsMemberNodeShapeDef", DWG_AEC_TYPE_AECSMemberNodeShapeDef },
  { "AecsTrimPlane", DWG_AEC_TYPE_AECSTrimPlane },
};

static size_t
aec_sizeof (const Dwg_AEC_Type type)
{
  switch (type)
    {
    case DWG_AEC_TYPE_ACAECBinRecord:
      return sizeof (Dwg_ACAECBinRecord);
    case DWG_AEC_TYPE_AEC2dSectionHatchRegion:
      return sizeof (Dwg_AEC2dSectionHatchRegion);
    case DWG_AEC_TYPE_AEC2dSectionSegmentGroup:
      return sizeof (Dwg_AEC2dSectionSegmentGroup);
    case DWG_AEC_TYPE_AECAbstractTreeNode:
      return sizeof (Dwg_AECAbstractTreeNode);
    case DWG_AEC_TYPE_AECAbstractTreeNodeSpace:
      return sizeof (Dwg_AECAbstractTreeNodeSpace);
    case DWG_AEC_TYPE_AECAnchorToCurveX:
      return sizeof (Dwg_AECAnchorToCurveX);
    case DWG_AEC_TYPE_AECAnchorToCurveY:
      return sizeof (Dwg_AECAnchorToCurveY);
    case DWG_AEC_TYPE_AECAnchorToCurveZ:
      return sizeof (Dwg_AECAnchorToCurveZ);
    case DWG_AEC_TYPE_AECAreaGroupDefNode:
      return sizeof (Dwg_AECAreaGroupDefNode);
    case DWG_AEC_TYPE_AECAttribute:
      return sizeof (Dwg_AECAttribute);
    case DWG_AEC_TYPE_AECAttributeAecId:
      return sizeof (Dwg_AECAttributeAecId);
    case DWG_AEC_TYPE_AECAttributeUnknown1:
      return sizeof (Dwg_AECAttributeUnknown1);
    case DWG_AEC_TYPE_AECBaluster:
      return sizeof (Dwg_AECBaluster);
    case DWG_AEC_TYPE_AECBrepFacets:
      return sizeof (Dwg_AECBrepFacets);
    case DWG_AEC_TYPE_AECCDbContour:
      return sizeof (Dwg_AECCDbContour);
    case DWG_AEC_TYPE_AECCDbContourStyle:
      return sizeof (Dwg_AECCDbContourStyle);
    case DWG_AEC_TYPE_AECCDbPoint:
      return sizeof (Dwg_AECCDbPoint);
    case DWG_AEC_TYPE_AECCDbViewContour:
      return sizeof (Dwg_AECCDbViewContour);
    case DWG_AEC_TYPE_AECCDbViewPoint:
      return sizeof (Dwg_AECCDbViewPoint);
    case DWG_AEC_TYPE_AECCImpContour:
      return sizeof (Dwg_AECCImpContour);
    case DWG_AEC_TYPE_AECCImpContourStyle:
      return sizeof (Dwg_AECCImpContourStyle);
    case DWG_AEC_TYPE_AECCImpPoint:
      return sizeof (Dwg_AECCImpPoint);
    case DWG_AEC_TYPE_AECCViewGrade:
      return sizeof (Dwg_AECCViewGrade);
    case DWG_AEC_TYPE_AECClassificationArray:
      return sizeof (Dwg_AECClassificationArray);
    case DWG_AEC_TYPE_AECClassificationTree:
      return sizeof (Dwg_AECClassificationTree);
    case DWG_AEC_TYPE_AECContentBlock:
      return sizeof (Dwg_AECContentBlock);
    case DWG_AEC_TYPE_AECCustomDoorBlock:
      return sizeof (Dwg_AECCustomDoorBlock);
    case DWG_AEC_TYPE_AECCustomGridNode:
      return sizeof (Dwg_AECCustomGridNode);
    case DWG_AEC_TYPE_AECCustomMemberBlock:
      return sizeof (Dwg_AECCustomMemberBlock);
    case DWG_AEC_TYPE_AECCustomOpenFillerBlock:
      return sizeof (Dwg_AECCustomOpenFillerBlock);
    case DWG_AEC_TYPE_AECCustomOpeningBlock:
      return sizeof (Dwg_AECCustomOpeningBlock);
    case DWG_AEC_TYPE_AECCustomRailingBlock:
      return sizeof (Dwg_AECCustomRailingBlock);
    case DWG_AEC_TYPE_AECCustomRailingProfile:
      return sizeof (Dwg_AECCustomRailingProfile);
    case DWG_AEC_TYPE_AECCustomRailingRepresentation:
      return sizeof (Dwg_AECCustomRailingRepresentation);
    case DWG_AEC_TYPE_AECCustomWindowBlock:
      return sizeof (Dwg_AECCustomWindowBlock);
    case DWG_AEC_TYPE_AECDb2dSection:
      return sizeof (Dwg_AECDb2dSection);
    case DWG_AEC_TYPE_AECDb2dSectionStyle:
      return sizeof (Dwg_AECDb2dSectionStyle);
    case DWG_AEC_TYPE_AECDbAnchor:
      return sizeof (Dwg_AECDbAnchor);
    case DWG_AEC_TYPE_AECDbAnchorBubToColumnGrid:
      return sizeof (Dwg_AECDbAnchorBubToColumnGrid);
    case DWG_AEC_TYPE_AECDbAnchorEntToCurve:
      return sizeof (Dwg_AECDbAnchorEntToCurve);
    case DWG_AEC_TYPE_AECDbAnchorEntToEnt:
      return sizeof (Dwg_AECDbAnchorEntToEnt);
    case DWG_AEC_TYPE_AECDbAnchorEntToGridAssembly:
      return sizeof (Dwg_AECDbAnchorEntToGridAssembly);
    case DWG_AEC_TYPE_AECDbAnchorEntToLayoutCell:
      return sizeof (Dwg_AECDbAnchorEntToLayoutCell);
    case DWG_AEC_TYPE_AECDbAnchorEntToLayoutNode:
      return sizeof (Dwg_AECDbAnchorEntToLayoutNode);
    case DWG_AEC_TYPE_AECDbAnchorEntToLayoutVolume:
      return sizeof (Dwg_AECDbAnchorEntToLayoutVolume);
    case DWG_AEC_TYPE_AECDbAnchorEntToStairLanding:
      return sizeof (Dwg_AECDbAnchorEntToStairLanding);
    case DWG_AEC_TYPE_AECDbAnchorEntToWall:
      return sizeof (Dwg_AECDbAnchorEntToWall);
    case DWG_AEC_TYPE_AECDbAnchorExtendedTagToEnt:
      return sizeof (Dwg_AECDbAnchorExtendedTagToEnt);
    case DWG_AEC_TYPE_AECDbAnchorFreeRailingToStair:
      return sizeof (Dwg_AECDbAnchorFreeRailingToStair);
    case DWG_AEC_TYPE_AECDbAnchorLeadEntToNode:
      return sizeof (Dwg_AECDbAnchorLeadEntToNode);
    case DWG_AEC_TYPE_AECDbAnchorMVBToUCS:
      return sizeof (Dwg_AECDbAnchorMVBToUCS);
    case DWG_AEC_TYPE_AECDbAnchorOpeningBaseToWall:
      return sizeof (Dwg_AECDbAnchorOpeningBaseToWall);
    case DWG_AEC_TYPE_AECDbAnchorPointToEnt:
      return sizeof (Dwg_AECDbAnchorPointToEnt);
    case DWG_AEC_TYPE_AECDbAnchorRailing:
      return sizeof (Dwg_AECDbAnchorRailing);
    case DWG_AEC_TYPE_AECDbAnchorRailingToObjects:
      return sizeof (Dwg_AECDbAnchorRailingToObjects);
    case DWG_AEC_TYPE_AECDbAnchorRailingToStair:
      return sizeof (Dwg_AECDbAnchorRailingToStair);
    case DWG_AEC_TYPE_AECDbAnchorTagToEnt:
      return sizeof (Dwg_AECDbAnchorTagToEnt);
    case DWG_AEC_TYPE_AECDbAnchorToNRef:
      return sizeof (Dwg_AECDbAnchorToNRef);
    case DWG_AEC_TYPE_AECDbAnchorToRef:
      return sizeof (Dwg_AECDbAnchorToRef);
    case DWG_AEC_TYPE_AECDbAnchorToRefFreeTrans:
      return sizeof (Dwg_AECDbAnchorToRefFreeTrans);
    case DWG_AEC_TYPE_AECDbAnchorToRefFreeTransOpening:
      return sizeof (Dwg_AECDbAnchorToRefFreeTransOpening);
    case DWG_AEC_TYPE_AECDbAnchorToSpaceBoundary:
      return sizeof (Dwg_AECDbAnchorToSpaceBoundary);
    case DWG_AEC_TYPE_AECDbAnchorWinAssemblyToWall:
      return sizeof (Dwg_AECDbAnchorWinAssemblyToWall);
    case DWG_AEC_TYPE_AECDbArea:
      return sizeof (Dwg_AECDbArea);
    case DWG_AEC_TYPE_AECDbAreaGroup:
      return sizeof (Dwg_AECDbAreaGroup);
    case DWG_AEC_TYPE_AECDbAreaGroupDef:
      return sizeof (Dwg_AECDbAreaGroupDef);
    case DWG_AEC_TYPE_AECDbAreaGroupStyle:
      return sizeof (Dwg_AECDbAreaGroupStyle);
    case DWG_AEC_TYPE_AECDbAreaModifier:
      return sizeof (Dwg_AECDbAreaModifier);
    case DWG_AEC_TYPE_AECDbAreaProposalNames:
      return sizeof (Dwg_AECDbAreaProposalNames);
    case DWG_AEC_TYPE_AECDbAreaStyle:
      return sizeof (Dwg_AECDbAreaStyle);
    case DWG_AEC_TYPE_AECDbBdgElevLine:
      return sizeof (Dwg_AECDbBdgElevLine);
    case DWG_AEC_TYPE_AECDbBdgSection:
      return sizeof (Dwg_AECDbBdgSection);
    case DWG_AEC_TYPE_AECDbBdgSectionLine:
      return sizeof (Dwg_AECDbBdgSectionLine);
    case DWG_AEC_TYPE_AECDbBlockRef:
      return sizeof (Dwg_AECDbBlockRef);
    case DWG_AEC_TYPE_AECDbBlockRefPath:
      return sizeof (Dwg_AECDbBlockRefPath);
    case DWG_AEC_TYPE_AECDbBlockRefPathDictRec:
      return sizeof (Dwg_AECDbBlockRefPathDictRec);
    case DWG_AEC_TYPE_AECDbCamera:
      return sizeof (Dwg_AECDbCamera);
    case DWG_AEC_TYPE_AECDbCeilingGrid:
      return sizeof (Dwg_AECDbCeilingGrid);
    case DWG_AEC_TYPE_AECDbCellLayoutTool:
      return sizeof (Dwg_AECDbCellLayoutTool);
    case DWG_AEC_TYPE_AECDbClassificationDef:
      return sizeof (Dwg_AECDbClassificationDef);
    case DWG_AEC_TYPE_AECDbClassificationSystemDef:
      return sizeof (Dwg_AECDbClassificationSystemDef);
    case DWG_AEC_TYPE_AECDbCleanupGroupDef:
      return sizeof (Dwg_AECDbCleanupGroupDef);
    case DWG_AEC_TYPE_AECDbClipVol:
      return sizeof (Dwg_AECDbClipVol);
    case DWG_AEC_TYPE_AECDbClipVolRes:
      return sizeof (Dwg_AECDbClipVolRes);
    case DWG_AEC_TYPE_AECDbColumnGrid:
      return sizeof (Dwg_AECDbColumnGrid);
    case DWG_AEC_TYPE_AECDbContour:
      return sizeof (Dwg_AECDbContour);
    case DWG_AEC_TYPE_AECDbCurtainWallLayout:
      return sizeof (Dwg_AECDbCurtainWallLayout);
    case DWG_AEC_TYPE_AECDbCurtainWallLayoutStyle:
      return sizeof (Dwg_AECDbCurtainWallLayoutStyle);
    case DWG_AEC_TYPE_AECDbCurtainWallUnit:
      return sizeof (Dwg_AECDbCurtainWallUnit);
    case DWG_AEC_TYPE_AECDbCurtainWallUnitStyle:
      return sizeof (Dwg_AECDbCurtainWallUnitStyle);
    case DWG_AEC_TYPE_AECDbDcContent:
      return sizeof (Dwg_AECDbDcContent);
    case DWG_AEC_TYPE_AECDbDictRecord:
      return sizeof (Dwg_AECDbDictRecord);
    case DWG_AEC_TYPE_AECDbDimensionGroup:
      return sizeof (Dwg_AECDbDimensionGroup);
    case DWG_AEC_TYPE_AECDbDimensionGroupOverride:
      return sizeof (Dwg_AECDbDimensionGroupOverride);
    case DWG_AEC_TYPE_AECDbDimensionStyle:
      return sizeof (Dwg_AECDbDimensionStyle);
    case DWG_AEC_TYPE_AECDbDispProps:
      return sizeof (Dwg_AECDbDispProps);
    case DWG_AEC_TYPE_AECDbDispProps2dSection:
      return sizeof (Dwg_AECDbDispProps2dSection);
    case DWG_AEC_TYPE_AECDbDispPropsArea:
      return sizeof (Dwg_AECDbDispPropsArea);
    case DWG_AEC_TYPE_AECDbDispPropsAreaDecomposed:
      return sizeof (Dwg_AECDbDispPropsAreaDecomposed);
    case DWG_AEC_TYPE_AECDbDispPropsAreaGroup:
      return sizeof (Dwg_AECDbDispPropsAreaGroup);
    case DWG_AEC_TYPE_AECDbDispPropsCamera:
      return sizeof (Dwg_AECDbDispPropsCamera);
    case DWG_AEC_TYPE_AECDbDispPropsClipVol:
      return sizeof (Dwg_AECDbDispPropsClipVol);
    case DWG_AEC_TYPE_AECDbDispPropsClipVolResSubDiv:
      return sizeof (Dwg_AECDbDispPropsClipVolResSubDiv);
    case DWG_AEC_TYPE_AECDbDispPropsDimGroup:
      return sizeof (Dwg_AECDbDispPropsDimGroup);
    case DWG_AEC_TYPE_AECDbDispPropsDisplayTheme:
      return sizeof (Dwg_AECDbDispPropsDisplayTheme);
    case DWG_AEC_TYPE_AECDbDispPropsDoor:
      return sizeof (Dwg_AECDbDispPropsDoor);
    case DWG_AEC_TYPE_AECDbDispPropsDoorNominal:
      return sizeof (Dwg_AECDbDispPropsDoorNominal);
    case DWG_AEC_TYPE_AECDbDispPropsDoorPlan100:
      return sizeof (Dwg_AECDbDispPropsDoorPlan100);
    case DWG_AEC_TYPE_AECDbDispPropsDoorPlan50:
      return sizeof (Dwg_AECDbDispPropsDoorPlan50);
    case DWG_AEC_TYPE_AECDbDispPropsDoorPlanGer:
      return sizeof (Dwg_AECDbDispPropsDoorPlanGer);
    case DWG_AEC_TYPE_AECDbDispPropsDoorThresholdPlan:
      return sizeof (Dwg_AECDbDispPropsDoorThresholdPlan);
    case DWG_AEC_TYPE_AECDbDispPropsDoorThresholdSymbolPlan:
      return sizeof (Dwg_AECDbDispPropsDoorThresholdSymbolPlan);
    case DWG_AEC_TYPE_AECDbDispPropsEditInPlaceProfile:
      return sizeof (Dwg_AECDbDispPropsEditInPlaceProfile);
    case DWG_AEC_TYPE_AECDbDispPropsEnt:
      return sizeof (Dwg_AECDbDispPropsEnt);
    case DWG_AEC_TYPE_AECDbDispPropsEntRef:
      return sizeof (Dwg_AECDbDispPropsEntRef);
    case DWG_AEC_TYPE_AECDbDispPropsGridAssemblyModel:
      return sizeof (Dwg_AECDbDispPropsGridAssemblyModel);
    case DWG_AEC_TYPE_AECDbDispPropsGridAssemblyPlan:
      return sizeof (Dwg_AECDbDispPropsGridAssemblyPlan);
    case DWG_AEC_TYPE_AECDbDispPropsLayoutCurve:
      return sizeof (Dwg_AECDbDispPropsLayoutCurve);
    case DWG_AEC_TYPE_AECDbDispPropsLayoutGrid2d:
      return sizeof (Dwg_AECDbDispPropsLayoutGrid2d);
    case DWG_AEC_TYPE_AECDbDispPropsLayoutGrid3d:
      return sizeof (Dwg_AECDbDispPropsLayoutGrid3d);
    case DWG_AEC_TYPE_AECDbDispPropsMaskBlock:
      return sizeof (Dwg_AECDbDispPropsMaskBlock);
    case DWG_AEC_TYPE_AECDbDispPropsMassElem:
      return sizeof (Dwg_AECDbDispPropsMassElem);
    case DWG_AEC_TYPE_AECDbDispPropsMassElemPlanCommon:
      return sizeof (Dwg_AECDbDispPropsMassElemPlanCommon);
    case DWG_AEC_TYPE_AECDbDispPropsMassGroup:
      return sizeof (Dwg_AECDbDispPropsMassGroup);
    case DWG_AEC_TYPE_AECDbDispPropsMassGroupPlanCommon:
      return sizeof (Dwg_AECDbDispPropsMassGroupPlanCommon);
    case DWG_AEC_TYPE_AECDbDispPropsMaterial:
      return sizeof (Dwg_AECDbDispPropsMaterial);
    case DWG_AEC_TYPE_AECDbDispPropsOpening:
      return sizeof (Dwg_AECDbDispPropsOpening);
    case DWG_AEC_TYPE_AECDbDispPropsOpeningBase:
      return sizeof (Dwg_AECDbDispPropsOpeningBase);
    case DWG_AEC_TYPE_AECDbDispPropsOpeningPlanCommon:
      return sizeof (Dwg_AECDbDispPropsOpeningPlanCommon);
    case DWG_AEC_TYPE_AECDbDispPropsOpeningPlanCommonHatched:
      return sizeof (Dwg_AECDbDispPropsOpeningPlanCommonHatched);
    case DWG_AEC_TYPE_AECDbDispPropsOpeningSillPlan:
      return sizeof (Dwg_AECDbDispPropsOpeningSillPlan);
    case DWG_AEC_TYPE_AECDbDispPropsPolygonModel:
      return sizeof (Dwg_AECDbDispPropsPolygonModel);
    case DWG_AEC_TYPE_AECDbDispPropsPolygonTrueColour:
      return sizeof (Dwg_AECDbDispPropsPolygonTrueColour);
    case DWG_AEC_TYPE_AECDbDispPropsProfileBased:
      return sizeof (Dwg_AECDbDispPropsProfileBased);
    case DWG_AEC_TYPE_AECDbDispPropsRailingModel:
      return sizeof (Dwg_AECDbDispPropsRailingModel);
    case DWG_AEC_TYPE_AECDbDispPropsRailingPlan:
      return sizeof (Dwg_AECDbDispPropsRailingPlan);
    case DWG_AEC_TYPE_AECDbDispPropsRailingPlan100:
      return sizeof (Dwg_AECDbDispPropsRailingPlan100);
    case DWG_AEC_TYPE_AECDbDispPropsRailingPlan50:
      return sizeof (Dwg_AECDbDispPropsRailingPlan50);
    case DWG_AEC_TYPE_AECDbDispPropsRailingPlanCommon:
      return sizeof (Dwg_AECDbDispPropsRailingPlanCommon);
    case DWG_AEC_TYPE_AECDbDispPropsRoof:
      return sizeof (Dwg_AECDbDispPropsRoof);
    case DWG_AEC_TYPE_AECDbDispPropsRoofSlab:
      return sizeof (Dwg_AECDbDispPropsRoofSlab);
    case DWG_AEC_TYPE_AECDbDispPropsRoofSlabPlan:
      return sizeof (Dwg_AECDbDispPropsRoofSlabPlan);
    case DWG_AEC_TYPE_AECDbDispPropsScheduleTable:
      return sizeof (Dwg_AECDbDispPropsScheduleTable);
    case DWG_AEC_TYPE_AECDbDispPropsSlab:
      return sizeof (Dwg_AECDbDispPropsSlab);
    case DWG_AEC_TYPE_AECDbDispPropsSlabPlan:
      return sizeof (Dwg_AECDbDispPropsSlabPlan);
    case DWG_AEC_TYPE_AECDbDispPropsSlice:
      return sizeof (Dwg_AECDbDispPropsSlice);
    case DWG_AEC_TYPE_AECDbDispPropsSpaceBoundary:
      return sizeof (Dwg_AECDbDispPropsSpaceBoundary);
    case DWG_AEC_TYPE_AECDbDispPropsSpaceDecomposed:
      return sizeof (Dwg_AECDbDispPropsSpaceDecomposed);
    case DWG_AEC_TYPE_AECDbDispPropsSpaceModel:
      return sizeof (Dwg_AECDbDispPropsSpaceModel);
    case DWG_AEC_TYPE_AECDbDispPropsSpacePlan:
      return sizeof (Dwg_AECDbDispPropsSpacePlan);
    case DWG_AEC_TYPE_AECDbDispPropsStairModel:
      return sizeof (Dwg_AECDbDispPropsStairModel);
    case DWG_AEC_TYPE_AECDbDispPropsStairPlan:
      return sizeof (Dwg_AECDbDispPropsStairPlan);
    case DWG_AEC_TYPE_AECDbDispPropsStairPlan100:
      return sizeof (Dwg_AECDbDispPropsStairPlan100);
    case DWG_AEC_TYPE_AECDbDispPropsStairPlan50:
      return sizeof (Dwg_AECDbDispPropsStairPlan50);
    case DWG_AEC_TYPE_AECDbDispPropsStairPlanCommon:
      return sizeof (Dwg_AECDbDispPropsStairPlanCommon);
    case DWG_AEC_TYPE_AECDbDispPropsStairPlanOverlapping:
      return sizeof (Dwg_AECDbDispPropsStairPlanOverlapping);
    case DWG_AEC_TYPE_AECDbDispPropsWall:
      return sizeof (Dwg_AECDbDispPropsWall);
    case DWG_AEC_TYPE_AECDbDispPropsWallGraph:
      return sizeof (Dwg_AECDbDispPropsWallGraph);
    case DWG_AEC_TYPE_AECDbDispPropsWallModel:
      return sizeof (Dwg_AECDbDispPropsWallModel);
    case DWG_AEC_TYPE_AECDbDispPropsWallPlan:
      return sizeof (Dwg_AECDbDispPropsWallPlan);
    case DWG_AEC_TYPE_AECDbDispPropsWallSchem:
      return sizeof (Dwg_AECDbDispPropsWallSchem);
    case DWG_AEC_TYPE_AECDbDispPropsWallXSection:
      return sizeof (Dwg_AECDbDispPropsWallXSection);
    case DWG_AEC_TYPE_AECDbDispPropsWindow:
      return sizeof (Dwg_AECDbDispPropsWindow);
    case DWG_AEC_TYPE_AECDbDispPropsWindowAssemblySillPlan:
      return sizeof (Dwg_AECDbDispPropsWindowAssemblySillPlan);
    case DWG_AEC_TYPE_AECDbDispPropsWindowNominal:
      return sizeof (Dwg_AECDbDispPropsWindowNominal);
    case DWG_AEC_TYPE_AECDbDispPropsWindowPlan100:
      return sizeof (Dwg_AECDbDispPropsWindowPlan100);
    case DWG_AEC_TYPE_AECDbDispPropsWindowPlan50:
      return sizeof (Dwg_AECDbDispPropsWindowPlan50);
    case DWG_AEC_TYPE_AECDbDispPropsWindowSillPlan:
      return sizeof (Dwg_AECDbDispPropsWindowSillPlan);
    case DWG_AEC_TYPE_AECDbDispPropsXSectionCmn:
      return sizeof (Dwg_AECDbDispPropsXSectionCmn);
    case DWG_AEC_TYPE_AECDbDispPropsZone:
      return sizeof (Dwg_AECDbDispPropsZone);
    case DWG_AEC_TYPE_AECDbDispRep:
      return sizeof (Dwg_AECDbDispRep);
    case DWG_AEC_TYPE_AECDbDispRep2dSection:
      return sizeof (Dwg_AECDbDispRep2dSection);
    case DWG_AEC_TYPE_AECDbDispRepAnchor:
      return sizeof (Dwg_AECDbDispRepAnchor);
    case DWG_AEC_TYPE_AECDbDispRepAnchorBubToGrid:
      return sizeof (Dwg_AECDbDispRepAnchorBubToGrid);
    case DWG_AEC_TYPE_AECDbDispRepAnchorBubToGridMdl:
      return sizeof (Dwg_AECDbDispRepAnchorBubToGridMdl);
    case DWG_AEC_TYPE_AECDbDispRepAnchorBubToGridRcp:
      return sizeof (Dwg_AECDbDispRepAnchorBubToGridRcp);
    case DWG_AEC_TYPE_AECDbDispRepAnchorEntToNode:
      return sizeof (Dwg_AECDbDispRepAnchorEntToNode);
    case DWG_AEC_TYPE_AECDbDispRepAnchorExtendedTagToEnt:
      return sizeof (Dwg_AECDbDispRepAnchorExtendedTagToEnt);
    case DWG_AEC_TYPE_AECDbDispRepAnchorTagToEnt:
      return sizeof (Dwg_AECDbDispRepAnchorTagToEnt);
    case DWG_AEC_TYPE_AECDbDispRepArea:
      return sizeof (Dwg_AECDbDispRepArea);
    case DWG_AEC_TYPE_AECDbDispRepArea100:
      return sizeof (Dwg_AECDbDispRepArea100);
    case DWG_AEC_TYPE_AECDbDispRepArea50:
      return sizeof (Dwg_AECDbDispRepArea50);
    case DWG_AEC_TYPE_AECDbDispRepAreaDecomposed:
      return sizeof (Dwg_AECDbDispRepAreaDecomposed);
    case DWG_AEC_TYPE_AECDbDispRepAreaGroup:
      return sizeof (Dwg_AECDbDispRepAreaGroup);
    case DWG_AEC_TYPE_AECDbDispRepAreaGroup100:
      return sizeof (Dwg_AECDbDispRepAreaGroup100);
    case DWG_AEC_TYPE_AECDbDispRepAreaGroup50:
      return sizeof (Dwg_AECDbDispRepAreaGroup50);
    case DWG_AEC_TYPE_AECDbDispRepBdgElevLineModel:
      return sizeof (Dwg_AECDbDispRepBdgElevLineModel);
    case DWG_AEC_TYPE_AECDbDispRepBdgElevLinePlan:
      return sizeof (Dwg_AECDbDispRepBdgElevLinePlan);
    case DWG_AEC_TYPE_AECDbDispRepBdgElevLinePlan100:
      return sizeof (Dwg_AECDbDispRepBdgElevLinePlan100);
    case DWG_AEC_TYPE_AECDbDispRepBdgElevLinePlan50:
      return sizeof (Dwg_AECDbDispRepBdgElevLinePlan50);
    case DWG_AEC_TYPE_AECDbDispRepBdgElevLineRcp:
      return sizeof (Dwg_AECDbDispRepBdgElevLineRcp);
    case DWG_AEC_TYPE_AECDbDispRepBdgSectionLineModel:
      return sizeof (Dwg_AECDbDispRepBdgSectionLineModel);
    case DWG_AEC_TYPE_AECDbDispRepBdgSectionLinePlan:
      return sizeof (Dwg_AECDbDispRepBdgSectionLinePlan);
    case DWG_AEC_TYPE_AECDbDispRepBdgSectionLinePlan100:
      return sizeof (Dwg_AECDbDispRepBdgSectionLinePlan100);
    case DWG_AEC_TYPE_AECDbDispRepBdgSectionLinePlan50:
      return sizeof (Dwg_AECDbDispRepBdgSectionLinePlan50);
    case DWG_AEC_TYPE_AECDbDispRepBdgSectionLineRcp:
      return sizeof (Dwg_AECDbDispRepBdgSectionLineRcp);
    case DWG_AEC_TYPE_AECDbDispRepBdgSectionModel:
      return sizeof (Dwg_AECDbDispRepBdgSectionModel);
    case DWG_AEC_TYPE_AECDbDispRepBdgSectionSubDiv:
      return sizeof (Dwg_AECDbDispRepBdgSectionSubDiv);
    case DWG_AEC_TYPE_AECDbDispRepCamera:
      return sizeof (Dwg_AECDbDispRepCamera);
    case DWG_AEC_TYPE_AECDbDispRepCeilingGrid:
      return sizeof (Dwg_AECDbDispRepCeilingGrid);
    case DWG_AEC_TYPE_AECDbDispRepCeilingGridModel:
      return sizeof (Dwg_AECDbDispRepCeilingGridModel);
    case DWG_AEC_TYPE_AECDbDispRepCeilingGridPlan100:
      return sizeof (Dwg_AECDbDispRepCeilingGridPlan100);
    case DWG_AEC_TYPE_AECDbDispRepCeilingGridPlan50:
      return sizeof (Dwg_AECDbDispRepCeilingGridPlan50);
    case DWG_AEC_TYPE_AECDbDispRepCeilingGridRcp:
      return sizeof (Dwg_AECDbDispRepCeilingGridRcp);
    case DWG_AEC_TYPE_AECDbDispRepClipVol:
      return sizeof (Dwg_AECDbDispRepClipVol);
    case DWG_AEC_TYPE_AECDbDispRepClipVolModel:
      return sizeof (Dwg_AECDbDispRepClipVolModel);
    case DWG_AEC_TYPE_AECDbDispRepClipVolPlan:
      return sizeof (Dwg_AECDbDispRepClipVolPlan);
    case DWG_AEC_TYPE_AECDbDispRepClipVolResSubDiv:
      return sizeof (Dwg_AECDbDispRepClipVolResSubDiv);
    case DWG_AEC_TYPE_AECDbDispRepClipVolResult:
      return sizeof (Dwg_AECDbDispRepClipVolResult);
    case DWG_AEC_TYPE_AECDbDispRepColumnGrid:
      return sizeof (Dwg_AECDbDispRepColumnGrid);
    case DWG_AEC_TYPE_AECDbDispRepColumnGridModel:
      return sizeof (Dwg_AECDbDispRepColumnGridModel);
    case DWG_AEC_TYPE_AECDbDispRepColumnGridPlan100:
      return sizeof (Dwg_AECDbDispRepColumnGridPlan100);
    case DWG_AEC_TYPE_AECDbDispRepColumnGridPlan50:
      return sizeof (Dwg_AECDbDispRepColumnGridPlan50);
    case DWG_AEC_TYPE_AECDbDispRepColumnGridRcp:
      return sizeof (Dwg_AECDbDispRepColumnGridRcp);
    case DWG_AEC_TYPE_AECDbDispRepConfig:
      return sizeof (Dwg_AECDbDispRepConfig);
    case DWG_AEC_TYPE_AECDbDispRepCurtainWallLayout:
      return sizeof (Dwg_AECDbDispRepCurtainWallLayout);
    case DWG_AEC_TYPE_AECDbDispRepCurtainWallLayoutModel:
      return sizeof (Dwg_AECDbDispRepCurtainWallLayoutModel);
    case DWG_AEC_TYPE_AECDbDispRepCurtainWallLayoutPlan:
      return sizeof (Dwg_AECDbDispRepCurtainWallLayoutPlan);
    case DWG_AEC_TYPE_AECDbDispRepCurtainWallLayoutPlan100:
      return sizeof (Dwg_AECDbDispRepCurtainWallLayoutPlan100);
    case DWG_AEC_TYPE_AECDbDispRepCurtainWallLayoutPlan50:
      return sizeof (Dwg_AECDbDispRepCurtainWallLayoutPlan50);
    case DWG_AEC_TYPE_AECDbDispRepCurtainWallLayoutXSection:
      return sizeof (Dwg_AECDbDispRepCurtainWallLayoutXSection);
    case DWG_AEC_TYPE_AECDbDispRepCurtainWallUnit:
      return sizeof (Dwg_AECDbDispRepCurtainWallUnit);
    case DWG_AEC_TYPE_AECDbDispRepCurtainWallUnitModel:
      return sizeof (Dwg_AECDbDispRepCurtainWallUnitModel);
    case DWG_AEC_TYPE_AECDbDispRepCurtainWallUnitPlan:
      return sizeof (Dwg_AECDbDispRepCurtainWallUnitPlan);
    case DWG_AEC_TYPE_AECDbDispRepCurtainWallUnitPlan100:
      return sizeof (Dwg_AECDbDispRepCurtainWallUnitPlan100);
    case DWG_AEC_TYPE_AECDbDispRepCurtainWallUnitPlan50:
      return sizeof (Dwg_AECDbDispRepCurtainWallUnitPlan50);
    case DWG_AEC_TYPE_AECDbDispRepCurtainWallUnitXSection:
      return sizeof (Dwg_AECDbDispRepCurtainWallUnitXSection);
    case DWG_AEC_TYPE_AECDbDispRepDimGroup:
      return sizeof (Dwg_AECDbDispRepDimGroup);
    case DWG_AEC_TYPE_AECDbDispRepDimGroupPlan:
      return sizeof (Dwg_AECDbDispRepDimGroupPlan);
    case DWG_AEC_TYPE_AECDbDispRepDimGroupPlan100:
      return sizeof (Dwg_AECDbDispRepDimGroupPlan100);
    case DWG_AEC_TYPE_AECDbDispRepDimGroupPlan50:
      return sizeof (Dwg_AECDbDispRepDimGroupPlan50);
    case DWG_AEC_TYPE_AECDbDispRepDisplayTheme:
      return sizeof (Dwg_AECDbDispRepDisplayTheme);
    case DWG_AEC_TYPE_AECDbDispRepDoor:
      return sizeof (Dwg_AECDbDispRepDoor);
    case DWG_AEC_TYPE_AECDbDispRepDoorElev:
      return sizeof (Dwg_AECDbDispRepDoorElev);
    case DWG_AEC_TYPE_AECDbDispRepDoorModel:
      return sizeof (Dwg_AECDbDispRepDoorModel);
    case DWG_AEC_TYPE_AECDbDispRepDoorNominal:
      return sizeof (Dwg_AECDbDispRepDoorNominal);
    case DWG_AEC_TYPE_AECDbDispRepDoorPlan:
      return sizeof (Dwg_AECDbDispRepDoorPlan);
    case DWG_AEC_TYPE_AECDbDispRepDoorPlan50:
      return sizeof (Dwg_AECDbDispRepDoorPlan50);
    case DWG_AEC_TYPE_AECDbDispRepDoorPlanHekto:
      return sizeof (Dwg_AECDbDispRepDoorPlanHekto);
    case DWG_AEC_TYPE_AECDbDispRepDoorRcp:
      return sizeof (Dwg_AECDbDispRepDoorRcp);
    case DWG_AEC_TYPE_AECDbDispRepDoorThresholdPlan:
      return sizeof (Dwg_AECDbDispRepDoorThresholdPlan);
    case DWG_AEC_TYPE_AECDbDispRepDoorThresholdSymbolPlan:
      return sizeof (Dwg_AECDbDispRepDoorThresholdSymbolPlan);
    case DWG_AEC_TYPE_AECDbDispRepDoorXSection:
      return sizeof (Dwg_AECDbDispRepDoorXSection);
    case DWG_AEC_TYPE_AECDbDispRepEditInPlaceProfile:
      return sizeof (Dwg_AECDbDispRepEditInPlaceProfile);
    case DWG_AEC_TYPE_AECDbDispRepEntRef:
      return sizeof (Dwg_AECDbDispRepEntRef);
    case DWG_AEC_TYPE_AECDbDispRepGridAssembly:
      return sizeof (Dwg_AECDbDispRepGridAssembly);
    case DWG_AEC_TYPE_AECDbDispRepLayoutCurve:
      return sizeof (Dwg_AECDbDispRepLayoutCurve);
    case DWG_AEC_TYPE_AECDbDispRepLayoutGrid2d:
      return sizeof (Dwg_AECDbDispRepLayoutGrid2d);
    case DWG_AEC_TYPE_AECDbDispRepLayoutGrid3d:
      return sizeof (Dwg_AECDbDispRepLayoutGrid3d);
    case DWG_AEC_TYPE_AECDbDispRepMaskBlockRef:
      return sizeof (Dwg_AECDbDispRepMaskBlockRef);
    case DWG_AEC_TYPE_AECDbDispRepMaskBlockRefRcp:
      return sizeof (Dwg_AECDbDispRepMaskBlockRefRcp);
    case DWG_AEC_TYPE_AECDbDispRepMassElem:
      return sizeof (Dwg_AECDbDispRepMassElem);
    case DWG_AEC_TYPE_AECDbDispRepMassElemModel:
      return sizeof (Dwg_AECDbDispRepMassElemModel);
    case DWG_AEC_TYPE_AECDbDispRepMassElemPlan100:
      return sizeof (Dwg_AECDbDispRepMassElemPlan100);
    case DWG_AEC_TYPE_AECDbDispRepMassElemPlan50:
      return sizeof (Dwg_AECDbDispRepMassElemPlan50);
    case DWG_AEC_TYPE_AECDbDispRepMassElemPlanCommon:
      return sizeof (Dwg_AECDbDispRepMassElemPlanCommon);
    case DWG_AEC_TYPE_AECDbDispRepMassElemRcp:
      return sizeof (Dwg_AECDbDispRepMassElemRcp);
    case DWG_AEC_TYPE_AECDbDispRepMassElemSchem:
      return sizeof (Dwg_AECDbDispRepMassElemSchem);
    case DWG_AEC_TYPE_AECDbDispRepMassElemXSection:
      return sizeof (Dwg_AECDbDispRepMassElemXSection);
    case DWG_AEC_TYPE_AECDbDispRepMassGroup:
      return sizeof (Dwg_AECDbDispRepMassGroup);
    case DWG_AEC_TYPE_AECDbDispRepMassGroupModel:
      return sizeof (Dwg_AECDbDispRepMassGroupModel);
    case DWG_AEC_TYPE_AECDbDispRepMassGroupPlan:
      return sizeof (Dwg_AECDbDispRepMassGroupPlan);
    case DWG_AEC_TYPE_AECDbDispRepMassGroupPlan100:
      return sizeof (Dwg_AECDbDispRepMassGroupPlan100);
    case DWG_AEC_TYPE_AECDbDispRepMassGroupPlan50:
      return sizeof (Dwg_AECDbDispRepMassGroupPlan50);
    case DWG_AEC_TYPE_AECDbDispRepMassGroupPlanRcp:
      return sizeof (Dwg_AECDbDispRepMassGroupPlanRcp);
    case DWG_AEC_TYPE_AECDbDispRepMassGroupRcp:
      return sizeof (Dwg_AECDbDispRepMassGroupRcp);
    case DWG_AEC_TYPE_AECDbDispRepMassGroupXSection:
      return sizeof (Dwg_AECDbDispRepMassGroupXSection);
    case DWG_AEC_TYPE_AECDbDispRepMaterial:
      return sizeof (Dwg_AECDbDispRepMaterial);
    case DWG_AEC_TYPE_AECDbDispRepMemberXSection:
      return sizeof (Dwg_AECDbDispRepMemberXSection);
    case DWG_AEC_TYPE_AECDbDispRepMvBlockRef:
      return sizeof (Dwg_AECDbDispRepMvBlockRef);
    case DWG_AEC_TYPE_AECDbDispRepMvBlockRefModel:
      return sizeof (Dwg_AECDbDispRepMvBlockRefModel);
    case DWG_AEC_TYPE_AECDbDispRepMvBlockRefPlan100:
      return sizeof (Dwg_AECDbDispRepMvBlockRefPlan100);
    case DWG_AEC_TYPE_AECDbDispRepMvBlockRefPlan50:
      return sizeof (Dwg_AECDbDispRepMvBlockRefPlan50);
    case DWG_AEC_TYPE_AECDbDispRepMvBlockRefRcp:
      return sizeof (Dwg_AECDbDispRepMvBlockRefRcp);
    case DWG_AEC_TYPE_AECDbDispRepOpening:
      return sizeof (Dwg_AECDbDispRepOpening);
    case DWG_AEC_TYPE_AECDbDispRepOpeningBase:
      return sizeof (Dwg_AECDbDispRepOpeningBase);
    case DWG_AEC_TYPE_AECDbDispRepOpeningModel:
      return sizeof (Dwg_AECDbDispRepOpeningModel);
    case DWG_AEC_TYPE_AECDbDispRepOpeningPlan100:
      return sizeof (Dwg_AECDbDispRepOpeningPlan100);
    case DWG_AEC_TYPE_AECDbDispRepOpeningPlan50:
      return sizeof (Dwg_AECDbDispRepOpeningPlan50);
    case DWG_AEC_TYPE_AECDbDispRepOpeningPlanCommon:
      return sizeof (Dwg_AECDbDispRepOpeningPlanCommon);
    case DWG_AEC_TYPE_AECDbDispRepOpeningPlanCommonHatched:
      return sizeof (Dwg_AECDbDispRepOpeningPlanCommonHatched);
    case DWG_AEC_TYPE_AECDbDispRepOpeningPlanReflected:
      return sizeof (Dwg_AECDbDispRepOpeningPlanReflected);
    case DWG_AEC_TYPE_AECDbDispRepOpeningSillPlan:
      return sizeof (Dwg_AECDbDispRepOpeningSillPlan);
    case DWG_AEC_TYPE_AECDbDispRepPolygon:
      return sizeof (Dwg_AECDbDispRepPolygon);
    case DWG_AEC_TYPE_AECDbDispRepPolygonModel:
      return sizeof (Dwg_AECDbDispRepPolygonModel);
    case DWG_AEC_TYPE_AECDbDispRepPolygonTrueColour:
      return sizeof (Dwg_AECDbDispRepPolygonTrueColour);
    case DWG_AEC_TYPE_AECDbDispRepProfileBased:
      return sizeof (Dwg_AECDbDispRepProfileBased);
    case DWG_AEC_TYPE_AECDbDispRepRailing:
      return sizeof (Dwg_AECDbDispRepRailing);
    case DWG_AEC_TYPE_AECDbDispRepRailingModel:
      return sizeof (Dwg_AECDbDispRepRailingModel);
    case DWG_AEC_TYPE_AECDbDispRepRailingPlan:
      return sizeof (Dwg_AECDbDispRepRailingPlan);
    case DWG_AEC_TYPE_AECDbDispRepRailingPlan100:
      return sizeof (Dwg_AECDbDispRepRailingPlan100);
    case DWG_AEC_TYPE_AECDbDispRepRailingPlan50:
      return sizeof (Dwg_AECDbDispRepRailingPlan50);
    case DWG_AEC_TYPE_AECDbDispRepRailingPlanCommon:
      return sizeof (Dwg_AECDbDispRepRailingPlanCommon);
    case DWG_AEC_TYPE_AECDbDispRepRailingXSection:
      return sizeof (Dwg_AECDbDispRepRailingXSection);
    case DWG_AEC_TYPE_AECDbDispRepRoof:
      return sizeof (Dwg_AECDbDispRepRoof);
    case DWG_AEC_TYPE_AECDbDispRepRoofModel:
      return sizeof (Dwg_AECDbDispRepRoofModel);
    case DWG_AEC_TYPE_AECDbDispRepRoofPlan:
      return sizeof (Dwg_AECDbDispRepRoofPlan);
    case DWG_AEC_TYPE_AECDbDispRepRoofPlan100:
      return sizeof (Dwg_AECDbDispRepRoofPlan100);
    case DWG_AEC_TYPE_AECDbDispRepRoofPlan50:
      return sizeof (Dwg_AECDbDispRepRoofPlan50);
    case DWG_AEC_TYPE_AECDbDispRepRoofPlanRcp:
      return sizeof (Dwg_AECDbDispRepRoofPlanRcp);
    case DWG_AEC_TYPE_AECDbDispRepRoofRcp:
      return sizeof (Dwg_AECDbDispRepRoofRcp);
    case DWG_AEC_TYPE_AECDbDispRepRoofSlab:
      return sizeof (Dwg_AECDbDispRepRoofSlab);
    case DWG_AEC_TYPE_AECDbDispRepRoofSlabModel:
      return sizeof (Dwg_AECDbDispRepRoofSlabModel);
    case DWG_AEC_TYPE_AECDbDispRepRoofSlabPlan:
      return sizeof (Dwg_AECDbDispRepRoofSlabPlan);
    case DWG_AEC_TYPE_AECDbDispRepRoofSlabPlan100:
      return sizeof (Dwg_AECDbDispRepRoofSlabPlan100);
    case DWG_AEC_TYPE_AECDbDispRepRoofSlabPlan50:
      return sizeof (Dwg_AECDbDispRepRoofSlabPlan50);
    case DWG_AEC_TYPE_AECDbDispRepRoofSlabXSection:
      return sizeof (Dwg_AECDbDispRepRoofSlabXSection);
    case DWG_AEC_TYPE_AECDbDispRepRoofXSection:
      return sizeof (Dwg_AECDbDispRepRoofXSection);
    case DWG_AEC_TYPE_AECDbDispRepScheduleTable:
      return sizeof (Dwg_AECDbDispRepScheduleTable);
    case DWG_AEC_TYPE_AECDbDispRepSet:
      return sizeof (Dwg_AECDbDispRepSet);
    case DWG_AEC_TYPE_AECDbDispRepSlab:
      return sizeof (Dwg_AECDbDispRepSlab);
    case DWG_AEC_TYPE_AECDbDispRepSlabModel:
      return sizeof (Dwg_AECDbDispRepSlabModel);
    case DWG_AEC_TYPE_AECDbDispRepSlabPlan:
      return sizeof (Dwg_AECDbDispRepSlabPlan);
    case DWG_AEC_TYPE_AECDbDispRepSlabPlan100:
      return sizeof (Dwg_AECDbDispRepSlabPlan100);
    case DWG_AEC_TYPE_AECDbDispRepSlabPlan50:
      return sizeof (Dwg_AECDbDispRepSlabPlan50);
    case DWG_AEC_TYPE_AECDbDispRepSlabXSection:
      return sizeof (Dwg_AECDbDispRepSlabXSection);
    case DWG_AEC_TYPE_AECDbDispRepSlice:
      return sizeof (Dwg_AECDbDispRepSlice);
    case DWG_AEC_TYPE_AECDbDispRepSpace:
      return sizeof (Dwg_AECDbDispRepSpace);
    case DWG_AEC_TYPE_AECDbDispRepSpaceBoundary:
      return sizeof (Dwg_AECDbDispRepSpaceBoundary);
    case DWG_AEC_TYPE_AECDbDispRepSpaceBoundaryDgrm:
      return sizeof (Dwg_AECDbDispRepSpaceBoundaryDgrm);
    case DWG_AEC_TYPE_AECDbDispRepSpaceBoundaryModel:
      return sizeof (Dwg_AECDbDispRepSpaceBoundaryModel);
    case DWG_AEC_TYPE_AECDbDispRepSpaceBoundaryPlan:
      return sizeof (Dwg_AECDbDispRepSpaceBoundaryPlan);
    case DWG_AEC_TYPE_AECDbDispRepSpaceBoundaryPlan100:
      return sizeof (Dwg_AECDbDispRepSpaceBoundaryPlan100);
    case DWG_AEC_TYPE_AECDbDispRepSpaceBoundaryPlan50:
      return sizeof (Dwg_AECDbDispRepSpaceBoundaryPlan50);
    case DWG_AEC_TYPE_AECDbDispRepSpaceBoundarySketch:
      return sizeof (Dwg_AECDbDispRepSpaceBoundarySketch);
    case DWG_AEC_TYPE_AECDbDispRepSpaceBoundaryXSection:
      return sizeof (Dwg_AECDbDispRepSpaceBoundaryXSection);
    case DWG_AEC_TYPE_AECDbDispRepSpaceDecomposed:
      return sizeof (Dwg_AECDbDispRepSpaceDecomposed);
    case DWG_AEC_TYPE_AECDbDispRepSpaceModel:
      return sizeof (Dwg_AECDbDispRepSpaceModel);
    case DWG_AEC_TYPE_AECDbDispRepSpacePlan:
      return sizeof (Dwg_AECDbDispRepSpacePlan);
    case DWG_AEC_TYPE_AECDbDispRepSpacePlan100:
      return sizeof (Dwg_AECDbDispRepSpacePlan100);
    case DWG_AEC_TYPE_AECDbDispRepSpacePlan50:
      return sizeof (Dwg_AECDbDispRepSpacePlan50);
    case DWG_AEC_TYPE_AECDbDispRepSpaceRcp:
      return sizeof (Dwg_AECDbDispRepSpaceRcp);
    case DWG_AEC_TYPE_AECDbDispRepSpaceVolume:
      return sizeof (Dwg_AECDbDispRepSpaceVolume);
    case DWG_AEC_TYPE_AECDbDispRepSpaceXSection:
      return sizeof (Dwg_AECDbDispRepSpaceXSection);
    case DWG_AEC_TYPE_AECDbDispRepStair:
      return sizeof (Dwg_AECDbDispRepStair);
    case DWG_AEC_TYPE_AECDbDispRepStairModel:
      return sizeof (Dwg_AECDbDispRepStairModel);
    case DWG_AEC_TYPE_AECDbDispRepStairPlan:
      return sizeof (Dwg_AECDbDispRepStairPlan);
    case DWG_AEC_TYPE_AECDbDispRepStairPlan100:
      return sizeof (Dwg_AECDbDispRepStairPlan100);
    case DWG_AEC_TYPE_AECDbDispRepStairPlan50:
      return sizeof (Dwg_AECDbDispRepStairPlan50);
    case DWG_AEC_TYPE_AECDbDispRepStairPlanCommon:
      return sizeof (Dwg_AECDbDispRepStairPlanCommon);
    case DWG_AEC_TYPE_AECDbDispRepStairPlanOverlapping:
      return sizeof (Dwg_AECDbDispRepStairPlanOverlapping);
    case DWG_AEC_TYPE_AECDbDispRepStairRcp:
      return sizeof (Dwg_AECDbDispRepStairRcp);
    case DWG_AEC_TYPE_AECDbDispRepStairXSection:
      return sizeof (Dwg_AECDbDispRepStairXSection);
    case DWG_AEC_TYPE_AECDbDispRepWall:
      return sizeof (Dwg_AECDbDispRepWall);
    case DWG_AEC_TYPE_AECDbDispRepWallGraph:
      return sizeof (Dwg_AECDbDispRepWallGraph);
    case DWG_AEC_TYPE_AECDbDispRepWallModel:
      return sizeof (Dwg_AECDbDispRepWallModel);
    case DWG_AEC_TYPE_AECDbDispRepWallPlan:
      return sizeof (Dwg_AECDbDispRepWallPlan);
    case DWG_AEC_TYPE_AECDbDispRepWallPlan100:
      return sizeof (Dwg_AECDbDispRepWallPlan100);
    case DWG_AEC_TYPE_AECDbDispRepWallPlan50:
      return sizeof (Dwg_AECDbDispRepWallPlan50);
    case DWG_AEC_TYPE_AECDbDispRepWallRcp:
      return sizeof (Dwg_AECDbDispRepWallRcp);
    case DWG_AEC_TYPE_AECDbDispRepWallSchem:
      return sizeof (Dwg_AECDbDispRepWallSchem);
    case DWG_AEC_TYPE_AECDbDispRepWallXSection:
      return sizeof (Dwg_AECDbDispRepWallXSection);
    case DWG_AEC_TYPE_AECDbDispRepWindow:
      return sizeof (Dwg_AECDbDispRepWindow);
    case DWG_AEC_TYPE_AECDbDispRepWindowAssembly:
      return sizeof (Dwg_AECDbDispRepWindowAssembly);
    case DWG_AEC_TYPE_AECDbDispRepWindowAssemblyModel:
      return sizeof (Dwg_AECDbDispRepWindowAssemblyModel);
    case DWG_AEC_TYPE_AECDbDispRepWindowAssemblyPlan:
      return sizeof (Dwg_AECDbDispRepWindowAssemblyPlan);
    case DWG_AEC_TYPE_AECDbDispRepWindowAssemblyPlan100:
      return sizeof (Dwg_AECDbDispRepWindowAssemblyPlan100);
    case DWG_AEC_TYPE_AECDbDispRepWindowAssemblyPlan50:
      return sizeof (Dwg_AECDbDispRepWindowAssemblyPlan50);
    case DWG_AEC_TYPE_AECDbDispRepWindowAssemblySillPlan:
      return sizeof (Dwg_AECDbDispRepWindowAssemblySillPlan);
    case DWG_AEC_TYPE_AECDbDispRepWindowAssemblyXSection:
      return sizeof (Dwg_AECDbDispRepWindowAssemblyXSection);
    case DWG_AEC_TYPE_AECDbDispRepWindowElev:
      return sizeof (Dwg_AECDbDispRepWindowElev);
    case DWG_AEC_TYPE_AECDbDispRepWindowModel:
      return sizeof (Dwg_AECDbDispRepWindowModel);
    case DWG_AEC_TYPE_AECDbDispRepWindowNominal:
      return sizeof (Dwg_AECDbDispRepWindowNominal);
    case DWG_AEC_TYPE_AECDbDispRepWindowPlan:
      return sizeof (Dwg_AECDbDispRepWindowPlan);
    case DWG_AEC_TYPE_AECDbDispRepWindowPlan100:
      return sizeof (Dwg_AECDbDispRepWindowPlan100);
    case DWG_AEC_TYPE_AECDbDispRepWindowPlan50:
      return sizeof (Dwg_AECDbDispRepWindowPlan50);
    case DWG_AEC_TYPE_AECDbDispRepWindowRcp:
      return sizeof (Dwg_AECDbDispRepWindowRcp);
    case DWG_AEC_TYPE_AECDbDispRepWindowSillPlan:
      return sizeof (Dwg_AECDbDispRepWindowSillPlan);
    case DWG_AEC_TYPE_AECDbDispRepWindowXSection:
      return sizeof (Dwg_AECDbDispRepWindowXSection);
    case DWG_AEC_TYPE_AECDbDispRepZone:
      return sizeof (Dwg_AECDbDispRepZone);
    case DWG_AEC_TYPE_AECDbDispRepZonePlan100:
      return sizeof (Dwg_AECDbDispRepZonePlan100);
    case DWG_AEC_TYPE_AECDbDispRepZonePlan50:
      return sizeof (Dwg_AECDbDispRepZonePlan50);
    case DWG_AEC_TYPE_AECDbDisplayTheme:
      return sizeof (Dwg_AECDbDisplayTheme);
    case DWG_AEC_TYPE_AECDbDisplayThemeStyle:
      return sizeof (Dwg_AECDbDisplayThemeStyle);
    case DWG_AEC_TYPE_AECDbDoor:
      return sizeof (Dwg_AECDbDoor);
    case DWG_AEC_TYPE_AECDbDoorStyle:
      return sizeof (Dwg_AECDbDoorStyle);
    case DWG_AEC_TYPE_AECDbEndcapStyle:
      return sizeof (Dwg_AECDbEndcapStyle);
    case DWG_AEC_TYPE_AECDbEntRef:
      return sizeof (Dwg_AECDbEntRef);
    case DWG_AEC_TYPE_AECDbEntity:
      return sizeof (Dwg_AECDbEntity);
    case DWG_AEC_TYPE_AECDbGeo:
      return sizeof (Dwg_AECDbGeo);
    case DWG_AEC_TYPE_AECDbGridAssembly:
      return sizeof (Dwg_AECDbGridAssembly);
    case DWG_AEC_TYPE_AECDbGridAssemblyStyle:
      return sizeof (Dwg_AECDbGridAssemblyStyle);
    case DWG_AEC_TYPE_AECDbLayerKeyStyle:
      return sizeof (Dwg_AECDbLayerKeyStyle);
    case DWG_AEC_TYPE_AECDbLayoutCurve:
      return sizeof (Dwg_AECDbLayoutCurve);
    case DWG_AEC_TYPE_AECDbLayoutGrid2d:
      return sizeof (Dwg_AECDbLayoutGrid2d);
    case DWG_AEC_TYPE_AECDbLayoutGrid3d:
      return sizeof (Dwg_AECDbLayoutGrid3d);
    case DWG_AEC_TYPE_AECDbLayoutTool:
      return sizeof (Dwg_AECDbLayoutTool);
    case DWG_AEC_TYPE_AECDbListDefinition:
      return sizeof (Dwg_AECDbListDefinition);
    case DWG_AEC_TYPE_AECDbListItem:
      return sizeof (Dwg_AECDbListItem);
    case DWG_AEC_TYPE_AECDbMaskBlockDef:
      return sizeof (Dwg_AECDbMaskBlockDef);
    case DWG_AEC_TYPE_AECDbMaskBlockRef:
      return sizeof (Dwg_AECDbMaskBlockRef);
    case DWG_AEC_TYPE_AECDbMassElem:
      return sizeof (Dwg_AECDbMassElem);
    case DWG_AEC_TYPE_AECDbMassElemStyle:
      return sizeof (Dwg_AECDbMassElemStyle);
    case DWG_AEC_TYPE_AECDbMassGroup:
      return sizeof (Dwg_AECDbMassGroup);
    case DWG_AEC_TYPE_AECDbMaterialDef:
      return sizeof (Dwg_AECDbMaterialDef);
    case DWG_AEC_TYPE_AECDbMvBlockDef:
      return sizeof (Dwg_AECDbMvBlockDef);
    case DWG_AEC_TYPE_AECDbMvBlockRef:
      return sizeof (Dwg_AECDbMvBlockRef);
    case DWG_AEC_TYPE_AECDbMvBlockRefAnnoScaleContextData:
      return sizeof (Dwg_AECDbMvBlockRefAnnoScaleContextData);
    case DWG_AEC_TYPE_AECDbObject:
      return sizeof (Dwg_AECDbObject);
    case DWG_AEC_TYPE_AECDbObjectGeometryVersionContainer:
      return sizeof (Dwg_AECDbObjectGeometryVersionContainer);
    case DWG_AEC_TYPE_AECDbObjectIdNotificationData:
      return sizeof (Dwg_AECDbObjectIdNotificationData);
    case DWG_AEC_TYPE_AECDbOpenFiller:
      return sizeof (Dwg_AECDbOpenFiller);
    case DWG_AEC_TYPE_AECDbOpening:
      return sizeof (Dwg_AECDbOpening);
    case DWG_AEC_TYPE_AECDbOpeningBase:
      return sizeof (Dwg_AECDbOpeningBase);
    case DWG_AEC_TYPE_AECDbOpeningEndcapStyle:
      return sizeof (Dwg_AECDbOpeningEndcapStyle);
    case DWG_AEC_TYPE_AECDbPoint:
      return sizeof (Dwg_AECDbPoint);
    case DWG_AEC_TYPE_AECDbPolygon:
      return sizeof (Dwg_AECDbPolygon);
    case DWG_AEC_TYPE_AECDbPolygonStyle:
      return sizeof (Dwg_AECDbPolygonStyle);
    case DWG_AEC_TYPE_AECDbProfileDef:
      return sizeof (Dwg_AECDbProfileDef);
    case DWG_AEC_TYPE_AECDbPropSetOverrideContainer:
      return sizeof (Dwg_AECDbPropSetOverrideContainer);
    case DWG_AEC_TYPE_AECDbPropertySet:
      return sizeof (Dwg_AECDbPropertySet);
    case DWG_AEC_TYPE_AECDbPropertySetDef:
      return sizeof (Dwg_AECDbPropertySetDef);
    case DWG_AEC_TYPE_AECDbRailing:
      return sizeof (Dwg_AECDbRailing);
    case DWG_AEC_TYPE_AECDbRailingStyle:
      return sizeof (Dwg_AECDbRailingStyle);
    case DWG_AEC_TYPE_AECDbRefDoc:
      return sizeof (Dwg_AECDbRefDoc);
    case DWG_AEC_TYPE_AECDbRoof:
      return sizeof (Dwg_AECDbRoof);
    case DWG_AEC_TYPE_AECDbRoofSlab:
      return sizeof (Dwg_AECDbRoofSlab);
    case DWG_AEC_TYPE_AECDbRoofSlabEdgeStyle:
      return sizeof (Dwg_AECDbRoofSlabEdgeStyle);
    case DWG_AEC_TYPE_AECDbRoofSlabStyle:
      return sizeof (Dwg_AECDbRoofSlabStyle);
    case DWG_AEC_TYPE_AECDbScheduleDataFormat:
      return sizeof (Dwg_AECDbScheduleDataFormat);
    case DWG_AEC_TYPE_AECDbScheduleTable:
      return sizeof (Dwg_AECDbScheduleTable);
    case DWG_AEC_TYPE_AECDbScheduleTableStyle:
      return sizeof (Dwg_AECDbScheduleTableStyle);
    case DWG_AEC_TYPE_AECDbSlab:
      return sizeof (Dwg_AECDbSlab);
    case DWG_AEC_TYPE_AECDbSlabBase:
      return sizeof (Dwg_AECDbSlabBase);
    case DWG_AEC_TYPE_AECDbSlabEdgeStyle:
      return sizeof (Dwg_AECDbSlabEdgeStyle);
    case DWG_AEC_TYPE_AECDbSlabStyle:
      return sizeof (Dwg_AECDbSlabStyle);
    case DWG_AEC_TYPE_AECDbSlice:
      return sizeof (Dwg_AECDbSlice);
    case DWG_AEC_TYPE_AECDbSpace:
      return sizeof (Dwg_AECDbSpace);
    case DWG_AEC_TYPE_AECDbSpaceBoundary:
      return sizeof (Dwg_AECDbSpaceBoundary);
    case DWG_AEC_TYPE_AECDbSpaceModifier:
      return sizeof (Dwg_AECDbSpaceModifier);
    case DWG_AEC_TYPE_AECDbSpaceStyle:
      return sizeof (Dwg_AECDbSpaceStyle);
    case DWG_AEC_TYPE_AECDbStair:
      return sizeof (Dwg_AECDbStair);
    case DWG_AEC_TYPE_AECDbStairStyle:
      return sizeof (Dwg_AECDbStairStyle);
    case DWG_AEC_TYPE_AECDbStairWinderStyle:
      return sizeof (Dwg_AECDbStairWinderStyle);
    case DWG_AEC_TYPE_AECDbStairWinderType:
      return sizeof (Dwg_AECDbStairWinderType);
    case DWG_AEC_TYPE_AECDbStairWinderTypeBalanced:
      return sizeof (Dwg_AECDbStairWinderTypeBalanced);
    case DWG_AEC_TYPE_AECDbStairWinderTypeManual:
      return sizeof (Dwg_AECDbStairWinderTypeManual);
    case DWG_AEC_TYPE_AECDbStairWinderTypeSinglePoint:
      return sizeof (Dwg_AECDbStairWinderTypeSinglePoint);
    case DWG_AEC_TYPE_AECDbStdSizeOpeningList:
      return sizeof (Dwg_AECDbStdSizeOpeningList);
    case DWG_AEC_TYPE_AECDbTextNote:
      return sizeof (Dwg_AECDbTextNote);
    case DWG_AEC_TYPE_AECDbVars:
      return sizeof (Dwg_AECDbVars);
    case DWG_AEC_TYPE_AECDbVarsArchBase:
      return sizeof (Dwg_AECDbVarsArchBase);
    case DWG_AEC_TYPE_AECDbVarsDwgSetup:
      return sizeof (Dwg_AECDbVarsDwgSetup);
    case DWG_AEC_TYPE_AECDbVarsMunich:
      return sizeof (Dwg_AECDbVarsMunich);
    case DWG_AEC_TYPE_AECDbVolumeLayoutTool:
      return sizeof (Dwg_AECDbVolumeLayoutTool);
    case DWG_AEC_TYPE_AECDbWall:
      return sizeof (Dwg_AECDbWall);
    case DWG_AEC_TYPE_AECDbWallModStyle:
      return sizeof (Dwg_AECDbWallModStyle);
    case DWG_AEC_TYPE_AECDbWallStyle:
      return sizeof (Dwg_AECDbWallStyle);
    case DWG_AEC_TYPE_AECDbWindow:
      return sizeof (Dwg_AECDbWindow);
    case DWG_AEC_TYPE_AECDbWindowAssembly:
      return sizeof (Dwg_AECDbWindowAssembly);
    case DWG_AEC_TYPE_AECDbWindowAssemblyStyle:
      return sizeof (Dwg_AECDbWindowAssemblyStyle);
    case DWG_AEC_TYPE_AECDbWindowStyle:
      return sizeof (Dwg_AECDbWindowStyle);
    case DWG_AEC_TYPE_AECDbZone:
      return sizeof (Dwg_AECDbZone);
    case DWG_AEC_TYPE_AECDbZoneDef:
      return sizeof (Dwg_AECDbZoneDef);
    case DWG_AEC_TYPE_AECDbZoneStyle:
      return sizeof (Dwg_AECDbZoneStyle);
    case DWG_AEC_TYPE_AECDimensionOverride:
      return sizeof (Dwg_AECDimensionOverride);
    case DWG_AEC_TYPE_AECDimensionOverrideData:
      return sizeof (Dwg_AECDimensionOverrideData);
    case DWG_AEC_TYPE_AECDimensionOverrideDataOffset:
      return sizeof (Dwg_AECDimensionOverrideDataOffset);
    case DWG_AEC_TYPE_AECDimensionOverrideDataTargetExtLinePositions:
      return sizeof (Dwg_AECDimensionOverrideDataTargetExtLinePositions);
    case DWG_AEC_TYPE_AECDimensionOverrideDataText:
      return sizeof (Dwg_AECDimensionOverrideDataText);
    case DWG_AEC_TYPE_AECDimensionOverrideDataVisibility:
      return sizeof (Dwg_AECDimensionOverrideDataVisibility);
    case DWG_AEC_TYPE_AECDimensionOverrideDimTarget:
      return sizeof (Dwg_AECDimensionOverrideDimTarget);
    case DWG_AEC_TYPE_AECDimensionOverrideExtLine:
      return sizeof (Dwg_AECDimensionOverrideExtLine);
    case DWG_AEC_TYPE_AECDimensionOverrideKeyDimTarget:
      return sizeof (Dwg_AECDimensionOverrideKeyDimTarget);
    case DWG_AEC_TYPE_AECDimensionOverrideKeyDimTargetComponents:
      return sizeof (Dwg_AECDimensionOverrideKeyDimTargetComponents);
    case DWG_AEC_TYPE_AECDimensionOverrideKeyExtensionLine:
      return sizeof (Dwg_AECDimensionOverrideKeyExtensionLine);
    case DWG_AEC_TYPE_AECDimensionOverrideKeyLogical:
      return sizeof (Dwg_AECDimensionOverrideKeyLogical);
    case DWG_AEC_TYPE_AECDimensionOverrideKeySegment:
      return sizeof (Dwg_AECDimensionOverrideKeySegment);
    case DWG_AEC_TYPE_AECDimensionOverrideKeySegmentAtIndex:
      return sizeof (Dwg_AECDimensionOverrideKeySegmentAtIndex);
    case DWG_AEC_TYPE_AECDimensionOverrideSegment:
      return sizeof (Dwg_AECDimensionOverrideSegment);
    case DWG_AEC_TYPE_AECDispComp:
      return sizeof (Dwg_AECDispComp);
    case DWG_AEC_TYPE_AECDispComp2dSection:
      return sizeof (Dwg_AECDispComp2dSection);
    case DWG_AEC_TYPE_AECDispCompEnt:
      return sizeof (Dwg_AECDispCompEnt);
    case DWG_AEC_TYPE_AECDispCompGaCustom:
      return sizeof (Dwg_AECDispCompGaCustom);
    case DWG_AEC_TYPE_AECDispCompHatch:
      return sizeof (Dwg_AECDispCompHatch);
    case DWG_AEC_TYPE_AECDisplayThemeCellFormat:
      return sizeof (Dwg_AECDisplayThemeCellFormat);
    case DWG_AEC_TYPE_AECDisplayThemeComponentBase:
      return sizeof (Dwg_AECDisplayThemeComponentBase);
    case DWG_AEC_TYPE_AECDisplayThemeRuleBase:
      return sizeof (Dwg_AECDisplayThemeRuleBase);
    case DWG_AEC_TYPE_AECDisplayThemeScheduleDataRule:
      return sizeof (Dwg_AECDisplayThemeScheduleDataRule);
    case DWG_AEC_TYPE_AECDoorMuntinsBlock:
      return sizeof (Dwg_AECDoorMuntinsBlock);
    case DWG_AEC_TYPE_AECEdgeJointConnection:
      return sizeof (Dwg_AECEdgeJointConnection);
    case DWG_AEC_TYPE_AECFormulaData:
      return sizeof (Dwg_AECFormulaData);
    case DWG_AEC_TYPE_AECFormulaDataProp:
      return sizeof (Dwg_AECFormulaDataProp);
    case DWG_AEC_TYPE_AECFormulaDataQuantity:
      return sizeof (Dwg_AECFormulaDataQuantity);
    case DWG_AEC_TYPE_AECFreeformSpaceSurface:
      return sizeof (Dwg_AECFreeformSpaceSurface);
    case DWG_AEC_TYPE_AECFreeformSpaceSurfaceComponent:
      return sizeof (Dwg_AECFreeformSpaceSurfaceComponent);
    case DWG_AEC_TYPE_AECFreeformSpaceSurfaceCurved:
      return sizeof (Dwg_AECFreeformSpaceSurfaceCurved);
    case DWG_AEC_TYPE_AECFreeformSpaceSurfaceCylinder:
      return sizeof (Dwg_AECFreeformSpaceSurfaceCylinder);
    case DWG_AEC_TYPE_AECFreeformSpaceSurfacePlane:
      return sizeof (Dwg_AECFreeformSpaceSurfacePlane);
    case DWG_AEC_TYPE_AECGaCleanup:
      return sizeof (Dwg_AECGaCleanup);
    case DWG_AEC_TYPE_AECGaCleanupButt:
      return sizeof (Dwg_AECGaCleanupButt);
    case DWG_AEC_TYPE_AECGaCleanupMitreDouble:
      return sizeof (Dwg_AECGaCleanupMitreDouble);
    case DWG_AEC_TYPE_AECGaCleanupMitreSingle:
      return sizeof (Dwg_AECGaCleanupMitreSingle);
    case DWG_AEC_TYPE_AECGaComponentSet:
      return sizeof (Dwg_AECGaComponentSet);
    case DWG_AEC_TYPE_AECGaCustomBlock:
      return sizeof (Dwg_AECGaCustomBlock);
    case DWG_AEC_TYPE_AECGaInterference:
      return sizeof (Dwg_AECGaInterference);
    case DWG_AEC_TYPE_AECGeCompCurve2d:
      return sizeof (Dwg_AECGeCompCurve2d);
    case DWG_AEC_TYPE_AECGeCompSegment:
      return sizeof (Dwg_AECGeCompSegment);
    case DWG_AEC_TYPE_AECGeCustomAssemblyDef:
      return sizeof (Dwg_AECGeCustomAssemblyDef);
    case DWG_AEC_TYPE_AECGeCustomGrid:
      return sizeof (Dwg_AECGeCustomGrid);
    case DWG_AEC_TYPE_AECGeCustomGridSegment:
      return sizeof (Dwg_AECGeCustomGridSegment);
    case DWG_AEC_TYPE_AECGeGridAssemblyDef:
      return sizeof (Dwg_AECGeGridAssemblyDef);
    case DWG_AEC_TYPE_AECGeGridUV:
      return sizeof (Dwg_AECGeGridUV);
    case DWG_AEC_TYPE_AECGeGridUVRadial:
      return sizeof (Dwg_AECGeGridUVRadial);
    case DWG_AEC_TYPE_AECGeGridUVRect:
      return sizeof (Dwg_AECGeGridUVRect);
    case DWG_AEC_TYPE_AECGeGridUVW:
      return sizeof (Dwg_AECGeGridUVW);
    case DWG_AEC_TYPE_AECGeGridUVWRect:
      return sizeof (Dwg_AECGeGridUVWRect);
    case DWG_AEC_TYPE_AECGeNestedGridDef:
      return sizeof (Dwg_AECGeNestedGridDef);
    case DWG_AEC_TYPE_AECGeNestedGridDivision:
      return sizeof (Dwg_AECGeNestedGridDivision);
    case DWG_AEC_TYPE_AECGeNestedGridDivisionByBaseHeights:
      return sizeof (Dwg_AECGeNestedGridDivisionByBaseHeights);
    case DWG_AEC_TYPE_AECGeNestedGridDivisionByRise:
      return sizeof (Dwg_AECGeNestedGridDivisionByRise);
    case DWG_AEC_TYPE_AECGeNestedGridDivisionDivideBy:
      return sizeof (Dwg_AECGeNestedGridDivisionDivideBy);
    case DWG_AEC_TYPE_AECGeNestedGridDivisionManual:
      return sizeof (Dwg_AECGeNestedGridDivisionManual);
    case DWG_AEC_TYPE_AECGeNestedGridDivisionManualEdgeDef:
      return sizeof (Dwg_AECGeNestedGridDivisionManualEdgeDef);
    case DWG_AEC_TYPE_AECGeNestedGridDivisionPline:
      return sizeof (Dwg_AECGeNestedGridDivisionPline);
    case DWG_AEC_TYPE_AECGeNestedGridDivisionRepeat:
      return sizeof (Dwg_AECGeNestedGridDivisionRepeat);
    case DWG_AEC_TYPE_AECGeNestedGridEdgeDef:
      return sizeof (Dwg_AECGeNestedGridEdgeDef);
    case DWG_AEC_TYPE_AECGeNestedGridInfillArch:
      return sizeof (Dwg_AECGeNestedGridInfillArch);
    case DWG_AEC_TYPE_AECGeNestedGridInfillDef:
      return sizeof (Dwg_AECGeNestedGridInfillDef);
    case DWG_AEC_TYPE_AECGeNestedGridSegment:
      return sizeof (Dwg_AECGeNestedGridSegment);
    case DWG_AEC_TYPE_AECGeNgCellAssignment:
      return sizeof (Dwg_AECGeNgCellAssignment);
    case DWG_AEC_TYPE_AECGeNgCellMergeData:
      return sizeof (Dwg_AECGeNgCellMergeData);
    case DWG_AEC_TYPE_AECGeNgCellOverride:
      return sizeof (Dwg_AECGeNgCellOverride);
    case DWG_AEC_TYPE_AECGeNgDivisionOverride:
      return sizeof (Dwg_AECGeNgDivisionOverride);
    case DWG_AEC_TYPE_AECGeNgEdgeAssignment:
      return sizeof (Dwg_AECGeNgEdgeAssignment);
    case DWG_AEC_TYPE_AECGeNgEdgeOverride:
      return sizeof (Dwg_AECGeNgEdgeOverride);
    case DWG_AEC_TYPE_AECGeNgEdgeProfileOverride:
      return sizeof (Dwg_AECGeNgEdgeProfileOverride);
    case DWG_AEC_TYPE_AECGePolyline2d:
      return sizeof (Dwg_AECGePolyline2d);
    case DWG_AEC_TYPE_AECGeProfile:
      return sizeof (Dwg_AECGeProfile);
    case DWG_AEC_TYPE_AECGeRing:
      return sizeof (Dwg_AECGeRing);
    case DWG_AEC_TYPE_AECGeRoofBody:
      return sizeof (Dwg_AECGeRoofBody);
    case DWG_AEC_TYPE_AECGeRoofFace:
      return sizeof (Dwg_AECGeRoofFace);
    case DWG_AEC_TYPE_AECGeRoofLine:
      return sizeof (Dwg_AECGeRoofLine);
    case DWG_AEC_TYPE_AECGeRoofProfile:
      return sizeof (Dwg_AECGeRoofProfile);
    case DWG_AEC_TYPE_AECGeRoofSegment:
      return sizeof (Dwg_AECGeRoofSegment);
    case DWG_AEC_TYPE_AECGeRoofSolution:
      return sizeof (Dwg_AECGeRoofSolution);
    case DWG_AEC_TYPE_AECGeSegment2d:
      return sizeof (Dwg_AECGeSegment2d);
    case DWG_AEC_TYPE_AECGeSlabEdge:
      return sizeof (Dwg_AECGeSlabEdge);
    case DWG_AEC_TYPE_AECGeSlabFace:
      return sizeof (Dwg_AECGeSlabFace);
    case DWG_AEC_TYPE_AECGeSlabLoop:
      return sizeof (Dwg_AECGeSlabLoop);
    case DWG_AEC_TYPE_AECGeometryVersionContainer:
      return sizeof (Dwg_AECGeometryVersionContainer);
    case DWG_AEC_TYPE_AECGraphicsStorage:
      return sizeof (Dwg_AECGraphicsStorage);
    case DWG_AEC_TYPE_AECGridAssemblyCell:
      return sizeof (Dwg_AECGridAssemblyCell);
    case DWG_AEC_TYPE_AECGridAssemblyEdge:
      return sizeof (Dwg_AECGridAssemblyEdge);
    case DWG_AEC_TYPE_AECImp2dSection:
      return sizeof (Dwg_AECImp2dSection);
    case DWG_AEC_TYPE_AECImp2dSectionStyle:
      return sizeof (Dwg_AECImp2dSectionStyle);
    case DWG_AEC_TYPE_AECImp2dSectionUnkSubObj:
      return sizeof (Dwg_AECImp2dSectionUnkSubObj);
    case DWG_AEC_TYPE_AECImpAnchor:
      return sizeof (Dwg_AECImpAnchor);
    case DWG_AEC_TYPE_AECImpAnchorBubToColumnGrid:
      return sizeof (Dwg_AECImpAnchorBubToColumnGrid);
    case DWG_AEC_TYPE_AECImpAnchorEntToCurve:
      return sizeof (Dwg_AECImpAnchorEntToCurve);
    case DWG_AEC_TYPE_AECImpAnchorEntToEnt:
      return sizeof (Dwg_AECImpAnchorEntToEnt);
    case DWG_AEC_TYPE_AECImpAnchorEntToGridAssembly:
      return sizeof (Dwg_AECImpAnchorEntToGridAssembly);
    case DWG_AEC_TYPE_AECImpAnchorEntToLayoutCell:
      return sizeof (Dwg_AECImpAnchorEntToLayoutCell);
    case DWG_AEC_TYPE_AECImpAnchorEntToLayoutNode:
      return sizeof (Dwg_AECImpAnchorEntToLayoutNode);
    case DWG_AEC_TYPE_AECImpAnchorEntToLayoutVolume:
      return sizeof (Dwg_AECImpAnchorEntToLayoutVolume);
    case DWG_AEC_TYPE_AECImpAnchorEntToSpaceBoundary:
      return sizeof (Dwg_AECImpAnchorEntToSpaceBoundary);
    case DWG_AEC_TYPE_AECImpAnchorEntToStairLanding:
      return sizeof (Dwg_AECImpAnchorEntToStairLanding);
    case DWG_AEC_TYPE_AECImpAnchorEntToWall:
      return sizeof (Dwg_AECImpAnchorEntToWall);
    case DWG_AEC_TYPE_AECImpAnchorExtendedTagToEnt:
      return sizeof (Dwg_AECImpAnchorExtendedTagToEnt);
    case DWG_AEC_TYPE_AECImpAnchorFreeRailingToStair:
      return sizeof (Dwg_AECImpAnchorFreeRailingToStair);
    case DWG_AEC_TYPE_AECImpAnchorLeadEntToNode:
      return sizeof (Dwg_AECImpAnchorLeadEntToNode);
    case DWG_AEC_TYPE_AECImpAnchorMVBToUCS:
      return sizeof (Dwg_AECImpAnchorMVBToUCS);
    case DWG_AEC_TYPE_AECImpAnchorOpeningBaseToWall:
      return sizeof (Dwg_AECImpAnchorOpeningBaseToWall);
    case DWG_AEC_TYPE_AECImpAnchorPointToEnt:
      return sizeof (Dwg_AECImpAnchorPointToEnt);
    case DWG_AEC_TYPE_AECImpAnchorRailing:
      return sizeof (Dwg_AECImpAnchorRailing);
    case DWG_AEC_TYPE_AECImpAnchorRailingToObjects:
      return sizeof (Dwg_AECImpAnchorRailingToObjects);
    case DWG_AEC_TYPE_AECImpAnchorRailingToStair:
      return sizeof (Dwg_AECImpAnchorRailingToStair);
    case DWG_AEC_TYPE_AECImpAnchorTagToEnt:
      return sizeof (Dwg_AECImpAnchorTagToEnt);
    case DWG_AEC_TYPE_AECImpAnchorToNRef:
      return sizeof (Dwg_AECImpAnchorToNRef);
    case DWG_AEC_TYPE_AECImpAnchorToRef:
      return sizeof (Dwg_AECImpAnchorToRef);
    case DWG_AEC_TYPE_AECImpAnchorWinAssemblyToWall:
      return sizeof (Dwg_AECImpAnchorWinAssemblyToWall);
    case DWG_AEC_TYPE_AECImpArea:
      return sizeof (Dwg_AECImpArea);
    case DWG_AEC_TYPE_AECImpAreaGroup:
      return sizeof (Dwg_AECImpAreaGroup);
    case DWG_AEC_TYPE_AECImpAreaGroupDef:
      return sizeof (Dwg_AECImpAreaGroupDef);
    case DWG_AEC_TYPE_AECImpAreaGroupDefNode:
      return sizeof (Dwg_AECImpAreaGroupDefNode);
    case DWG_AEC_TYPE_AECImpAreaGroupStyle:
      return sizeof (Dwg_AECImpAreaGroupStyle);
    case DWG_AEC_TYPE_AECImpAreaModifier:
      return sizeof (Dwg_AECImpAreaModifier);
    case DWG_AEC_TYPE_AECImpAreaProposalNames:
      return sizeof (Dwg_AECImpAreaProposalNames);
    case DWG_AEC_TYPE_AECImpAreaStyle:
      return sizeof (Dwg_AECImpAreaStyle);
    case DWG_AEC_TYPE_AECImpArray:
      return sizeof (Dwg_AECImpArray);
    case DWG_AEC_TYPE_AECImpAssociativeDimensionChain:
      return sizeof (Dwg_AECImpAssociativeDimensionChain);
    case DWG_AEC_TYPE_AECImpBlockRef:
      return sizeof (Dwg_AECImpBlockRef);
    case DWG_AEC_TYPE_AECImpBlockRefPathDictRec:
      return sizeof (Dwg_AECImpBlockRefPathDictRec);
    case DWG_AEC_TYPE_AECImpBody:
      return sizeof (Dwg_AECImpBody);
    case DWG_AEC_TYPE_AECImpCamera:
      return sizeof (Dwg_AECImpCamera);
    case DWG_AEC_TYPE_AECImpCellLayoutTool:
      return sizeof (Dwg_AECImpCellLayoutTool);
    case DWG_AEC_TYPE_AECImpClassificationDef:
      return sizeof (Dwg_AECImpClassificationDef);
    case DWG_AEC_TYPE_AECImpClassificationSystemDef:
      return sizeof (Dwg_AECImpClassificationSystemDef);
    case DWG_AEC_TYPE_AECImpCleanupGroupDef:
      return sizeof (Dwg_AECImpCleanupGroupDef);
    case DWG_AEC_TYPE_AECImpClipVol:
      return sizeof (Dwg_AECImpClipVol);
    case DWG_AEC_TYPE_AECImpClipVolRes:
      return sizeof (Dwg_AECImpClipVolRes);
    case DWG_AEC_TYPE_AECImpCurtainWallLayout:
      return sizeof (Dwg_AECImpCurtainWallLayout);
    case DWG_AEC_TYPE_AECImpCurtainWallLayoutStyle:
      return sizeof (Dwg_AECImpCurtainWallLayoutStyle);
    case DWG_AEC_TYPE_AECImpCurtainWallUnit:
      return sizeof (Dwg_AECImpCurtainWallUnit);
    case DWG_AEC_TYPE_AECImpCurtainWallUnitStyle:
      return sizeof (Dwg_AECImpCurtainWallUnitStyle);
    case DWG_AEC_TYPE_AECImpDcContent:
      return sizeof (Dwg_AECImpDcContent);
    case DWG_AEC_TYPE_AECImpDictRecord:
      return sizeof (Dwg_AECImpDictRecord);
    case DWG_AEC_TYPE_AECImpDimensionChain:
      return sizeof (Dwg_AECImpDimensionChain);
    case DWG_AEC_TYPE_AECImpDimensionGroup:
      return sizeof (Dwg_AECImpDimensionGroup);
    case DWG_AEC_TYPE_AECImpDimensionStyle:
      return sizeof (Dwg_AECImpDimensionStyle);
    case DWG_AEC_TYPE_AECImpDispRepConfig:
      return sizeof (Dwg_AECImpDispRepConfig);
    case DWG_AEC_TYPE_AECImpDispRepSet:
      return sizeof (Dwg_AECImpDispRepSet);
    case DWG_AEC_TYPE_AECImpDisplayTheme:
      return sizeof (Dwg_AECImpDisplayTheme);
    case DWG_AEC_TYPE_AECImpDisplayThemeStyle:
      return sizeof (Dwg_AECImpDisplayThemeStyle);
    case DWG_AEC_TYPE_AECImpDoor:
      return sizeof (Dwg_AECImpDoor);
    case DWG_AEC_TYPE_AECImpDoorStyle:
      return sizeof (Dwg_AECImpDoorStyle);
    case DWG_AEC_TYPE_AECImpEndcapStyle:
      return sizeof (Dwg_AECImpEndcapStyle);
    case DWG_AEC_TYPE_AECImpEnt:
      return sizeof (Dwg_AECImpEnt);
    case DWG_AEC_TYPE_AECImpEntRef:
      return sizeof (Dwg_AECImpEntRef);
    case DWG_AEC_TYPE_AECImpGeo:
      return sizeof (Dwg_AECImpGeo);
    case DWG_AEC_TYPE_AECImpGridAssembly:
      return sizeof (Dwg_AECImpGridAssembly);
    case DWG_AEC_TYPE_AECImpGridAssemblyStyle:
      return sizeof (Dwg_AECImpGridAssemblyStyle);
    case DWG_AEC_TYPE_AECImpLayerKeyStyle:
      return sizeof (Dwg_AECImpLayerKeyStyle);
    case DWG_AEC_TYPE_AECImpLayoutCurve:
      return sizeof (Dwg_AECImpLayoutCurve);
    case DWG_AEC_TYPE_AECImpLayoutGrid2d:
      return sizeof (Dwg_AECImpLayoutGrid2d);
    case DWG_AEC_TYPE_AECImpLayoutGrid3d:
      return sizeof (Dwg_AECImpLayoutGrid3d);
    case DWG_AEC_TYPE_AECImpLayoutTool:
      return sizeof (Dwg_AECImpLayoutTool);
    case DWG_AEC_TYPE_AECImpListDefinition:
      return sizeof (Dwg_AECImpListDefinition);
    case DWG_AEC_TYPE_AECImpMaskBlockDef:
      return sizeof (Dwg_AECImpMaskBlockDef);
    case DWG_AEC_TYPE_AECImpMaskBlockRef:
      return sizeof (Dwg_AECImpMaskBlockRef);
    case DWG_AEC_TYPE_AECImpMassElem:
      return sizeof (Dwg_AECImpMassElem);
    case DWG_AEC_TYPE_AECImpMassElemArch:
      return sizeof (Dwg_AECImpMassElemArch);
    case DWG_AEC_TYPE_AECImpMassElemBRep:
      return sizeof (Dwg_AECImpMassElemBRep);
    case DWG_AEC_TYPE_AECImpMassElemBarrelVault:
      return sizeof (Dwg_AECImpMassElemBarrelVault);
    case DWG_AEC_TYPE_AECImpMassElemBox:
      return sizeof (Dwg_AECImpMassElemBox);
    case DWG_AEC_TYPE_AECImpMassElemCone:
      return sizeof (Dwg_AECImpMassElemCone);
    case DWG_AEC_TYPE_AECImpMassElemCylinder:
      return sizeof (Dwg_AECImpMassElemCylinder);
    case DWG_AEC_TYPE_AECImpMassElemDome:
      return sizeof (Dwg_AECImpMassElemDome);
    case DWG_AEC_TYPE_AECImpMassElemDoric:
      return sizeof (Dwg_AECImpMassElemDoric);
    case DWG_AEC_TYPE_AECImpMassElemExtrusion:
      return sizeof (Dwg_AECImpMassElemExtrusion);
    case DWG_AEC_TYPE_AECImpMassElemGable:
      return sizeof (Dwg_AECImpMassElemGable);
    case DWG_AEC_TYPE_AECImpMassElemIsoc:
      return sizeof (Dwg_AECImpMassElemIsoc);
    case DWG_AEC_TYPE_AECImpMassElemPyramid:
      return sizeof (Dwg_AECImpMassElemPyramid);
    case DWG_AEC_TYPE_AECImpMassElemRevolution:
      return sizeof (Dwg_AECImpMassElemRevolution);
    case DWG_AEC_TYPE_AECImpMassElemRightTriangle:
      return sizeof (Dwg_AECImpMassElemRightTriangle);
    case DWG_AEC_TYPE_AECImpMassElemSphere:
      return sizeof (Dwg_AECImpMassElemSphere);
    case DWG_AEC_TYPE_AECImpMassElemStyle:
      return sizeof (Dwg_AECImpMassElemStyle);
    case DWG_AEC_TYPE_AECImpMassGroup:
      return sizeof (Dwg_AECImpMassGroup);
    case DWG_AEC_TYPE_AECImpMaterialDef:
      return sizeof (Dwg_AECImpMaterialDef);
    case DWG_AEC_TYPE_AECImpMvBlockDef:
      return sizeof (Dwg_AECImpMvBlockDef);
    case DWG_AEC_TYPE_AECImpMvBlockRef:
      return sizeof (Dwg_AECImpMvBlockRef);
    case DWG_AEC_TYPE_AECImpObj:
      return sizeof (Dwg_AECImpObj);
    case DWG_AEC_TYPE_AECImpOpenFiller:
      return sizeof (Dwg_AECImpOpenFiller);
    case DWG_AEC_TYPE_AECImpOpening:
      return sizeof (Dwg_AECImpOpening);
    case DWG_AEC_TYPE_AECImpOpeningBase:
      return sizeof (Dwg_AECImpOpeningBase);
    case DWG_AEC_TYPE_AECImpOpeningEndcapStyle:
      return sizeof (Dwg_AECImpOpeningEndcapStyle);
    case DWG_AEC_TYPE_AECImpPoint:
      return sizeof (Dwg_AECImpPoint);
    case DWG_AEC_TYPE_AECImpPolygon:
      return sizeof (Dwg_AECImpPolygon);
    case DWG_AEC_TYPE_AECImpPolygonStyle:
      return sizeof (Dwg_AECImpPolygonStyle);
    case DWG_AEC_TYPE_AECImpProfileDef:
      return sizeof (Dwg_AECImpProfileDef);
    case DWG_AEC_TYPE_AECImpPropSetOverrideContainer:
      return sizeof (Dwg_AECImpPropSetOverrideContainer);
    case DWG_AEC_TYPE_AECImpPropertySet:
      return sizeof (Dwg_AECImpPropertySet);
    case DWG_AEC_TYPE_AECImpPropertySetDef:
      return sizeof (Dwg_AECImpPropertySetDef);
    case DWG_AEC_TYPE_AECImpRail:
      return sizeof (Dwg_AECImpRail);
    case DWG_AEC_TYPE_AECImpRailing:
      return sizeof (Dwg_AECImpRailing);
    case DWG_AEC_TYPE_AECImpRailingPostDef:
      return sizeof (Dwg_AECImpRailingPostDef);
    case DWG_AEC_TYPE_AECImpRailingStyle:
      return sizeof (Dwg_AECImpRailingStyle);
    case DWG_AEC_TYPE_AECImpRailingVerticalCompMassing:
      return sizeof (Dwg_AECImpRailingVerticalCompMassing);
    case DWG_AEC_TYPE_AECImpRailingVerticalComponent:
      return sizeof (Dwg_AECImpRailingVerticalComponent);
    case DWG_AEC_TYPE_AECImpRoof:
      return sizeof (Dwg_AECImpRoof);
    case DWG_AEC_TYPE_AECImpScheduleDataFormat:
      return sizeof (Dwg_AECImpScheduleDataFormat);
    case DWG_AEC_TYPE_AECImpScheduleTable:
      return sizeof (Dwg_AECImpScheduleTable);
    case DWG_AEC_TYPE_AECImpScheduleTableStyle:
      return sizeof (Dwg_AECImpScheduleTableStyle);
    case DWG_AEC_TYPE_AECImpSlab:
      return sizeof (Dwg_AECImpSlab);
    case DWG_AEC_TYPE_AECImpSlabEdgeStyle:
      return sizeof (Dwg_AECImpSlabEdgeStyle);
    case DWG_AEC_TYPE_AECImpSlabStyle:
      return sizeof (Dwg_AECImpSlabStyle);
    case DWG_AEC_TYPE_AECImpSlice:
      return sizeof (Dwg_AECImpSlice);
    case DWG_AEC_TYPE_AECImpSpace:
      return sizeof (Dwg_AECImpSpace);
    case DWG_AEC_TYPE_AECImpSpace2d:
      return sizeof (Dwg_AECImpSpace2d);
    case DWG_AEC_TYPE_AECImpSpaceBoundary:
      return sizeof (Dwg_AECImpSpaceBoundary);
    case DWG_AEC_TYPE_AECImpSpaceExtrusion:
      return sizeof (Dwg_AECImpSpaceExtrusion);
    case DWG_AEC_TYPE_AECImpSpaceFreeform:
      return sizeof (Dwg_AECImpSpaceFreeform);
    case DWG_AEC_TYPE_AECImpSpaceModifier:
      return sizeof (Dwg_AECImpSpaceModifier);
    case DWG_AEC_TYPE_AECImpSpaceProfileBased:
      return sizeof (Dwg_AECImpSpaceProfileBased);
    case DWG_AEC_TYPE_AECImpSpaceStyle:
      return sizeof (Dwg_AECImpSpaceStyle);
    case DWG_AEC_TYPE_AECImpStair:
      return sizeof (Dwg_AECImpStair);
    case DWG_AEC_TYPE_AECImpStairCalculatorData:
      return sizeof (Dwg_AECImpStairCalculatorData);
    case DWG_AEC_TYPE_AECImpStairCalculatorLimits:
      return sizeof (Dwg_AECImpStairCalculatorLimits);
    case DWG_AEC_TYPE_AECImpStairComponent:
      return sizeof (Dwg_AECImpStairComponent);
    case DWG_AEC_TYPE_AECImpStairCustomComponent:
      return sizeof (Dwg_AECImpStairCustomComponent);
    case DWG_AEC_TYPE_AECImpStairFlight:
      return sizeof (Dwg_AECImpStairFlight);
    case DWG_AEC_TYPE_AECImpStairFlightArc:
      return sizeof (Dwg_AECImpStairFlightArc);
    case DWG_AEC_TYPE_AECImpStairFlightLinear:
      return sizeof (Dwg_AECImpStairFlightLinear);
    case DWG_AEC_TYPE_AECImpStairStyle:
      return sizeof (Dwg_AECImpStairStyle);
    case DWG_AEC_TYPE_AECImpStairTurn:
      return sizeof (Dwg_AECImpStairTurn);
    case DWG_AEC_TYPE_AECImpStdSizeOpeningList:
      return sizeof (Dwg_AECImpStdSizeOpeningList);
    case DWG_AEC_TYPE_AECImpTree:
      return sizeof (Dwg_AECImpTree);
    case DWG_AEC_TYPE_AECImpVolumeLayoutTool:
      return sizeof (Dwg_AECImpVolumeLayoutTool);
    case DWG_AEC_TYPE_AECImpWall:
      return sizeof (Dwg_AECImpWall);
    case DWG_AEC_TYPE_AECImpWallArc:
      return sizeof (Dwg_AECImpWallArc);
    case DWG_AEC_TYPE_AECImpWallLinear:
      return sizeof (Dwg_AECImpWallLinear);
    case DWG_AEC_TYPE_AECImpWallModStyle:
      return sizeof (Dwg_AECImpWallModStyle);
    case DWG_AEC_TYPE_AECImpWallStyle:
      return sizeof (Dwg_AECImpWallStyle);
    case DWG_AEC_TYPE_AECImpWindow:
      return sizeof (Dwg_AECImpWindow);
    case DWG_AEC_TYPE_AECImpWindowAssembly:
      return sizeof (Dwg_AECImpWindowAssembly);
    case DWG_AEC_TYPE_AECImpWindowAssemblyStyle:
      return sizeof (Dwg_AECImpWindowAssemblyStyle);
    case DWG_AEC_TYPE_AECImpWindowStyle:
      return sizeof (Dwg_AECImpWindowStyle);
    case DWG_AEC_TYPE_AECImpZone:
      return sizeof (Dwg_AECImpZone);
    case DWG_AEC_TYPE_AECImpZoneDef:
      return sizeof (Dwg_AECImpZoneDef);
    case DWG_AEC_TYPE_AECImpZoneDefNode:
      return sizeof (Dwg_AECImpZoneDefNode);
    case DWG_AEC_TYPE_AECImpZoneStyle:
      return sizeof (Dwg_AECImpZoneStyle);
    case DWG_AEC_TYPE_AECIndexSpecifier:
      return sizeof (Dwg_AECIndexSpecifier);
    case DWG_AEC_TYPE_AECIndexSpecifierBoundaryEdge:
      return sizeof (Dwg_AECIndexSpecifierBoundaryEdge);
    case DWG_AEC_TYPE_AECIndexSpecifierExplicit:
      return sizeof (Dwg_AECIndexSpecifierExplicit);
    case DWG_AEC_TYPE_AECIndexSpecifierLocation:
      return sizeof (Dwg_AECIndexSpecifierLocation);
    case DWG_AEC_TYPE_AECInstanceBasedValue:
      return sizeof (Dwg_AECInstanceBasedValue);
    case DWG_AEC_TYPE_AECInterferenceEntityData:
      return sizeof (Dwg_AECInterferenceEntityData);
    case DWG_AEC_TYPE_AECInterferenceEntityProfileData:
      return sizeof (Dwg_AECInterferenceEntityProfileData);
    case DWG_AEC_TYPE_AECLayerKeyDefinition:
      return sizeof (Dwg_AECLayerKeyDefinition);
    case DWG_AEC_TYPE_AECLayoutCell:
      return sizeof (Dwg_AECLayoutCell);
    case DWG_AEC_TYPE_AECLayoutCurveNode:
      return sizeof (Dwg_AECLayoutCurveNode);
    case DWG_AEC_TYPE_AECLayoutGrid2dCell:
      return sizeof (Dwg_AECLayoutGrid2dCell);
    case DWG_AEC_TYPE_AECLayoutGrid2dNode:
      return sizeof (Dwg_AECLayoutGrid2dNode);
    case DWG_AEC_TYPE_AECLayoutGrid3dCell:
      return sizeof (Dwg_AECLayoutGrid3dCell);
    case DWG_AEC_TYPE_AECLayoutGrid3dNode:
      return sizeof (Dwg_AECLayoutGrid3dNode);
    case DWG_AEC_TYPE_AECLayoutGrid3dVolume:
      return sizeof (Dwg_AECLayoutGrid3dVolume);
    case DWG_AEC_TYPE_AECLayoutNode:
      return sizeof (Dwg_AECLayoutNode);
    case DWG_AEC_TYPE_AECLayoutVolume:
      return sizeof (Dwg_AECLayoutVolume);
    case DWG_AEC_TYPE_AECLineWorkComponent:
      return sizeof (Dwg_AECLineWorkComponent);
    case DWG_AEC_TYPE_AECLineWorkRule:
      return sizeof (Dwg_AECLineWorkRule);
    case DWG_AEC_TYPE_AECMuntinsBlock:
      return sizeof (Dwg_AECMuntinsBlock);
    case DWG_AEC_TYPE_AECMvBlockAttribute:
      return sizeof (Dwg_AECMvBlockAttribute);
    case DWG_AEC_TYPE_AECMvBlockDispRepDef:
      return sizeof (Dwg_AECMvBlockDispRepDef);
    case DWG_AEC_TYPE_AECMvBlockViewDefinition:
      return sizeof (Dwg_AECMvBlockViewDefinition);
    case DWG_AEC_TYPE_AECMvBlockViewInstance:
      return sizeof (Dwg_AECMvBlockViewInstance);
    case DWG_AEC_TYPE_AECOverride:
      return sizeof (Dwg_AECOverride);
    case DWG_AEC_TYPE_AECOverrideCalculationModifier:
      return sizeof (Dwg_AECOverrideCalculationModifier);
    case DWG_AEC_TYPE_AECOverrideCanBoundSpaces:
      return sizeof (Dwg_AECOverrideCanBoundSpaces);
    case DWG_AEC_TYPE_AECOverrideDispProps:
      return sizeof (Dwg_AECOverrideDispProps);
    case DWG_AEC_TYPE_AECOverrideHatchAlignment:
      return sizeof (Dwg_AECOverrideHatchAlignment);
    case DWG_AEC_TYPE_AECOverrideMask:
      return sizeof (Dwg_AECOverrideMask);
    case DWG_AEC_TYPE_AECOverrideMaterialAssignment:
      return sizeof (Dwg_AECOverrideMaterialAssignment);
    case DWG_AEC_TYPE_AECOverrideScheduleDataLocation:
      return sizeof (Dwg_AECOverrideScheduleDataLocation);
    case DWG_AEC_TYPE_AECProperty:
      return sizeof (Dwg_AECProperty);
    case DWG_AEC_TYPE_AECPropertyDef:
      return sizeof (Dwg_AECPropertyDef);
    case DWG_AEC_TYPE_AECPropertyDefAnchor:
      return sizeof (Dwg_AECPropertyDefAnchor);
    case DWG_AEC_TYPE_AECPropertyDefClassification:
      return sizeof (Dwg_AECPropertyDefClassification);
    case DWG_AEC_TYPE_AECPropertyDefFormula:
      return sizeof (Dwg_AECPropertyDefFormula);
    case DWG_AEC_TYPE_AECPropertyDefGraphic:
      return sizeof (Dwg_AECPropertyDefGraphic);
    case DWG_AEC_TYPE_AECPropertyDefLocation:
      return sizeof (Dwg_AECPropertyDefLocation);
    case DWG_AEC_TYPE_AECPropertyDefMaterial:
      return sizeof (Dwg_AECPropertyDefMaterial);
    case DWG_AEC_TYPE_AECPropertyDefProject:
      return sizeof (Dwg_AECPropertyDefProject);
    case DWG_AEC_TYPE_AECRailing:
      return sizeof (Dwg_AECRailing);
    case DWG_AEC_TYPE_AECRailingHeightInfo:
      return sizeof (Dwg_AECRailingHeightInfo);
    case DWG_AEC_TYPE_AECRailingLowerProfile:
      return sizeof (Dwg_AECRailingLowerProfile);
    case DWG_AEC_TYPE_AECRailingPost:
      return sizeof (Dwg_AECRailingPost);
    case DWG_AEC_TYPE_AECRailingVerticalComponent:
      return sizeof (Dwg_AECRailingVerticalComponent);
    case DWG_AEC_TYPE_AECRoofComp:
      return sizeof (Dwg_AECRoofComp);
    case DWG_AEC_TYPE_AECSDbDispPropsMember:
      return sizeof (Dwg_AECSDbDispPropsMember);
    case DWG_AEC_TYPE_AECSDbDispPropsMemberLogical:
      return sizeof (Dwg_AECSDbDispPropsMemberLogical);
    case DWG_AEC_TYPE_AECSDbDispPropsMemberPlan:
      return sizeof (Dwg_AECSDbDispPropsMemberPlan);
    case DWG_AEC_TYPE_AECSDbDispPropsMemberPlanSketch:
      return sizeof (Dwg_AECSDbDispPropsMemberPlanSketch);
    case DWG_AEC_TYPE_AECSDbDispPropsMemberProjected:
      return sizeof (Dwg_AECSDbDispPropsMemberProjected);
    case DWG_AEC_TYPE_AECSDbDispRepMember:
      return sizeof (Dwg_AECSDbDispRepMember);
    case DWG_AEC_TYPE_AECSDbDispRepMemberElevationDesign:
      return sizeof (Dwg_AECSDbDispRepMemberElevationDesign);
    case DWG_AEC_TYPE_AECSDbDispRepMemberElevationDetail:
      return sizeof (Dwg_AECSDbDispRepMemberElevationDetail);
    case DWG_AEC_TYPE_AECSDbDispRepMemberLogical:
      return sizeof (Dwg_AECSDbDispRepMemberLogical);
    case DWG_AEC_TYPE_AECSDbDispRepMemberModel:
      return sizeof (Dwg_AECSDbDispRepMemberModel);
    case DWG_AEC_TYPE_AECSDbDispRepMemberModelDesign:
      return sizeof (Dwg_AECSDbDispRepMemberModelDesign);
    case DWG_AEC_TYPE_AECSDbDispRepMemberModelDetail:
      return sizeof (Dwg_AECSDbDispRepMemberModelDetail);
    case DWG_AEC_TYPE_AECSDbDispRepMemberPlan:
      return sizeof (Dwg_AECSDbDispRepMemberPlan);
    case DWG_AEC_TYPE_AECSDbDispRepMemberPlan100:
      return sizeof (Dwg_AECSDbDispRepMemberPlan100);
    case DWG_AEC_TYPE_AECSDbDispRepMemberPlan50:
      return sizeof (Dwg_AECSDbDispRepMemberPlan50);
    case DWG_AEC_TYPE_AECSDbDispRepMemberPlanDesign:
      return sizeof (Dwg_AECSDbDispRepMemberPlanDesign);
    case DWG_AEC_TYPE_AECSDbDispRepMemberPlanDetail:
      return sizeof (Dwg_AECSDbDispRepMemberPlanDetail);
    case DWG_AEC_TYPE_AECSDbDispRepMemberPlanSketch:
      return sizeof (Dwg_AECSDbDispRepMemberPlanSketch);
    case DWG_AEC_TYPE_AECSDbDispRepMemberProjected:
      return sizeof (Dwg_AECSDbDispRepMemberProjected);
    case DWG_AEC_TYPE_AECSDbMember:
      return sizeof (Dwg_AECSDbMember);
    case DWG_AEC_TYPE_AECSDbMemberNodeShape:
      return sizeof (Dwg_AECSDbMemberNodeShape);
    case DWG_AEC_TYPE_AECSDbMemberStyle:
      return sizeof (Dwg_AECSDbMemberStyle);
    case DWG_AEC_TYPE_AECSDbVarsStructureBase:
      return sizeof (Dwg_AECSDbVarsStructureBase);
    case DWG_AEC_TYPE_AECSImpMember:
      return sizeof (Dwg_AECSImpMember);
    case DWG_AEC_TYPE_AECSImpMemberNodeShape:
      return sizeof (Dwg_AECSImpMemberNodeShape);
    case DWG_AEC_TYPE_AECSImpMemberStyle:
      return sizeof (Dwg_AECSImpMemberStyle);
    case DWG_AEC_TYPE_AECSMemberBodyModifier:
      return sizeof (Dwg_AECSMemberBodyModifier);
    case DWG_AEC_TYPE_AECSMemberComponent:
      return sizeof (Dwg_AECSMemberComponent);
    case DWG_AEC_TYPE_AECSMemberInterference:
      return sizeof (Dwg_AECSMemberInterference);
    case DWG_AEC_TYPE_AECSMemberNodeComponent:
      return sizeof (Dwg_AECSMemberNodeComponent);
    case DWG_AEC_TYPE_AECSMemberNodeId:
      return sizeof (Dwg_AECSMemberNodeId);
    case DWG_AEC_TYPE_AECSMemberNodeShapeDef:
      return sizeof (Dwg_AECSMemberNodeShapeDef);
    case DWG_AEC_TYPE_AECSTrimPlane:
      return sizeof (Dwg_AECSTrimPlane);
    case DWG_AEC_TYPE_AECScheduleTableCellFormat:
      return sizeof (Dwg_AECScheduleTableCellFormat);
    case DWG_AEC_TYPE_AECScheduleTableCellFormatOverride:
      return sizeof (Dwg_AECScheduleTableCellFormatOverride);
    case DWG_AEC_TYPE_AECScheduleTableSorting:
      return sizeof (Dwg_AECScheduleTableSorting);
    case DWG_AEC_TYPE_AECScheduleTableStyleColumn:
      return sizeof (Dwg_AECScheduleTableStyleColumn);
    case DWG_AEC_TYPE_AECScheduleTableStyleHeaderNode:
      return sizeof (Dwg_AECScheduleTableStyleHeaderNode);
    case DWG_AEC_TYPE_AECScheduleTableStyleHeaderTree:
      return sizeof (Dwg_AECScheduleTableStyleHeaderTree);
    case DWG_AEC_TYPE_AECScheduleTableStyleHeaderTreeNode:
      return sizeof (Dwg_AECScheduleTableStyleHeaderTreeNode);
    case DWG_AEC_TYPE_AECSectionSegment:
      return sizeof (Dwg_AECSectionSegment);
    case DWG_AEC_TYPE_AECSectionVertex:
      return sizeof (Dwg_AECSectionVertex);
    case DWG_AEC_TYPE_AECSlabCustomGeometry:
      return sizeof (Dwg_AECSlabCustomGeometry);
    case DWG_AEC_TYPE_AECSlabCustomGeometryBody:
      return sizeof (Dwg_AECSlabCustomGeometryBody);
    case DWG_AEC_TYPE_AECSlabInterference:
      return sizeof (Dwg_AECSlabInterference);
    case DWG_AEC_TYPE_AECSlabStyleComp:
      return sizeof (Dwg_AECSlabStyleComp);
    case DWG_AEC_TYPE_AECSlabStyleCompInstanceBasedValue:
      return sizeof (Dwg_AECSlabStyleCompInstanceBasedValue);
    case DWG_AEC_TYPE_AECSlabStyleCompPos:
      return sizeof (Dwg_AECSlabStyleCompPos);
    case DWG_AEC_TYPE_AECSpaceEdge:
      return sizeof (Dwg_AECSpaceEdge);
    case DWG_AEC_TYPE_AECSpaceGraph:
      return sizeof (Dwg_AECSpaceGraph);
    case DWG_AEC_TYPE_AECSpaceJoint:
      return sizeof (Dwg_AECSpaceJoint);
    case DWG_AEC_TYPE_AECSpaceObject:
      return sizeof (Dwg_AECSpaceObject);
    case DWG_AEC_TYPE_AECSpaceOverrideCalculationModifier:
      return sizeof (Dwg_AECSpaceOverrideCalculationModifier);
    case DWG_AEC_TYPE_AECSpaceSurface:
      return sizeof (Dwg_AECSpaceSurface);
    case DWG_AEC_TYPE_AECSpaceSurfaceComponent:
      return sizeof (Dwg_AECSpaceSurfaceComponent);
    case DWG_AEC_TYPE_AECSpaceSurfaceData:
      return sizeof (Dwg_AECSpaceSurfaceData);
    case DWG_AEC_TYPE_AECStairBodyModifier:
      return sizeof (Dwg_AECStairBodyModifier);
    case DWG_AEC_TYPE_AECStairCalculatorData:
      return sizeof (Dwg_AECStairCalculatorData);
    case DWG_AEC_TYPE_AECStairCalculatorLimits:
      return sizeof (Dwg_AECStairCalculatorLimits);
    case DWG_AEC_TYPE_AECStairCompDef:
      return sizeof (Dwg_AECStairCompDef);
    case DWG_AEC_TYPE_AECStairComponent:
      return sizeof (Dwg_AECStairComponent);
    case DWG_AEC_TYPE_AECStairCreator:
      return sizeof (Dwg_AECStairCreator);
    case DWG_AEC_TYPE_AECStairCreatorCustom:
      return sizeof (Dwg_AECStairCreatorCustom);
    case DWG_AEC_TYPE_AECStairCreatorMultiLanding:
      return sizeof (Dwg_AECStairCreatorMultiLanding);
    case DWG_AEC_TYPE_AECStairCreatorSpiral:
      return sizeof (Dwg_AECStairCreatorSpiral);
    case DWG_AEC_TYPE_AECStairCreatorUShaped:
      return sizeof (Dwg_AECStairCreatorUShaped);
    case DWG_AEC_TYPE_AECStairCustomComponent:
      return sizeof (Dwg_AECStairCustomComponent);
    case DWG_AEC_TYPE_AECStairCustomTreadDef:
      return sizeof (Dwg_AECStairCustomTreadDef);
    case DWG_AEC_TYPE_AECStairFlight:
      return sizeof (Dwg_AECStairFlight);
    case DWG_AEC_TYPE_AECStairFlightSpan:
      return sizeof (Dwg_AECStairFlightSpan);
    case DWG_AEC_TYPE_AECStairInterference:
      return sizeof (Dwg_AECStairInterference);
    case DWG_AEC_TYPE_AECStairStringerCompDef:
      return sizeof (Dwg_AECStairStringerCompDef);
    case DWG_AEC_TYPE_AECStairTurn:
      return sizeof (Dwg_AECStairTurn);
    case DWG_AEC_TYPE_AECStdSizeOpening:
      return sizeof (Dwg_AECStdSizeOpening);
    case DWG_AEC_TYPE_AECStorageArc:
      return sizeof (Dwg_AECStorageArc);
    case DWG_AEC_TYPE_AECStorageFace:
      return sizeof (Dwg_AECStorageFace);
    case DWG_AEC_TYPE_AECStorageHatch:
      return sizeof (Dwg_AECStorageHatch);
    case DWG_AEC_TYPE_AECStoragePline:
      return sizeof (Dwg_AECStoragePline);
    case DWG_AEC_TYPE_AECStoragePoint:
      return sizeof (Dwg_AECStoragePoint);
    case DWG_AEC_TYPE_AECStorageShell:
      return sizeof (Dwg_AECStorageShell);
    case DWG_AEC_TYPE_AECSubObj:
      return sizeof (Dwg_AECSubObj);
    case DWG_AEC_TYPE_AECUnitType:
      return sizeof (Dwg_AECUnitType);
    case DWG_AEC_TYPE_AECUnitVar:
      return sizeof (Dwg_AECUnitVar);
    case DWG_AEC_TYPE_AECViewRelatedOverride:
      return sizeof (Dwg_AECViewRelatedOverride);
    case DWG_AEC_TYPE_AECWallCleanupRadiusOverride:
      return sizeof (Dwg_AECWallCleanupRadiusOverride);
    case DWG_AEC_TYPE_AECWallCompOverride:
      return sizeof (Dwg_AECWallCompOverride);
    case DWG_AEC_TYPE_AECWallCustomGeometry:
      return sizeof (Dwg_AECWallCustomGeometry);
    case DWG_AEC_TYPE_AECWallCustomGeometryBody:
      return sizeof (Dwg_AECWallCustomGeometryBody);
    case DWG_AEC_TYPE_AECWallCustomGeometrySweep:
      return sizeof (Dwg_AECWallCustomGeometrySweep);
    case DWG_AEC_TYPE_AECWallCutLine:
      return sizeof (Dwg_AECWallCutLine);
    case DWG_AEC_TYPE_AECWallCutLineAnchor:
      return sizeof (Dwg_AECWallCutLineAnchor);
    case DWG_AEC_TYPE_AECWallElev:
      return sizeof (Dwg_AECWallElev);
    case DWG_AEC_TYPE_AECWallInterference:
      return sizeof (Dwg_AECWallInterference);
    case DWG_AEC_TYPE_AECWallMergeInfo:
      return sizeof (Dwg_AECWallMergeInfo);
    case DWG_AEC_TYPE_AECWallModifier:
      return sizeof (Dwg_AECWallModifier);
    case DWG_AEC_TYPE_AECWallStyleComp:
      return sizeof (Dwg_AECWallStyleComp);
    case DWG_AEC_TYPE_AECWallStyleCompPos:
      return sizeof (Dwg_AECWallStyleCompPos);
    case DWG_AEC_TYPE_AECWallStyleEndcapOverride:
      return sizeof (Dwg_AECWallStyleEndcapOverride);
    case DWG_AEC_TYPE_AECWallStyleOverride:
      return sizeof (Dwg_AECWallStyleOverride);
    case DWG_AEC_TYPE_AECWallStylePriorityOverride:
      return sizeof (Dwg_AECWallStylePriorityOverride);
    case DWG_AEC_TYPE_AECWindowMuntinsBlock:
      return sizeof (Dwg_AECWindowMuntinsBlock);
    case DWG_AEC_TYPE_AECZoneDefNode:
      return sizeof (Dwg_AECZoneDefNode);
    case DWG_AEC_TYPE_AECZoneInterferenceData:
      return sizeof (Dwg_AECZoneInterferenceData);
    case DWG_AEC_TYPE_AEC_OdGeCurve2d:
      return sizeof (Dwg_AEC_OdGeCurve2d);
    case DWG_AEC_TYPE_AEC_OdGeCurve3d:
      return sizeof (Dwg_AEC_OdGeCurve3d);
    case DWG_AEC_TYPE_AecCvViewSection:
      return sizeof (Dwg_AecCvViewSection);
    default:
      return 0;
    }
}
#endif /* IS_DECODER */

/* any owned implementation object. fixed is the type of a member with a
   fixed class, without the class header. */
static int DWG_PRIVATE_N (ACTION, AEC_ImpObj) (
    Dwg_AEC_ImpObj *restrict _obj, Bit_Chain *dat, Bit_Chain *hdl_dat,
    Bit_Chain *str_dat, Dwg_Object *restrict obj, const Dwg_AEC_Type fixed)
{
  BITCODE_BL vcount = 0;
  Dwg_Data *dwg = obj->parent;
  int error = 0;
  BITCODE_BS leaf_class;
  (void)vcount;
  (void)dwg;
  AEC_IMPOBJ_HEADER
  leaf_class = aec_leaf_class;
  aec_leaf_class = _obj->classid;
  switch (_obj->type)
    {
    case DWG_AEC_TYPE_ACAECBinRecord:
      AEC_DISPATCH (ACAECBinRecord);
      break;
    case DWG_AEC_TYPE_AEC2dSectionHatchRegion:
      AEC_DISPATCH (AEC2dSectionHatchRegion);
      break;
    case DWG_AEC_TYPE_AEC2dSectionSegmentGroup:
      AEC_DISPATCH (AEC2dSectionSegmentGroup);
      break;
    case DWG_AEC_TYPE_AECAbstractTreeNode:
      AEC_DISPATCH (AECAbstractTreeNode);
      break;
    case DWG_AEC_TYPE_AECAbstractTreeNodeSpace:
      AEC_DISPATCH (AECAbstractTreeNodeSpace);
      break;
    case DWG_AEC_TYPE_AECAnchorToCurveX:
      AEC_DISPATCH (AECAnchorToCurveX);
      break;
    case DWG_AEC_TYPE_AECAnchorToCurveY:
      AEC_DISPATCH (AECAnchorToCurveY);
      break;
    case DWG_AEC_TYPE_AECAnchorToCurveZ:
      AEC_DISPATCH (AECAnchorToCurveZ);
      break;
    case DWG_AEC_TYPE_AECAreaGroupDefNode:
      AEC_DISPATCH (AECAreaGroupDefNode);
      break;
    case DWG_AEC_TYPE_AECAttribute:
      AEC_DISPATCH (AECAttribute);
      break;
    case DWG_AEC_TYPE_AECAttributeAecId:
      AEC_DISPATCH (AECAttributeAecId);
      break;
    case DWG_AEC_TYPE_AECAttributeUnknown1:
      AEC_DISPATCH (AECAttributeUnknown1);
      break;
    case DWG_AEC_TYPE_AECBaluster:
      AEC_DISPATCH (AECBaluster);
      break;
    case DWG_AEC_TYPE_AECBrepFacets:
      AEC_DISPATCH (AECBrepFacets);
      break;
    case DWG_AEC_TYPE_AECCDbContour:
      AEC_DISPATCH (AECCDbContour);
      break;
    case DWG_AEC_TYPE_AECCDbContourStyle:
      AEC_DISPATCH (AECCDbContourStyle);
      break;
    case DWG_AEC_TYPE_AECCDbPoint:
      AEC_DISPATCH (AECCDbPoint);
      break;
    case DWG_AEC_TYPE_AECCDbViewContour:
      AEC_DISPATCH (AECCDbViewContour);
      break;
    case DWG_AEC_TYPE_AECCDbViewPoint:
      AEC_DISPATCH (AECCDbViewPoint);
      break;
    case DWG_AEC_TYPE_AECCImpContour:
      AEC_DISPATCH (AECCImpContour);
      break;
    case DWG_AEC_TYPE_AECCImpContourStyle:
      AEC_DISPATCH (AECCImpContourStyle);
      break;
    case DWG_AEC_TYPE_AECCImpPoint:
      AEC_DISPATCH (AECCImpPoint);
      break;
    case DWG_AEC_TYPE_AECCViewGrade:
      AEC_DISPATCH (AECCViewGrade);
      break;
    case DWG_AEC_TYPE_AECClassificationArray:
      AEC_DISPATCH (AECClassificationArray);
      break;
    case DWG_AEC_TYPE_AECClassificationTree:
      AEC_DISPATCH (AECClassificationTree);
      break;
    case DWG_AEC_TYPE_AECContentBlock:
      AEC_DISPATCH (AECContentBlock);
      break;
    case DWG_AEC_TYPE_AECCustomDoorBlock:
      AEC_DISPATCH (AECCustomDoorBlock);
      break;
    case DWG_AEC_TYPE_AECCustomGridNode:
      AEC_DISPATCH (AECCustomGridNode);
      break;
    case DWG_AEC_TYPE_AECCustomMemberBlock:
      AEC_DISPATCH (AECCustomMemberBlock);
      break;
    case DWG_AEC_TYPE_AECCustomOpenFillerBlock:
      AEC_DISPATCH (AECCustomOpenFillerBlock);
      break;
    case DWG_AEC_TYPE_AECCustomOpeningBlock:
      AEC_DISPATCH (AECCustomOpeningBlock);
      break;
    case DWG_AEC_TYPE_AECCustomRailingBlock:
      AEC_DISPATCH (AECCustomRailingBlock);
      break;
    case DWG_AEC_TYPE_AECCustomRailingProfile:
      AEC_DISPATCH (AECCustomRailingProfile);
      break;
    case DWG_AEC_TYPE_AECCustomRailingRepresentation:
      AEC_DISPATCH (AECCustomRailingRepresentation);
      break;
    case DWG_AEC_TYPE_AECCustomWindowBlock:
      AEC_DISPATCH (AECCustomWindowBlock);
      break;
    case DWG_AEC_TYPE_AECDb2dSection:
      AEC_DISPATCH (AECDb2dSection);
      break;
    case DWG_AEC_TYPE_AECDb2dSectionStyle:
      AEC_DISPATCH (AECDb2dSectionStyle);
      break;
    case DWG_AEC_TYPE_AECDbAnchor:
      AEC_DISPATCH (AECDbAnchor);
      break;
    case DWG_AEC_TYPE_AECDbAnchorBubToColumnGrid:
      AEC_DISPATCH (AECDbAnchorBubToColumnGrid);
      break;
    case DWG_AEC_TYPE_AECDbAnchorEntToCurve:
      AEC_DISPATCH (AECDbAnchorEntToCurve);
      break;
    case DWG_AEC_TYPE_AECDbAnchorEntToEnt:
      AEC_DISPATCH (AECDbAnchorEntToEnt);
      break;
    case DWG_AEC_TYPE_AECDbAnchorEntToGridAssembly:
      AEC_DISPATCH (AECDbAnchorEntToGridAssembly);
      break;
    case DWG_AEC_TYPE_AECDbAnchorEntToLayoutCell:
      AEC_DISPATCH (AECDbAnchorEntToLayoutCell);
      break;
    case DWG_AEC_TYPE_AECDbAnchorEntToLayoutNode:
      AEC_DISPATCH (AECDbAnchorEntToLayoutNode);
      break;
    case DWG_AEC_TYPE_AECDbAnchorEntToLayoutVolume:
      AEC_DISPATCH (AECDbAnchorEntToLayoutVolume);
      break;
    case DWG_AEC_TYPE_AECDbAnchorEntToStairLanding:
      AEC_DISPATCH (AECDbAnchorEntToStairLanding);
      break;
    case DWG_AEC_TYPE_AECDbAnchorEntToWall:
      AEC_DISPATCH (AECDbAnchorEntToWall);
      break;
    case DWG_AEC_TYPE_AECDbAnchorExtendedTagToEnt:
      AEC_DISPATCH (AECDbAnchorExtendedTagToEnt);
      break;
    case DWG_AEC_TYPE_AECDbAnchorFreeRailingToStair:
      AEC_DISPATCH (AECDbAnchorFreeRailingToStair);
      break;
    case DWG_AEC_TYPE_AECDbAnchorLeadEntToNode:
      AEC_DISPATCH (AECDbAnchorLeadEntToNode);
      break;
    case DWG_AEC_TYPE_AECDbAnchorMVBToUCS:
      AEC_DISPATCH (AECDbAnchorMVBToUCS);
      break;
    case DWG_AEC_TYPE_AECDbAnchorOpeningBaseToWall:
      AEC_DISPATCH (AECDbAnchorOpeningBaseToWall);
      break;
    case DWG_AEC_TYPE_AECDbAnchorPointToEnt:
      AEC_DISPATCH (AECDbAnchorPointToEnt);
      break;
    case DWG_AEC_TYPE_AECDbAnchorRailing:
      AEC_DISPATCH (AECDbAnchorRailing);
      break;
    case DWG_AEC_TYPE_AECDbAnchorRailingToObjects:
      AEC_DISPATCH (AECDbAnchorRailingToObjects);
      break;
    case DWG_AEC_TYPE_AECDbAnchorRailingToStair:
      AEC_DISPATCH (AECDbAnchorRailingToStair);
      break;
    case DWG_AEC_TYPE_AECDbAnchorTagToEnt:
      AEC_DISPATCH (AECDbAnchorTagToEnt);
      break;
    case DWG_AEC_TYPE_AECDbAnchorToNRef:
      AEC_DISPATCH (AECDbAnchorToNRef);
      break;
    case DWG_AEC_TYPE_AECDbAnchorToRef:
      AEC_DISPATCH (AECDbAnchorToRef);
      break;
    case DWG_AEC_TYPE_AECDbAnchorToRefFreeTrans:
      AEC_DISPATCH (AECDbAnchorToRefFreeTrans);
      break;
    case DWG_AEC_TYPE_AECDbAnchorToRefFreeTransOpening:
      AEC_DISPATCH (AECDbAnchorToRefFreeTransOpening);
      break;
    case DWG_AEC_TYPE_AECDbAnchorToSpaceBoundary:
      AEC_DISPATCH (AECDbAnchorToSpaceBoundary);
      break;
    case DWG_AEC_TYPE_AECDbAnchorWinAssemblyToWall:
      AEC_DISPATCH (AECDbAnchorWinAssemblyToWall);
      break;
    case DWG_AEC_TYPE_AECDbArea:
      AEC_DISPATCH (AECDbArea);
      break;
    case DWG_AEC_TYPE_AECDbAreaGroup:
      AEC_DISPATCH (AECDbAreaGroup);
      break;
    case DWG_AEC_TYPE_AECDbAreaGroupDef:
      AEC_DISPATCH (AECDbAreaGroupDef);
      break;
    case DWG_AEC_TYPE_AECDbAreaGroupStyle:
      AEC_DISPATCH (AECDbAreaGroupStyle);
      break;
    case DWG_AEC_TYPE_AECDbAreaModifier:
      AEC_DISPATCH (AECDbAreaModifier);
      break;
    case DWG_AEC_TYPE_AECDbAreaProposalNames:
      AEC_DISPATCH (AECDbAreaProposalNames);
      break;
    case DWG_AEC_TYPE_AECDbAreaStyle:
      AEC_DISPATCH (AECDbAreaStyle);
      break;
    case DWG_AEC_TYPE_AECDbBdgElevLine:
      AEC_DISPATCH (AECDbBdgElevLine);
      break;
    case DWG_AEC_TYPE_AECDbBdgSection:
      AEC_DISPATCH (AECDbBdgSection);
      break;
    case DWG_AEC_TYPE_AECDbBdgSectionLine:
      AEC_DISPATCH (AECDbBdgSectionLine);
      break;
    case DWG_AEC_TYPE_AECDbBlockRef:
      AEC_DISPATCH (AECDbBlockRef);
      break;
    case DWG_AEC_TYPE_AECDbBlockRefPath:
      AEC_DISPATCH (AECDbBlockRefPath);
      break;
    case DWG_AEC_TYPE_AECDbBlockRefPathDictRec:
      AEC_DISPATCH (AECDbBlockRefPathDictRec);
      break;
    case DWG_AEC_TYPE_AECDbCamera:
      AEC_DISPATCH (AECDbCamera);
      break;
    case DWG_AEC_TYPE_AECDbCeilingGrid:
      AEC_DISPATCH (AECDbCeilingGrid);
      break;
    case DWG_AEC_TYPE_AECDbCellLayoutTool:
      AEC_DISPATCH (AECDbCellLayoutTool);
      break;
    case DWG_AEC_TYPE_AECDbClassificationDef:
      AEC_DISPATCH (AECDbClassificationDef);
      break;
    case DWG_AEC_TYPE_AECDbClassificationSystemDef:
      AEC_DISPATCH (AECDbClassificationSystemDef);
      break;
    case DWG_AEC_TYPE_AECDbCleanupGroupDef:
      AEC_DISPATCH (AECDbCleanupGroupDef);
      break;
    case DWG_AEC_TYPE_AECDbClipVol:
      AEC_DISPATCH (AECDbClipVol);
      break;
    case DWG_AEC_TYPE_AECDbClipVolRes:
      AEC_DISPATCH (AECDbClipVolRes);
      break;
    case DWG_AEC_TYPE_AECDbColumnGrid:
      AEC_DISPATCH (AECDbColumnGrid);
      break;
    case DWG_AEC_TYPE_AECDbContour:
      AEC_DISPATCH (AECDbContour);
      break;
    case DWG_AEC_TYPE_AECDbCurtainWallLayout:
      AEC_DISPATCH (AECDbCurtainWallLayout);
      break;
    case DWG_AEC_TYPE_AECDbCurtainWallLayoutStyle:
      AEC_DISPATCH (AECDbCurtainWallLayoutStyle);
      break;
    case DWG_AEC_TYPE_AECDbCurtainWallUnit:
      AEC_DISPATCH (AECDbCurtainWallUnit);
      break;
    case DWG_AEC_TYPE_AECDbCurtainWallUnitStyle:
      AEC_DISPATCH (AECDbCurtainWallUnitStyle);
      break;
    case DWG_AEC_TYPE_AECDbDcContent:
      AEC_DISPATCH (AECDbDcContent);
      break;
    case DWG_AEC_TYPE_AECDbDictRecord:
      AEC_DISPATCH (AECDbDictRecord);
      break;
    case DWG_AEC_TYPE_AECDbDimensionGroup:
      AEC_DISPATCH (AECDbDimensionGroup);
      break;
    case DWG_AEC_TYPE_AECDbDimensionGroupOverride:
      AEC_DISPATCH (AECDbDimensionGroupOverride);
      break;
    case DWG_AEC_TYPE_AECDbDimensionStyle:
      AEC_DISPATCH (AECDbDimensionStyle);
      break;
    case DWG_AEC_TYPE_AECDbDispProps:
      AEC_DISPATCH (AECDbDispProps);
      break;
    case DWG_AEC_TYPE_AECDbDispProps2dSection:
      AEC_DISPATCH (AECDbDispProps2dSection);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsArea:
      AEC_DISPATCH (AECDbDispPropsArea);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsAreaDecomposed:
      AEC_DISPATCH (AECDbDispPropsAreaDecomposed);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsAreaGroup:
      AEC_DISPATCH (AECDbDispPropsAreaGroup);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsCamera:
      AEC_DISPATCH (AECDbDispPropsCamera);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsClipVol:
      AEC_DISPATCH (AECDbDispPropsClipVol);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsClipVolResSubDiv:
      AEC_DISPATCH (AECDbDispPropsClipVolResSubDiv);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsDimGroup:
      AEC_DISPATCH (AECDbDispPropsDimGroup);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsDisplayTheme:
      AEC_DISPATCH (AECDbDispPropsDisplayTheme);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsDoor:
      AEC_DISPATCH (AECDbDispPropsDoor);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsDoorNominal:
      AEC_DISPATCH (AECDbDispPropsDoorNominal);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsDoorPlan100:
      AEC_DISPATCH (AECDbDispPropsDoorPlan100);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsDoorPlan50:
      AEC_DISPATCH (AECDbDispPropsDoorPlan50);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsDoorPlanGer:
      AEC_DISPATCH (AECDbDispPropsDoorPlanGer);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsDoorThresholdPlan:
      AEC_DISPATCH (AECDbDispPropsDoorThresholdPlan);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsDoorThresholdSymbolPlan:
      AEC_DISPATCH (AECDbDispPropsDoorThresholdSymbolPlan);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsEditInPlaceProfile:
      AEC_DISPATCH (AECDbDispPropsEditInPlaceProfile);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsEnt:
      AEC_DISPATCH (AECDbDispPropsEnt);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsEntRef:
      AEC_DISPATCH (AECDbDispPropsEntRef);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsGridAssemblyModel:
      AEC_DISPATCH (AECDbDispPropsGridAssemblyModel);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsGridAssemblyPlan:
      AEC_DISPATCH (AECDbDispPropsGridAssemblyPlan);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsLayoutCurve:
      AEC_DISPATCH (AECDbDispPropsLayoutCurve);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsLayoutGrid2d:
      AEC_DISPATCH (AECDbDispPropsLayoutGrid2d);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsLayoutGrid3d:
      AEC_DISPATCH (AECDbDispPropsLayoutGrid3d);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsMaskBlock:
      AEC_DISPATCH (AECDbDispPropsMaskBlock);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsMassElem:
      AEC_DISPATCH (AECDbDispPropsMassElem);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsMassElemPlanCommon:
      AEC_DISPATCH (AECDbDispPropsMassElemPlanCommon);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsMassGroup:
      AEC_DISPATCH (AECDbDispPropsMassGroup);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsMassGroupPlanCommon:
      AEC_DISPATCH (AECDbDispPropsMassGroupPlanCommon);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsMaterial:
      AEC_DISPATCH (AECDbDispPropsMaterial);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsOpening:
      AEC_DISPATCH (AECDbDispPropsOpening);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsOpeningBase:
      AEC_DISPATCH (AECDbDispPropsOpeningBase);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsOpeningPlanCommon:
      AEC_DISPATCH (AECDbDispPropsOpeningPlanCommon);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsOpeningPlanCommonHatched:
      AEC_DISPATCH (AECDbDispPropsOpeningPlanCommonHatched);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsOpeningSillPlan:
      AEC_DISPATCH (AECDbDispPropsOpeningSillPlan);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsPolygonModel:
      AEC_DISPATCH (AECDbDispPropsPolygonModel);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsPolygonTrueColour:
      AEC_DISPATCH (AECDbDispPropsPolygonTrueColour);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsProfileBased:
      AEC_DISPATCH (AECDbDispPropsProfileBased);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsRailingModel:
      AEC_DISPATCH (AECDbDispPropsRailingModel);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsRailingPlan:
      AEC_DISPATCH (AECDbDispPropsRailingPlan);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsRailingPlan100:
      AEC_DISPATCH (AECDbDispPropsRailingPlan100);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsRailingPlan50:
      AEC_DISPATCH (AECDbDispPropsRailingPlan50);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsRailingPlanCommon:
      AEC_DISPATCH (AECDbDispPropsRailingPlanCommon);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsRoof:
      AEC_DISPATCH (AECDbDispPropsRoof);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsRoofSlab:
      AEC_DISPATCH (AECDbDispPropsRoofSlab);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsRoofSlabPlan:
      AEC_DISPATCH (AECDbDispPropsRoofSlabPlan);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsScheduleTable:
      AEC_DISPATCH (AECDbDispPropsScheduleTable);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsSlab:
      AEC_DISPATCH (AECDbDispPropsSlab);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsSlabPlan:
      AEC_DISPATCH (AECDbDispPropsSlabPlan);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsSlice:
      AEC_DISPATCH (AECDbDispPropsSlice);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsSpaceBoundary:
      AEC_DISPATCH (AECDbDispPropsSpaceBoundary);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsSpaceDecomposed:
      AEC_DISPATCH (AECDbDispPropsSpaceDecomposed);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsSpaceModel:
      AEC_DISPATCH (AECDbDispPropsSpaceModel);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsSpacePlan:
      AEC_DISPATCH (AECDbDispPropsSpacePlan);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsStairModel:
      AEC_DISPATCH (AECDbDispPropsStairModel);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsStairPlan:
      AEC_DISPATCH (AECDbDispPropsStairPlan);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsStairPlan100:
      AEC_DISPATCH (AECDbDispPropsStairPlan100);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsStairPlan50:
      AEC_DISPATCH (AECDbDispPropsStairPlan50);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsStairPlanCommon:
      AEC_DISPATCH (AECDbDispPropsStairPlanCommon);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsStairPlanOverlapping:
      AEC_DISPATCH (AECDbDispPropsStairPlanOverlapping);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsWall:
      AEC_DISPATCH (AECDbDispPropsWall);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsWallGraph:
      AEC_DISPATCH (AECDbDispPropsWallGraph);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsWallModel:
      AEC_DISPATCH (AECDbDispPropsWallModel);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsWallPlan:
      AEC_DISPATCH (AECDbDispPropsWallPlan);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsWallSchem:
      AEC_DISPATCH (AECDbDispPropsWallSchem);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsWallXSection:
      AEC_DISPATCH (AECDbDispPropsWallXSection);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsWindow:
      AEC_DISPATCH (AECDbDispPropsWindow);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsWindowAssemblySillPlan:
      AEC_DISPATCH (AECDbDispPropsWindowAssemblySillPlan);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsWindowNominal:
      AEC_DISPATCH (AECDbDispPropsWindowNominal);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsWindowPlan100:
      AEC_DISPATCH (AECDbDispPropsWindowPlan100);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsWindowPlan50:
      AEC_DISPATCH (AECDbDispPropsWindowPlan50);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsWindowSillPlan:
      AEC_DISPATCH (AECDbDispPropsWindowSillPlan);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsXSectionCmn:
      AEC_DISPATCH (AECDbDispPropsXSectionCmn);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsZone:
      AEC_DISPATCH (AECDbDispPropsZone);
      break;
    case DWG_AEC_TYPE_AECDbDispRep:
      AEC_DISPATCH (AECDbDispRep);
      break;
    case DWG_AEC_TYPE_AECDbDispRep2dSection:
      AEC_DISPATCH (AECDbDispRep2dSection);
      break;
    case DWG_AEC_TYPE_AECDbDispRepAnchor:
      AEC_DISPATCH (AECDbDispRepAnchor);
      break;
    case DWG_AEC_TYPE_AECDbDispRepAnchorBubToGrid:
      AEC_DISPATCH (AECDbDispRepAnchorBubToGrid);
      break;
    case DWG_AEC_TYPE_AECDbDispRepAnchorBubToGridMdl:
      AEC_DISPATCH (AECDbDispRepAnchorBubToGridMdl);
      break;
    case DWG_AEC_TYPE_AECDbDispRepAnchorBubToGridRcp:
      AEC_DISPATCH (AECDbDispRepAnchorBubToGridRcp);
      break;
    case DWG_AEC_TYPE_AECDbDispRepAnchorEntToNode:
      AEC_DISPATCH (AECDbDispRepAnchorEntToNode);
      break;
    case DWG_AEC_TYPE_AECDbDispRepAnchorExtendedTagToEnt:
      AEC_DISPATCH (AECDbDispRepAnchorExtendedTagToEnt);
      break;
    case DWG_AEC_TYPE_AECDbDispRepAnchorTagToEnt:
      AEC_DISPATCH (AECDbDispRepAnchorTagToEnt);
      break;
    case DWG_AEC_TYPE_AECDbDispRepArea:
      AEC_DISPATCH (AECDbDispRepArea);
      break;
    case DWG_AEC_TYPE_AECDbDispRepArea100:
      AEC_DISPATCH (AECDbDispRepArea100);
      break;
    case DWG_AEC_TYPE_AECDbDispRepArea50:
      AEC_DISPATCH (AECDbDispRepArea50);
      break;
    case DWG_AEC_TYPE_AECDbDispRepAreaDecomposed:
      AEC_DISPATCH (AECDbDispRepAreaDecomposed);
      break;
    case DWG_AEC_TYPE_AECDbDispRepAreaGroup:
      AEC_DISPATCH (AECDbDispRepAreaGroup);
      break;
    case DWG_AEC_TYPE_AECDbDispRepAreaGroup100:
      AEC_DISPATCH (AECDbDispRepAreaGroup100);
      break;
    case DWG_AEC_TYPE_AECDbDispRepAreaGroup50:
      AEC_DISPATCH (AECDbDispRepAreaGroup50);
      break;
    case DWG_AEC_TYPE_AECDbDispRepBdgElevLineModel:
      AEC_DISPATCH (AECDbDispRepBdgElevLineModel);
      break;
    case DWG_AEC_TYPE_AECDbDispRepBdgElevLinePlan:
      AEC_DISPATCH (AECDbDispRepBdgElevLinePlan);
      break;
    case DWG_AEC_TYPE_AECDbDispRepBdgElevLinePlan100:
      AEC_DISPATCH (AECDbDispRepBdgElevLinePlan100);
      break;
    case DWG_AEC_TYPE_AECDbDispRepBdgElevLinePlan50:
      AEC_DISPATCH (AECDbDispRepBdgElevLinePlan50);
      break;
    case DWG_AEC_TYPE_AECDbDispRepBdgElevLineRcp:
      AEC_DISPATCH (AECDbDispRepBdgElevLineRcp);
      break;
    case DWG_AEC_TYPE_AECDbDispRepBdgSectionLineModel:
      AEC_DISPATCH (AECDbDispRepBdgSectionLineModel);
      break;
    case DWG_AEC_TYPE_AECDbDispRepBdgSectionLinePlan:
      AEC_DISPATCH (AECDbDispRepBdgSectionLinePlan);
      break;
    case DWG_AEC_TYPE_AECDbDispRepBdgSectionLinePlan100:
      AEC_DISPATCH (AECDbDispRepBdgSectionLinePlan100);
      break;
    case DWG_AEC_TYPE_AECDbDispRepBdgSectionLinePlan50:
      AEC_DISPATCH (AECDbDispRepBdgSectionLinePlan50);
      break;
    case DWG_AEC_TYPE_AECDbDispRepBdgSectionLineRcp:
      AEC_DISPATCH (AECDbDispRepBdgSectionLineRcp);
      break;
    case DWG_AEC_TYPE_AECDbDispRepBdgSectionModel:
      AEC_DISPATCH (AECDbDispRepBdgSectionModel);
      break;
    case DWG_AEC_TYPE_AECDbDispRepBdgSectionSubDiv:
      AEC_DISPATCH (AECDbDispRepBdgSectionSubDiv);
      break;
    case DWG_AEC_TYPE_AECDbDispRepCamera:
      AEC_DISPATCH (AECDbDispRepCamera);
      break;
    case DWG_AEC_TYPE_AECDbDispRepCeilingGrid:
      AEC_DISPATCH (AECDbDispRepCeilingGrid);
      break;
    case DWG_AEC_TYPE_AECDbDispRepCeilingGridModel:
      AEC_DISPATCH (AECDbDispRepCeilingGridModel);
      break;
    case DWG_AEC_TYPE_AECDbDispRepCeilingGridPlan100:
      AEC_DISPATCH (AECDbDispRepCeilingGridPlan100);
      break;
    case DWG_AEC_TYPE_AECDbDispRepCeilingGridPlan50:
      AEC_DISPATCH (AECDbDispRepCeilingGridPlan50);
      break;
    case DWG_AEC_TYPE_AECDbDispRepCeilingGridRcp:
      AEC_DISPATCH (AECDbDispRepCeilingGridRcp);
      break;
    case DWG_AEC_TYPE_AECDbDispRepClipVol:
      AEC_DISPATCH (AECDbDispRepClipVol);
      break;
    case DWG_AEC_TYPE_AECDbDispRepClipVolModel:
      AEC_DISPATCH (AECDbDispRepClipVolModel);
      break;
    case DWG_AEC_TYPE_AECDbDispRepClipVolPlan:
      AEC_DISPATCH (AECDbDispRepClipVolPlan);
      break;
    case DWG_AEC_TYPE_AECDbDispRepClipVolResSubDiv:
      AEC_DISPATCH (AECDbDispRepClipVolResSubDiv);
      break;
    case DWG_AEC_TYPE_AECDbDispRepClipVolResult:
      AEC_DISPATCH (AECDbDispRepClipVolResult);
      break;
    case DWG_AEC_TYPE_AECDbDispRepColumnGrid:
      AEC_DISPATCH (AECDbDispRepColumnGrid);
      break;
    case DWG_AEC_TYPE_AECDbDispRepColumnGridModel:
      AEC_DISPATCH (AECDbDispRepColumnGridModel);
      break;
    case DWG_AEC_TYPE_AECDbDispRepColumnGridPlan100:
      AEC_DISPATCH (AECDbDispRepColumnGridPlan100);
      break;
    case DWG_AEC_TYPE_AECDbDispRepColumnGridPlan50:
      AEC_DISPATCH (AECDbDispRepColumnGridPlan50);
      break;
    case DWG_AEC_TYPE_AECDbDispRepColumnGridRcp:
      AEC_DISPATCH (AECDbDispRepColumnGridRcp);
      break;
    case DWG_AEC_TYPE_AECDbDispRepConfig:
      AEC_DISPATCH (AECDbDispRepConfig);
      break;
    case DWG_AEC_TYPE_AECDbDispRepCurtainWallLayout:
      AEC_DISPATCH (AECDbDispRepCurtainWallLayout);
      break;
    case DWG_AEC_TYPE_AECDbDispRepCurtainWallLayoutModel:
      AEC_DISPATCH (AECDbDispRepCurtainWallLayoutModel);
      break;
    case DWG_AEC_TYPE_AECDbDispRepCurtainWallLayoutPlan:
      AEC_DISPATCH (AECDbDispRepCurtainWallLayoutPlan);
      break;
    case DWG_AEC_TYPE_AECDbDispRepCurtainWallLayoutPlan100:
      AEC_DISPATCH (AECDbDispRepCurtainWallLayoutPlan100);
      break;
    case DWG_AEC_TYPE_AECDbDispRepCurtainWallLayoutPlan50:
      AEC_DISPATCH (AECDbDispRepCurtainWallLayoutPlan50);
      break;
    case DWG_AEC_TYPE_AECDbDispRepCurtainWallLayoutXSection:
      AEC_DISPATCH (AECDbDispRepCurtainWallLayoutXSection);
      break;
    case DWG_AEC_TYPE_AECDbDispRepCurtainWallUnit:
      AEC_DISPATCH (AECDbDispRepCurtainWallUnit);
      break;
    case DWG_AEC_TYPE_AECDbDispRepCurtainWallUnitModel:
      AEC_DISPATCH (AECDbDispRepCurtainWallUnitModel);
      break;
    case DWG_AEC_TYPE_AECDbDispRepCurtainWallUnitPlan:
      AEC_DISPATCH (AECDbDispRepCurtainWallUnitPlan);
      break;
    case DWG_AEC_TYPE_AECDbDispRepCurtainWallUnitPlan100:
      AEC_DISPATCH (AECDbDispRepCurtainWallUnitPlan100);
      break;
    case DWG_AEC_TYPE_AECDbDispRepCurtainWallUnitPlan50:
      AEC_DISPATCH (AECDbDispRepCurtainWallUnitPlan50);
      break;
    case DWG_AEC_TYPE_AECDbDispRepCurtainWallUnitXSection:
      AEC_DISPATCH (AECDbDispRepCurtainWallUnitXSection);
      break;
    case DWG_AEC_TYPE_AECDbDispRepDimGroup:
      AEC_DISPATCH (AECDbDispRepDimGroup);
      break;
    case DWG_AEC_TYPE_AECDbDispRepDimGroupPlan:
      AEC_DISPATCH (AECDbDispRepDimGroupPlan);
      break;
    case DWG_AEC_TYPE_AECDbDispRepDimGroupPlan100:
      AEC_DISPATCH (AECDbDispRepDimGroupPlan100);
      break;
    case DWG_AEC_TYPE_AECDbDispRepDimGroupPlan50:
      AEC_DISPATCH (AECDbDispRepDimGroupPlan50);
      break;
    case DWG_AEC_TYPE_AECDbDispRepDisplayTheme:
      AEC_DISPATCH (AECDbDispRepDisplayTheme);
      break;
    case DWG_AEC_TYPE_AECDbDispRepDoor:
      AEC_DISPATCH (AECDbDispRepDoor);
      break;
    case DWG_AEC_TYPE_AECDbDispRepDoorElev:
      AEC_DISPATCH (AECDbDispRepDoorElev);
      break;
    case DWG_AEC_TYPE_AECDbDispRepDoorModel:
      AEC_DISPATCH (AECDbDispRepDoorModel);
      break;
    case DWG_AEC_TYPE_AECDbDispRepDoorNominal:
      AEC_DISPATCH (AECDbDispRepDoorNominal);
      break;
    case DWG_AEC_TYPE_AECDbDispRepDoorPlan:
      AEC_DISPATCH (AECDbDispRepDoorPlan);
      break;
    case DWG_AEC_TYPE_AECDbDispRepDoorPlan50:
      AEC_DISPATCH (AECDbDispRepDoorPlan50);
      break;
    case DWG_AEC_TYPE_AECDbDispRepDoorPlanHekto:
      AEC_DISPATCH (AECDbDispRepDoorPlanHekto);
      break;
    case DWG_AEC_TYPE_AECDbDispRepDoorRcp:
      AEC_DISPATCH (AECDbDispRepDoorRcp);
      break;
    case DWG_AEC_TYPE_AECDbDispRepDoorThresholdPlan:
      AEC_DISPATCH (AECDbDispRepDoorThresholdPlan);
      break;
    case DWG_AEC_TYPE_AECDbDispRepDoorThresholdSymbolPlan:
      AEC_DISPATCH (AECDbDispRepDoorThresholdSymbolPlan);
      break;
    case DWG_AEC_TYPE_AECDbDispRepDoorXSection:
      AEC_DISPATCH (AECDbDispRepDoorXSection);
      break;
    case DWG_AEC_TYPE_AECDbDispRepEditInPlaceProfile:
      AEC_DISPATCH (AECDbDispRepEditInPlaceProfile);
      break;
    case DWG_AEC_TYPE_AECDbDispRepEntRef:
      AEC_DISPATCH (AECDbDispRepEntRef);
      break;
    case DWG_AEC_TYPE_AECDbDispRepGridAssembly:
      AEC_DISPATCH (AECDbDispRepGridAssembly);
      break;
    case DWG_AEC_TYPE_AECDbDispRepLayoutCurve:
      AEC_DISPATCH (AECDbDispRepLayoutCurve);
      break;
    case DWG_AEC_TYPE_AECDbDispRepLayoutGrid2d:
      AEC_DISPATCH (AECDbDispRepLayoutGrid2d);
      break;
    case DWG_AEC_TYPE_AECDbDispRepLayoutGrid3d:
      AEC_DISPATCH (AECDbDispRepLayoutGrid3d);
      break;
    case DWG_AEC_TYPE_AECDbDispRepMaskBlockRef:
      AEC_DISPATCH (AECDbDispRepMaskBlockRef);
      break;
    case DWG_AEC_TYPE_AECDbDispRepMaskBlockRefRcp:
      AEC_DISPATCH (AECDbDispRepMaskBlockRefRcp);
      break;
    case DWG_AEC_TYPE_AECDbDispRepMassElem:
      AEC_DISPATCH (AECDbDispRepMassElem);
      break;
    case DWG_AEC_TYPE_AECDbDispRepMassElemModel:
      AEC_DISPATCH (AECDbDispRepMassElemModel);
      break;
    case DWG_AEC_TYPE_AECDbDispRepMassElemPlan100:
      AEC_DISPATCH (AECDbDispRepMassElemPlan100);
      break;
    case DWG_AEC_TYPE_AECDbDispRepMassElemPlan50:
      AEC_DISPATCH (AECDbDispRepMassElemPlan50);
      break;
    case DWG_AEC_TYPE_AECDbDispRepMassElemPlanCommon:
      AEC_DISPATCH (AECDbDispRepMassElemPlanCommon);
      break;
    case DWG_AEC_TYPE_AECDbDispRepMassElemRcp:
      AEC_DISPATCH (AECDbDispRepMassElemRcp);
      break;
    case DWG_AEC_TYPE_AECDbDispRepMassElemSchem:
      AEC_DISPATCH (AECDbDispRepMassElemSchem);
      break;
    case DWG_AEC_TYPE_AECDbDispRepMassElemXSection:
      AEC_DISPATCH (AECDbDispRepMassElemXSection);
      break;
    case DWG_AEC_TYPE_AECDbDispRepMassGroup:
      AEC_DISPATCH (AECDbDispRepMassGroup);
      break;
    case DWG_AEC_TYPE_AECDbDispRepMassGroupModel:
      AEC_DISPATCH (AECDbDispRepMassGroupModel);
      break;
    case DWG_AEC_TYPE_AECDbDispRepMassGroupPlan:
      AEC_DISPATCH (AECDbDispRepMassGroupPlan);
      break;
    case DWG_AEC_TYPE_AECDbDispRepMassGroupPlan100:
      AEC_DISPATCH (AECDbDispRepMassGroupPlan100);
      break;
    case DWG_AEC_TYPE_AECDbDispRepMassGroupPlan50:
      AEC_DISPATCH (AECDbDispRepMassGroupPlan50);
      break;
    case DWG_AEC_TYPE_AECDbDispRepMassGroupPlanRcp:
      AEC_DISPATCH (AECDbDispRepMassGroupPlanRcp);
      break;
    case DWG_AEC_TYPE_AECDbDispRepMassGroupRcp:
      AEC_DISPATCH (AECDbDispRepMassGroupRcp);
      break;
    case DWG_AEC_TYPE_AECDbDispRepMassGroupXSection:
      AEC_DISPATCH (AECDbDispRepMassGroupXSection);
      break;
    case DWG_AEC_TYPE_AECDbDispRepMaterial:
      AEC_DISPATCH (AECDbDispRepMaterial);
      break;
    case DWG_AEC_TYPE_AECDbDispRepMemberXSection:
      AEC_DISPATCH (AECDbDispRepMemberXSection);
      break;
    case DWG_AEC_TYPE_AECDbDispRepMvBlockRef:
      AEC_DISPATCH (AECDbDispRepMvBlockRef);
      break;
    case DWG_AEC_TYPE_AECDbDispRepMvBlockRefModel:
      AEC_DISPATCH (AECDbDispRepMvBlockRefModel);
      break;
    case DWG_AEC_TYPE_AECDbDispRepMvBlockRefPlan100:
      AEC_DISPATCH (AECDbDispRepMvBlockRefPlan100);
      break;
    case DWG_AEC_TYPE_AECDbDispRepMvBlockRefPlan50:
      AEC_DISPATCH (AECDbDispRepMvBlockRefPlan50);
      break;
    case DWG_AEC_TYPE_AECDbDispRepMvBlockRefRcp:
      AEC_DISPATCH (AECDbDispRepMvBlockRefRcp);
      break;
    case DWG_AEC_TYPE_AECDbDispRepOpening:
      AEC_DISPATCH (AECDbDispRepOpening);
      break;
    case DWG_AEC_TYPE_AECDbDispRepOpeningBase:
      AEC_DISPATCH (AECDbDispRepOpeningBase);
      break;
    case DWG_AEC_TYPE_AECDbDispRepOpeningModel:
      AEC_DISPATCH (AECDbDispRepOpeningModel);
      break;
    case DWG_AEC_TYPE_AECDbDispRepOpeningPlan100:
      AEC_DISPATCH (AECDbDispRepOpeningPlan100);
      break;
    case DWG_AEC_TYPE_AECDbDispRepOpeningPlan50:
      AEC_DISPATCH (AECDbDispRepOpeningPlan50);
      break;
    case DWG_AEC_TYPE_AECDbDispRepOpeningPlanCommon:
      AEC_DISPATCH (AECDbDispRepOpeningPlanCommon);
      break;
    case DWG_AEC_TYPE_AECDbDispRepOpeningPlanCommonHatched:
      AEC_DISPATCH (AECDbDispRepOpeningPlanCommonHatched);
      break;
    case DWG_AEC_TYPE_AECDbDispRepOpeningPlanReflected:
      AEC_DISPATCH (AECDbDispRepOpeningPlanReflected);
      break;
    case DWG_AEC_TYPE_AECDbDispRepOpeningSillPlan:
      AEC_DISPATCH (AECDbDispRepOpeningSillPlan);
      break;
    case DWG_AEC_TYPE_AECDbDispRepPolygon:
      AEC_DISPATCH (AECDbDispRepPolygon);
      break;
    case DWG_AEC_TYPE_AECDbDispRepPolygonModel:
      AEC_DISPATCH (AECDbDispRepPolygonModel);
      break;
    case DWG_AEC_TYPE_AECDbDispRepPolygonTrueColour:
      AEC_DISPATCH (AECDbDispRepPolygonTrueColour);
      break;
    case DWG_AEC_TYPE_AECDbDispRepProfileBased:
      AEC_DISPATCH (AECDbDispRepProfileBased);
      break;
    case DWG_AEC_TYPE_AECDbDispRepRailing:
      AEC_DISPATCH (AECDbDispRepRailing);
      break;
    case DWG_AEC_TYPE_AECDbDispRepRailingModel:
      AEC_DISPATCH (AECDbDispRepRailingModel);
      break;
    case DWG_AEC_TYPE_AECDbDispRepRailingPlan:
      AEC_DISPATCH (AECDbDispRepRailingPlan);
      break;
    case DWG_AEC_TYPE_AECDbDispRepRailingPlan100:
      AEC_DISPATCH (AECDbDispRepRailingPlan100);
      break;
    case DWG_AEC_TYPE_AECDbDispRepRailingPlan50:
      AEC_DISPATCH (AECDbDispRepRailingPlan50);
      break;
    case DWG_AEC_TYPE_AECDbDispRepRailingPlanCommon:
      AEC_DISPATCH (AECDbDispRepRailingPlanCommon);
      break;
    case DWG_AEC_TYPE_AECDbDispRepRailingXSection:
      AEC_DISPATCH (AECDbDispRepRailingXSection);
      break;
    case DWG_AEC_TYPE_AECDbDispRepRoof:
      AEC_DISPATCH (AECDbDispRepRoof);
      break;
    case DWG_AEC_TYPE_AECDbDispRepRoofModel:
      AEC_DISPATCH (AECDbDispRepRoofModel);
      break;
    case DWG_AEC_TYPE_AECDbDispRepRoofPlan:
      AEC_DISPATCH (AECDbDispRepRoofPlan);
      break;
    case DWG_AEC_TYPE_AECDbDispRepRoofPlan100:
      AEC_DISPATCH (AECDbDispRepRoofPlan100);
      break;
    case DWG_AEC_TYPE_AECDbDispRepRoofPlan50:
      AEC_DISPATCH (AECDbDispRepRoofPlan50);
      break;
    case DWG_AEC_TYPE_AECDbDispRepRoofPlanRcp:
      AEC_DISPATCH (AECDbDispRepRoofPlanRcp);
      break;
    case DWG_AEC_TYPE_AECDbDispRepRoofRcp:
      AEC_DISPATCH (AECDbDispRepRoofRcp);
      break;
    case DWG_AEC_TYPE_AECDbDispRepRoofSlab:
      AEC_DISPATCH (AECDbDispRepRoofSlab);
      break;
    case DWG_AEC_TYPE_AECDbDispRepRoofSlabModel:
      AEC_DISPATCH (AECDbDispRepRoofSlabModel);
      break;
    case DWG_AEC_TYPE_AECDbDispRepRoofSlabPlan:
      AEC_DISPATCH (AECDbDispRepRoofSlabPlan);
      break;
    case DWG_AEC_TYPE_AECDbDispRepRoofSlabPlan100:
      AEC_DISPATCH (AECDbDispRepRoofSlabPlan100);
      break;
    case DWG_AEC_TYPE_AECDbDispRepRoofSlabPlan50:
      AEC_DISPATCH (AECDbDispRepRoofSlabPlan50);
      break;
    case DWG_AEC_TYPE_AECDbDispRepRoofSlabXSection:
      AEC_DISPATCH (AECDbDispRepRoofSlabXSection);
      break;
    case DWG_AEC_TYPE_AECDbDispRepRoofXSection:
      AEC_DISPATCH (AECDbDispRepRoofXSection);
      break;
    case DWG_AEC_TYPE_AECDbDispRepScheduleTable:
      AEC_DISPATCH (AECDbDispRepScheduleTable);
      break;
    case DWG_AEC_TYPE_AECDbDispRepSet:
      AEC_DISPATCH (AECDbDispRepSet);
      break;
    case DWG_AEC_TYPE_AECDbDispRepSlab:
      AEC_DISPATCH (AECDbDispRepSlab);
      break;
    case DWG_AEC_TYPE_AECDbDispRepSlabModel:
      AEC_DISPATCH (AECDbDispRepSlabModel);
      break;
    case DWG_AEC_TYPE_AECDbDispRepSlabPlan:
      AEC_DISPATCH (AECDbDispRepSlabPlan);
      break;
    case DWG_AEC_TYPE_AECDbDispRepSlabPlan100:
      AEC_DISPATCH (AECDbDispRepSlabPlan100);
      break;
    case DWG_AEC_TYPE_AECDbDispRepSlabPlan50:
      AEC_DISPATCH (AECDbDispRepSlabPlan50);
      break;
    case DWG_AEC_TYPE_AECDbDispRepSlabXSection:
      AEC_DISPATCH (AECDbDispRepSlabXSection);
      break;
    case DWG_AEC_TYPE_AECDbDispRepSlice:
      AEC_DISPATCH (AECDbDispRepSlice);
      break;
    case DWG_AEC_TYPE_AECDbDispRepSpace:
      AEC_DISPATCH (AECDbDispRepSpace);
      break;
    case DWG_AEC_TYPE_AECDbDispRepSpaceBoundary:
      AEC_DISPATCH (AECDbDispRepSpaceBoundary);
      break;
    case DWG_AEC_TYPE_AECDbDispRepSpaceBoundaryDgrm:
      AEC_DISPATCH (AECDbDispRepSpaceBoundaryDgrm);
      break;
    case DWG_AEC_TYPE_AECDbDispRepSpaceBoundaryModel:
      AEC_DISPATCH (AECDbDispRepSpaceBoundaryModel);
      break;
    case DWG_AEC_TYPE_AECDbDispRepSpaceBoundaryPlan:
      AEC_DISPATCH (AECDbDispRepSpaceBoundaryPlan);
      break;
    case DWG_AEC_TYPE_AECDbDispRepSpaceBoundaryPlan100:
      AEC_DISPATCH (AECDbDispRepSpaceBoundaryPlan100);
      break;
    case DWG_AEC_TYPE_AECDbDispRepSpaceBoundaryPlan50:
      AEC_DISPATCH (AECDbDispRepSpaceBoundaryPlan50);
      break;
    case DWG_AEC_TYPE_AECDbDispRepSpaceBoundarySketch:
      AEC_DISPATCH (AECDbDispRepSpaceBoundarySketch);
      break;
    case DWG_AEC_TYPE_AECDbDispRepSpaceBoundaryXSection:
      AEC_DISPATCH (AECDbDispRepSpaceBoundaryXSection);
      break;
    case DWG_AEC_TYPE_AECDbDispRepSpaceDecomposed:
      AEC_DISPATCH (AECDbDispRepSpaceDecomposed);
      break;
    case DWG_AEC_TYPE_AECDbDispRepSpaceModel:
      AEC_DISPATCH (AECDbDispRepSpaceModel);
      break;
    case DWG_AEC_TYPE_AECDbDispRepSpacePlan:
      AEC_DISPATCH (AECDbDispRepSpacePlan);
      break;
    case DWG_AEC_TYPE_AECDbDispRepSpacePlan100:
      AEC_DISPATCH (AECDbDispRepSpacePlan100);
      break;
    case DWG_AEC_TYPE_AECDbDispRepSpacePlan50:
      AEC_DISPATCH (AECDbDispRepSpacePlan50);
      break;
    case DWG_AEC_TYPE_AECDbDispRepSpaceRcp:
      AEC_DISPATCH (AECDbDispRepSpaceRcp);
      break;
    case DWG_AEC_TYPE_AECDbDispRepSpaceVolume:
      AEC_DISPATCH (AECDbDispRepSpaceVolume);
      break;
    case DWG_AEC_TYPE_AECDbDispRepSpaceXSection:
      AEC_DISPATCH (AECDbDispRepSpaceXSection);
      break;
    case DWG_AEC_TYPE_AECDbDispRepStair:
      AEC_DISPATCH (AECDbDispRepStair);
      break;
    case DWG_AEC_TYPE_AECDbDispRepStairModel:
      AEC_DISPATCH (AECDbDispRepStairModel);
      break;
    case DWG_AEC_TYPE_AECDbDispRepStairPlan:
      AEC_DISPATCH (AECDbDispRepStairPlan);
      break;
    case DWG_AEC_TYPE_AECDbDispRepStairPlan100:
      AEC_DISPATCH (AECDbDispRepStairPlan100);
      break;
    case DWG_AEC_TYPE_AECDbDispRepStairPlan50:
      AEC_DISPATCH (AECDbDispRepStairPlan50);
      break;
    case DWG_AEC_TYPE_AECDbDispRepStairPlanCommon:
      AEC_DISPATCH (AECDbDispRepStairPlanCommon);
      break;
    case DWG_AEC_TYPE_AECDbDispRepStairPlanOverlapping:
      AEC_DISPATCH (AECDbDispRepStairPlanOverlapping);
      break;
    case DWG_AEC_TYPE_AECDbDispRepStairRcp:
      AEC_DISPATCH (AECDbDispRepStairRcp);
      break;
    case DWG_AEC_TYPE_AECDbDispRepStairXSection:
      AEC_DISPATCH (AECDbDispRepStairXSection);
      break;
    case DWG_AEC_TYPE_AECDbDispRepWall:
      AEC_DISPATCH (AECDbDispRepWall);
      break;
    case DWG_AEC_TYPE_AECDbDispRepWallGraph:
      AEC_DISPATCH (AECDbDispRepWallGraph);
      break;
    case DWG_AEC_TYPE_AECDbDispRepWallModel:
      AEC_DISPATCH (AECDbDispRepWallModel);
      break;
    case DWG_AEC_TYPE_AECDbDispRepWallPlan:
      AEC_DISPATCH (AECDbDispRepWallPlan);
      break;
    case DWG_AEC_TYPE_AECDbDispRepWallPlan100:
      AEC_DISPATCH (AECDbDispRepWallPlan100);
      break;
    case DWG_AEC_TYPE_AECDbDispRepWallPlan50:
      AEC_DISPATCH (AECDbDispRepWallPlan50);
      break;
    case DWG_AEC_TYPE_AECDbDispRepWallRcp:
      AEC_DISPATCH (AECDbDispRepWallRcp);
      break;
    case DWG_AEC_TYPE_AECDbDispRepWallSchem:
      AEC_DISPATCH (AECDbDispRepWallSchem);
      break;
    case DWG_AEC_TYPE_AECDbDispRepWallXSection:
      AEC_DISPATCH (AECDbDispRepWallXSection);
      break;
    case DWG_AEC_TYPE_AECDbDispRepWindow:
      AEC_DISPATCH (AECDbDispRepWindow);
      break;
    case DWG_AEC_TYPE_AECDbDispRepWindowAssembly:
      AEC_DISPATCH (AECDbDispRepWindowAssembly);
      break;
    case DWG_AEC_TYPE_AECDbDispRepWindowAssemblyModel:
      AEC_DISPATCH (AECDbDispRepWindowAssemblyModel);
      break;
    case DWG_AEC_TYPE_AECDbDispRepWindowAssemblyPlan:
      AEC_DISPATCH (AECDbDispRepWindowAssemblyPlan);
      break;
    case DWG_AEC_TYPE_AECDbDispRepWindowAssemblyPlan100:
      AEC_DISPATCH (AECDbDispRepWindowAssemblyPlan100);
      break;
    case DWG_AEC_TYPE_AECDbDispRepWindowAssemblyPlan50:
      AEC_DISPATCH (AECDbDispRepWindowAssemblyPlan50);
      break;
    case DWG_AEC_TYPE_AECDbDispRepWindowAssemblySillPlan:
      AEC_DISPATCH (AECDbDispRepWindowAssemblySillPlan);
      break;
    case DWG_AEC_TYPE_AECDbDispRepWindowAssemblyXSection:
      AEC_DISPATCH (AECDbDispRepWindowAssemblyXSection);
      break;
    case DWG_AEC_TYPE_AECDbDispRepWindowElev:
      AEC_DISPATCH (AECDbDispRepWindowElev);
      break;
    case DWG_AEC_TYPE_AECDbDispRepWindowModel:
      AEC_DISPATCH (AECDbDispRepWindowModel);
      break;
    case DWG_AEC_TYPE_AECDbDispRepWindowNominal:
      AEC_DISPATCH (AECDbDispRepWindowNominal);
      break;
    case DWG_AEC_TYPE_AECDbDispRepWindowPlan:
      AEC_DISPATCH (AECDbDispRepWindowPlan);
      break;
    case DWG_AEC_TYPE_AECDbDispRepWindowPlan100:
      AEC_DISPATCH (AECDbDispRepWindowPlan100);
      break;
    case DWG_AEC_TYPE_AECDbDispRepWindowPlan50:
      AEC_DISPATCH (AECDbDispRepWindowPlan50);
      break;
    case DWG_AEC_TYPE_AECDbDispRepWindowRcp:
      AEC_DISPATCH (AECDbDispRepWindowRcp);
      break;
    case DWG_AEC_TYPE_AECDbDispRepWindowSillPlan:
      AEC_DISPATCH (AECDbDispRepWindowSillPlan);
      break;
    case DWG_AEC_TYPE_AECDbDispRepWindowXSection:
      AEC_DISPATCH (AECDbDispRepWindowXSection);
      break;
    case DWG_AEC_TYPE_AECDbDispRepZone:
      AEC_DISPATCH (AECDbDispRepZone);
      break;
    case DWG_AEC_TYPE_AECDbDispRepZonePlan100:
      AEC_DISPATCH (AECDbDispRepZonePlan100);
      break;
    case DWG_AEC_TYPE_AECDbDispRepZonePlan50:
      AEC_DISPATCH (AECDbDispRepZonePlan50);
      break;
    case DWG_AEC_TYPE_AECDbDisplayTheme:
      AEC_DISPATCH (AECDbDisplayTheme);
      break;
    case DWG_AEC_TYPE_AECDbDisplayThemeStyle:
      AEC_DISPATCH (AECDbDisplayThemeStyle);
      break;
    case DWG_AEC_TYPE_AECDbDoor:
      AEC_DISPATCH (AECDbDoor);
      break;
    case DWG_AEC_TYPE_AECDbDoorStyle:
      AEC_DISPATCH (AECDbDoorStyle);
      break;
    case DWG_AEC_TYPE_AECDbEndcapStyle:
      AEC_DISPATCH (AECDbEndcapStyle);
      break;
    case DWG_AEC_TYPE_AECDbEntRef:
      AEC_DISPATCH (AECDbEntRef);
      break;
    case DWG_AEC_TYPE_AECDbEntity:
      AEC_DISPATCH (AECDbEntity);
      break;
    case DWG_AEC_TYPE_AECDbGeo:
      AEC_DISPATCH (AECDbGeo);
      break;
    case DWG_AEC_TYPE_AECDbGridAssembly:
      AEC_DISPATCH (AECDbGridAssembly);
      break;
    case DWG_AEC_TYPE_AECDbGridAssemblyStyle:
      AEC_DISPATCH (AECDbGridAssemblyStyle);
      break;
    case DWG_AEC_TYPE_AECDbLayerKeyStyle:
      AEC_DISPATCH (AECDbLayerKeyStyle);
      break;
    case DWG_AEC_TYPE_AECDbLayoutCurve:
      AEC_DISPATCH (AECDbLayoutCurve);
      break;
    case DWG_AEC_TYPE_AECDbLayoutGrid2d:
      AEC_DISPATCH (AECDbLayoutGrid2d);
      break;
    case DWG_AEC_TYPE_AECDbLayoutGrid3d:
      AEC_DISPATCH (AECDbLayoutGrid3d);
      break;
    case DWG_AEC_TYPE_AECDbLayoutTool:
      AEC_DISPATCH (AECDbLayoutTool);
      break;
    case DWG_AEC_TYPE_AECDbListDefinition:
      AEC_DISPATCH (AECDbListDefinition);
      break;
    case DWG_AEC_TYPE_AECDbListItem:
      AEC_DISPATCH (AECDbListItem);
      break;
    case DWG_AEC_TYPE_AECDbMaskBlockDef:
      AEC_DISPATCH (AECDbMaskBlockDef);
      break;
    case DWG_AEC_TYPE_AECDbMaskBlockRef:
      AEC_DISPATCH (AECDbMaskBlockRef);
      break;
    case DWG_AEC_TYPE_AECDbMassElem:
      AEC_DISPATCH (AECDbMassElem);
      break;
    case DWG_AEC_TYPE_AECDbMassElemStyle:
      AEC_DISPATCH (AECDbMassElemStyle);
      break;
    case DWG_AEC_TYPE_AECDbMassGroup:
      AEC_DISPATCH (AECDbMassGroup);
      break;
    case DWG_AEC_TYPE_AECDbMaterialDef:
      AEC_DISPATCH (AECDbMaterialDef);
      break;
    case DWG_AEC_TYPE_AECDbMvBlockDef:
      AEC_DISPATCH (AECDbMvBlockDef);
      break;
    case DWG_AEC_TYPE_AECDbMvBlockRef:
      AEC_DISPATCH (AECDbMvBlockRef);
      break;
    case DWG_AEC_TYPE_AECDbMvBlockRefAnnoScaleContextData:
      AEC_DISPATCH (AECDbMvBlockRefAnnoScaleContextData);
      break;
    case DWG_AEC_TYPE_AECDbObject:
      AEC_DISPATCH (AECDbObject);
      break;
    case DWG_AEC_TYPE_AECDbObjectGeometryVersionContainer:
      AEC_DISPATCH (AECDbObjectGeometryVersionContainer);
      break;
    case DWG_AEC_TYPE_AECDbObjectIdNotificationData:
      AEC_DISPATCH (AECDbObjectIdNotificationData);
      break;
    case DWG_AEC_TYPE_AECDbOpenFiller:
      AEC_DISPATCH (AECDbOpenFiller);
      break;
    case DWG_AEC_TYPE_AECDbOpening:
      AEC_DISPATCH (AECDbOpening);
      break;
    case DWG_AEC_TYPE_AECDbOpeningBase:
      AEC_DISPATCH (AECDbOpeningBase);
      break;
    case DWG_AEC_TYPE_AECDbOpeningEndcapStyle:
      AEC_DISPATCH (AECDbOpeningEndcapStyle);
      break;
    case DWG_AEC_TYPE_AECDbPoint:
      AEC_DISPATCH (AECDbPoint);
      break;
    case DWG_AEC_TYPE_AECDbPolygon:
      AEC_DISPATCH (AECDbPolygon);
      break;
    case DWG_AEC_TYPE_AECDbPolygonStyle:
      AEC_DISPATCH (AECDbPolygonStyle);
      break;
    case DWG_AEC_TYPE_AECDbProfileDef:
      AEC_DISPATCH (AECDbProfileDef);
      break;
    case DWG_AEC_TYPE_AECDbPropSetOverrideContainer:
      AEC_DISPATCH (AECDbPropSetOverrideContainer);
      break;
    case DWG_AEC_TYPE_AECDbPropertySet:
      AEC_DISPATCH (AECDbPropertySet);
      break;
    case DWG_AEC_TYPE_AECDbPropertySetDef:
      AEC_DISPATCH (AECDbPropertySetDef);
      break;
    case DWG_AEC_TYPE_AECDbRailing:
      AEC_DISPATCH (AECDbRailing);
      break;
    case DWG_AEC_TYPE_AECDbRailingStyle:
      AEC_DISPATCH (AECDbRailingStyle);
      break;
    case DWG_AEC_TYPE_AECDbRefDoc:
      AEC_DISPATCH (AECDbRefDoc);
      break;
    case DWG_AEC_TYPE_AECDbRoof:
      AEC_DISPATCH (AECDbRoof);
      break;
    case DWG_AEC_TYPE_AECDbRoofSlab:
      AEC_DISPATCH (AECDbRoofSlab);
      break;
    case DWG_AEC_TYPE_AECDbRoofSlabEdgeStyle:
      AEC_DISPATCH (AECDbRoofSlabEdgeStyle);
      break;
    case DWG_AEC_TYPE_AECDbRoofSlabStyle:
      AEC_DISPATCH (AECDbRoofSlabStyle);
      break;
    case DWG_AEC_TYPE_AECDbScheduleDataFormat:
      AEC_DISPATCH (AECDbScheduleDataFormat);
      break;
    case DWG_AEC_TYPE_AECDbScheduleTable:
      AEC_DISPATCH (AECDbScheduleTable);
      break;
    case DWG_AEC_TYPE_AECDbScheduleTableStyle:
      AEC_DISPATCH (AECDbScheduleTableStyle);
      break;
    case DWG_AEC_TYPE_AECDbSlab:
      AEC_DISPATCH (AECDbSlab);
      break;
    case DWG_AEC_TYPE_AECDbSlabBase:
      AEC_DISPATCH (AECDbSlabBase);
      break;
    case DWG_AEC_TYPE_AECDbSlabEdgeStyle:
      AEC_DISPATCH (AECDbSlabEdgeStyle);
      break;
    case DWG_AEC_TYPE_AECDbSlabStyle:
      AEC_DISPATCH (AECDbSlabStyle);
      break;
    case DWG_AEC_TYPE_AECDbSlice:
      AEC_DISPATCH (AECDbSlice);
      break;
    case DWG_AEC_TYPE_AECDbSpace:
      AEC_DISPATCH (AECDbSpace);
      break;
    case DWG_AEC_TYPE_AECDbSpaceBoundary:
      AEC_DISPATCH (AECDbSpaceBoundary);
      break;
    case DWG_AEC_TYPE_AECDbSpaceModifier:
      AEC_DISPATCH (AECDbSpaceModifier);
      break;
    case DWG_AEC_TYPE_AECDbSpaceStyle:
      AEC_DISPATCH (AECDbSpaceStyle);
      break;
    case DWG_AEC_TYPE_AECDbStair:
      AEC_DISPATCH (AECDbStair);
      break;
    case DWG_AEC_TYPE_AECDbStairStyle:
      AEC_DISPATCH (AECDbStairStyle);
      break;
    case DWG_AEC_TYPE_AECDbStairWinderStyle:
      AEC_DISPATCH (AECDbStairWinderStyle);
      break;
    case DWG_AEC_TYPE_AECDbStairWinderType:
      AEC_DISPATCH (AECDbStairWinderType);
      break;
    case DWG_AEC_TYPE_AECDbStairWinderTypeBalanced:
      AEC_DISPATCH (AECDbStairWinderTypeBalanced);
      break;
    case DWG_AEC_TYPE_AECDbStairWinderTypeManual:
      AEC_DISPATCH (AECDbStairWinderTypeManual);
      break;
    case DWG_AEC_TYPE_AECDbStairWinderTypeSinglePoint:
      AEC_DISPATCH (AECDbStairWinderTypeSinglePoint);
      break;
    case DWG_AEC_TYPE_AECDbStdSizeOpeningList:
      AEC_DISPATCH (AECDbStdSizeOpeningList);
      break;
    case DWG_AEC_TYPE_AECDbTextNote:
      AEC_DISPATCH (AECDbTextNote);
      break;
    case DWG_AEC_TYPE_AECDbVars:
      AEC_DISPATCH (AECDbVars);
      break;
    case DWG_AEC_TYPE_AECDbVarsArchBase:
      AEC_DISPATCH (AECDbVarsArchBase);
      break;
    case DWG_AEC_TYPE_AECDbVarsDwgSetup:
      AEC_DISPATCH (AECDbVarsDwgSetup);
      break;
    case DWG_AEC_TYPE_AECDbVarsMunich:
      AEC_DISPATCH (AECDbVarsMunich);
      break;
    case DWG_AEC_TYPE_AECDbVolumeLayoutTool:
      AEC_DISPATCH (AECDbVolumeLayoutTool);
      break;
    case DWG_AEC_TYPE_AECDbWall:
      AEC_DISPATCH (AECDbWall);
      break;
    case DWG_AEC_TYPE_AECDbWallModStyle:
      AEC_DISPATCH (AECDbWallModStyle);
      break;
    case DWG_AEC_TYPE_AECDbWallStyle:
      AEC_DISPATCH (AECDbWallStyle);
      break;
    case DWG_AEC_TYPE_AECDbWindow:
      AEC_DISPATCH (AECDbWindow);
      break;
    case DWG_AEC_TYPE_AECDbWindowAssembly:
      AEC_DISPATCH (AECDbWindowAssembly);
      break;
    case DWG_AEC_TYPE_AECDbWindowAssemblyStyle:
      AEC_DISPATCH (AECDbWindowAssemblyStyle);
      break;
    case DWG_AEC_TYPE_AECDbWindowStyle:
      AEC_DISPATCH (AECDbWindowStyle);
      break;
    case DWG_AEC_TYPE_AECDbZone:
      AEC_DISPATCH (AECDbZone);
      break;
    case DWG_AEC_TYPE_AECDbZoneDef:
      AEC_DISPATCH (AECDbZoneDef);
      break;
    case DWG_AEC_TYPE_AECDbZoneStyle:
      AEC_DISPATCH (AECDbZoneStyle);
      break;
    case DWG_AEC_TYPE_AECDimensionOverride:
      AEC_DISPATCH (AECDimensionOverride);
      break;
    case DWG_AEC_TYPE_AECDimensionOverrideData:
      AEC_DISPATCH (AECDimensionOverrideData);
      break;
    case DWG_AEC_TYPE_AECDimensionOverrideDataOffset:
      AEC_DISPATCH (AECDimensionOverrideDataOffset);
      break;
    case DWG_AEC_TYPE_AECDimensionOverrideDataTargetExtLinePositions:
      AEC_DISPATCH (AECDimensionOverrideDataTargetExtLinePositions);
      break;
    case DWG_AEC_TYPE_AECDimensionOverrideDataText:
      AEC_DISPATCH (AECDimensionOverrideDataText);
      break;
    case DWG_AEC_TYPE_AECDimensionOverrideDataVisibility:
      AEC_DISPATCH (AECDimensionOverrideDataVisibility);
      break;
    case DWG_AEC_TYPE_AECDimensionOverrideDimTarget:
      AEC_DISPATCH (AECDimensionOverrideDimTarget);
      break;
    case DWG_AEC_TYPE_AECDimensionOverrideExtLine:
      AEC_DISPATCH (AECDimensionOverrideExtLine);
      break;
    case DWG_AEC_TYPE_AECDimensionOverrideKeyDimTarget:
      AEC_DISPATCH (AECDimensionOverrideKeyDimTarget);
      break;
    case DWG_AEC_TYPE_AECDimensionOverrideKeyDimTargetComponents:
      AEC_DISPATCH (AECDimensionOverrideKeyDimTargetComponents);
      break;
    case DWG_AEC_TYPE_AECDimensionOverrideKeyExtensionLine:
      AEC_DISPATCH (AECDimensionOverrideKeyExtensionLine);
      break;
    case DWG_AEC_TYPE_AECDimensionOverrideKeyLogical:
      AEC_DISPATCH (AECDimensionOverrideKeyLogical);
      break;
    case DWG_AEC_TYPE_AECDimensionOverrideKeySegment:
      AEC_DISPATCH (AECDimensionOverrideKeySegment);
      break;
    case DWG_AEC_TYPE_AECDimensionOverrideKeySegmentAtIndex:
      AEC_DISPATCH (AECDimensionOverrideKeySegmentAtIndex);
      break;
    case DWG_AEC_TYPE_AECDimensionOverrideSegment:
      AEC_DISPATCH (AECDimensionOverrideSegment);
      break;
    case DWG_AEC_TYPE_AECDispComp:
      AEC_DISPATCH (AECDispComp);
      break;
    case DWG_AEC_TYPE_AECDispComp2dSection:
      AEC_DISPATCH (AECDispComp2dSection);
      break;
    case DWG_AEC_TYPE_AECDispCompEnt:
      AEC_DISPATCH (AECDispCompEnt);
      break;
    case DWG_AEC_TYPE_AECDispCompGaCustom:
      AEC_DISPATCH (AECDispCompGaCustom);
      break;
    case DWG_AEC_TYPE_AECDispCompHatch:
      AEC_DISPATCH (AECDispCompHatch);
      break;
    case DWG_AEC_TYPE_AECDisplayThemeCellFormat:
      AEC_DISPATCH (AECDisplayThemeCellFormat);
      break;
    case DWG_AEC_TYPE_AECDisplayThemeComponentBase:
      AEC_DISPATCH (AECDisplayThemeComponentBase);
      break;
    case DWG_AEC_TYPE_AECDisplayThemeRuleBase:
      AEC_DISPATCH (AECDisplayThemeRuleBase);
      break;
    case DWG_AEC_TYPE_AECDisplayThemeScheduleDataRule:
      AEC_DISPATCH (AECDisplayThemeScheduleDataRule);
      break;
    case DWG_AEC_TYPE_AECDoorMuntinsBlock:
      AEC_DISPATCH (AECDoorMuntinsBlock);
      break;
    case DWG_AEC_TYPE_AECEdgeJointConnection:
      AEC_DISPATCH (AECEdgeJointConnection);
      break;
    case DWG_AEC_TYPE_AECFormulaData:
      AEC_DISPATCH (AECFormulaData);
      break;
    case DWG_AEC_TYPE_AECFormulaDataProp:
      AEC_DISPATCH (AECFormulaDataProp);
      break;
    case DWG_AEC_TYPE_AECFormulaDataQuantity:
      AEC_DISPATCH (AECFormulaDataQuantity);
      break;
    case DWG_AEC_TYPE_AECFreeformSpaceSurface:
      AEC_DISPATCH (AECFreeformSpaceSurface);
      break;
    case DWG_AEC_TYPE_AECFreeformSpaceSurfaceComponent:
      AEC_DISPATCH (AECFreeformSpaceSurfaceComponent);
      break;
    case DWG_AEC_TYPE_AECFreeformSpaceSurfaceCurved:
      AEC_DISPATCH (AECFreeformSpaceSurfaceCurved);
      break;
    case DWG_AEC_TYPE_AECFreeformSpaceSurfaceCylinder:
      AEC_DISPATCH (AECFreeformSpaceSurfaceCylinder);
      break;
    case DWG_AEC_TYPE_AECFreeformSpaceSurfacePlane:
      AEC_DISPATCH (AECFreeformSpaceSurfacePlane);
      break;
    case DWG_AEC_TYPE_AECGaCleanup:
      AEC_DISPATCH (AECGaCleanup);
      break;
    case DWG_AEC_TYPE_AECGaCleanupButt:
      AEC_DISPATCH (AECGaCleanupButt);
      break;
    case DWG_AEC_TYPE_AECGaCleanupMitreDouble:
      AEC_DISPATCH (AECGaCleanupMitreDouble);
      break;
    case DWG_AEC_TYPE_AECGaCleanupMitreSingle:
      AEC_DISPATCH (AECGaCleanupMitreSingle);
      break;
    case DWG_AEC_TYPE_AECGaComponentSet:
      AEC_DISPATCH (AECGaComponentSet);
      break;
    case DWG_AEC_TYPE_AECGaCustomBlock:
      AEC_DISPATCH (AECGaCustomBlock);
      break;
    case DWG_AEC_TYPE_AECGaInterference:
      AEC_DISPATCH (AECGaInterference);
      break;
    case DWG_AEC_TYPE_AECGeCompCurve2d:
      AEC_DISPATCH (AECGeCompCurve2d);
      break;
    case DWG_AEC_TYPE_AECGeCompSegment:
      AEC_DISPATCH (AECGeCompSegment);
      break;
    case DWG_AEC_TYPE_AECGeCustomAssemblyDef:
      AEC_DISPATCH (AECGeCustomAssemblyDef);
      break;
    case DWG_AEC_TYPE_AECGeCustomGrid:
      AEC_DISPATCH (AECGeCustomGrid);
      break;
    case DWG_AEC_TYPE_AECGeCustomGridSegment:
      AEC_DISPATCH (AECGeCustomGridSegment);
      break;
    case DWG_AEC_TYPE_AECGeGridAssemblyDef:
      AEC_DISPATCH (AECGeGridAssemblyDef);
      break;
    case DWG_AEC_TYPE_AECGeGridUV:
      AEC_DISPATCH (AECGeGridUV);
      break;
    case DWG_AEC_TYPE_AECGeGridUVRadial:
      AEC_DISPATCH (AECGeGridUVRadial);
      break;
    case DWG_AEC_TYPE_AECGeGridUVRect:
      AEC_DISPATCH (AECGeGridUVRect);
      break;
    case DWG_AEC_TYPE_AECGeGridUVW:
      AEC_DISPATCH (AECGeGridUVW);
      break;
    case DWG_AEC_TYPE_AECGeGridUVWRect:
      AEC_DISPATCH (AECGeGridUVWRect);
      break;
    case DWG_AEC_TYPE_AECGeNestedGridDef:
      AEC_DISPATCH (AECGeNestedGridDef);
      break;
    case DWG_AEC_TYPE_AECGeNestedGridDivision:
      AEC_DISPATCH (AECGeNestedGridDivision);
      break;
    case DWG_AEC_TYPE_AECGeNestedGridDivisionByBaseHeights:
      AEC_DISPATCH (AECGeNestedGridDivisionByBaseHeights);
      break;
    case DWG_AEC_TYPE_AECGeNestedGridDivisionByRise:
      AEC_DISPATCH (AECGeNestedGridDivisionByRise);
      break;
    case DWG_AEC_TYPE_AECGeNestedGridDivisionDivideBy:
      AEC_DISPATCH (AECGeNestedGridDivisionDivideBy);
      break;
    case DWG_AEC_TYPE_AECGeNestedGridDivisionManual:
      AEC_DISPATCH (AECGeNestedGridDivisionManual);
      break;
    case DWG_AEC_TYPE_AECGeNestedGridDivisionManualEdgeDef:
      AEC_DISPATCH (AECGeNestedGridDivisionManualEdgeDef);
      break;
    case DWG_AEC_TYPE_AECGeNestedGridDivisionPline:
      AEC_DISPATCH (AECGeNestedGridDivisionPline);
      break;
    case DWG_AEC_TYPE_AECGeNestedGridDivisionRepeat:
      AEC_DISPATCH (AECGeNestedGridDivisionRepeat);
      break;
    case DWG_AEC_TYPE_AECGeNestedGridEdgeDef:
      AEC_DISPATCH (AECGeNestedGridEdgeDef);
      break;
    case DWG_AEC_TYPE_AECGeNestedGridInfillArch:
      AEC_DISPATCH (AECGeNestedGridInfillArch);
      break;
    case DWG_AEC_TYPE_AECGeNestedGridInfillDef:
      AEC_DISPATCH (AECGeNestedGridInfillDef);
      break;
    case DWG_AEC_TYPE_AECGeNestedGridSegment:
      AEC_DISPATCH (AECGeNestedGridSegment);
      break;
    case DWG_AEC_TYPE_AECGeNgCellAssignment:
      AEC_DISPATCH (AECGeNgCellAssignment);
      break;
    case DWG_AEC_TYPE_AECGeNgCellMergeData:
      AEC_DISPATCH (AECGeNgCellMergeData);
      break;
    case DWG_AEC_TYPE_AECGeNgCellOverride:
      AEC_DISPATCH (AECGeNgCellOverride);
      break;
    case DWG_AEC_TYPE_AECGeNgDivisionOverride:
      AEC_DISPATCH (AECGeNgDivisionOverride);
      break;
    case DWG_AEC_TYPE_AECGeNgEdgeAssignment:
      AEC_DISPATCH (AECGeNgEdgeAssignment);
      break;
    case DWG_AEC_TYPE_AECGeNgEdgeOverride:
      AEC_DISPATCH (AECGeNgEdgeOverride);
      break;
    case DWG_AEC_TYPE_AECGeNgEdgeProfileOverride:
      AEC_DISPATCH (AECGeNgEdgeProfileOverride);
      break;
    case DWG_AEC_TYPE_AECGePolyline2d:
      AEC_DISPATCH (AECGePolyline2d);
      break;
    case DWG_AEC_TYPE_AECGeProfile:
      AEC_DISPATCH (AECGeProfile);
      break;
    case DWG_AEC_TYPE_AECGeRing:
      AEC_DISPATCH (AECGeRing);
      break;
    case DWG_AEC_TYPE_AECGeRoofBody:
      AEC_DISPATCH (AECGeRoofBody);
      break;
    case DWG_AEC_TYPE_AECGeRoofFace:
      AEC_DISPATCH (AECGeRoofFace);
      break;
    case DWG_AEC_TYPE_AECGeRoofLine:
      AEC_DISPATCH (AECGeRoofLine);
      break;
    case DWG_AEC_TYPE_AECGeRoofProfile:
      AEC_DISPATCH (AECGeRoofProfile);
      break;
    case DWG_AEC_TYPE_AECGeRoofSegment:
      AEC_DISPATCH (AECGeRoofSegment);
      break;
    case DWG_AEC_TYPE_AECGeRoofSolution:
      AEC_DISPATCH (AECGeRoofSolution);
      break;
    case DWG_AEC_TYPE_AECGeSegment2d:
      AEC_DISPATCH (AECGeSegment2d);
      break;
    case DWG_AEC_TYPE_AECGeSlabEdge:
      AEC_DISPATCH (AECGeSlabEdge);
      break;
    case DWG_AEC_TYPE_AECGeSlabFace:
      AEC_DISPATCH (AECGeSlabFace);
      break;
    case DWG_AEC_TYPE_AECGeSlabLoop:
      AEC_DISPATCH (AECGeSlabLoop);
      break;
    case DWG_AEC_TYPE_AECGeometryVersionContainer:
      AEC_DISPATCH (AECGeometryVersionContainer);
      break;
    case DWG_AEC_TYPE_AECGraphicsStorage:
      AEC_DISPATCH (AECGraphicsStorage);
      break;
    case DWG_AEC_TYPE_AECGridAssemblyCell:
      AEC_DISPATCH (AECGridAssemblyCell);
      break;
    case DWG_AEC_TYPE_AECGridAssemblyEdge:
      AEC_DISPATCH (AECGridAssemblyEdge);
      break;
    case DWG_AEC_TYPE_AECImp2dSection:
      AEC_DISPATCH (AECImp2dSection);
      break;
    case DWG_AEC_TYPE_AECImp2dSectionStyle:
      AEC_DISPATCH (AECImp2dSectionStyle);
      break;
    case DWG_AEC_TYPE_AECImp2dSectionUnkSubObj:
      AEC_DISPATCH (AECImp2dSectionUnkSubObj);
      break;
    case DWG_AEC_TYPE_AECImpAnchor:
      AEC_DISPATCH (AECImpAnchor);
      break;
    case DWG_AEC_TYPE_AECImpAnchorBubToColumnGrid:
      AEC_DISPATCH (AECImpAnchorBubToColumnGrid);
      break;
    case DWG_AEC_TYPE_AECImpAnchorEntToCurve:
      AEC_DISPATCH (AECImpAnchorEntToCurve);
      break;
    case DWG_AEC_TYPE_AECImpAnchorEntToEnt:
      AEC_DISPATCH (AECImpAnchorEntToEnt);
      break;
    case DWG_AEC_TYPE_AECImpAnchorEntToGridAssembly:
      AEC_DISPATCH (AECImpAnchorEntToGridAssembly);
      break;
    case DWG_AEC_TYPE_AECImpAnchorEntToLayoutCell:
      AEC_DISPATCH (AECImpAnchorEntToLayoutCell);
      break;
    case DWG_AEC_TYPE_AECImpAnchorEntToLayoutNode:
      AEC_DISPATCH (AECImpAnchorEntToLayoutNode);
      break;
    case DWG_AEC_TYPE_AECImpAnchorEntToLayoutVolume:
      AEC_DISPATCH (AECImpAnchorEntToLayoutVolume);
      break;
    case DWG_AEC_TYPE_AECImpAnchorEntToSpaceBoundary:
      AEC_DISPATCH (AECImpAnchorEntToSpaceBoundary);
      break;
    case DWG_AEC_TYPE_AECImpAnchorEntToStairLanding:
      AEC_DISPATCH (AECImpAnchorEntToStairLanding);
      break;
    case DWG_AEC_TYPE_AECImpAnchorEntToWall:
      AEC_DISPATCH (AECImpAnchorEntToWall);
      break;
    case DWG_AEC_TYPE_AECImpAnchorExtendedTagToEnt:
      AEC_DISPATCH (AECImpAnchorExtendedTagToEnt);
      break;
    case DWG_AEC_TYPE_AECImpAnchorFreeRailingToStair:
      AEC_DISPATCH (AECImpAnchorFreeRailingToStair);
      break;
    case DWG_AEC_TYPE_AECImpAnchorLeadEntToNode:
      AEC_DISPATCH (AECImpAnchorLeadEntToNode);
      break;
    case DWG_AEC_TYPE_AECImpAnchorMVBToUCS:
      AEC_DISPATCH (AECImpAnchorMVBToUCS);
      break;
    case DWG_AEC_TYPE_AECImpAnchorOpeningBaseToWall:
      AEC_DISPATCH (AECImpAnchorOpeningBaseToWall);
      break;
    case DWG_AEC_TYPE_AECImpAnchorPointToEnt:
      AEC_DISPATCH (AECImpAnchorPointToEnt);
      break;
    case DWG_AEC_TYPE_AECImpAnchorRailing:
      AEC_DISPATCH (AECImpAnchorRailing);
      break;
    case DWG_AEC_TYPE_AECImpAnchorRailingToObjects:
      AEC_DISPATCH (AECImpAnchorRailingToObjects);
      break;
    case DWG_AEC_TYPE_AECImpAnchorRailingToStair:
      AEC_DISPATCH (AECImpAnchorRailingToStair);
      break;
    case DWG_AEC_TYPE_AECImpAnchorTagToEnt:
      AEC_DISPATCH (AECImpAnchorTagToEnt);
      break;
    case DWG_AEC_TYPE_AECImpAnchorToNRef:
      AEC_DISPATCH (AECImpAnchorToNRef);
      break;
    case DWG_AEC_TYPE_AECImpAnchorToRef:
      AEC_DISPATCH (AECImpAnchorToRef);
      break;
    case DWG_AEC_TYPE_AECImpAnchorWinAssemblyToWall:
      AEC_DISPATCH (AECImpAnchorWinAssemblyToWall);
      break;
    case DWG_AEC_TYPE_AECImpArea:
      AEC_DISPATCH (AECImpArea);
      break;
    case DWG_AEC_TYPE_AECImpAreaGroup:
      AEC_DISPATCH (AECImpAreaGroup);
      break;
    case DWG_AEC_TYPE_AECImpAreaGroupDef:
      AEC_DISPATCH (AECImpAreaGroupDef);
      break;
    case DWG_AEC_TYPE_AECImpAreaGroupDefNode:
      AEC_DISPATCH (AECImpAreaGroupDefNode);
      break;
    case DWG_AEC_TYPE_AECImpAreaGroupStyle:
      AEC_DISPATCH (AECImpAreaGroupStyle);
      break;
    case DWG_AEC_TYPE_AECImpAreaModifier:
      AEC_DISPATCH (AECImpAreaModifier);
      break;
    case DWG_AEC_TYPE_AECImpAreaProposalNames:
      AEC_DISPATCH (AECImpAreaProposalNames);
      break;
    case DWG_AEC_TYPE_AECImpAreaStyle:
      AEC_DISPATCH (AECImpAreaStyle);
      break;
    case DWG_AEC_TYPE_AECImpArray:
      AEC_DISPATCH (AECImpArray);
      break;
    case DWG_AEC_TYPE_AECImpAssociativeDimensionChain:
      AEC_DISPATCH (AECImpAssociativeDimensionChain);
      break;
    case DWG_AEC_TYPE_AECImpBlockRef:
      AEC_DISPATCH (AECImpBlockRef);
      break;
    case DWG_AEC_TYPE_AECImpBlockRefPathDictRec:
      AEC_DISPATCH (AECImpBlockRefPathDictRec);
      break;
    case DWG_AEC_TYPE_AECImpBody:
      AEC_DISPATCH (AECImpBody);
      break;
    case DWG_AEC_TYPE_AECImpCamera:
      AEC_DISPATCH (AECImpCamera);
      break;
    case DWG_AEC_TYPE_AECImpCellLayoutTool:
      AEC_DISPATCH (AECImpCellLayoutTool);
      break;
    case DWG_AEC_TYPE_AECImpClassificationDef:
      AEC_DISPATCH (AECImpClassificationDef);
      break;
    case DWG_AEC_TYPE_AECImpClassificationSystemDef:
      AEC_DISPATCH (AECImpClassificationSystemDef);
      break;
    case DWG_AEC_TYPE_AECImpCleanupGroupDef:
      AEC_DISPATCH (AECImpCleanupGroupDef);
      break;
    case DWG_AEC_TYPE_AECImpClipVol:
      AEC_DISPATCH (AECImpClipVol);
      break;
    case DWG_AEC_TYPE_AECImpClipVolRes:
      AEC_DISPATCH (AECImpClipVolRes);
      break;
    case DWG_AEC_TYPE_AECImpCurtainWallLayout:
      AEC_DISPATCH (AECImpCurtainWallLayout);
      break;
    case DWG_AEC_TYPE_AECImpCurtainWallLayoutStyle:
      AEC_DISPATCH (AECImpCurtainWallLayoutStyle);
      break;
    case DWG_AEC_TYPE_AECImpCurtainWallUnit:
      AEC_DISPATCH (AECImpCurtainWallUnit);
      break;
    case DWG_AEC_TYPE_AECImpCurtainWallUnitStyle:
      AEC_DISPATCH (AECImpCurtainWallUnitStyle);
      break;
    case DWG_AEC_TYPE_AECImpDcContent:
      AEC_DISPATCH (AECImpDcContent);
      break;
    case DWG_AEC_TYPE_AECImpDictRecord:
      AEC_DISPATCH (AECImpDictRecord);
      break;
    case DWG_AEC_TYPE_AECImpDimensionChain:
      AEC_DISPATCH (AECImpDimensionChain);
      break;
    case DWG_AEC_TYPE_AECImpDimensionGroup:
      AEC_DISPATCH (AECImpDimensionGroup);
      break;
    case DWG_AEC_TYPE_AECImpDimensionStyle:
      AEC_DISPATCH (AECImpDimensionStyle);
      break;
    case DWG_AEC_TYPE_AECImpDispRepConfig:
      AEC_DISPATCH (AECImpDispRepConfig);
      break;
    case DWG_AEC_TYPE_AECImpDispRepSet:
      AEC_DISPATCH (AECImpDispRepSet);
      break;
    case DWG_AEC_TYPE_AECImpDisplayTheme:
      AEC_DISPATCH (AECImpDisplayTheme);
      break;
    case DWG_AEC_TYPE_AECImpDisplayThemeStyle:
      AEC_DISPATCH (AECImpDisplayThemeStyle);
      break;
    case DWG_AEC_TYPE_AECImpDoor:
      AEC_DISPATCH (AECImpDoor);
      break;
    case DWG_AEC_TYPE_AECImpDoorStyle:
      AEC_DISPATCH (AECImpDoorStyle);
      break;
    case DWG_AEC_TYPE_AECImpEndcapStyle:
      AEC_DISPATCH (AECImpEndcapStyle);
      break;
    case DWG_AEC_TYPE_AECImpEnt:
      AEC_DISPATCH (AECImpEnt);
      break;
    case DWG_AEC_TYPE_AECImpEntRef:
      AEC_DISPATCH (AECImpEntRef);
      break;
    case DWG_AEC_TYPE_AECImpGeo:
      AEC_DISPATCH (AECImpGeo);
      break;
    case DWG_AEC_TYPE_AECImpGridAssembly:
      AEC_DISPATCH (AECImpGridAssembly);
      break;
    case DWG_AEC_TYPE_AECImpGridAssemblyStyle:
      AEC_DISPATCH (AECImpGridAssemblyStyle);
      break;
    case DWG_AEC_TYPE_AECImpLayerKeyStyle:
      AEC_DISPATCH (AECImpLayerKeyStyle);
      break;
    case DWG_AEC_TYPE_AECImpLayoutCurve:
      AEC_DISPATCH (AECImpLayoutCurve);
      break;
    case DWG_AEC_TYPE_AECImpLayoutGrid2d:
      AEC_DISPATCH (AECImpLayoutGrid2d);
      break;
    case DWG_AEC_TYPE_AECImpLayoutGrid3d:
      AEC_DISPATCH (AECImpLayoutGrid3d);
      break;
    case DWG_AEC_TYPE_AECImpLayoutTool:
      AEC_DISPATCH (AECImpLayoutTool);
      break;
    case DWG_AEC_TYPE_AECImpListDefinition:
      AEC_DISPATCH (AECImpListDefinition);
      break;
    case DWG_AEC_TYPE_AECImpMaskBlockDef:
      AEC_DISPATCH (AECImpMaskBlockDef);
      break;
    case DWG_AEC_TYPE_AECImpMaskBlockRef:
      AEC_DISPATCH (AECImpMaskBlockRef);
      break;
    case DWG_AEC_TYPE_AECImpMassElem:
      AEC_DISPATCH (AECImpMassElem);
      break;
    case DWG_AEC_TYPE_AECImpMassElemArch:
      AEC_DISPATCH (AECImpMassElemArch);
      break;
    case DWG_AEC_TYPE_AECImpMassElemBRep:
      AEC_DISPATCH (AECImpMassElemBRep);
      break;
    case DWG_AEC_TYPE_AECImpMassElemBarrelVault:
      AEC_DISPATCH (AECImpMassElemBarrelVault);
      break;
    case DWG_AEC_TYPE_AECImpMassElemBox:
      AEC_DISPATCH (AECImpMassElemBox);
      break;
    case DWG_AEC_TYPE_AECImpMassElemCone:
      AEC_DISPATCH (AECImpMassElemCone);
      break;
    case DWG_AEC_TYPE_AECImpMassElemCylinder:
      AEC_DISPATCH (AECImpMassElemCylinder);
      break;
    case DWG_AEC_TYPE_AECImpMassElemDome:
      AEC_DISPATCH (AECImpMassElemDome);
      break;
    case DWG_AEC_TYPE_AECImpMassElemDoric:
      AEC_DISPATCH (AECImpMassElemDoric);
      break;
    case DWG_AEC_TYPE_AECImpMassElemExtrusion:
      AEC_DISPATCH (AECImpMassElemExtrusion);
      break;
    case DWG_AEC_TYPE_AECImpMassElemGable:
      AEC_DISPATCH (AECImpMassElemGable);
      break;
    case DWG_AEC_TYPE_AECImpMassElemIsoc:
      AEC_DISPATCH (AECImpMassElemIsoc);
      break;
    case DWG_AEC_TYPE_AECImpMassElemPyramid:
      AEC_DISPATCH (AECImpMassElemPyramid);
      break;
    case DWG_AEC_TYPE_AECImpMassElemRevolution:
      AEC_DISPATCH (AECImpMassElemRevolution);
      break;
    case DWG_AEC_TYPE_AECImpMassElemRightTriangle:
      AEC_DISPATCH (AECImpMassElemRightTriangle);
      break;
    case DWG_AEC_TYPE_AECImpMassElemSphere:
      AEC_DISPATCH (AECImpMassElemSphere);
      break;
    case DWG_AEC_TYPE_AECImpMassElemStyle:
      AEC_DISPATCH (AECImpMassElemStyle);
      break;
    case DWG_AEC_TYPE_AECImpMassGroup:
      AEC_DISPATCH (AECImpMassGroup);
      break;
    case DWG_AEC_TYPE_AECImpMaterialDef:
      AEC_DISPATCH (AECImpMaterialDef);
      break;
    case DWG_AEC_TYPE_AECImpMvBlockDef:
      AEC_DISPATCH (AECImpMvBlockDef);
      break;
    case DWG_AEC_TYPE_AECImpMvBlockRef:
      AEC_DISPATCH (AECImpMvBlockRef);
      break;
    case DWG_AEC_TYPE_AECImpObj:
      AEC_DISPATCH (AECImpObj);
      break;
    case DWG_AEC_TYPE_AECImpOpenFiller:
      AEC_DISPATCH (AECImpOpenFiller);
      break;
    case DWG_AEC_TYPE_AECImpOpening:
      AEC_DISPATCH (AECImpOpening);
      break;
    case DWG_AEC_TYPE_AECImpOpeningBase:
      AEC_DISPATCH (AECImpOpeningBase);
      break;
    case DWG_AEC_TYPE_AECImpOpeningEndcapStyle:
      AEC_DISPATCH (AECImpOpeningEndcapStyle);
      break;
    case DWG_AEC_TYPE_AECImpPoint:
      AEC_DISPATCH (AECImpPoint);
      break;
    case DWG_AEC_TYPE_AECImpPolygon:
      AEC_DISPATCH (AECImpPolygon);
      break;
    case DWG_AEC_TYPE_AECImpPolygonStyle:
      AEC_DISPATCH (AECImpPolygonStyle);
      break;
    case DWG_AEC_TYPE_AECImpProfileDef:
      AEC_DISPATCH (AECImpProfileDef);
      break;
    case DWG_AEC_TYPE_AECImpPropSetOverrideContainer:
      AEC_DISPATCH (AECImpPropSetOverrideContainer);
      break;
    case DWG_AEC_TYPE_AECImpPropertySet:
      AEC_DISPATCH (AECImpPropertySet);
      break;
    case DWG_AEC_TYPE_AECImpPropertySetDef:
      AEC_DISPATCH (AECImpPropertySetDef);
      break;
    case DWG_AEC_TYPE_AECImpRail:
      AEC_DISPATCH (AECImpRail);
      break;
    case DWG_AEC_TYPE_AECImpRailing:
      AEC_DISPATCH (AECImpRailing);
      break;
    case DWG_AEC_TYPE_AECImpRailingPostDef:
      AEC_DISPATCH (AECImpRailingPostDef);
      break;
    case DWG_AEC_TYPE_AECImpRailingStyle:
      AEC_DISPATCH (AECImpRailingStyle);
      break;
    case DWG_AEC_TYPE_AECImpRailingVerticalCompMassing:
      AEC_DISPATCH (AECImpRailingVerticalCompMassing);
      break;
    case DWG_AEC_TYPE_AECImpRailingVerticalComponent:
      AEC_DISPATCH (AECImpRailingVerticalComponent);
      break;
    case DWG_AEC_TYPE_AECImpRoof:
      AEC_DISPATCH (AECImpRoof);
      break;
    case DWG_AEC_TYPE_AECImpScheduleDataFormat:
      AEC_DISPATCH (AECImpScheduleDataFormat);
      break;
    case DWG_AEC_TYPE_AECImpScheduleTable:
      AEC_DISPATCH (AECImpScheduleTable);
      break;
    case DWG_AEC_TYPE_AECImpScheduleTableStyle:
      AEC_DISPATCH (AECImpScheduleTableStyle);
      break;
    case DWG_AEC_TYPE_AECImpSlab:
      AEC_DISPATCH (AECImpSlab);
      break;
    case DWG_AEC_TYPE_AECImpSlabEdgeStyle:
      AEC_DISPATCH (AECImpSlabEdgeStyle);
      break;
    case DWG_AEC_TYPE_AECImpSlabStyle:
      AEC_DISPATCH (AECImpSlabStyle);
      break;
    case DWG_AEC_TYPE_AECImpSlice:
      AEC_DISPATCH (AECImpSlice);
      break;
    case DWG_AEC_TYPE_AECImpSpace:
      AEC_DISPATCH (AECImpSpace);
      break;
    case DWG_AEC_TYPE_AECImpSpace2d:
      AEC_DISPATCH (AECImpSpace2d);
      break;
    case DWG_AEC_TYPE_AECImpSpaceBoundary:
      AEC_DISPATCH (AECImpSpaceBoundary);
      break;
    case DWG_AEC_TYPE_AECImpSpaceExtrusion:
      AEC_DISPATCH (AECImpSpaceExtrusion);
      break;
    case DWG_AEC_TYPE_AECImpSpaceFreeform:
      AEC_DISPATCH (AECImpSpaceFreeform);
      break;
    case DWG_AEC_TYPE_AECImpSpaceModifier:
      AEC_DISPATCH (AECImpSpaceModifier);
      break;
    case DWG_AEC_TYPE_AECImpSpaceProfileBased:
      AEC_DISPATCH (AECImpSpaceProfileBased);
      break;
    case DWG_AEC_TYPE_AECImpSpaceStyle:
      AEC_DISPATCH (AECImpSpaceStyle);
      break;
    case DWG_AEC_TYPE_AECImpStair:
      AEC_DISPATCH (AECImpStair);
      break;
    case DWG_AEC_TYPE_AECImpStairCalculatorData:
      AEC_DISPATCH (AECImpStairCalculatorData);
      break;
    case DWG_AEC_TYPE_AECImpStairCalculatorLimits:
      AEC_DISPATCH (AECImpStairCalculatorLimits);
      break;
    case DWG_AEC_TYPE_AECImpStairComponent:
      AEC_DISPATCH (AECImpStairComponent);
      break;
    case DWG_AEC_TYPE_AECImpStairCustomComponent:
      AEC_DISPATCH (AECImpStairCustomComponent);
      break;
    case DWG_AEC_TYPE_AECImpStairFlight:
      AEC_DISPATCH (AECImpStairFlight);
      break;
    case DWG_AEC_TYPE_AECImpStairFlightArc:
      AEC_DISPATCH (AECImpStairFlightArc);
      break;
    case DWG_AEC_TYPE_AECImpStairFlightLinear:
      AEC_DISPATCH (AECImpStairFlightLinear);
      break;
    case DWG_AEC_TYPE_AECImpStairStyle:
      AEC_DISPATCH (AECImpStairStyle);
      break;
    case DWG_AEC_TYPE_AECImpStairTurn:
      AEC_DISPATCH (AECImpStairTurn);
      break;
    case DWG_AEC_TYPE_AECImpStdSizeOpeningList:
      AEC_DISPATCH (AECImpStdSizeOpeningList);
      break;
    case DWG_AEC_TYPE_AECImpTree:
      AEC_DISPATCH (AECImpTree);
      break;
    case DWG_AEC_TYPE_AECImpVolumeLayoutTool:
      AEC_DISPATCH (AECImpVolumeLayoutTool);
      break;
    case DWG_AEC_TYPE_AECImpWall:
      AEC_DISPATCH (AECImpWall);
      break;
    case DWG_AEC_TYPE_AECImpWallArc:
      AEC_DISPATCH (AECImpWallArc);
      break;
    case DWG_AEC_TYPE_AECImpWallLinear:
      AEC_DISPATCH (AECImpWallLinear);
      break;
    case DWG_AEC_TYPE_AECImpWallModStyle:
      AEC_DISPATCH (AECImpWallModStyle);
      break;
    case DWG_AEC_TYPE_AECImpWallStyle:
      AEC_DISPATCH (AECImpWallStyle);
      break;
    case DWG_AEC_TYPE_AECImpWindow:
      AEC_DISPATCH (AECImpWindow);
      break;
    case DWG_AEC_TYPE_AECImpWindowAssembly:
      AEC_DISPATCH (AECImpWindowAssembly);
      break;
    case DWG_AEC_TYPE_AECImpWindowAssemblyStyle:
      AEC_DISPATCH (AECImpWindowAssemblyStyle);
      break;
    case DWG_AEC_TYPE_AECImpWindowStyle:
      AEC_DISPATCH (AECImpWindowStyle);
      break;
    case DWG_AEC_TYPE_AECImpZone:
      AEC_DISPATCH (AECImpZone);
      break;
    case DWG_AEC_TYPE_AECImpZoneDef:
      AEC_DISPATCH (AECImpZoneDef);
      break;
    case DWG_AEC_TYPE_AECImpZoneDefNode:
      AEC_DISPATCH (AECImpZoneDefNode);
      break;
    case DWG_AEC_TYPE_AECImpZoneStyle:
      AEC_DISPATCH (AECImpZoneStyle);
      break;
    case DWG_AEC_TYPE_AECIndexSpecifier:
      AEC_DISPATCH (AECIndexSpecifier);
      break;
    case DWG_AEC_TYPE_AECIndexSpecifierBoundaryEdge:
      AEC_DISPATCH (AECIndexSpecifierBoundaryEdge);
      break;
    case DWG_AEC_TYPE_AECIndexSpecifierExplicit:
      AEC_DISPATCH (AECIndexSpecifierExplicit);
      break;
    case DWG_AEC_TYPE_AECIndexSpecifierLocation:
      AEC_DISPATCH (AECIndexSpecifierLocation);
      break;
    case DWG_AEC_TYPE_AECInstanceBasedValue:
      AEC_DISPATCH (AECInstanceBasedValue);
      break;
    case DWG_AEC_TYPE_AECInterferenceEntityData:
      AEC_DISPATCH (AECInterferenceEntityData);
      break;
    case DWG_AEC_TYPE_AECInterferenceEntityProfileData:
      AEC_DISPATCH (AECInterferenceEntityProfileData);
      break;
    case DWG_AEC_TYPE_AECLayerKeyDefinition:
      AEC_DISPATCH (AECLayerKeyDefinition);
      break;
    case DWG_AEC_TYPE_AECLayoutCell:
      AEC_DISPATCH (AECLayoutCell);
      break;
    case DWG_AEC_TYPE_AECLayoutCurveNode:
      AEC_DISPATCH (AECLayoutCurveNode);
      break;
    case DWG_AEC_TYPE_AECLayoutGrid2dCell:
      AEC_DISPATCH (AECLayoutGrid2dCell);
      break;
    case DWG_AEC_TYPE_AECLayoutGrid2dNode:
      AEC_DISPATCH (AECLayoutGrid2dNode);
      break;
    case DWG_AEC_TYPE_AECLayoutGrid3dCell:
      AEC_DISPATCH (AECLayoutGrid3dCell);
      break;
    case DWG_AEC_TYPE_AECLayoutGrid3dNode:
      AEC_DISPATCH (AECLayoutGrid3dNode);
      break;
    case DWG_AEC_TYPE_AECLayoutGrid3dVolume:
      AEC_DISPATCH (AECLayoutGrid3dVolume);
      break;
    case DWG_AEC_TYPE_AECLayoutNode:
      AEC_DISPATCH (AECLayoutNode);
      break;
    case DWG_AEC_TYPE_AECLayoutVolume:
      AEC_DISPATCH (AECLayoutVolume);
      break;
    case DWG_AEC_TYPE_AECLineWorkComponent:
      AEC_DISPATCH (AECLineWorkComponent);
      break;
    case DWG_AEC_TYPE_AECLineWorkRule:
      AEC_DISPATCH (AECLineWorkRule);
      break;
    case DWG_AEC_TYPE_AECMuntinsBlock:
      AEC_DISPATCH (AECMuntinsBlock);
      break;
    case DWG_AEC_TYPE_AECMvBlockAttribute:
      AEC_DISPATCH (AECMvBlockAttribute);
      break;
    case DWG_AEC_TYPE_AECMvBlockDispRepDef:
      AEC_DISPATCH (AECMvBlockDispRepDef);
      break;
    case DWG_AEC_TYPE_AECMvBlockViewDefinition:
      AEC_DISPATCH (AECMvBlockViewDefinition);
      break;
    case DWG_AEC_TYPE_AECMvBlockViewInstance:
      AEC_DISPATCH (AECMvBlockViewInstance);
      break;
    case DWG_AEC_TYPE_AECOverride:
      AEC_DISPATCH (AECOverride);
      break;
    case DWG_AEC_TYPE_AECOverrideCalculationModifier:
      AEC_DISPATCH (AECOverrideCalculationModifier);
      break;
    case DWG_AEC_TYPE_AECOverrideCanBoundSpaces:
      AEC_DISPATCH (AECOverrideCanBoundSpaces);
      break;
    case DWG_AEC_TYPE_AECOverrideDispProps:
      AEC_DISPATCH (AECOverrideDispProps);
      break;
    case DWG_AEC_TYPE_AECOverrideHatchAlignment:
      AEC_DISPATCH (AECOverrideHatchAlignment);
      break;
    case DWG_AEC_TYPE_AECOverrideMask:
      AEC_DISPATCH (AECOverrideMask);
      break;
    case DWG_AEC_TYPE_AECOverrideMaterialAssignment:
      AEC_DISPATCH (AECOverrideMaterialAssignment);
      break;
    case DWG_AEC_TYPE_AECOverrideScheduleDataLocation:
      AEC_DISPATCH (AECOverrideScheduleDataLocation);
      break;
    case DWG_AEC_TYPE_AECProperty:
      AEC_DISPATCH (AECProperty);
      break;
    case DWG_AEC_TYPE_AECPropertyDef:
      AEC_DISPATCH (AECPropertyDef);
      break;
    case DWG_AEC_TYPE_AECPropertyDefAnchor:
      AEC_DISPATCH (AECPropertyDefAnchor);
      break;
    case DWG_AEC_TYPE_AECPropertyDefClassification:
      AEC_DISPATCH (AECPropertyDefClassification);
      break;
    case DWG_AEC_TYPE_AECPropertyDefFormula:
      AEC_DISPATCH (AECPropertyDefFormula);
      break;
    case DWG_AEC_TYPE_AECPropertyDefGraphic:
      AEC_DISPATCH (AECPropertyDefGraphic);
      break;
    case DWG_AEC_TYPE_AECPropertyDefLocation:
      AEC_DISPATCH (AECPropertyDefLocation);
      break;
    case DWG_AEC_TYPE_AECPropertyDefMaterial:
      AEC_DISPATCH (AECPropertyDefMaterial);
      break;
    case DWG_AEC_TYPE_AECPropertyDefProject:
      AEC_DISPATCH (AECPropertyDefProject);
      break;
    case DWG_AEC_TYPE_AECRailing:
      AEC_DISPATCH (AECRailing);
      break;
    case DWG_AEC_TYPE_AECRailingHeightInfo:
      AEC_DISPATCH (AECRailingHeightInfo);
      break;
    case DWG_AEC_TYPE_AECRailingLowerProfile:
      AEC_DISPATCH (AECRailingLowerProfile);
      break;
    case DWG_AEC_TYPE_AECRailingPost:
      AEC_DISPATCH (AECRailingPost);
      break;
    case DWG_AEC_TYPE_AECRailingVerticalComponent:
      AEC_DISPATCH (AECRailingVerticalComponent);
      break;
    case DWG_AEC_TYPE_AECRoofComp:
      AEC_DISPATCH (AECRoofComp);
      break;
    case DWG_AEC_TYPE_AECSDbDispPropsMember:
      AEC_DISPATCH (AECSDbDispPropsMember);
      break;
    case DWG_AEC_TYPE_AECSDbDispPropsMemberLogical:
      AEC_DISPATCH (AECSDbDispPropsMemberLogical);
      break;
    case DWG_AEC_TYPE_AECSDbDispPropsMemberPlan:
      AEC_DISPATCH (AECSDbDispPropsMemberPlan);
      break;
    case DWG_AEC_TYPE_AECSDbDispPropsMemberPlanSketch:
      AEC_DISPATCH (AECSDbDispPropsMemberPlanSketch);
      break;
    case DWG_AEC_TYPE_AECSDbDispPropsMemberProjected:
      AEC_DISPATCH (AECSDbDispPropsMemberProjected);
      break;
    case DWG_AEC_TYPE_AECSDbDispRepMember:
      AEC_DISPATCH (AECSDbDispRepMember);
      break;
    case DWG_AEC_TYPE_AECSDbDispRepMemberElevationDesign:
      AEC_DISPATCH (AECSDbDispRepMemberElevationDesign);
      break;
    case DWG_AEC_TYPE_AECSDbDispRepMemberElevationDetail:
      AEC_DISPATCH (AECSDbDispRepMemberElevationDetail);
      break;
    case DWG_AEC_TYPE_AECSDbDispRepMemberLogical:
      AEC_DISPATCH (AECSDbDispRepMemberLogical);
      break;
    case DWG_AEC_TYPE_AECSDbDispRepMemberModel:
      AEC_DISPATCH (AECSDbDispRepMemberModel);
      break;
    case DWG_AEC_TYPE_AECSDbDispRepMemberModelDesign:
      AEC_DISPATCH (AECSDbDispRepMemberModelDesign);
      break;
    case DWG_AEC_TYPE_AECSDbDispRepMemberModelDetail:
      AEC_DISPATCH (AECSDbDispRepMemberModelDetail);
      break;
    case DWG_AEC_TYPE_AECSDbDispRepMemberPlan:
      AEC_DISPATCH (AECSDbDispRepMemberPlan);
      break;
    case DWG_AEC_TYPE_AECSDbDispRepMemberPlan100:
      AEC_DISPATCH (AECSDbDispRepMemberPlan100);
      break;
    case DWG_AEC_TYPE_AECSDbDispRepMemberPlan50:
      AEC_DISPATCH (AECSDbDispRepMemberPlan50);
      break;
    case DWG_AEC_TYPE_AECSDbDispRepMemberPlanDesign:
      AEC_DISPATCH (AECSDbDispRepMemberPlanDesign);
      break;
    case DWG_AEC_TYPE_AECSDbDispRepMemberPlanDetail:
      AEC_DISPATCH (AECSDbDispRepMemberPlanDetail);
      break;
    case DWG_AEC_TYPE_AECSDbDispRepMemberPlanSketch:
      AEC_DISPATCH (AECSDbDispRepMemberPlanSketch);
      break;
    case DWG_AEC_TYPE_AECSDbDispRepMemberProjected:
      AEC_DISPATCH (AECSDbDispRepMemberProjected);
      break;
    case DWG_AEC_TYPE_AECSDbMember:
      AEC_DISPATCH (AECSDbMember);
      break;
    case DWG_AEC_TYPE_AECSDbMemberNodeShape:
      AEC_DISPATCH (AECSDbMemberNodeShape);
      break;
    case DWG_AEC_TYPE_AECSDbMemberStyle:
      AEC_DISPATCH (AECSDbMemberStyle);
      break;
    case DWG_AEC_TYPE_AECSDbVarsStructureBase:
      AEC_DISPATCH (AECSDbVarsStructureBase);
      break;
    case DWG_AEC_TYPE_AECSImpMember:
      AEC_DISPATCH (AECSImpMember);
      break;
    case DWG_AEC_TYPE_AECSImpMemberNodeShape:
      AEC_DISPATCH (AECSImpMemberNodeShape);
      break;
    case DWG_AEC_TYPE_AECSImpMemberStyle:
      AEC_DISPATCH (AECSImpMemberStyle);
      break;
    case DWG_AEC_TYPE_AECSMemberBodyModifier:
      AEC_DISPATCH (AECSMemberBodyModifier);
      break;
    case DWG_AEC_TYPE_AECSMemberComponent:
      AEC_DISPATCH (AECSMemberComponent);
      break;
    case DWG_AEC_TYPE_AECSMemberInterference:
      AEC_DISPATCH (AECSMemberInterference);
      break;
    case DWG_AEC_TYPE_AECSMemberNodeComponent:
      AEC_DISPATCH (AECSMemberNodeComponent);
      break;
    case DWG_AEC_TYPE_AECSMemberNodeId:
      AEC_DISPATCH (AECSMemberNodeId);
      break;
    case DWG_AEC_TYPE_AECSMemberNodeShapeDef:
      AEC_DISPATCH (AECSMemberNodeShapeDef);
      break;
    case DWG_AEC_TYPE_AECSTrimPlane:
      AEC_DISPATCH (AECSTrimPlane);
      break;
    case DWG_AEC_TYPE_AECScheduleTableCellFormat:
      AEC_DISPATCH (AECScheduleTableCellFormat);
      break;
    case DWG_AEC_TYPE_AECScheduleTableCellFormatOverride:
      AEC_DISPATCH (AECScheduleTableCellFormatOverride);
      break;
    case DWG_AEC_TYPE_AECScheduleTableSorting:
      AEC_DISPATCH (AECScheduleTableSorting);
      break;
    case DWG_AEC_TYPE_AECScheduleTableStyleColumn:
      AEC_DISPATCH (AECScheduleTableStyleColumn);
      break;
    case DWG_AEC_TYPE_AECScheduleTableStyleHeaderNode:
      AEC_DISPATCH (AECScheduleTableStyleHeaderNode);
      break;
    case DWG_AEC_TYPE_AECScheduleTableStyleHeaderTree:
      AEC_DISPATCH (AECScheduleTableStyleHeaderTree);
      break;
    case DWG_AEC_TYPE_AECScheduleTableStyleHeaderTreeNode:
      AEC_DISPATCH (AECScheduleTableStyleHeaderTreeNode);
      break;
    case DWG_AEC_TYPE_AECSectionSegment:
      AEC_DISPATCH (AECSectionSegment);
      break;
    case DWG_AEC_TYPE_AECSectionVertex:
      AEC_DISPATCH (AECSectionVertex);
      break;
    case DWG_AEC_TYPE_AECSlabCustomGeometry:
      AEC_DISPATCH (AECSlabCustomGeometry);
      break;
    case DWG_AEC_TYPE_AECSlabCustomGeometryBody:
      AEC_DISPATCH (AECSlabCustomGeometryBody);
      break;
    case DWG_AEC_TYPE_AECSlabInterference:
      AEC_DISPATCH (AECSlabInterference);
      break;
    case DWG_AEC_TYPE_AECSlabStyleComp:
      AEC_DISPATCH (AECSlabStyleComp);
      break;
    case DWG_AEC_TYPE_AECSlabStyleCompInstanceBasedValue:
      AEC_DISPATCH (AECSlabStyleCompInstanceBasedValue);
      break;
    case DWG_AEC_TYPE_AECSlabStyleCompPos:
      AEC_DISPATCH (AECSlabStyleCompPos);
      break;
    case DWG_AEC_TYPE_AECSpaceEdge:
      AEC_DISPATCH (AECSpaceEdge);
      break;
    case DWG_AEC_TYPE_AECSpaceGraph:
      AEC_DISPATCH (AECSpaceGraph);
      break;
    case DWG_AEC_TYPE_AECSpaceJoint:
      AEC_DISPATCH (AECSpaceJoint);
      break;
    case DWG_AEC_TYPE_AECSpaceObject:
      AEC_DISPATCH (AECSpaceObject);
      break;
    case DWG_AEC_TYPE_AECSpaceOverrideCalculationModifier:
      AEC_DISPATCH (AECSpaceOverrideCalculationModifier);
      break;
    case DWG_AEC_TYPE_AECSpaceSurface:
      AEC_DISPATCH (AECSpaceSurface);
      break;
    case DWG_AEC_TYPE_AECSpaceSurfaceComponent:
      AEC_DISPATCH (AECSpaceSurfaceComponent);
      break;
    case DWG_AEC_TYPE_AECSpaceSurfaceData:
      AEC_DISPATCH (AECSpaceSurfaceData);
      break;
    case DWG_AEC_TYPE_AECStairBodyModifier:
      AEC_DISPATCH (AECStairBodyModifier);
      break;
    case DWG_AEC_TYPE_AECStairCalculatorData:
      AEC_DISPATCH (AECStairCalculatorData);
      break;
    case DWG_AEC_TYPE_AECStairCalculatorLimits:
      AEC_DISPATCH (AECStairCalculatorLimits);
      break;
    case DWG_AEC_TYPE_AECStairCompDef:
      AEC_DISPATCH (AECStairCompDef);
      break;
    case DWG_AEC_TYPE_AECStairComponent:
      AEC_DISPATCH (AECStairComponent);
      break;
    case DWG_AEC_TYPE_AECStairCreator:
      AEC_DISPATCH (AECStairCreator);
      break;
    case DWG_AEC_TYPE_AECStairCreatorCustom:
      AEC_DISPATCH (AECStairCreatorCustom);
      break;
    case DWG_AEC_TYPE_AECStairCreatorMultiLanding:
      AEC_DISPATCH (AECStairCreatorMultiLanding);
      break;
    case DWG_AEC_TYPE_AECStairCreatorSpiral:
      AEC_DISPATCH (AECStairCreatorSpiral);
      break;
    case DWG_AEC_TYPE_AECStairCreatorUShaped:
      AEC_DISPATCH (AECStairCreatorUShaped);
      break;
    case DWG_AEC_TYPE_AECStairCustomComponent:
      AEC_DISPATCH (AECStairCustomComponent);
      break;
    case DWG_AEC_TYPE_AECStairCustomTreadDef:
      AEC_DISPATCH (AECStairCustomTreadDef);
      break;
    case DWG_AEC_TYPE_AECStairFlight:
      AEC_DISPATCH (AECStairFlight);
      break;
    case DWG_AEC_TYPE_AECStairFlightSpan:
      AEC_DISPATCH (AECStairFlightSpan);
      break;
    case DWG_AEC_TYPE_AECStairInterference:
      AEC_DISPATCH (AECStairInterference);
      break;
    case DWG_AEC_TYPE_AECStairStringerCompDef:
      AEC_DISPATCH (AECStairStringerCompDef);
      break;
    case DWG_AEC_TYPE_AECStairTurn:
      AEC_DISPATCH (AECStairTurn);
      break;
    case DWG_AEC_TYPE_AECStdSizeOpening:
      AEC_DISPATCH (AECStdSizeOpening);
      break;
    case DWG_AEC_TYPE_AECStorageArc:
      AEC_DISPATCH (AECStorageArc);
      break;
    case DWG_AEC_TYPE_AECStorageFace:
      AEC_DISPATCH (AECStorageFace);
      break;
    case DWG_AEC_TYPE_AECStorageHatch:
      AEC_DISPATCH (AECStorageHatch);
      break;
    case DWG_AEC_TYPE_AECStoragePline:
      AEC_DISPATCH (AECStoragePline);
      break;
    case DWG_AEC_TYPE_AECStoragePoint:
      AEC_DISPATCH (AECStoragePoint);
      break;
    case DWG_AEC_TYPE_AECStorageShell:
      AEC_DISPATCH (AECStorageShell);
      break;
    case DWG_AEC_TYPE_AECSubObj:
      AEC_DISPATCH (AECSubObj);
      break;
    case DWG_AEC_TYPE_AECUnitType:
      AEC_DISPATCH (AECUnitType);
      break;
    case DWG_AEC_TYPE_AECUnitVar:
      AEC_DISPATCH (AECUnitVar);
      break;
    case DWG_AEC_TYPE_AECViewRelatedOverride:
      AEC_DISPATCH (AECViewRelatedOverride);
      break;
    case DWG_AEC_TYPE_AECWallCleanupRadiusOverride:
      AEC_DISPATCH (AECWallCleanupRadiusOverride);
      break;
    case DWG_AEC_TYPE_AECWallCompOverride:
      AEC_DISPATCH (AECWallCompOverride);
      break;
    case DWG_AEC_TYPE_AECWallCustomGeometry:
      AEC_DISPATCH (AECWallCustomGeometry);
      break;
    case DWG_AEC_TYPE_AECWallCustomGeometryBody:
      AEC_DISPATCH (AECWallCustomGeometryBody);
      break;
    case DWG_AEC_TYPE_AECWallCustomGeometrySweep:
      AEC_DISPATCH (AECWallCustomGeometrySweep);
      break;
    case DWG_AEC_TYPE_AECWallCutLine:
      AEC_DISPATCH (AECWallCutLine);
      break;
    case DWG_AEC_TYPE_AECWallCutLineAnchor:
      AEC_DISPATCH (AECWallCutLineAnchor);
      break;
    case DWG_AEC_TYPE_AECWallElev:
      AEC_DISPATCH (AECWallElev);
      break;
    case DWG_AEC_TYPE_AECWallInterference:
      AEC_DISPATCH (AECWallInterference);
      break;
    case DWG_AEC_TYPE_AECWallMergeInfo:
      AEC_DISPATCH (AECWallMergeInfo);
      break;
    case DWG_AEC_TYPE_AECWallModifier:
      AEC_DISPATCH (AECWallModifier);
      break;
    case DWG_AEC_TYPE_AECWallStyleComp:
      AEC_DISPATCH (AECWallStyleComp);
      break;
    case DWG_AEC_TYPE_AECWallStyleCompPos:
      AEC_DISPATCH (AECWallStyleCompPos);
      break;
    case DWG_AEC_TYPE_AECWallStyleEndcapOverride:
      AEC_DISPATCH (AECWallStyleEndcapOverride);
      break;
    case DWG_AEC_TYPE_AECWallStyleOverride:
      AEC_DISPATCH (AECWallStyleOverride);
      break;
    case DWG_AEC_TYPE_AECWallStylePriorityOverride:
      AEC_DISPATCH (AECWallStylePriorityOverride);
      break;
    case DWG_AEC_TYPE_AECWindowMuntinsBlock:
      AEC_DISPATCH (AECWindowMuntinsBlock);
      break;
    case DWG_AEC_TYPE_AECZoneDefNode:
      AEC_DISPATCH (AECZoneDefNode);
      break;
    case DWG_AEC_TYPE_AECZoneInterferenceData:
      AEC_DISPATCH (AECZoneInterferenceData);
      break;
    case DWG_AEC_TYPE_AEC_OdGeCurve2d:
      AEC_DISPATCH (AEC_OdGeCurve2d);
      break;
    case DWG_AEC_TYPE_AEC_OdGeCurve3d:
      AEC_DISPATCH (AEC_OdGeCurve3d);
      break;
    case DWG_AEC_TYPE_AecCvViewSection:
      AEC_DISPATCH (AecCvViewSection);
      break;
    default:
      break;
    }
  aec_leaf_class = leaf_class;
  AEC_IMPOBJ_END
  return error;
}

DWG_AEC_CLASS (ACAECBinRecord)
  SUBCLASS (AcAecBinRecord)
  FIELD_BL (unknown_20, 90);
  FIELD_BL (num_bytes, 91);
  FIELD_BS (unknown_28, 70);
  FIELD_TF (data, _obj->num_bytes, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpObj)
  SUBCLASS (AecImpObj)
  AEC_VERSION (AECImpObj, 1);
  FIELD_T (name, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AEC2dSectionHatchRegion)
  AEC_BASE (AECImpObj);
  SUBCLASS (Aec2dSectionHatchRegion)
  AEC_VERSION (AEC2dSectionHatchRegion, 1);
  FIELD_BL (index, 0);
  FIELD_BL (apply_to, 0);
  AEC_TOBJ (boundary, AECGeProfile);
  FIELD_BL (num_materials, 0);
  HANDLE_VECTOR (materials, num_materials, 5, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpArray)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecImpArray)
  AEC_VERSION (AECImpArray, 1);
  FIELD_BL (num_items, 0);
  AEC_OBJVEC (items, num_items, i1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AEC2dSectionSegmentGroup)
  AEC_BASE (AECImpObj);
  SUBCLASS (Aec2dSectionSegmentGroup)
  AEC_VERSION (AEC2dSectionSegmentGroup, 1);
  FIELD_HANDLE (material, 5, 0);
  AEC_SUB (array_40, AECImpArray);
  AEC_SUB (array_80, AECImpArray);
  AEC_SUB (array_c0, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECAbstractTreeNode)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecAbstractTreeNode)
  AEC_VERSION (AECAbstractTreeNode, 1);
  AEC_SUB (children, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECAbstractTreeNodeSpace)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecAbstractTreeNodeSpace)
  AEC_VERSION (AECAbstractTreeNodeSpace, 1);
  AEC_SUB (array_38, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECAnchorToCurveX)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecAnchorToCurveX)
  AEC_VERSION (AECAnchorToCurveX, 1);
  FIELD_BD (offset, 40);
  FIELD_BS (from, 71);
  FIELD_BS (to, 73);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECAnchorToCurveY)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecAnchorToCurveY)
  AEC_VERSION (AECAnchorToCurveY, 1);
  FIELD_BD (offset, 49);
  FIELD_BS (from, 79);
  FIELD_BS (to, 73);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECAnchorToCurveZ)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecAnchorToCurveZ)
  AEC_VERSION (AECAnchorToCurveZ, 1);
  FIELD_BD (offset, 40);
  FIELD_BS (to, 71);
  FIELD_BS (from, 70);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpAreaGroupDefNode)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecImpAreaGroupDefNode)
  AEC_VERSION (AECImpAreaGroupDefNode, 1);
  FIELD_T (name, 1);
  FIELD_T (description, 2);
  if (_obj->version < 40)
    {
      FIELD_BS (unknown_48, 170);
    }
  FIELD_BS (may_include_area_groups, 171);
  FIELD_HANDLE (proposal_names, 5, 341);
  FIELD_HANDLE (area_group_style, 5, 0);
  FIELD_BL (num_algorithms, 0);
  AEC_T_VECTOR (algorithms, num_algorithms, 3);
  FIELD_BL (num_modifiers, 0);
  HANDLE_VECTOR (modifiers, num_modifiers, 5, 340);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECAreaGroupDefNode)
  AEC_BASE (AECAbstractTreeNode);
  SUBCLASS (AecAreaGroupDefNode)
  AEC_VERSION (AECAreaGroupDefNode, 1);
  AEC_SUB (unknown_80, AECImpAreaGroupDefNode);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECAttribute)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecAttribute)
  AEC_VERSION (AECAttribute, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECAttributeAecId)
  AEC_BASE (AECAttribute);
  SUBCLASS (AecAttributeAecId)
  AEC_VERSION (AECAttributeAecId, 1);
  FIELD_RC (object_ref_type, 0);
  if (_obj->object_ref_type == 0)
    {
      FIELD_HANDLE (object_ref_target, 4, 0);
    }
  if (_obj->object_ref_type == 1)
    {
      FIELD_HANDLE (object_ref_target_h4, 5, 0);
      FIELD_T (object_ref_handle, 0);
    }
  if (_obj->object_ref_type == 2)
    {
      FIELD_HANDLE (object_ref_target_h5, 4, 0);
      FIELD_HANDLE (object_ref_path, 5, 0);
    }
  if (_obj->object_ref_type == 3)
    {
      FIELD_HANDLE (object_ref_target_h4x, 5, 0);
      FIELD_RC (object_ref_flags, 0);
      FIELD_T (object_ref_handle_x, 0);
      FIELD_HANDLE (object_ref_path_x, 5, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECAttributeUnknown1)
  AEC_BASE (AECAttribute);
  SUBCLASS (AECAttributeUnknown1)
  AEC_VERSION (AECAttributeUnknown1, 1);
  FIELD_BL (unknown_40, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECRailingVerticalComponent)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecRailingVerticalComponent)
  AEC_VERSION (AECRailingVerticalComponent, 1);
  AEC_OBJ (obj_38);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECBaluster)
  AEC_BASE (AECRailingVerticalComponent);
  SUBCLASS (AecBaluster)
  AEC_VERSION (AECBaluster, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECBrepFacets)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecBrepFacets)
  AEC_VERSION (AECBrepFacets, 1);
  FIELD_BL (num_vertices, 0);
  AEC_3BD_VECTOR (vertices, num_vertices, 14);
  FIELD_BL (num_face_data, 0);
  FIELD_VECTOR (face_data, BS, num_face_data, 63);
  FIELD_B (unknown_68, 0);
  if (_obj->unknown_68)
    {
      FIELD_BS (num_unknown_70, 0);
      AEC_REPEAT (_obj->num_unknown_70, unknown_70s, Dwg_AECBrepFacets_unknown_70s, i1)
          FIELD_RC (unknown_70s[i1].unknown_70, 280);
      AEC_END_REPEAT (unknown_70s)
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbEntity)
  SUBCLASS (AecDbEntity)
  AEC_VERSION (AECDbEntity, 40);
  AEC_OBJ (imp);
  AEC_OBJ (ext);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbGeo)
  AEC_BASE (AECDbEntity);
  SUBCLASS (AecDbGeo)
  AEC_VERSION (AECDbGeo, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbContour)
  AEC_BASE (AECDbGeo);
  SUBCLASS (AecCivilBase)
  AEC_VERSION (AECCDbContour, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbObject)
  SUBCLASS (AecDbObject)
  AEC_VERSION (AECDbObject, 40);
  AEC_OBJ (imp);
  AEC_OBJ (ext);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDictRecord)
  AEC_BASE (AECDbObject);
  SUBCLASS (AecDbDictRecord)
  AEC_VERSION (AECDbDictRecord, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbContourStyle)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecCivilBase)
  AEC_VERSION (AECCDbContourStyle, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbPoint)
  AEC_BASE (AECDbGeo);
  SUBCLASS (AecCivilBase)
  AEC_VERSION (AECCDbPoint, 21);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRep)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbDispRep)
  AEC_VERSION (AECDbDispRep, 2);
  FIELD_B (b70, 70);
  FIELD_HANDLE (disp_props, 5, 340);
  FIELD_T (extended_name, 3);
  FIELD_B (is_background, 71);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewContour)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AecCivilBase)
  AEC_VERSION (AECCDbViewContour, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewPoint)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AecCivilBase)
  AEC_VERSION (AECCDbViewPoint, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGeometryVersionContainer)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecGeometryVersionContainer)
  AEC_VERSION (AECGeometryVersionContainer, 1);
  FIELD_BL (num_items, 0);
  AEC_REPEAT (_obj->num_items, items, Dwg_AECGeometryVersionContainer_items, i1)
      FIELD_RC (items[i1].reference_unknown_18, 0);
      FIELD_HANDLE (items[i1].reference_id, 4, 0);
      FIELD_T (items[i1].reference_geometry_version, 0);
  AEC_END_REPEAT (items)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpEnt)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecImpEnt)
  AEC_VERSION (AECImpEnt, 1);
  FIELD_BS (unknown_38, 171);
  if (_obj->version >= 40)
    {
      FIELD_RC (flags, 0);
      if ((_obj->flags & 1) == 0)
        {
          FIELD_B (unknown_3a, 0);
          AEC_ECS (unknown_40);
        }
      if (_obj->version >= 50)
        {
          AEC_TOBJ (unknown_48, AECClassificationArray);
        }
      if ((_obj->flags & 2) != 0)
        {
          AEC_SUB (unknown_58, AECGeometryVersionContainer);
        }
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpGeo)
  AEC_BASE (AECImpEnt);
  SUBCLASS (AecImpGeo)
  AEC_VERSION (AECImpGeo, 1);
  AEC_ECS (ecs);
  if (_obj->version >= 60)
    {
      FIELD_T (unknown_d8, 0);
    }
  FIELD_HANDLE (h360, 3, 360);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpContour)
  AEC_BASE (AECImpGeo);
  SUBCLASS (AeccImpContour)
  FIELD_BS (contour_version, 170);
  if (aec_version == 20)
    {
      FIELD_B (unknown_r20, 0);
    }
  FIELD_BL (is_closed, 0);
  FIELD_BD (elevation, 0);
  FIELD_BL (num_vertices, 0);
  AEC_2RD_VECTOR (vertices, num_vertices, 0);
  FIELD_BL (num_label_locations, 0);
  AEC_3BD_VECTOR (label_locations, num_label_locations, 0);
  if ((_obj->is_closed & 0x30) != 0)
    {
      FIELD_2RD (unknown_118, 0);
    }
  if ((_obj->is_closed & 0xfffffefe) == 0x38 || _obj->is_closed == 0x13c || _obj->is_closed == 0x13d)
    {
      FIELD_2RD (unknown_128, 0);
    }
  FIELD_HANDLE (contour_style, 5, 0);
  AEC_ECS (unknown_150);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpDictRecord)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecImpDictRecord)
  AEC_VERSION (AECImpDictRecord, 1);
  if (_obj->version >= 2)
    {
      FIELD_T (description, 3);
    }
  if (_obj->version >= 50)
    {
      AEC_TOBJ (classifications, AECClassificationArray);
      FIELD_RC (flags, 0);
    }
  else
    {
      if (_obj->version >= 40)
        {
          FIELD_BL (num_classification_defs, 0);
          HANDLE_VECTOR (classification_defs, num_classification_defs, 5, 0);
          FIELD_BL (num_classification_ids, 0);
          HANDLE_VECTOR (classification_ids, num_classification_ids, 5, 0);
        }
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpContourStyle)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AeccImpContourStyle)
  AEC_VERSION (AECCImpContourStyle, 1);
  FIELD_T (unknown_58, 0);
  FIELD_T (unknown_60, 0);
  FIELD_T (unknown_68, 0);
  FIELD_BD (label_offset, 0);
  FIELD_BD (line_width, 0);
  FIELD_BD (text_height, 0);
  FIELD_BD (unknown_88, 0);
  FIELD_BS (text_color, 0);
  FIELD_BS (unknown_92, 0);
  FIELD_BS (unknown_94, 0);
  FIELD_BS (contour_display, 0);
  FIELD_BS (unknown_98, 0);
  FIELD_BS (unknown_9a, 0);
  FIELD_BS (is_break_contour_for_label, 0);
  FIELD_BL (label_orientation, 0);
  FIELD_BL (border_type, 0);
  FIELD_BL (precision, 0);
  FIELD_BL (smoothing_val, 0);
  FIELD_BL (readability, 0);
  FIELD_BL (unknown_b4, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpPoint)
  AEC_BASE (AECImpGeo);
  SUBCLASS (AeccImpPoint)
  AEC_VERSION (AECCImpPoint, 1);
  FIELD_BL (number, 0);
  FIELD_3BD (unknown_f0, 0);
  FIELD_T (unknown_108, 0);
  FIELD_T (unknown_110, 0);
  FIELD_T (unknown_118, 0);
  FIELD_B (is_raw_description, 0);
  FIELD_T (unknown_128, 0);
  FIELD_T (unknown_130, 0);
  FIELD_T (unknown_138, 0);
  FIELD_3BD (unknown_140, 0);
  FIELD_B (is_point_marker, 0);
  FIELD_B (unknown_159, 0);
  FIELD_BS (marker, 0);
  FIELD_BD (marker_size, 0);
  FIELD_T (unknown_168, 0);
  FIELD_BD (text_size, 0);
  FIELD_B (is_number_visible, 0);
  FIELD_B (is_elevation_visible, 0);
  FIELD_B (is_description_visible, 0);
  FIELD_BS (number_color, 0);
  FIELD_BS (elevation_color, 0);
  FIELD_BS (descr_color, 0);
  FIELD_B (is_auto_leader, 0);
  FIELD_BD (text_rotation, 0);
  FIELD_B (is_align_marker_with_text, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCViewGrade)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AecCivilBase)
  AEC_VERSION (AECCViewGrade, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECClassificationArray)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecClassificationArray)
  AEC_VERSION (AECClassificationArray, 1);
  FIELD_BL (num_vec_38, 0);
  HANDLE_VECTOR (vec_38, num_vec_38, 5, 0);
  FIELD_BL (num_vec_50, 0);
  HANDLE_VECTOR (vec_50, num_vec_50, 5, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpTree)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecImpTree)
  AEC_VERSION (AECImpTree, 1);
  FIELD_RC (unknown_38, 0);
  AEC_SUB (array_40, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECClassificationTree)
  AEC_BASE (AECImpTree);
  SUBCLASS (AecClassificationTree)
  AEC_VERSION (AECClassificationTree, 1);
  FIELD_HANDLE (item, 5, 0);
  FIELD_RC (unknown_90, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECContentBlock)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecContentBlock)
  AEC_VERSION (AECContentBlock, 1);
  FIELD_T (t2, 2);
  FIELD_BL (bl90, 90);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDispComp)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecDispComp)
  AEC_VERSION (AECDispComp, 1);
  FIELD_B (b70, 70);
  FIELD_B (b71, 71);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDispCompEnt)
  AEC_BASE (AECDispComp);
  SUBCLASS (AecDispCompEnt)
  AEC_VERSION (AECDispCompEnt, 1);
  FIELD_B (is_visible, 71);
  FIELD_HANDLE (layer, 5, 340);
  if (_obj->version >= 40)
    {
      FIELD_CMC (color, 62);
    }
  else
    {
      FIELD_BS (color_index, 62);
    }
  FIELD_HANDLE (linetype, 5, 341);
  FIELD_BS (line_weight, 173);
  FIELD_BD (lt_scale, 40);
  FIELD_BS (plot_style_name_type, 174);
  FIELD_HANDLE (plot_style, 5, 342);
  if (_obj->version >= 40)
    {
      FIELD_BS (unknown_a8, 0);
    }
  if (_obj->version >= 70)
    {
      FIELD_BL (material_flags, 0);
      FIELD_T (unknown_b0, 0);
      FIELD_BL (layer_key_id, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCustomOpeningBlock)
  AEC_BASE (AECDispCompEnt);
  SUBCLASS (AecCustomOpeningBlock)
  AEC_VERSION (AECCustomOpeningBlock, 40);
  FIELD_HANDLE (block, 5, 0);
  FIELD_BS (x_position, 71);
  FIELD_3BD (insertion_offset, 15);
  FIELD_RC (display_option, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCustomDoorBlock)
  AEC_BASE (AECCustomOpeningBlock);
  SUBCLASS (AecCustomDoorBlock)
  AEC_VERSION (AECCustomDoorBlock, 40);
  FIELD_RCd (block_position, 71);
  FIELD_RCd (single_index, 72);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECLayoutNode)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecLayoutNode)
  AEC_VERSION (AECLayoutNode, 1);
  FIELD_BL (bl90, 90);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCustomGridNode)
  AEC_BASE (AECLayoutNode);
  SUBCLASS (AecCustomGridNode)
  AEC_VERSION (AECCustomGridNode, 1);
  FIELD_BS (type, 70);
  if (_obj->type == 2)
    {
      FIELD_BS (num_segments, 90);
      AEC_REPEAT (_obj->num_segments, segments, Dwg_AECCustomGridNode_segments, i1)
          FIELD_BL (segments[i1].segment, 91);
      AEC_END_REPEAT (segments)
      FIELD_BL (num_params, 0);
      FIELD_VECTOR (params, BD, num_params, 40);
    }
  else
    {
      FIELD_BL (single_segment, 91);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCustomMemberBlock)
  AEC_BASE (AECDispCompEnt);
  SUBCLASS (AecCustomMemberBlock)
  AEC_VERSION (AECCustomMemberBlock, 1);
  FIELD_HANDLE (block, 5, 341);
  FIELD_BS (position_flags, 71);
  FIELD_3BD (insertion_offset, 15);
  FIELD_BD (start_offset_x, 40);
  FIELD_BD (end_offset_x, 41);
  FIELD_BD (space_between, 42);
  if (_obj->version >= 40)
    {
      FIELD_RC (display_condition, 0);
    }
  if (_obj->version >= 50)
    {
      FIELD_RC (operation_type, 0);
      FIELD_BS (num_unknown_110, 0);
      AEC_REPEAT (_obj->num_unknown_110, unknown_110, Dwg_AECCustomMemberBlock_unknown_110, i1)
          FIELD_BL (unknown_110[i1].unknown_110_item, 0);
      AEC_END_REPEAT (unknown_110)
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCustomOpenFillerBlock)
  AEC_BASE (AECCustomOpeningBlock);
  SUBCLASS (AecCustomOpenFillerBlock)
  AEC_VERSION (AECCustomOpenFillerBlock, 1);
  FIELD_RC (block_position, 71);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCustomRailingRepresentation)
  AEC_BASE (AECDispCompEnt);
  SUBCLASS (AecCustomRailingRepresentation)
  AEC_VERSION (AECCustomRailingRepresentation, 1);
  FIELD_BL (x_position, 90);
  FIELD_BS (is_baluster_component, 72);
  FIELD_RC (attach_to, 281);
  FIELD_BS (selection_start, 73);
  FIELD_BS (selection_end, 74);
  FIELD_BD (z_rotation, 41);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCustomRailingBlock)
  AEC_BASE (AECCustomRailingRepresentation);
  SUBCLASS (AecCustomRailingBlock)
  AEC_VERSION (AECCustomRailingBlock, 1);
  FIELD_HANDLE (block, 5, 0);
  FIELD_3BD (insertion_point, 15);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCustomRailingProfile)
  AEC_BASE (AECCustomRailingRepresentation);
  SUBCLASS (AecCustomRailingProfile)
  AEC_VERSION (AECCustomRailingProfile, 1);
  FIELD_HANDLE (profile, 5, 0);
  FIELD_2RD (insertion_point, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCustomWindowBlock)
  AEC_BASE (AECCustomOpeningBlock);
  SUBCLASS (AecCustomWindowBlock)
  AEC_VERSION (AECCustomWindowBlock, 1);
  FIELD_RCd (block_position, 71);
  FIELD_RCd (single_index, 72);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDb2dSection)
  AEC_BASE (AECDbGeo);
  SUBCLASS (AecDb2dSection)
  AEC_VERSION (AECDb2dSection, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDb2dSectionStyle)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDb2dSectionStyle)
  AEC_VERSION (AECDb2dSectionStyle, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbAnchor)
  AEC_BASE (AECDbObject);
  SUBCLASS (AecDbAnchor)
  AEC_VERSION (AECDbAnchor, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbAnchorToRef)
  AEC_BASE (AECDbAnchor);
  SUBCLASS (AecDbAnchorToRef)
  AEC_VERSION (AECDbAnchorToRef, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbAnchorEntToLayoutNode)
  AEC_BASE (AECDbAnchorToRef);
  SUBCLASS (AecDbAnchorEntToLayoutNode)
  AEC_VERSION (AECDbAnchorEntToLayoutNode, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbAnchorLeadEntToNode)
  AEC_BASE (AECDbAnchorEntToLayoutNode);
  SUBCLASS (AecDbAnchorLeadEntToNode)
  AEC_VERSION (AECDbAnchorLeadEntToNode, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbAnchorBubToColumnGrid)
  AEC_BASE (AECDbAnchorLeadEntToNode);
  SUBCLASS (AecDbAnchorBubToColumnGrid)
  AEC_VERSION (AECDbAnchorBubToColumnGrid, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbAnchorEntToCurve)
  AEC_BASE (AECDbAnchorToRef);
  SUBCLASS (AecDbAnchorEntToCurve)
  AEC_VERSION (AECDbAnchorEntToCurve, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbAnchorEntToEnt)
  AEC_BASE (AECDbAnchorToRef);
  SUBCLASS (AecDbAnchorEntToEnt)
  AEC_VERSION (AECDbAnchorEntToEnt, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbAnchorEntToGridAssembly)
  AEC_BASE (AECDbAnchorToRef);
  SUBCLASS (AecDbAnchorEntToGridAssembly)
  AEC_VERSION (AECDbAnchorEntToGridAssembly, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbAnchorEntToLayoutCell)
  AEC_BASE (AECDbAnchorEntToLayoutNode);
  SUBCLASS (AecDbAnchorEntToLayoutCell)
  AEC_VERSION (AECDbAnchorEntToLayoutCell, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbAnchorEntToLayoutVolume)
  AEC_BASE (AECDbAnchorEntToLayoutCell);
  SUBCLASS (AecDbAnchorEntToLayoutVolume)
  AEC_VERSION (AECDbAnchorEntToLayoutVolume, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbAnchorEntToStairLanding)
  AEC_BASE (AECDbAnchorEntToCurve);
  SUBCLASS (AecDbAnchorEntToStairLanding)
  AEC_VERSION (AECDbAnchorEntToStairLanding, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbAnchorEntToWall)
  AEC_BASE (AECDbAnchorEntToCurve);
  SUBCLASS (AecDbAnchorEntToWall)
  AEC_VERSION (AECDbAnchorEntToWall, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbAnchorTagToEnt)
  AEC_BASE (AECDbAnchorToRef);
  SUBCLASS (AecDbAnchorTagToEnt)
  AEC_VERSION (AECDbAnchorTagToEnt, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbAnchorExtendedTagToEnt)
  AEC_BASE (AECDbAnchorTagToEnt);
  SUBCLASS (AecDbAnchorExtendedTagToEnt)
  AEC_VERSION (AECDbAnchorExtendedTagToEnt, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbAnchorRailing)
  AEC_BASE (AECDbAnchorToRef);
  SUBCLASS (AecDbAnchorRailing)
  AEC_VERSION (AECDbAnchorRailing, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbAnchorFreeRailingToStair)
  AEC_BASE (AECDbAnchorRailing);
  SUBCLASS (AecDbAnchorFreeRailingToStair)
  AEC_VERSION (AECDbAnchorFreeRailingToStair, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbAnchorMVBToUCS)
  AEC_BASE (AECDbAnchorToRef);
  SUBCLASS (AecDbAnchorMVBToUCS)
  AEC_VERSION (AECDbAnchorMVBToUCS, 1);
  if (_obj->version > 60)
    {
      FIELD_B (unknown_48, 0);
      FIELD_BD (unknown_50, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbAnchorOpeningBaseToWall)
  AEC_BASE (AECDbAnchorEntToWall);
  SUBCLASS (AecDbAnchorOpeningBaseToWall)
  AEC_VERSION (AECDbAnchorOpeningBaseToWall, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbAnchorPointToEnt)
  AEC_BASE (AECDbAnchorEntToEnt);
  SUBCLASS (AecDbAnchorPointToEnt)
  AEC_VERSION (AECDbAnchorPointToEnt, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbAnchorRailingToObjects)
  AEC_BASE (AECDbAnchorRailing);
  SUBCLASS (AecDbAnchorRailingToObjects)
  AEC_VERSION (AECDbAnchorRailingToObjects, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbAnchorRailingToStair)
  AEC_BASE (AECDbAnchorRailing);
  SUBCLASS (AecDbAnchorRailingToStair)
  AEC_VERSION (AECDbAnchorRailingToStair, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbAnchorToNRef)
  AEC_BASE (AECDbAnchorToRef);
  SUBCLASS (AecDbAnchorToNRef)
  AEC_VERSION (AECDbAnchorToNRef, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbAnchorToRefFreeTrans)
  AEC_BASE (AECDbAnchorToRef);
  SUBCLASS (AecDbAnchorToRefFreeTrans)
  AEC_VERSION (AECDbAnchorToRefFreeTrans, 1);
  AEC_ECS (unknown_48);
  AEC_ECS (unknown_a8);
  FIELD_HANDLE (unknown_108, 5, 0);
  FIELD_B (b280, 280);
  FIELD_B (b280_2, 280);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbAnchorToRefFreeTransOpening)
  AEC_BASE (AECDbAnchorToRefFreeTrans);
  SUBCLASS (AecDbAnchorToRefFreeTransOpening)
  AEC_VERSION (AECDbAnchorToRefFreeTransOpening, 1);
  FIELD_B (b280, 280);
  FIELD_B (b281, 281);
  FIELD_B (b282, 282);
  FIELD_HANDLE (h340, 4, 340);
  FIELD_B (b283, 283);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbAnchorToSpaceBoundary)
  AEC_BASE (AECDbAnchorEntToCurve);
  SUBCLASS (AecDbAnchorToSpaceBoundary)
  AEC_VERSION (AECDbAnchorToSpaceBoundary, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbAnchorWinAssemblyToWall)
  AEC_BASE (AECDbAnchorOpeningBaseToWall);
  SUBCLASS (AecDbAnchorWinAssemblyToWall)
  AEC_VERSION (AECDbAnchorWinAssemblyToWall, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbArea)
  AEC_BASE (AECDbGeo);
  SUBCLASS (AecDbArea)
  AEC_VERSION (AECDbArea, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbAreaGroup)
  AEC_BASE (AECDbGeo);
  SUBCLASS (AecDbAreaGroup)
  AEC_VERSION (AECDbAreaGroup, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbAreaGroupDef)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbAreaGroupDef)
  AEC_VERSION (AECDbAreaGroupDef, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbAreaGroupStyle)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbAreaGroupStyle)
  AEC_VERSION (AECDbAreaGroupStyle, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbAreaModifier)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbAreaModifier)
  AEC_VERSION (AECDbAreaModifier, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbAreaProposalNames)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbAreaProposalNames)
  AEC_VERSION (AECDbAreaProposalNames, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbAreaStyle)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbAreaStyle)
  AEC_VERSION (AECDbAreaStyle, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbLayoutTool)
  AEC_BASE (AECDbGeo);
  SUBCLASS (AecDbLayoutTool)
  AEC_VERSION (AECDbLayoutTool, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbClipVol)
  AEC_BASE (AECDbLayoutTool);
  SUBCLASS (AecDbClipVol)
  AEC_VERSION (AECDbClipVol, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbBdgElevLine)
  AEC_BASE (AECDbClipVol);
  SUBCLASS (AecDbBdgElevLine)
  AEC_VERSION (AECDbBdgElevLine, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbClipVolRes)
  AEC_BASE (AECDbGeo);
  SUBCLASS (AecDbClipVolRes)
  AEC_VERSION (AECDbClipVolRes, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbBdgSection)
  AEC_BASE (AECDbClipVolRes);
  SUBCLASS (AecDbBdgSection)
  AEC_VERSION (AECDbBdgSection, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbBdgSectionLine)
  AEC_BASE (AECDbClipVol);
  SUBCLASS (AecDbBdgSectionLine)
  AEC_VERSION (AECDbBdgSectionLine, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbBlockRef)
  AEC_BASE (AECDbGeo);
  SUBCLASS (AecDbBlockRef)
  AEC_VERSION (AECDbBlockRef, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbBlockRefPath)
  AEC_BASE (AECDbObject);
  SUBCLASS (AecDbBlockRefPath)
  AEC_VERSION (AECDbBlockRefPath, 1);
  FIELD_BL (num_path, 0);
  AEC_REPEAT (_obj->num_path, path, Dwg_AECDbBlockRefPath_path, i1)
      FIELD_RC (path[i1].reference_type, 0);
      if (_obj->path[i1].reference_type == 0)
        {
          FIELD_HANDLE (path[i1].reference_target, 4, 0);
        }
      if (_obj->path[i1].reference_type == 1)
        {
          FIELD_HANDLE (path[i1].reference_target_h4, 5, 0);
          FIELD_T (path[i1].reference_handle, 0);
        }
      if (_obj->path[i1].reference_type == 2)
        {
          FIELD_HANDLE (path[i1].reference_target_h5, 4, 0);
          FIELD_HANDLE (path[i1].reference_path, 5, 0);
        }
      if (_obj->path[i1].reference_type == 3)
        {
          FIELD_HANDLE (path[i1].reference_target_h4x, 5, 0);
          FIELD_RC (path[i1].reference_flags, 0);
          FIELD_T (path[i1].reference_handle_x, 0);
          FIELD_HANDLE (path[i1].reference_path_x, 5, 0);
        }
  AEC_END_REPEAT (path)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbBlockRefPathDictRec)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbBlockRefPathDictRec)
  AEC_VERSION (AECDbBlockRefPathDictRec, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbCamera)
  AEC_BASE (AECDbGeo);
  SUBCLASS (AecDbCamera)
  AEC_VERSION (AECDbCamera, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbCellLayoutTool)
  AEC_BASE (AECDbLayoutTool);
  SUBCLASS (AecDbCellLayoutTool)
  AEC_VERSION (AECDbCellLayoutTool, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbLayoutGrid2d)
  AEC_BASE (AECDbCellLayoutTool);
  SUBCLASS (AecDbLayoutGrid2d)
  AEC_VERSION (AECDbLayoutGrid2d, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbCeilingGrid)
  AEC_BASE (AECDbLayoutGrid2d);
  SUBCLASS (AecDbCeilingGrid)
  AEC_VERSION (AECDbCeilingGrid, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbClassificationDef)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbClassificationDef)
  AEC_VERSION (AECDbClassificationDef, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbClassificationSystemDef)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbClassificationSystemDef)
  AEC_VERSION (AECDbClassificationSystemDef, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbCleanupGroupDef)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbCleanupGroupDef)
  AEC_VERSION (AECDbCleanupGroupDef, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbColumnGrid)
  AEC_BASE (AECDbLayoutGrid2d);
  SUBCLASS (AecDbColumnGrid)
  AEC_VERSION (AECDbColumnGrid, 1);
  if (_obj->version > 60)
    {
      FIELD_B (unknown_70, 0);
      FIELD_BS (unknown_c4, 0);
      FIELD_B (unknown_71, 0);
      FIELD_B (unknown_72, 0);
      FIELD_B (unknown_73, 0);
      FIELD_B (unknown_74, 0);
      FIELD_B (unknown_75, 0);
      FIELD_B (unknown_76, 0);
      FIELD_BD (unknown_80, 0);
      FIELD_BD (unknown_88, 0);
      FIELD_BD (unknown_90, 0);
      FIELD_T (unknown_98, 0);
      FIELD_B (unknown_77, 0);
      FIELD_T (unknown_a0, 0);
      FIELD_BS (unknown_c0, 0);
      FIELD_BS (unknown_c2, 0);
      FIELD_T (unknown_a8, 0);
      FIELD_T (unknown_b0, 0);
      FIELD_T (unknown_b8, 0);
      FIELD_B (unknown_78, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbContour)
  SUBCLASS (AecDbContour)
  FIELD_BS (unknown_20, 0);
  FIELD_BS (unknown_22, 0);
  FIELD_BS (unknown_24, 0);
  FIELD_HANDLE (unknown_28, 5, 0);
  FIELD_BL (unknown_30, 0);
  FIELD_BL (data_size, 0);
  FIELD_TF (data, _obj->data_size, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbGridAssembly)
  AEC_BASE (AECDbCellLayoutTool);
  SUBCLASS (AecDbGridAssembly)
  AEC_VERSION (AECDbGridAssembly, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbCurtainWallLayout)
  AEC_BASE (AECDbGridAssembly);
  SUBCLASS (AecDbCurtainWallLayout)
  AEC_VERSION (AECDbCurtainWallLayout, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbGridAssemblyStyle)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbGridAssemblyStyle)
  AEC_VERSION (AECDbGridAssemblyStyle, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbCurtainWallLayoutStyle)
  AEC_BASE (AECDbGridAssemblyStyle);
  SUBCLASS (AecDbCurtainWallLayoutStyle)
  AEC_VERSION (AECDbCurtainWallLayoutStyle, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbCurtainWallUnit)
  AEC_BASE (AECDbGridAssembly);
  SUBCLASS (AecDbCurtainWallUnit)
  AEC_VERSION (AECDbCurtainWallUnit, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbCurtainWallUnitStyle)
  AEC_BASE (AECDbGridAssemblyStyle);
  SUBCLASS (AecDbCurtainWallUnitStyle)
  AEC_VERSION (AECDbCurtainWallUnitStyle, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDcContent)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbDcContent)
  AEC_VERSION (AECDbDcContent, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDimensionGroup)
  AEC_BASE (AECDbGeo);
  SUBCLASS (AecDbDimensionGroup)
  AEC_VERSION (AECDbDimensionGroup, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDimensionGroupOverride)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbDimensionGroupOverride)
  AEC_VERSION (AECDbDimensionGroupOverride, 1);
  FIELD_BL (num_chains, 0);
  AEC_REPEAT (_obj->num_chains, chains, Dwg_AECDbDimensionGroupOverride_chains, i1)
      FIELD_BS (chains[i1].chain_index, 0);
      FIELD_BL (chains[i1].num_overrides, 0);
      AEC_REPEAT (_obj->chains[i1].num_overrides, chains[i1].overrides, Dwg_AECDbDimensionGroupOverride_overrides, i2)
          AEC_OBJ (chains[i1].overrides[i2].override_key);
          AEC_OBJ (chains[i1].overrides[i2].override_value);
      AEC_END_REPEAT (chains[i1].overrides)
  AEC_END_REPEAT (chains)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDimensionStyle)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbDimensionStyle)
  AEC_VERSION (AECDbDimensionStyle, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispProps)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbDispProps)
  AEC_VERSION (AECDbDispProps, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispProps2dSection)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecDbDispProps2dSection)
  AEC_VERSION (AECDbDispProps2dSection, 40);
  AEC_SUB (array_48, AECImpArray);
  AEC_SUB (array_88, AECImpArray);
  AEC_SUB (array_c8, AECImpArray);
  FIELD_BS (is_use3d_body_component_for_by_material_linework, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsProfileBased)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecDbDispPropsProfileBased)
  AEC_VERSION (AECDbDispPropsProfileBased, 1);
  FIELD_BD (bd40, 40);
  AEC_SUB (array_50, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsArea)
  AEC_BASE (AECDbDispPropsProfileBased);
  SUBCLASS (AecDbDispPropsArea)
  AEC_VERSION (AECDbDispPropsArea, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsAreaDecomposed)
  AEC_BASE (AECDbDispPropsProfileBased);
  SUBCLASS (AecDbDispPropsAreaDecomposed)
  AEC_VERSION (AECDbDispPropsAreaDecomposed, 1);
  FIELD_T (t1, 1);
  FIELD_T (tag_prefix, 2);
  FIELD_B (explode_result, 280);
  FIELD_HANDLE (tag_text_style, 5, 340);
  FIELD_HANDLE (dimension_text_style, 5, 341);
  FIELD_BD (tag_height, 40);
  FIELD_BD (dimension_height, 41);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsAreaGroup)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecDbDispPropsAreaGroup)
  AEC_VERSION (AECDbDispPropsAreaGroup, 1);
  AEC_SUB (components, AECImpArray);
  if (_obj->version >= 40)
    {
      FIELD_3BD (width_3bd, 0);
      FIELD_B (use_display_scale, 281);
    }
  else
    {
      FIELD_BD (width, 40);
      FIELD_BD (height, 41);
    }
  FIELD_HANDLE (text_style, 5, 340);
  FIELD_BD (text_height, 42);
  FIELD_B (draw_all_areas, 280);
  if (_obj->version < 40)
    {
      FIELD_B (use_display_scale_r30, 281);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsCamera)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecDbDispPropsCamera)
  AEC_VERSION (AECDbDispPropsCamera, 1);
  FIELD_BD (marker_size_minimized, 40);
  AEC_SUB (array_50, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsClipVol)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecDbDispPropsClipVol)
  AEC_VERSION (AECDbDispPropsClipVol, 1);
  AEC_SUB (array_48, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsClipVolResSubDiv)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecDbDispPropsClipVolResSubDiv)
  AEC_VERSION (AECDbDispPropsClipVolResSubDiv, 1);
  AEC_SUB (array_48, AECImpArray);
  AEC_SUB (array_88, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsDimGroup)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecDbDispPropsDimGroup)
  AEC_VERSION (AECDbDispPropsDimGroup, 1);
  AEC_SUB (display_components, AECImpArray);
  FIELD_HANDLE (dim_style, 5, 340);
  FIELD_B (is_fixed_distance_between_chains, 68);
  FIELD_BL (num_chain_offsets, 0);
  FIELD_VECTOR (chain_offsets, BD, num_chain_offsets, 40);
  FIELD_BD (extension_line_length, 41);
  FIELD_B (is_show_height_of_openings, 69);
  FIELD_BL (num_chain_settings, 0);
  AEC_REPEAT (_obj->num_chain_settings, chain_settings, Dwg_AECDbDispPropsDimGroup_chain_settings, i1)
      FIELD_BL (chain_settings[i1].num_chain_setting_flags, 0);
      AEC_T_VECTOR (chain_settings[i1].chain_setting_flags, chain_settings[i1].num_chain_setting_flags, 1);
  AEC_END_REPEAT (chain_settings)
  if (_obj->version < 40)
    {
      FIELD_BL (num_removed_chains, 0);
      AEC_REPEAT (_obj->num_removed_chains, removed_chains, Dwg_AECDbDispPropsDimGroup_removed_chains, i1)
          FIELD_BL (removed_chains[i1].num_removed_points, 0);
          AEC_REPEAT (_obj->removed_chains[i1].num_removed_points, removed_chains[i1].removed_points, Dwg_AECDbDispPropsDimGroup_removed_points, i2)
              FIELD_3BD (removed_chains[i1].removed_points[i2].removed_point_location, 10);
              FIELD_BL (removed_chains[i1].removed_points[i2].removed_point_type, 91);
              FIELD_BL (removed_chains[i1].removed_points[i2].removed_point_category, 92);
              FIELD_BL (removed_chains[i1].removed_points[i2].removed_point_index, 93);
              FIELD_T (removed_chains[i1].removed_points[i2].removed_point_group, 1);
              FIELD_HANDLE (removed_chains[i1].removed_points[i2].removed_point_primary_object, 4, 330);
              FIELD_HANDLE (removed_chains[i1].removed_points[i2].removed_point_secondary_object, 4, 331);
              FIELD_BS (removed_chains[i1].removed_points[i2].removed_point_tag, 94);
          AEC_END_REPEAT (removed_chains[i1].removed_points)
      AEC_END_REPEAT (removed_chains)
      FIELD_BL (num_moved_chains, 0);
      AEC_REPEAT (_obj->num_moved_chains, moved_chains, Dwg_AECDbDispPropsDimGroup_moved_chains, i1)
          FIELD_BL (moved_chains[i1].num_moved_points, 0);
          AEC_REPEAT (_obj->moved_chains[i1].num_moved_points, moved_chains[i1].moved_points, Dwg_AECDbDispPropsDimGroup_moved_points, i2)
              FIELD_3BD (moved_chains[i1].moved_points[i2].moved_point_location, 10);
              FIELD_BL (moved_chains[i1].moved_points[i2].moved_point_type, 91);
              FIELD_BL (moved_chains[i1].moved_points[i2].moved_point_category, 92);
              FIELD_BL (moved_chains[i1].moved_points[i2].moved_point_index, 93);
              FIELD_T (moved_chains[i1].moved_points[i2].moved_point_group, 1);
              FIELD_HANDLE (moved_chains[i1].moved_points[i2].moved_point_primary_object, 4, 330);
              FIELD_HANDLE (moved_chains[i1].moved_points[i2].moved_point_secondary_object, 4, 331);
              FIELD_BS (moved_chains[i1].moved_points[i2].moved_point_tag, 94);
          AEC_END_REPEAT (moved_chains[i1].moved_points)
      AEC_END_REPEAT (moved_chains)
      FIELD_BL (num_moved_index_chains, 0);
      AEC_REPEAT (_obj->num_moved_index_chains, moved_index_chains, Dwg_AECDbDispPropsDimGroup_moved_index_chains, i1)
          FIELD_BL (moved_index_chains[i1].num_moved_point_indices, 0);
          FIELD_VECTOR (moved_index_chains[i1].moved_point_indices, BL, moved_index_chains[i1].num_moved_point_indices, 0);
      AEC_END_REPEAT (moved_index_chains)
      FIELD_BL (num_offset_chains, 0);
      AEC_REPEAT (_obj->num_offset_chains, offset_chains, Dwg_AECDbDispPropsDimGroup_offset_chains, i1)
          FIELD_BL (offset_chains[i1].num_ext_line_offsets, 0);
          AEC_3BD_VECTOR (offset_chains[i1].ext_line_offsets, offset_chains[i1].num_ext_line_offsets, 0);
      AEC_END_REPEAT (offset_chains)
    }
  FIELD_B (is_use_fixed_length_extension_lines, 70);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsDisplayTheme)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecDbDispPropsDisplayTheme)
  AEC_VERSION (AECDbDispPropsDisplayTheme, 1);
  AEC_SUB (array_48, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsOpeningBase)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecDbDispPropsOpeningBase)
  AEC_VERSION (AECDbDispPropsOpeningBase, 1);
  AEC_SUB (array_48, AECImpArray);
  FIELD_RC (is_container_cut_plane_used, 71);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsDoor)
  AEC_BASE (AECDbDispPropsOpeningBase);
  SUBCLASS (AecDbDispPropsDoor)
  AEC_VERSION (AECDbDispPropsDoor, 1);
  AEC_SUB (unknown_98, AECImpArray);
  FIELD_RC (unknown_d8, 71);
  if (_obj->version >= 60)
    {
      FIELD_BD (open_percent, 72);
    }
  else
    {
      FIELD_RC (open_percent_rc, 72);
    }
  if (_obj->version >= 40)
    {
      AEC_SUB (unknown_e8, AECImpArray);
      if ((_obj->unknown_d8 & 16) == 0)
        {
          AEC_SUB (unknown_128, AECImpArray);
          AEC_SUB (unknown_168, AECImpArray);
        }
      FIELD_BD (arrow_head_size, 0);
      FIELD_BD (arrow_offset, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsDoorNominal)
  AEC_BASE (AECDbDispPropsOpeningBase);
  SUBCLASS (AecDbDispPropsDoorNominal)
  AEC_VERSION (AECDbDispPropsDoorNominal, 1);
  AEC_SUB (array_98, AECImpArray);
  if (_obj->version >= 40)
    {
      AEC_SUB (array_d8, AECImpArray);
      AEC_SUB (array_118, AECImpArray);
    }
  FIELD_RC (flags, 71);
  if (_obj->version >= 60)
    {
      FIELD_BD (open_percent, 72);
    }
  else
    {
      FIELD_RC (open_percent_rc, 72);
    }
  if (_obj->version >= 40)
    {
      FIELD_BD (arrow_head_size, 0);
      FIELD_BD (arrow_offset, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsDoorPlanGer)
  AEC_BASE (AECDbDispPropsDoor);
  SUBCLASS (AecDbDispPropsDoorPlanGer)
  AEC_VERSION (AECDbDispPropsDoorPlanGer, 40);
  FIELD_RC (num_bifold_chains, 280);
  FIELD_RC (num_double_bifold_chains, 281);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsDoorPlan100)
  AEC_BASE (AECDbDispPropsDoorPlanGer);
  AEC_VERSION (AECDbDispPropsDoorPlan100, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsDoorPlan50)
  AEC_BASE (AECDbDispPropsDoorPlanGer);
  AEC_VERSION (AECDbDispPropsDoorPlan50, 40);
  FIELD_RC (frame_display_type, 71);
  FIELD_BD (a_extenstion, 40);
  FIELD_BD (b_extenstion, 41);
  FIELD_B (is_draw_panel_as_single_line, 0);
  FIELD_BD (width_extension, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsDoorThresholdPlan)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecDbDispPropsDoorThresholdPlan)
  AEC_VERSION (AECDbDispPropsDoorThresholdPlan, 40);
  AEC_OBJ (obj_48);
  AEC_OBJ (obj_50);
  FIELD_BD (swing_extension, 40);
  FIELD_BD (other_extension, 41);
  FIELD_BD (swing_depth, 42);
  FIELD_BD (other_depth, 43);
  AEC_SUB (array_78, AECImpArray);
  AEC_SUB (array_b8, AECImpArray);
  FIELD_RC (unknown_f8, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsDoorThresholdSymbolPlan)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecDbDispPropsDoorThresholdSymbolPlan)
  AEC_VERSION (AECDbDispPropsDoorThresholdSymbolPlan, 1);
  AEC_OBJ (obj_48);
  FIELD_RC (threshold_symbol, 0);
  FIELD_BD (symbol_constant_x, 0);
  FIELD_BD (symbol_constant_y, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsEditInPlaceProfile)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecDbDispPropsEditInPlaceProfile)
  AEC_VERSION (AECDbDispPropsEditInPlaceProfile, 1);
  AEC_SUB (array_48, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsEnt)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecDbDispPropsEnt)
  AEC_VERSION (AECDbDispPropsEnt, 1);
  AEC_OBJ (obj_48);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsEntRef)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecDbDispPropsEntRef)
  AEC_VERSION (AECDbDispPropsEntRef, 1);
  FIELD_BD (bd40, 40);
  AEC_SUB (array_50, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsGridAssemblyModel)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecDbDispPropsGridAssemblyModel)
  AEC_VERSION (AECDbDispPropsGridAssemblyModel, 40);
  FIELD_BS (is_mitres_at_frame_corners_shown, 0);
  AEC_SUB (array_48, AECImpArray);
  AEC_SUB (array_88, AECImpArray);
  FIELD_BD (cell_marker_size, 40);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsGridAssemblyPlan)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecDbDispPropsGridAssemblyPlan)
  AEC_VERSION (AECDbDispPropsGridAssemblyPlan, 1);
  FIELD_BS (flags, 70);
  AEC_SUB (display_components, AECImpArray);
  AEC_SUB (custom_display_components, AECImpArray);
  AEC_SUB (hatch_components, AECImpArray);
  FIELD_BL (num_cut_plane_heights, 0);
  FIELD_VECTOR (cut_plane_heights, BD, num_cut_plane_heights, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsLayoutCurve)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecDbDispPropsLayoutCurve)
  AEC_VERSION (AECDbDispPropsLayoutCurve, 1);
  AEC_SUB (array_48, AECImpArray);
  FIELD_BD (bd40, 40);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsLayoutGrid2d)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecDbDispPropsLayoutGrid2d)
  AEC_VERSION (AECDbDispPropsLayoutGrid2d, 1);
  AEC_SUB (array_48, AECImpArray);
  FIELD_BD (node_radius, 40);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsLayoutGrid3d)
  AEC_BASE (AECDbDispPropsLayoutGrid2d);
  SUBCLASS (AecDbDispPropsLayoutGrid3d)
  AEC_VERSION (AECDbDispPropsLayoutGrid3d, 1);
  AEC_SUB (array_98, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsMaskBlock)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecDbDispPropsMaskBlock)
  AEC_VERSION (AECDbDispPropsMaskBlock, 1);
  AEC_SUB (array_48, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsMassElem)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecDbDispPropsMassElem)
  AEC_VERSION (AECDbDispPropsMassElem, 1);
  AEC_SUB (array_48, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsMassElemPlanCommon)
  AEC_BASE (AECDbDispPropsMassElem);
  SUBCLASS (AecDbDispPropsMassElemPlanCommon)
  AEC_VERSION (AECDbDispPropsMassElemPlanCommon, 40);
  AEC_SUB (array_90, AECImpArray);
  FIELD_BD (cut_height, 40);
  FIELD_RC (unknown_d8, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsMassGroup)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecDbDispPropsMassGroup)
  AEC_VERSION (AECDbDispPropsMassGroup, 1);
  FIELD_BD (marker_size, 40);
  AEC_SUB (array_48, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsMassGroupPlanCommon)
  AEC_BASE (AECDbDispPropsMassGroup);
  SUBCLASS (AecDbDispPropsMassGroupPlanCommon)
  AEC_VERSION (AECDbDispPropsMassGroupPlanCommon, 40);
  AEC_SUB (array_98, AECImpArray);
  FIELD_BD (cut_height, 40);
  FIELD_RC (unknown_e0, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsMaterial)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecDbDispPropsMaterial)
  AEC_VERSION (AECDbDispPropsMaterial, 1);
  AEC_SUB (array_48, AECImpArray);
  AEC_SUB (array_88, AECImpArray);
  FIELD_BL (unknown_c8, 0);
  FIELD_HANDLE (render_material, 5, 0);
  FIELD_HANDLE (cut_surface_material, 5, 0);
  FIELD_HANDLE (sectioned_body_material, 5, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsOpening)
  AEC_BASE (AECDbDispPropsOpeningBase);
  SUBCLASS (AecDbDispPropsOpening)
  AEC_VERSION (AECDbDispPropsOpening, 1);
  AEC_SUB (array_98, AECImpArray);
  if (_obj->version >= 40)
    {
      FIELD_RC (unknown_d8, 0);
      if ((_obj->unknown_d8 & 1) == 0)
        {
          AEC_SUB (array_e0, AECImpArray);
          FIELD_RC (fill_type, 0);
        }
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsOpeningPlanCommon)
  AEC_BASE (AECDbDispPropsOpening);
  SUBCLASS (AecDbDispPropsOpeningPlanCommon)
  AEC_VERSION (AECDbDispPropsOpeningPlanCommon, 40);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsOpeningPlanCommonHatched)
  AEC_BASE (AECDbDispPropsOpeningPlanCommon);
  SUBCLASS (AecDbDispPropsOpeningPlanCommonHatched)
  AEC_VERSION (AECDbDispPropsOpeningPlanCommonHatched, 1);
  FIELD_RC (rc71, 71);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsOpeningSillPlan)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecDbDispPropsOpeningSillPlan)
  AEC_VERSION (AECDbDispPropsOpeningSillPlan, 1);
  AEC_OBJ (obj_48);
  AEC_OBJ (obj_50);
  FIELD_BD (sill_a_extension, 40);
  FIELD_BD (sill_b_extension, 41);
  FIELD_BD (sill_a_depth, 42);
  FIELD_BD (sill_b_depth, 43);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsPolygonModel)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecDbDispPropsPolygonModel)
  AEC_VERSION (AECDbDispPropsPolygonModel, 1);
  AEC_SUB (array_48, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsPolygonTrueColour)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecDbDispPropsPolygonTrueColour)
  AEC_VERSION (AECDbDispPropsPolygonTrueColour, 1);
  FIELD_RC (exterior_fill_color_red, 0);
  FIELD_RC (exterior_fill_color_green, 0);
  FIELD_RC (exterior_fill_color_blue, 0);
  FIELD_RC (interior_fill_color_red, 0);
  FIELD_RC (interior_fill_color_green, 0);
  FIELD_RC (interior_fill_color_blue, 0);
  FIELD_BS (exterior_fill_type, 0);
  FIELD_BS (interior_fill_type, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsRailingModel)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecDbDispPropsRailingModel)
  AEC_VERSION (AECDbDispPropsRailingModel, 1);
  AEC_SUB (array_48, AECImpArray);
  AEC_SUB (custom_blocks, AECImpArray);
  FIELD_RC (flags, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsRailingPlan)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecDbDispPropsRailingPlan)
  AEC_VERSION (AECDbDispPropsRailingPlan, 1);
  AEC_SUB (array_48, AECImpArray);
  AEC_SUB (array_88, AECImpArray);
  FIELD_BD (elevation, 40);
  FIELD_BD (distance, 41);
  FIELD_BD (angle, 42);
  AEC_SUB (profiles, AECImpArray);
  FIELD_RC (is_disable_custom_profiles, 71);
  if (_obj->version >= 50)
    {
      AEC_SUB (array_c8, AECImpArray);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsRailingPlanCommon)
  AEC_BASE (AECDbDispPropsRailingPlan);
  SUBCLASS (AecDbDispPropsRailingPlanCommon)
  AEC_VERSION (AECDbDispPropsRailingPlanCommon, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsRailingPlan100)
  AEC_BASE (AECDbDispPropsRailingPlanCommon);
  AEC_VERSION (AECDbDispPropsRailingPlan100, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsRailingPlan50)
  AEC_BASE (AECDbDispPropsRailingPlanCommon);
  AEC_VERSION (AECDbDispPropsRailingPlan50, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsRoof)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecDbDispPropsRoof)
  AEC_VERSION (AECDbDispPropsRoof, 1);
  AEC_SUB (array_48, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsSlab)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecDbDispPropsSlab)
  AEC_VERSION (AECDbDispPropsSlab, 1);
  AEC_OBJ (obj_48);
  AEC_OBJ (obj_50);
  AEC_SUB (array_58, AECImpArray);
  AEC_SUB (array_98, AECImpArray);
  AEC_SUB (array_d8, AECImpArray);
  AEC_OBJ (obj_118);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsRoofSlab)
  AEC_BASE (AECDbDispPropsSlab);
  SUBCLASS (AecDbDispPropsRoofSlab)
  AEC_VERSION (AECDbDispPropsRoofSlab, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsSlabPlan)
  AEC_BASE (AECDbDispPropsSlab);
  SUBCLASS (AecDbDispPropsSlabPlan)
  AEC_VERSION (AECDbDispPropsSlabPlan, 1);
  AEC_OBJ (obj_128);
  AEC_OBJ (obj_130);
  AEC_OBJ (obj_138);
  AEC_OBJ (obj_140);
  AEC_OBJ (obj_148);
  AEC_SUB (hatches, AECImpArray);
  FIELD_BD (cut_plane, 40);
  if (_obj->version >= 40)
    {
      FIELD_RC (is_override_cut_plane, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsRoofSlabPlan)
  AEC_BASE (AECDbDispPropsSlabPlan);
  SUBCLASS (AecDbDispPropsRoofSlabPlan)
  AEC_VERSION (AECDbDispPropsRoofSlabPlan, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsScheduleTable)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecDbDispPropsScheduleTable)
  AEC_VERSION (AECDbDispPropsScheduleTable, 40);
  AEC_SUB (array_48, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsSlice)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecDbDispPropsSlice)
  AEC_VERSION (AECDbDispPropsSlice, 1);
  AEC_SUB (array_48, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsSpaceBoundary)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecDbDispPropsSpaceBoundary)
  AEC_VERSION (AECDbDispPropsSpaceBoundary, 1);
  AEC_SUB (array_48, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsSpaceDecomposed)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecDbDispPropsSpaceDecomposed)
  AEC_VERSION (AECDbDispPropsSpaceDecomposed, 1);
  FIELD_T (t1, 1);
  FIELD_T (tag_prefix, 2);
  FIELD_B (explode_result, 280);
  FIELD_HANDLE (tag_text_style, 5, 0);
  FIELD_HANDLE (dimension_text_style, 5, 0);
  FIELD_BD (tag_height, 40);
  FIELD_BD (dimension_height, 41);
  AEC_SUB (array_80, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsSpaceModel)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecDbDispPropsSpaceModel)
  AEC_VERSION (AECDbDispPropsSpaceModel, 1);
  AEC_SUB (array_48, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsSpacePlan)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecDbDispPropsSpacePlan)
  AEC_VERSION (AECDbDispPropsSpacePlan, 1);
  AEC_SUB (array_48, AECImpArray);
  if (_obj->version >= 50)
    {
      FIELD_BD (cut_plane, 0);
      FIELD_RC (is_override_cut_plane, 0);
      FIELD_BD (unknown_98, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsStairModel)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecDbDispPropsStairModel)
  AEC_VERSION (AECDbDispPropsStairModel, 40);
  AEC_SUB (array_48, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsStairPlan)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecDbDispPropsStairPlan)
  AEC_VERSION (AECDbDispPropsStairPlan, 1);
  AEC_SUB (array_48, AECImpArray);
  AEC_SUB (array_88, AECImpArray);
  FIELD_BD (cutplane_elevation, 40);
  FIELD_BD (cutplane_distance, 41);
  FIELD_BD (cutplane_angle, 44);
  FIELD_BD (arrow_size, 42);
  FIELD_HANDLE (arrow_dim_style, 5, 340);
  FIELD_BD (arrow_offset, 43);
  FIELD_BS (break_mark_type, 70);
  FIELD_HANDLE (break_mark_block, 5, 341);
  FIELD_B (is_stair_line_for_each_filight, 74);
  FIELD_BS (path_shape, 75);
  FIELD_BS (path_applied_to, 76);
  FIELD_B (standart_arrow, 77);
  if (_obj->version >= 40)
    {
      FIELD_HANDLE (text_style, 5, 0);
      FIELD_BD (text_height, 0);
      FIELD_2RD (text_offset, 0);
      FIELD_BS (first_riser_number, 0);
      FIELD_BS (text_alignment, 0);
      FIELD_BS (text_justification, 0);
      FIELD_BS (text_orientation, 0);
      FIELD_BS (flags, 0);
      AEC_SUB (array_148, AECImpArray);
      if (_obj->version >= 50)
        {
          AEC_SUB (array_188, AECImpArray);
          if (_obj->version >= 60)
            {
              FIELD_BD (cut_line_extension, 0);
              FIELD_B (cut_line_extension_b, 0);
            }
        }
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsStairPlanCommon)
  AEC_BASE (AECDbDispPropsStairPlan);
  SUBCLASS (AecDbDispPropsStairPlanCommon)
  AEC_VERSION (AECDbDispPropsStairPlanCommon, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsStairPlan100)
  AEC_BASE (AECDbDispPropsStairPlanCommon);
  AEC_VERSION (AECDbDispPropsStairPlan100, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsStairPlan50)
  AEC_BASE (AECDbDispPropsStairPlanCommon);
  AEC_VERSION (AECDbDispPropsStairPlan50, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsStairPlanOverlapping)
  AEC_BASE (AECDbDispPropsStairPlan);
  SUBCLASS (AecDbDispPropsStairPlanOverlapping)
  AEC_VERSION (AECDbDispPropsStairPlanOverlapping, 1);
  if (_obj->version >= 50)
    {
      AEC_SUB (array_1e0, AECImpArray);
    }
  AEC_SUB (array_220, AECImpArray);
  AEC_SUB (array_260, AECImpArray);
  if (_obj->version >= 50)
    {
      AEC_SUB (array_2a0, AECImpArray);
    }
  AEC_SUB (array_2e0, AECImpArray);
  AEC_SUB (array_320, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsWall)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecDbDispPropsWall)
  AEC_VERSION (AECDbDispPropsWall, 1);
  AEC_SUB (array_48, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsWallGraph)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecDbDispPropsWallGraph)
  AEC_VERSION (AECDbDispPropsWallGraph, 1);
  AEC_SUB (array_48, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsWallModel)
  AEC_BASE (AECDbDispPropsWall);
  SUBCLASS (AecDbDispPropsWallModel)
  AEC_VERSION (AECDbDispPropsWallModel, 1);
  FIELD_B (is_display_opening_endcaps, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsWallPlan)
  AEC_BASE (AECDbDispPropsWall);
  SUBCLASS (AecDbDispPropsWallPlan)
  AEC_VERSION (AECDbDispPropsWallPlan, 1);
  AEC_SUB (array_90, AECImpArray);
  AEC_SUB (array_d0, AECImpArray);
  FIELD_BD (cut_plane, 40);
  FIELD_BL (num_miter_draw_for_comp, 0);
  FIELD_BL (num_miter_draw_for_comp_2, 0);
  FIELD_BL (miter_draw_for_comp_size, 0);
  AEC_REPEAT (_obj->num_miter_draw_for_comp, miter_draw_for_comp, Dwg_AECDbDispPropsWallPlan_miter_draw_for_comp, i1)
      FIELD_BL (miter_draw_for_comp[i1].miter_draw_for_comp, 0);
  AEC_END_REPEAT (miter_draw_for_comp)
  FIELD_BS (flags, 70);
  if ((_obj->flags & 256) != 0)
    {
      FIELD_BL (num_plane_heights, 0);
      FIELD_VECTOR (plane_heights, BD, num_plane_heights, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsWallSchem)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecDbDispPropsWallSchem)
  AEC_VERSION (AECDbDispPropsWallSchem, 40);
  AEC_SUB (array_48, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsXSectionCmn)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecDbDispPropsXSectionCmn)
  AEC_VERSION (AECDbDispPropsXSectionCmn, 1);
  AEC_SUB (array_48, AECImpArray);
  AEC_SUB (array_88, AECImpArray);
  AEC_SUB (array_c8, AECImpArray);
  AEC_SUB (array_108, AECImpArray);
  AEC_SUB (array_148, AECImpArray);
  AEC_SUB (array_188, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsWallXSection)
  AEC_BASE (AECDbDispPropsXSectionCmn);
  SUBCLASS (AecDbDispPropsWallXSection)
  AEC_VERSION (AECDbDispPropsWallXSection, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsWindow)
  AEC_BASE (AECDbDispPropsOpeningBase);
  SUBCLASS (AecDbDispPropsWindow)
  AEC_VERSION (AECDbDispPropsWindow, 1);
  AEC_SUB (array_98, AECImpArray);
  FIELD_RC (flags, 71);
  if (_obj->version >= 60)
    {
      FIELD_BD (open_percent, 72);
    }
  else
    {
      FIELD_RC (open_percent_rc, 72);
    }
  AEC_SUB (muntins_blocks, AECImpArray);
  if (_obj->version >= 40 && (_obj->flags & 16) == 0)
    {
      AEC_SUB (array_128, AECImpArray);
      AEC_SUB (array_168, AECImpArray);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsWindowAssemblySillPlan)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecDbDispPropsWindowAssemblySillPlan)
  AEC_VERSION (AECDbDispPropsWindowAssemblySillPlan, 1);
  AEC_OBJ (obj_48);
  AEC_OBJ (obj_50);
  FIELD_BD (sill_a_extension, 40);
  FIELD_BD (sill_b_extension, 41);
  FIELD_BD (sill_a_depth, 42);
  FIELD_BD (sill_b_depth, 43);
  if (_obj->version > 40)
    {
      AEC_SUB (array_78, AECImpArray);
      AEC_SUB (array_b8, AECImpArray);
      FIELD_RC (is_container_cut_plane_used, 71);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsWindowNominal)
  AEC_BASE (AECDbDispPropsOpeningBase);
  SUBCLASS (AecDbDispPropsWindowNominal)
  AEC_VERSION (AECDbDispPropsWindowNominal, 1);
  AEC_SUB (array_98, AECImpArray);
  if (_obj->version >= 40)
    {
      AEC_SUB (array_d8, AECImpArray);
      AEC_SUB (array_118, AECImpArray);
    }
  FIELD_RC (unknown_88, 71);
  if (_obj->version >= 60)
    {
      FIELD_BD (open_percent, 72);
    }
  else
    {
      FIELD_RC (open_percent_rc, 72);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsWindowPlan100)
  AEC_BASE (AECDbDispPropsWindow);
  AEC_VERSION (AECDbDispPropsWindowPlan100, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsWindowPlan50)
  AEC_BASE (AECDbDispPropsWindow);
  AEC_VERSION (AECDbDispPropsWindowPlan50, 40);
  FIELD_RC (frame_display_type, 71);
  FIELD_BD (frame_offset, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsWindowSillPlan)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecDbDispPropsWindowSillPlan)
  AEC_VERSION (AECDbDispPropsWindowSillPlan, 40);
  AEC_OBJ (obj_48);
  AEC_OBJ (obj_50);
  FIELD_BD (sill_a_extension, 40);
  FIELD_BD (sill_b_extension, 41);
  FIELD_BD (sill_a_depth, 42);
  FIELD_BD (sill_b_depth, 43);
  AEC_SUB (array_78, AECImpArray);
  AEC_SUB (array_b8, AECImpArray);
  FIELD_RC (unknown_f8, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsZone)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecDbDispPropsZone)
  AEC_VERSION (AECDbDispPropsZone, 1);
  AEC_SUB (array_48, AECImpArray);
  FIELD_3BD (width, 0);
  FIELD_B (is_user_defined_scaling, 0);
  FIELD_HANDLE (name_text_style, 5, 0);
  FIELD_BD (name_text_height, 0);
  FIELD_B (is_draw_all_zones, 0);
  FIELD_BD (arrow_size, 0);
  FIELD_BD (unknown_c8, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRep2dSection)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AecDbDispRep2dSection)
  AEC_VERSION (AECDbDispRep2dSection, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepAnchor)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AecDbDispRepAnchor)
  AEC_VERSION (AECDbDispRepAnchor, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepAnchorEntToNode)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AecDbDispRepAnchorEntToNode)
  AEC_VERSION (AECDbDispRepAnchorEntToNode, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepAnchorBubToGrid)
  AEC_BASE (AECDbDispRepAnchorEntToNode);
  SUBCLASS (AecDbDispRepAnchorBubToGrid)
  AEC_VERSION (AECDbDispRepAnchorBubToGrid, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepAnchorBubToGridMdl)
  AEC_BASE (AECDbDispRepAnchorBubToGrid);
  SUBCLASS (AecDbDispRepAnchorBubToGridMdl)
  AEC_VERSION (AECDbDispRepAnchorBubToGridMdl, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepAnchorBubToGridRcp)
  AEC_BASE (AECDbDispRepAnchorBubToGrid);
  SUBCLASS (AecDbDispRepAnchorBubToGridRcp)
  AEC_VERSION (AECDbDispRepAnchorBubToGridRcp, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepAnchorTagToEnt)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AecDbDispRepAnchorTagToEnt)
  AEC_VERSION (AECDbDispRepAnchorTagToEnt, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepAnchorExtendedTagToEnt)
  AEC_BASE (AECDbDispRepAnchorTagToEnt);
  SUBCLASS (AecDbDispRepAnchorExtendedTagToEnt)
  AEC_VERSION (AECDbDispRepAnchorExtendedTagToEnt, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepProfileBased)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AecDbDispRepProfileBased)
  AEC_VERSION (AECDbDispRepProfileBased, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepArea)
  AEC_BASE (AECDbDispRepProfileBased);
  SUBCLASS (AecDbDispRepArea)
  AEC_VERSION (AECDbDispRepArea, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepArea100)
  AEC_BASE (AECDbDispRepArea);
  AEC_VERSION (AECDbDispRepArea100, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepArea50)
  AEC_BASE (AECDbDispRepArea);
  AEC_VERSION (AECDbDispRepArea50, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepAreaDecomposed)
  AEC_BASE (AECDbDispRepProfileBased);
  SUBCLASS (AecDbDispRepAreaDecomposed)
  AEC_VERSION (AECDbDispRepAreaDecomposed, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepAreaGroup)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AecDbDispRepAreaGroup)
  AEC_VERSION (AECDbDispRepAreaGroup, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepAreaGroup100)
  AEC_BASE (AECDbDispRepAreaGroup);
  AEC_VERSION (AECDbDispRepAreaGroup100, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepAreaGroup50)
  AEC_BASE (AECDbDispRepAreaGroup);
  AEC_VERSION (AECDbDispRepAreaGroup50, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepClipVol)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AecDbDispRepClipVol)
  AEC_VERSION (AECDbDispRepClipVol, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepClipVolModel)
  AEC_BASE (AECDbDispRepClipVol);
  SUBCLASS (AecDbDispRepClipVolModel)
  AEC_VERSION (AECDbDispRepClipVolModel, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepBdgElevLineModel)
  AEC_BASE (AECDbDispRepClipVolModel);
  SUBCLASS (AecDbDispRepBdgElevLineModel)
  AEC_VERSION (AECDbDispRepBdgElevLineModel, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepBdgElevLinePlan)
  AEC_BASE (AECDbDispRepClipVol);
  SUBCLASS (AecDbDispRepBdgElevLinePlan)
  AEC_VERSION (AECDbDispRepBdgElevLinePlan, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepBdgElevLinePlan100)
  AEC_BASE (AECDbDispRepBdgElevLinePlan);
  AEC_VERSION (AECDbDispRepBdgElevLinePlan100, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepBdgElevLinePlan50)
  AEC_BASE (AECDbDispRepBdgElevLinePlan);
  AEC_VERSION (AECDbDispRepBdgElevLinePlan50, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepBdgElevLineRcp)
  AEC_BASE (AECDbDispRepBdgElevLinePlan);
  SUBCLASS (AecDbDispRepBdgElevLineRcp)
  AEC_VERSION (AECDbDispRepBdgElevLineRcp, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepBdgSectionLineModel)
  AEC_BASE (AECDbDispRepClipVolModel);
  SUBCLASS (AecDbDispRepBdgSectionLineModel)
  AEC_VERSION (AECDbDispRepBdgSectionLineModel, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepBdgSectionLinePlan)
  AEC_BASE (AECDbDispRepClipVol);
  SUBCLASS (AecDbDispRepBdgSectionLinePlan)
  AEC_VERSION (AECDbDispRepBdgSectionLinePlan, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepBdgSectionLinePlan100)
  AEC_BASE (AECDbDispRepBdgSectionLinePlan);
  AEC_VERSION (AECDbDispRepBdgSectionLinePlan100, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepBdgSectionLinePlan50)
  AEC_BASE (AECDbDispRepBdgSectionLinePlan);
  AEC_VERSION (AECDbDispRepBdgSectionLinePlan50, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepBdgSectionLineRcp)
  AEC_BASE (AECDbDispRepBdgSectionLinePlan);
  SUBCLASS (AecDbDispRepBdgSectionLineRcp)
  AEC_VERSION (AECDbDispRepBdgSectionLineRcp, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepClipVolResult)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AecDbDispRepClipVolResult)
  AEC_VERSION (AECDbDispRepClipVolResult, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepBdgSectionModel)
  AEC_BASE (AECDbDispRepClipVolResult);
  SUBCLASS (AecDbDispRepBdgSectionModel)
  AEC_VERSION (AECDbDispRepBdgSectionModel, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepClipVolResSubDiv)
  AEC_BASE (AECDbDispRepClipVolResult);
  SUBCLASS (AecDbDispRepClipVolResSubDiv)
  AEC_VERSION (AECDbDispRepClipVolResSubDiv, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepBdgSectionSubDiv)
  AEC_BASE (AECDbDispRepClipVolResSubDiv);
  SUBCLASS (AecDbDispRepBdgSectionSubDiv)
  AEC_VERSION (AECDbDispRepBdgSectionSubDiv, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepCamera)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AecDbDispRepCamera)
  AEC_VERSION (AECDbDispRepCamera, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepLayoutGrid2d)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AecDbDispRepLayoutGrid2d)
  AEC_VERSION (AECDbDispRepLayoutGrid2d, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepCeilingGrid)
  AEC_BASE (AECDbDispRepLayoutGrid2d);
  SUBCLASS (AecDbDispRepCeilingGrid)
  AEC_VERSION (AECDbDispRepCeilingGrid, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepCeilingGridModel)
  AEC_BASE (AECDbDispRepCeilingGrid);
  SUBCLASS (AecDbDispRepCeilingGridModel)
  AEC_VERSION (AECDbDispRepCeilingGridModel, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepCeilingGridPlan100)
  AEC_BASE (AECDbDispRepCeilingGrid);
  AEC_VERSION (AECDbDispRepCeilingGridPlan100, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepCeilingGridPlan50)
  AEC_BASE (AECDbDispRepCeilingGrid);
  AEC_VERSION (AECDbDispRepCeilingGridPlan50, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepCeilingGridRcp)
  AEC_BASE (AECDbDispRepCeilingGrid);
  SUBCLASS (AecDbDispRepCeilingGridRcp)
  AEC_VERSION (AECDbDispRepCeilingGridRcp, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepClipVolPlan)
  AEC_BASE (AECDbDispRepClipVol);
  SUBCLASS (AecDbDispRepClipVolPlan)
  AEC_VERSION (AECDbDispRepClipVolPlan, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepColumnGrid)
  AEC_BASE (AECDbDispRepLayoutGrid2d);
  SUBCLASS (AecDbDispRepColumnGrid)
  AEC_VERSION (AECDbDispRepColumnGrid, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepColumnGridModel)
  AEC_BASE (AECDbDispRepColumnGrid);
  SUBCLASS (AecDbDispRepColumnGridModel)
  AEC_VERSION (AECDbDispRepColumnGridModel, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepColumnGridPlan100)
  AEC_BASE (AECDbDispRepColumnGrid);
  AEC_VERSION (AECDbDispRepColumnGridPlan100, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepColumnGridPlan50)
  AEC_BASE (AECDbDispRepColumnGrid);
  AEC_VERSION (AECDbDispRepColumnGridPlan50, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepColumnGridRcp)
  AEC_BASE (AECDbDispRepColumnGrid);
  SUBCLASS (AecDbDispRepColumnGridRcp)
  AEC_VERSION (AECDbDispRepColumnGridRcp, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepConfig)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbDispRepConfig)
  AEC_VERSION (AECDbDispRepConfig, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepGridAssembly)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AecDbDispRepGridAssembly)
  AEC_VERSION (AECDbDispRepGridAssembly, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepCurtainWallLayout)
  AEC_BASE (AECDbDispRepGridAssembly);
  SUBCLASS (AecDbDispRepCurtainWallLayout)
  AEC_VERSION (AECDbDispRepCurtainWallLayout, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepCurtainWallLayoutModel)
  AEC_BASE (AECDbDispRepCurtainWallLayout);
  SUBCLASS (AecDbDispRepCurtainWallLayoutModel)
  AEC_VERSION (AECDbDispRepCurtainWallLayoutModel, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepCurtainWallLayoutPlan)
  AEC_BASE (AECDbDispRepCurtainWallLayout);
  SUBCLASS (AecDbDispRepCurtainWallLayoutPlan)
  AEC_VERSION (AECDbDispRepCurtainWallLayoutPlan, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepCurtainWallLayoutPlan100)
  AEC_BASE (AECDbDispRepCurtainWallLayoutPlan);
  AEC_VERSION (AECDbDispRepCurtainWallLayoutPlan100, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepCurtainWallLayoutPlan50)
  AEC_BASE (AECDbDispRepCurtainWallLayoutPlan);
  AEC_VERSION (AECDbDispRepCurtainWallLayoutPlan50, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepCurtainWallLayoutXSection)
  AEC_BASE (AECDbDispRepCurtainWallLayout);
  SUBCLASS (AecDbDispRepCurtainWallLayoutXSection)
  AEC_VERSION (AECDbDispRepCurtainWallLayoutXSection, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepCurtainWallUnit)
  AEC_BASE (AECDbDispRepGridAssembly);
  SUBCLASS (AecDbDispRepCurtainWallUnit)
  AEC_VERSION (AECDbDispRepCurtainWallUnit, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepCurtainWallUnitModel)
  AEC_BASE (AECDbDispRepCurtainWallUnit);
  SUBCLASS (AecDbDispRepCurtainWallUnitModel)
  AEC_VERSION (AECDbDispRepCurtainWallUnitModel, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepCurtainWallUnitPlan)
  AEC_BASE (AECDbDispRepCurtainWallUnit);
  SUBCLASS (AecDbDispRepCurtainWallUnitPlan)
  AEC_VERSION (AECDbDispRepCurtainWallUnitPlan, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepCurtainWallUnitPlan100)
  AEC_BASE (AECDbDispRepCurtainWallUnitPlan);
  AEC_VERSION (AECDbDispRepCurtainWallUnitPlan100, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepCurtainWallUnitPlan50)
  AEC_BASE (AECDbDispRepCurtainWallUnitPlan);
  AEC_VERSION (AECDbDispRepCurtainWallUnitPlan50, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepCurtainWallUnitXSection)
  AEC_BASE (AECDbDispRepCurtainWallUnit);
  SUBCLASS (AecDbDispRepCurtainWallUnitXSection)
  AEC_VERSION (AECDbDispRepCurtainWallUnitXSection, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepDimGroup)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AecDbDispRepDimGroup)
  AEC_VERSION (AECDbDispRepDimGroup, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepDimGroupPlan)
  AEC_BASE (AECDbDispRepDimGroup);
  SUBCLASS (AecDbDispRepDimGroupPlan)
  AEC_VERSION (AECDbDispRepDimGroupPlan, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepDimGroupPlan100)
  AEC_BASE (AECDbDispRepDimGroup);
  AEC_VERSION (AECDbDispRepDimGroupPlan100, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepDimGroupPlan50)
  AEC_BASE (AECDbDispRepDimGroup);
  AEC_VERSION (AECDbDispRepDimGroupPlan50, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepDisplayTheme)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AecDbDispRepDisplayTheme)
  AEC_VERSION (AECDbDispRepDisplayTheme, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepOpeningBase)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AecDbDispRepOpeningBase)
  AEC_VERSION (AECDbDispRepOpeningBase, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepDoor)
  AEC_BASE (AECDbDispRepOpeningBase);
  SUBCLASS (AecDbDispRepDoor)
  AEC_VERSION (AECDbDispRepDoor, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepDoorModel)
  AEC_BASE (AECDbDispRepDoor);
  SUBCLASS (AecDbDispRepDoorModel)
  AEC_VERSION (AECDbDispRepDoorModel, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepDoorElev)
  AEC_BASE (AECDbDispRepDoorModel);
  SUBCLASS (AecDbDispRepDoorElev)
  AEC_VERSION (AECDbDispRepDoorElev, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepDoorPlan)
  AEC_BASE (AECDbDispRepDoor);
  SUBCLASS (AecDbDispRepDoorPlan)
  AEC_VERSION (AECDbDispRepDoorPlan, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepDoorNominal)
  AEC_BASE (AECDbDispRepDoorPlan);
  SUBCLASS (AecDbDispRepDoorNominal)
  AEC_VERSION (AECDbDispRepDoorNominal, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepDoorPlan50)
  AEC_BASE (AECDbDispRepDoorPlan);
  AEC_VERSION (AECDbDispRepDoorPlan50, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepDoorPlanHekto)
  AEC_BASE (AECDbDispRepDoorPlan);
  SUBCLASS (AecDbDispRepDoorPlanHekto)
  AEC_VERSION (AECDbDispRepDoorPlanHekto, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepDoorRcp)
  AEC_BASE (AECDbDispRepDoorPlan);
  SUBCLASS (AecDbDispRepDoorRcp)
  AEC_VERSION (AECDbDispRepDoorRcp, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepDoorThresholdPlan)
  AEC_BASE (AECDbDispRepOpeningBase);
  SUBCLASS (AecDbDispRepDoorThresholdPlan)
  AEC_VERSION (AECDbDispRepDoorThresholdPlan, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepDoorThresholdSymbolPlan)
  AEC_BASE (AECDbDispRepOpeningBase);
  SUBCLASS (AecDbDispRepDoorThresholdSymbolPlan)
  AEC_VERSION (AECDbDispRepDoorThresholdSymbolPlan, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepDoorXSection)
  AEC_BASE (AECDbDispRepDoor);
  SUBCLASS (AecDbDispRepDoorXSection)
  AEC_VERSION (AECDbDispRepDoorXSection, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepEditInPlaceProfile)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AecDbDispRepEditInPlaceProfile)
  AEC_VERSION (AECDbDispRepEditInPlaceProfile, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepEntRef)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AecDbDispRepEntRef)
  AEC_VERSION (AECDbDispRepEntRef, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepLayoutCurve)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AecDbDispRepLayoutCurve)
  AEC_VERSION (AECDbDispRepLayoutCurve, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepLayoutGrid3d)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AecDbDispRepLayoutGrid3d)
  AEC_VERSION (AECDbDispRepLayoutGrid3d, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepMaskBlockRef)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AecDbDispRepMaskBlockRef)
  AEC_VERSION (AECDbDispRepMaskBlockRef, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepMaskBlockRefRcp)
  AEC_BASE (AECDbDispRepMaskBlockRef);
  SUBCLASS (AecDbDispRepMaskBlockRefRcp)
  AEC_VERSION (AECDbDispRepMaskBlockRefRcp, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepMassElem)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AecDbDispRepMassElem)
  AEC_VERSION (AECDbDispRepMassElem, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepMassElemModel)
  AEC_BASE (AECDbDispRepMassElem);
  SUBCLASS (AecDbDispRepMassElemModel)
  AEC_VERSION (AECDbDispRepMassElemModel, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepMassElemPlanCommon)
  AEC_BASE (AECDbDispRepMassElem);
  SUBCLASS (AecDbDispRepMassElemPlanCommon)
  AEC_VERSION (AECDbDispRepMassElemPlanCommon, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepMassElemPlan100)
  AEC_BASE (AECDbDispRepMassElemPlanCommon);
  AEC_VERSION (AECDbDispRepMassElemPlan100, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepMassElemPlan50)
  AEC_BASE (AECDbDispRepMassElemPlanCommon);
  AEC_VERSION (AECDbDispRepMassElemPlan50, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepMassElemSchem)
  AEC_BASE (AECDbDispRepMassElem);
  SUBCLASS (AecDbDispRepMassElemSchem)
  AEC_VERSION (AECDbDispRepMassElemSchem, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepMassElemRcp)
  AEC_BASE (AECDbDispRepMassElemSchem);
  SUBCLASS (AecDbDispRepMassElemRcp)
  AEC_VERSION (AECDbDispRepMassElemRcp, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepMassElemXSection)
  AEC_BASE (AECDbDispRepMassElem);
  SUBCLASS (AecDbDispRepMassElemXSection)
  AEC_VERSION (AECDbDispRepMassElemXSection, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepMassGroup)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AecDbDispRepMassGroup)
  AEC_VERSION (AECDbDispRepMassGroup, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepMassGroupModel)
  AEC_BASE (AECDbDispRepMassGroup);
  SUBCLASS (AecDbDispRepMassGroupModel)
  AEC_VERSION (AECDbDispRepMassGroupModel, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepMassGroupPlan)
  AEC_BASE (AECDbDispRepMassGroup);
  SUBCLASS (AecDbDispRepMassGroupPlan)
  AEC_VERSION (AECDbDispRepMassGroupPlan, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepMassGroupPlan100)
  AEC_BASE (AECDbDispRepMassGroupPlan);
  AEC_VERSION (AECDbDispRepMassGroupPlan100, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepMassGroupPlan50)
  AEC_BASE (AECDbDispRepMassGroupPlan);
  AEC_VERSION (AECDbDispRepMassGroupPlan50, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepMassGroupPlanRcp)
  AEC_BASE (AECDbDispRepMassGroupPlan);
  SUBCLASS (AecDbDispRepMassGroupPlanRcp)
  AEC_VERSION (AECDbDispRepMassGroupPlanRcp, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepMassGroupRcp)
  AEC_BASE (AECDbDispRepMassGroupPlan);
  SUBCLASS (AecDbDispRepMassGroupRcp)
  AEC_VERSION (AECDbDispRepMassGroupRcp, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepMassGroupXSection)
  AEC_BASE (AECDbDispRepMassGroup);
  SUBCLASS (AecDbDispRepMassGroupXSection)
  AEC_VERSION (AECDbDispRepMassGroupXSection, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepMaterial)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AecDbDispRepMaterial)
  AEC_VERSION (AECDbDispRepMaterial, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSDbDispRepMember)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AecsDbDispRepMember)
  AEC_VERSION (AECSDbDispRepMember, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepMemberXSection)
  AEC_BASE (AECSDbDispRepMember);
  SUBCLASS (AecDbDispRepMemberXSection)
  AEC_VERSION (AECDbDispRepMemberXSection, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepMvBlockRef)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AecDbDispRepMvBlockRef)
  AEC_VERSION (AECDbDispRepMvBlockRef, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepMvBlockRefModel)
  AEC_BASE (AECDbDispRepMvBlockRef);
  SUBCLASS (AecDbDispRepMvBlockRefModel)
  AEC_VERSION (AECDbDispRepMvBlockRefModel, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepMvBlockRefPlan100)
  AEC_BASE (AECDbDispRepMvBlockRef);
  AEC_VERSION (AECDbDispRepMvBlockRefPlan100, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepMvBlockRefPlan50)
  AEC_BASE (AECDbDispRepMvBlockRef);
  AEC_VERSION (AECDbDispRepMvBlockRefPlan50, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepMvBlockRefRcp)
  AEC_BASE (AECDbDispRepMvBlockRef);
  SUBCLASS (AecDbDispRepMvBlockRefRcp)
  AEC_VERSION (AECDbDispRepMvBlockRefRcp, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepOpening)
  AEC_BASE (AECDbDispRepOpeningBase);
  SUBCLASS (AecDbDispRepOpening)
  AEC_VERSION (AECDbDispRepOpening, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepOpeningModel)
  AEC_BASE (AECDbDispRepOpening);
  SUBCLASS (AecDbDispRepOpeningModel)
  AEC_VERSION (AECDbDispRepOpeningModel, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepOpeningPlanCommon)
  AEC_BASE (AECDbDispRepOpening);
  SUBCLASS (AecDbDispRepOpeningPlanCommon)
  AEC_VERSION (AECDbDispRepOpeningPlanCommon, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepOpeningPlanCommonHatched)
  AEC_BASE (AECDbDispRepOpeningPlanCommon);
  SUBCLASS (AecDbDispRepOpeningPlanCommonHatched)
  AEC_VERSION (AECDbDispRepOpeningPlanCommonHatched, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepOpeningPlan100)
  AEC_BASE (AECDbDispRepOpeningPlanCommonHatched);
  AEC_VERSION (AECDbDispRepOpeningPlan100, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepOpeningPlan50)
  AEC_BASE (AECDbDispRepOpeningPlanCommonHatched);
  AEC_VERSION (AECDbDispRepOpeningPlan50, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepOpeningPlanReflected)
  AEC_BASE (AECDbDispRepOpeningPlanCommon);
  SUBCLASS (AecDbDispRepOpeningPlanReflected)
  AEC_VERSION (AECDbDispRepOpeningPlanReflected, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepOpeningSillPlan)
  AEC_BASE (AECDbDispRepOpeningBase);
  SUBCLASS (AecDbDispRepOpeningSillPlan)
  AEC_VERSION (AECDbDispRepOpeningSillPlan, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepPolygon)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AecDbDispRepPolygon)
  AEC_VERSION (AECDbDispRepPolygon, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepPolygonModel)
  AEC_BASE (AECDbDispRepPolygon);
  SUBCLASS (AecDbDispRepPolygonModel)
  AEC_VERSION (AECDbDispRepPolygonModel, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepPolygonTrueColour)
  AEC_BASE (AECDbDispRepPolygon);
  SUBCLASS (AecDbDispRepPolygonTrueColour)
  AEC_VERSION (AECDbDispRepPolygonTrueColour, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepRailing)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AecDbDispRepRailing)
  AEC_VERSION (AECDbDispRepRailing, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepRailingModel)
  AEC_BASE (AECDbDispRepRailing);
  SUBCLASS (AecDbDispRepRailingModel)
  AEC_VERSION (AECDbDispRepRailingModel, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepRailingPlan)
  AEC_BASE (AECDbDispRepRailing);
  SUBCLASS (AecDbDispRepRailingPlan)
  AEC_VERSION (AECDbDispRepRailingPlan, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepRailingPlanCommon)
  AEC_BASE (AECDbDispRepRailingPlan);
  SUBCLASS (AecDbDispRepRailingPlanCommon)
  AEC_VERSION (AECDbDispRepRailingPlanCommon, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepRailingPlan100)
  AEC_BASE (AECDbDispRepRailingPlanCommon);
  AEC_VERSION (AECDbDispRepRailingPlan100, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepRailingPlan50)
  AEC_BASE (AECDbDispRepRailingPlanCommon);
  AEC_VERSION (AECDbDispRepRailingPlan50, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepRailingXSection)
  AEC_BASE (AECDbDispRepRailing);
  SUBCLASS (AecDbDispRepRailingXSection)
  AEC_VERSION (AECDbDispRepRailingXSection, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepRoof)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AecDbDispRepRoof)
  AEC_VERSION (AECDbDispRepRoof, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepRoofModel)
  AEC_BASE (AECDbDispRepRoof);
  SUBCLASS (AecDbDispRepRoofModel)
  AEC_VERSION (AECDbDispRepRoofModel, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepRoofPlan)
  AEC_BASE (AECDbDispRepRoof);
  SUBCLASS (AecDbDispRepRoofPlan)
  AEC_VERSION (AECDbDispRepRoofPlan, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepRoofPlan100)
  AEC_BASE (AECDbDispRepRoofPlan);
  AEC_VERSION (AECDbDispRepRoofPlan100, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepRoofPlan50)
  AEC_BASE (AECDbDispRepRoofPlan);
  AEC_VERSION (AECDbDispRepRoofPlan50, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepRoofPlanRcp)
  AEC_BASE (AECDbDispRepRoofPlan);
  SUBCLASS (AecDbDispRepRoofPlanRcp)
  AEC_VERSION (AECDbDispRepRoofPlanRcp, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepRoofRcp)
  AEC_BASE (AECDbDispRepRoofPlan);
  SUBCLASS (AecDbDispRepRoofRcp)
  AEC_VERSION (AECDbDispRepRoofRcp, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepSlab)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AecDbDispRepSlab)
  AEC_VERSION (AECDbDispRepSlab, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepRoofSlab)
  AEC_BASE (AECDbDispRepSlab);
  SUBCLASS (AecDbDispRepRoofSlab)
  AEC_VERSION (AECDbDispRepRoofSlab, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepSlabModel)
  AEC_BASE (AECDbDispRepSlab);
  SUBCLASS (AecDbDispRepSlabModel)
  AEC_VERSION (AECDbDispRepSlabModel, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepRoofSlabModel)
  AEC_BASE (AECDbDispRepSlabModel);
  SUBCLASS (AecDbDispRepRoofSlabModel)
  AEC_VERSION (AECDbDispRepRoofSlabModel, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepSlabPlan)
  AEC_BASE (AECDbDispRepSlab);
  SUBCLASS (AecDbDispRepSlabPlan)
  AEC_VERSION (AECDbDispRepSlabPlan, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepRoofSlabPlan)
  AEC_BASE (AECDbDispRepSlabPlan);
  SUBCLASS (AecDbDispRepRoofSlabPlan)
  AEC_VERSION (AECDbDispRepRoofSlabPlan, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepRoofSlabPlan100)
  AEC_BASE (AECDbDispRepRoofSlabPlan);
  AEC_VERSION (AECDbDispRepRoofSlabPlan100, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepRoofSlabPlan50)
  AEC_BASE (AECDbDispRepRoofSlabPlan);
  AEC_VERSION (AECDbDispRepRoofSlabPlan50, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepRoofSlabXSection)
  AEC_BASE (AECDbDispRepRoofSlab);
  SUBCLASS (AecDbDispRepRoofSlabXSection)
  AEC_VERSION (AECDbDispRepRoofSlabXSection, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepRoofXSection)
  AEC_BASE (AECDbDispRepRoof);
  SUBCLASS (AecDbDispRepRoofXSection)
  AEC_VERSION (AECDbDispRepRoofXSection, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepScheduleTable)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AecDbDispRepScheduleTable)
  AEC_VERSION (AECDbDispRepScheduleTable, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepSet)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbDispRepSet)
  AEC_VERSION (AECDbDispRepSet, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepSlabPlan100)
  AEC_BASE (AECDbDispRepSlabPlan);
  AEC_VERSION (AECDbDispRepSlabPlan100, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepSlabPlan50)
  AEC_BASE (AECDbDispRepSlabPlan);
  AEC_VERSION (AECDbDispRepSlabPlan50, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepSlabXSection)
  AEC_BASE (AECDbDispRepSlab);
  SUBCLASS (AecDbDispRepSlabXSection)
  AEC_VERSION (AECDbDispRepSlabXSection, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepSlice)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AecDbDispRepSlice)
  AEC_VERSION (AECDbDispRepSlice, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepSpace)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AecDbDispRepSpace)
  AEC_VERSION (AECDbDispRepSpace, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepSpaceBoundary)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AecDbDispRepSpaceBoundary)
  AEC_VERSION (AECDbDispRepSpaceBoundary, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepSpaceBoundaryDgrm)
  AEC_BASE (AECDbDispRepSpaceBoundary);
  SUBCLASS (AecDbDispRepSpaceBoundaryDgrm)
  AEC_VERSION (AECDbDispRepSpaceBoundaryDgrm, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepSpaceBoundaryModel)
  AEC_BASE (AECDbDispRepSpaceBoundary);
  SUBCLASS (AecDbDispRepSpaceBoundaryModel)
  AEC_VERSION (AECDbDispRepSpaceBoundaryModel, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepSpaceBoundaryPlan)
  AEC_BASE (AECDbDispRepSpaceBoundary);
  SUBCLASS (AecDbDispRepSpaceBoundaryPlan)
  AEC_VERSION (AECDbDispRepSpaceBoundaryPlan, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepSpaceBoundaryPlan100)
  AEC_BASE (AECDbDispRepSpaceBoundaryPlan);
  AEC_VERSION (AECDbDispRepSpaceBoundaryPlan100, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepSpaceBoundaryPlan50)
  AEC_BASE (AECDbDispRepSpaceBoundaryPlan);
  AEC_VERSION (AECDbDispRepSpaceBoundaryPlan50, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepSpaceBoundarySketch)
  AEC_BASE (AECDbDispRepSpaceBoundary);
  SUBCLASS (AecDbDispRepSpaceBoundarySketch)
  AEC_VERSION (AECDbDispRepSpaceBoundarySketch, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepSpaceBoundaryXSection)
  AEC_BASE (AECDbDispRepSpaceBoundary);
  SUBCLASS (AecDbDispRepSpaceBoundaryXSection)
  AEC_VERSION (AECDbDispRepSpaceBoundaryXSection, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepSpaceDecomposed)
  AEC_BASE (AECDbDispRepSpace);
  SUBCLASS (AecDbDispRepSpaceDecomposed)
  AEC_VERSION (AECDbDispRepSpaceDecomposed, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepSpaceModel)
  AEC_BASE (AECDbDispRepSpace);
  SUBCLASS (AecDbDispRepSpaceModel)
  AEC_VERSION (AECDbDispRepSpaceModel, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepSpacePlan)
  AEC_BASE (AECDbDispRepSpace);
  SUBCLASS (AecDbDispRepSpacePlan)
  AEC_VERSION (AECDbDispRepSpacePlan, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepSpacePlan100)
  AEC_BASE (AECDbDispRepSpacePlan);
  AEC_VERSION (AECDbDispRepSpacePlan100, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepSpacePlan50)
  AEC_BASE (AECDbDispRepSpacePlan);
  AEC_VERSION (AECDbDispRepSpacePlan50, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepSpaceRcp)
  AEC_BASE (AECDbDispRepSpacePlan);
  SUBCLASS (AecDbDispRepSpaceRcp)
  AEC_VERSION (AECDbDispRepSpaceRcp, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepSpaceVolume)
  AEC_BASE (AECDbDispRepSpace);
  SUBCLASS (AecDbDispRepSpaceVolume)
  AEC_VERSION (AECDbDispRepSpaceVolume, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepSpaceXSection)
  AEC_BASE (AECDbDispRepSpace);
  SUBCLASS (AecDbDispRepSpaceXSection)
  AEC_VERSION (AECDbDispRepSpaceXSection, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepStair)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AecDbDispRepStair)
  AEC_VERSION (AECDbDispRepStair, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepStairModel)
  AEC_BASE (AECDbDispRepStair);
  SUBCLASS (AecDbDispRepStairModel)
  AEC_VERSION (AECDbDispRepStairModel, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepStairPlan)
  AEC_BASE (AECDbDispRepStair);
  SUBCLASS (AecDbDispRepStairPlan)
  AEC_VERSION (AECDbDispRepStairPlan, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepStairPlanCommon)
  AEC_BASE (AECDbDispRepStairPlan);
  SUBCLASS (AecDbDispRepStairPlanCommon)
  AEC_VERSION (AECDbDispRepStairPlanCommon, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepStairPlan100)
  AEC_BASE (AECDbDispRepStairPlanCommon);
  AEC_VERSION (AECDbDispRepStairPlan100, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepStairPlan50)
  AEC_BASE (AECDbDispRepStairPlanCommon);
  AEC_VERSION (AECDbDispRepStairPlan50, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepStairPlanOverlapping)
  AEC_BASE (AECDbDispRepStairPlan);
  SUBCLASS (AecDbDispRepStairPlanOverlapping)
  AEC_VERSION (AECDbDispRepStairPlanOverlapping, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepStairRcp)
  AEC_BASE (AECDbDispRepStairPlan);
  SUBCLASS (AecDbDispRepStairRcp)
  AEC_VERSION (AECDbDispRepStairRcp, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepStairXSection)
  AEC_BASE (AECDbDispRepStair);
  SUBCLASS (AecDbDispRepStairXSection)
  AEC_VERSION (AECDbDispRepStairXSection, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepWall)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AecDbDispRepWall)
  AEC_VERSION (AECDbDispRepWall, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepWallGraph)
  AEC_BASE (AECDbDispRepWall);
  SUBCLASS (AecDbDispRepWallGraph)
  AEC_VERSION (AECDbDispRepWallGraph, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepWallModel)
  AEC_BASE (AECDbDispRepWall);
  SUBCLASS (AecDbDispRepWallModel)
  AEC_VERSION (AECDbDispRepWallModel, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepWallPlan)
  AEC_BASE (AECDbDispRepWall);
  SUBCLASS (AecDbDispRepWallPlan)
  AEC_VERSION (AECDbDispRepWallPlan, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepWallPlan100)
  AEC_BASE (AECDbDispRepWallPlan);
  AEC_VERSION (AECDbDispRepWallPlan100, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepWallPlan50)
  AEC_BASE (AECDbDispRepWallPlan);
  AEC_VERSION (AECDbDispRepWallPlan50, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepWallRcp)
  AEC_BASE (AECDbDispRepWallPlan);
  SUBCLASS (AecDbDispRepWallRcp)
  AEC_VERSION (AECDbDispRepWallRcp, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepWallSchem)
  AEC_BASE (AECDbDispRepWall);
  SUBCLASS (AecDbDispRepWallSchem)
  AEC_VERSION (AECDbDispRepWallSchem, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepWallXSection)
  AEC_BASE (AECDbDispRepWall);
  SUBCLASS (AecDbDispRepWallXSection)
  AEC_VERSION (AECDbDispRepWallXSection, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepWindow)
  AEC_BASE (AECDbDispRepOpeningBase);
  SUBCLASS (AecDbDispRepWindow)
  AEC_VERSION (AECDbDispRepWindow, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepWindowAssembly)
  AEC_BASE (AECDbDispRepGridAssembly);
  SUBCLASS (AecDbDispRepWindowAssembly)
  AEC_VERSION (AECDbDispRepWindowAssembly, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepWindowAssemblyModel)
  AEC_BASE (AECDbDispRepWindowAssembly);
  SUBCLASS (AecDbDispRepWindowAssemblyModel)
  AEC_VERSION (AECDbDispRepWindowAssemblyModel, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepWindowAssemblyPlan)
  AEC_BASE (AECDbDispRepWindowAssembly);
  SUBCLASS (AecDbDispRepWindowAssemblyPlan)
  AEC_VERSION (AECDbDispRepWindowAssemblyPlan, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepWindowAssemblyPlan100)
  AEC_BASE (AECDbDispRepWindowAssemblyPlan);
  AEC_VERSION (AECDbDispRepWindowAssemblyPlan100, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepWindowAssemblyPlan50)
  AEC_BASE (AECDbDispRepWindowAssemblyPlan);
  AEC_VERSION (AECDbDispRepWindowAssemblyPlan50, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepWindowAssemblySillPlan)
  AEC_BASE (AECDbDispRepWindowAssembly);
  SUBCLASS (AecDbDispRepWindowAssemblySillPlan)
  AEC_VERSION (AECDbDispRepWindowAssemblySillPlan, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepWindowAssemblyXSection)
  AEC_BASE (AECDbDispRepWindowAssembly);
  SUBCLASS (AecDbDispRepWindowAssemblyXSection)
  AEC_VERSION (AECDbDispRepWindowAssemblyXSection, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepWindowModel)
  AEC_BASE (AECDbDispRepWindow);
  SUBCLASS (AecDbDispRepWindowModel)
  AEC_VERSION (AECDbDispRepWindowModel, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepWindowElev)
  AEC_BASE (AECDbDispRepWindowModel);
  SUBCLASS (AecDbDispRepWindowElev)
  AEC_VERSION (AECDbDispRepWindowElev, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepWindowPlan)
  AEC_BASE (AECDbDispRepWindow);
  SUBCLASS (AecDbDispRepWindowPlan)
  AEC_VERSION (AECDbDispRepWindowPlan, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepWindowNominal)
  AEC_BASE (AECDbDispRepWindowPlan);
  SUBCLASS (AecDbDispRepWindowNominal)
  AEC_VERSION (AECDbDispRepWindowNominal, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepWindowPlan100)
  AEC_BASE (AECDbDispRepWindowPlan);
  AEC_VERSION (AECDbDispRepWindowPlan100, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepWindowPlan50)
  AEC_BASE (AECDbDispRepWindowPlan);
  AEC_VERSION (AECDbDispRepWindowPlan50, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepWindowRcp)
  AEC_BASE (AECDbDispRepWindowPlan);
  SUBCLASS (AecDbDispRepWindowRcp)
  AEC_VERSION (AECDbDispRepWindowRcp, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepWindowSillPlan)
  AEC_BASE (AECDbDispRepOpeningBase);
  SUBCLASS (AecDbDispRepWindowSillPlan)
  AEC_VERSION (AECDbDispRepWindowSillPlan, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepWindowXSection)
  AEC_BASE (AECDbDispRepWindow);
  SUBCLASS (AecDbDispRepWindowXSection)
  AEC_VERSION (AECDbDispRepWindowXSection, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepZone)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AecDbDispRepZone)
  AEC_VERSION (AECDbDispRepZone, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepZonePlan100)
  AEC_BASE (AECDbDispRepZone);
  AEC_VERSION (AECDbDispRepZonePlan100, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepZonePlan50)
  AEC_BASE (AECDbDispRepZone);
  AEC_VERSION (AECDbDispRepZonePlan50, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDisplayTheme)
  AEC_BASE (AECDbGeo);
  SUBCLASS (AecDbDisplayTheme)
  AEC_VERSION (AECDbDisplayTheme, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDisplayThemeStyle)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbDisplayThemeStyle)
  AEC_VERSION (AECDbDisplayThemeStyle, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbOpeningBase)
  AEC_BASE (AECDbGeo);
  SUBCLASS (AecDbOpeningBase)
  AEC_VERSION (AECDbOpeningBase, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbOpenFiller)
  AEC_BASE (AECDbOpeningBase);
  SUBCLASS (AecDbOpenFiller)
  AEC_VERSION (AECDbOpenFiller, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDoor)
  AEC_BASE (AECDbOpenFiller);
  SUBCLASS (AecDbDoor)
  AEC_VERSION (AECDbDoor, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDoorStyle)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbDoorStyle)
  AEC_VERSION (AECDbDoorStyle, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbEndcapStyle)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbEndcapStyle)
  AEC_VERSION (AECDbEndcapStyle, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbEntRef)
  AEC_BASE (AECDbBlockRef);
  SUBCLASS (AecDbEntRef)
  AEC_VERSION (AECDbEntRef, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbLayerKeyStyle)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbLayerKeyStyle)
  AEC_VERSION (AECDbLayerKeyStyle, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbLayoutCurve)
  AEC_BASE (AECDbLayoutTool);
  SUBCLASS (AecDbLayoutCurve)
  AEC_VERSION (AECDbLayoutCurve, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbVolumeLayoutTool)
  AEC_BASE (AECDbCellLayoutTool);
  SUBCLASS (AecDbVolumeLayoutTool)
  AEC_VERSION (AECDbVolumeLayoutTool, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbLayoutGrid3d)
  AEC_BASE (AECDbVolumeLayoutTool);
  SUBCLASS (AecDbLayoutGrid3d)
  AEC_VERSION (AECDbLayoutGrid3d, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbListDefinition)
  AEC_BASE (AECDbClassificationSystemDef);
  SUBCLASS (AecDbListDefinition)
  AEC_VERSION (AECDbListDefinition, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbListItem)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbListItem)
  AEC_VERSION (AECDbListItem, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbMaskBlockDef)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbMaskBlockDef)
  AEC_VERSION (AECDbMaskBlockDef, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbMaskBlockRef)
  AEC_BASE (AECDbBlockRef);
  SUBCLASS (AecDbMaskBlockRef)
  AEC_VERSION (AECDbMaskBlockRef, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbMassElem)
  AEC_BASE (AECDbGeo);
  SUBCLASS (AecDbMassElem)
  AEC_VERSION (AECDbMassElem, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbMassElemStyle)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbMassElemStyle)
  AEC_VERSION (AECDbMassElemStyle, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbMassGroup)
  AEC_BASE (AECDbGeo);
  SUBCLASS (AecDbMassGroup)
  AEC_VERSION (AECDbMassGroup, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbMaterialDef)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbMaterialDef)
  AEC_VERSION (AECDbMaterialDef, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbMvBlockDef)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbMvBlockDef)
  AEC_VERSION (AECDbMvBlockDef, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbMvBlockRef)
  AEC_BASE (AECDbBlockRef);
  SUBCLASS (AecDbMvBlockRef)
  AEC_VERSION (AECDbMvBlockRef, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbMvBlockRefAnnoScaleContextData)
  SUBCLASS (AecDbMvBlockRefAnnoScaleContextData)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbObjectGeometryVersionContainer)
  AEC_BASE (AECDbObject);
  SUBCLASS (AecDbObjectGeometryVersionContainer)
  AEC_VERSION (AECDbObjectGeometryVersionContainer, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbObjectIdNotificationData)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecDbObjectIdNotificationData)
  AEC_VERSION (AECDbObjectIdNotificationData, 1);
  FIELD_RC (object_ref_type, 0);
  if (_obj->object_ref_type == 0)
    {
      FIELD_HANDLE (object_ref_target, 4, 0);
    }
  if (_obj->object_ref_type == 1)
    {
      FIELD_HANDLE (object_ref_target_h4, 5, 0);
      FIELD_T (object_ref_handle, 0);
    }
  if (_obj->object_ref_type == 2)
    {
      FIELD_HANDLE (object_ref_target_h5, 4, 0);
      FIELD_HANDLE (object_ref_path, 5, 0);
    }
  if (_obj->object_ref_type == 3)
    {
      FIELD_HANDLE (object_ref_target_h4x, 5, 0);
      FIELD_RC (object_ref_flags, 0);
      FIELD_T (object_ref_handle_x, 0);
      FIELD_HANDLE (object_ref_path_x, 5, 0);
    }
  FIELD_RC (flags, 0);
  if (_obj->version >= 60 && (_obj->flags & 4) != 0)
    {
      FIELD_T (object_version_guid, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbOpening)
  AEC_BASE (AECDbOpeningBase);
  SUBCLASS (AecDbOpening)
  AEC_VERSION (AECDbOpening, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbOpeningEndcapStyle)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbOpeningEndcapStyle)
  AEC_VERSION (AECDbOpeningEndcapStyle, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbPoint)
  AEC_BASE (AECDbGeo);
  SUBCLASS (AecDbPoint)
  AEC_VERSION (AECDbPoint, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbPolygon)
  AEC_BASE (AECDbCellLayoutTool);
  SUBCLASS (AecDbPolygon)
  AEC_VERSION (AECDbPolygon, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbPolygonStyle)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbPolygonStyle)
  AEC_VERSION (AECDbPolygonStyle, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbProfileDef)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbProfileDef)
  AEC_VERSION (AECDbProfileDef, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbPropSetOverrideContainer)
  AEC_BASE (AECDbObject);
  SUBCLASS (AecDbPropSetOverrideContainer)
  AEC_VERSION (AECDbPropSetOverrideContainer, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbPropertySet)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbPropertySet)
  AEC_VERSION (AECDbPropertySet, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbPropertySetDef)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbPropertySetDef)
  AEC_VERSION (AECDbPropertySetDef, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbRailing)
  AEC_BASE (AECDbGeo);
  SUBCLASS (AecDbRailing)
  AEC_VERSION (AECDbRailing, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbRailingStyle)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbRailingStyle)
  AEC_VERSION (AECDbRailingStyle, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbRefDoc)
  AEC_BASE (AECDbObject);
  SUBCLASS (AecDbRefDoc)
  AEC_VERSION (AECDbRefDoc, 1);
  FIELD_T (reference, 2);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbRoof)
  AEC_BASE (AECDbGeo);
  SUBCLASS (AecDbRoof)
  AEC_VERSION (AECDbRoof, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbSlabBase)
  AEC_BASE (AECDbGeo);
  SUBCLASS (AecDbSlabBase)
  AEC_VERSION (AECDbSlabBase, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbRoofSlab)
  AEC_BASE (AECDbSlabBase);
  SUBCLASS (AecDbRoofSlab)
  AEC_VERSION (AECDbRoofSlab, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbSlabEdgeStyle)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbSlabEdgeStyle)
  AEC_VERSION (AECDbSlabEdgeStyle, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbRoofSlabEdgeStyle)
  AEC_BASE (AECDbSlabEdgeStyle);
  SUBCLASS (AecDbRoofSlabEdgeStyle)
  AEC_VERSION (AECDbRoofSlabEdgeStyle, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbSlabStyle)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbSlabStyle)
  AEC_VERSION (AECDbSlabStyle, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbRoofSlabStyle)
  AEC_BASE (AECDbSlabStyle);
  SUBCLASS (AecDbRoofSlabStyle)
  AEC_VERSION (AECDbRoofSlabStyle, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbScheduleDataFormat)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbScheduleDataFormat)
  AEC_VERSION (AECDbScheduleDataFormat, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbScheduleTable)
  AEC_BASE (AECDbGeo);
  SUBCLASS (AecDbScheduleTable)
  AEC_VERSION (AECDbScheduleTable, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbScheduleTableStyle)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbScheduleTableStyle)
  AEC_VERSION (AECDbScheduleTableStyle, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbSlab)
  AEC_BASE (AECDbSlabBase);
  SUBCLASS (AecDbSlab)
  AEC_VERSION (AECDbSlab, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbSlice)
  AEC_BASE (AECDbLayoutTool);
  SUBCLASS (AecDbSlice)
  AEC_VERSION (AECDbSlice, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbSpace)
  AEC_BASE (AECDbCellLayoutTool);
  SUBCLASS (AecDbSpace)
  AEC_VERSION (AECDbSpace, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbSpaceBoundary)
  AEC_BASE (AECDbGeo);
  SUBCLASS (AecDbSpaceBoundary)
  AEC_VERSION (AECDbSpaceBoundary, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbSpaceModifier)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AEC_AECDbSPACEMODIFIER)
  AEC_VERSION (AECDbSpaceModifier, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbSpaceStyle)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbSpaceStyle)
  AEC_VERSION (AECDbSpaceStyle, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbStair)
  AEC_BASE (AECDbGeo);
  SUBCLASS (AecDbStair)
  AEC_VERSION (AECDbStair, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbStairStyle)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbStairStyle)
  AEC_VERSION (AECDbStairStyle, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbStairWinderStyle)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbStairWinderStyle)
  AEC_VERSION (AECDbStairWinderStyle, 1);
  FIELD_BS (flags, 70);
  FIELD_HANDLE (type, 5, 340);
  FIELD_BS (tread_in_turn, 71);
  if (_obj->version >= 50)
    {
      FIELD_2RD (unknown_58, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbStairWinderType)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbStairWinderType)
  AEC_VERSION (AECDbStairWinderType, 1);
  FIELD_BS (bs70, 70);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbStairWinderTypeBalanced)
  AEC_BASE (AECDbStairWinderType);
  SUBCLASS (AecDbStairWinderTypeBalanced)
  AEC_VERSION (AECDbStairWinderTypeBalanced, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbStairWinderTypeManual)
  AEC_BASE (AECDbStairWinderType);
  SUBCLASS (AecDbStairWinderTypeManual)
  AEC_VERSION (AECDbStairWinderTypeManual, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbStairWinderTypeSinglePoint)
  AEC_BASE (AECDbStairWinderType);
  SUBCLASS (AecDbStairWinderTypeSinglePoint)
  AEC_VERSION (AECDbStairWinderTypeSinglePoint, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbStdSizeOpeningList)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbStdSizeOpeningList)
  AEC_VERSION (AECDbStdSizeOpeningList, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbTextNote)
  AEC_BASE (AECDbObject);
  SUBCLASS (AecDbTextNote)
  AEC_VERSION (AECDbTextNote, 1);
  FIELD_T (note, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbVars)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbVars)
  AEC_VERSION (AECDbVars, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbVarsArchBase)
  AEC_BASE (AECDbVars);
  SUBCLASS (AecDbVarsArchBase)
  AEC_VERSION (AECDbVarsArchBase, 1);
  FIELD_BS (wall_dimension_mode, 270);
  FIELD_B (default_door_measure_to, 70);
  FIELD_B (default_window_measure_to, 71);
  FIELD_B (wall_display_flags_a8, 72);
  FIELD_B (wall_display_flags_a9, 73);
  FIELD_B (wall_display_flags_aa, 74);
  FIELD_B (wall_display_flags_ab, 75);
  FIELD_B (wall_display_flags_ac, 76);
  FIELD_B (wall_display_flags_ad, 77);
  FIELD_BD (default_roof_thickness, 40);
  FIELD_BD (default_space_height_above_ceiling, 41);
  FIELD_BD (default_floor_boundary_thickness, 42);
  FIELD_BD (default_ceiling_boundary_thickness, 43);
  FIELD_BD (railing_handrail_height, 44);
  FIELD_BD (railing_guardrail_height, 45);
  FIELD_BD (railing_bottomrail_height, 46);
  FIELD_BD (max_slope_riser_height, 47);
  FIELD_BD (min_slope_riser_height, 48);
  FIELD_BD (min_slope_tread_depth, 49);
  FIELD_BD (max_slope_tread_depth, 50);
  FIELD_BD (default_cleanup_radius, 51);
  FIELD_BD (opt_slope_tread_depth, 52);
  FIELD_BD (opt_slope_riser_height, 53);
  FIELD_B (is_stair_presentation_format, 171);
  FIELD_BS (stair_node_osnap, 172);
  FIELD_BS (stair_min_flight_limit_type, 173);
  FIELD_BS (stair_min_treads_per_flight, 174);
  FIELD_BD (stair_min_height_per_flight, 54);
  FIELD_BS (u_shape_stair_alignment, 175);
  FIELD_BD (u_shape_stair_offset, 55);
  FIELD_BS (stair_spiral_arc_constraint, 176);
  FIELD_BD (stair_spiral_arc_total, 56);
  FIELD_BD (stair_spiral_arc_per_tread, 57);
  FIELD_BD (stair_spiral_radius, 58);
  FIELD_BD (headroom_height, 140);
  FIELD_BD (side_clearance, 59);
  FIELD_B (stair_height_measure, 177);
  FIELD_BD (autosnap_radius, 141);
  FIELD_B (is_use_center_line_as_graph_line, 78);
  FIELD_B (is_autosnap_wall_baselines, 271);
  FIELD_B (is_autosnap_grid_edited_baselines, 79);
  if (_obj->version >= 40)
    {
      FIELD_BS (stair_max_flight_limit_type, 0);
      FIELD_BS (stair_max_treads_per_flight, 0);
      FIELD_BD (stair_max_height_per_flight, 0);
      FIELD_B (unknown_138, 0);
      if (_obj->version > 40)
        {
          FIELD_RCd (unknown_148, 0);
          if (_obj->version >= 50)
            {
              FIELD_B (auto_detect_adjacencies, 0);
              FIELD_B (display_attach_changes_warnings, 0);
              FIELD_BD (max_auto_adjacency_dist, 0);
              FIELD_T (space_offset_standard, 0);
              FIELD_T (unknown_160, 0);
              if (_obj->version >= 60)
                {
                  FIELD_BD (space_maximum_gap_size, 0);
                }
            }
        }
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbVarsDwgSetup)
  AEC_BASE (AECDbVars);
  SUBCLASS (AecDbVarsDwgSetup)
  AEC_VERSION (AECDbVarsDwgSetup, 20);
  FIELD_B (is_scale_on_insert_enabled, 0);
  FIELD_BS (linear_unit, 0);
  if (_obj->version < 40)
    {
      FIELD_BS (linear_disp_format, 0);
      FIELD_BS (linear_precision, 0);
      FIELD_BS (angular_disp_format, 0);
      FIELD_BS (angular_azimuth_old, 0);
      FIELD_BS (angular_precision, 0);
    }
  else
    {
      FIELD_BS (angular_azimuth, 0);
    }
  FIELD_BS (elevation_precision, 0);
  FIELD_BS (coordinate_precision, 0);
  FIELD_3BD (dwg_base_pt, 0);
  FIELD_3BD (base_pt_ne, 0);
  FIELD_BD (north_rotation_degrees, 0);
  FIELD_BD (drawing_scale, 0);
  FIELD_BD (vertical_scale, 0);
  FIELD_BD (text_height, 0);
  FIELD_BS (area_display_unit, 0);
  FIELD_BS (area_precision, 0);
  FIELD_T (area_suffix, 0);
  FIELD_BS (volume_display_unit, 0);
  FIELD_BS (volume_precision, 0);
  FIELD_T (volume_suffix, 0);
  FIELD_BL (civil_state_flag1, 0);
  FIELD_BL (civil_state_flag2, 0);
  FIELD_BL (civil_state_flag3, 0);
  FIELD_BS (civil_dimaltd, 0);
  FIELD_T (civil_text_style, 0);
  FIELD_T (civil_dimpost, 0);
  FIELD_T (civil_dimapost, 0);
  FIELD_BD (civil_dimexo, 0);
  FIELD_BD (civil_dimscale, 0);
  FIELD_BD (civil_dimaltf, 0);
  FIELD_T (layer_standard, 0);
  FIELD_T (unknown_110, 0);
  FIELD_HANDLE (unknown_120, 4, 0);
  FIELD_BD (facet_deviation, 0);
  FIELD_T (layer_file, 0);
  if (_obj->version >= 30)
    {
      FIELD_B (is_superscript_mm_used, 0);
      FIELD_B (is_trailing_zeroes_for_superscript_suppressed, 0);
      FIELD_B (elevation_label_plus, 0);
      FIELD_B (elevation_label_plus_minus, 0);
      FIELD_BS (current_dim_unit, 0);
    }
  if (_obj->version >= 40)
    {
      FIELD_B (create_dim_override, 0);
      FIELD_B (non_x_ref_configurations, 0);
      FIELD_BS (max_facets_on_circle, 0);
      FIELD_B (always_import_layer_key_style, 0);
      FIELD_BL (last_layer_style_update_time_low, 0);
      FIELD_BL (last_layer_style_update_time_high, 0);
    }
  if (_obj->version > 40)
    {
      if (_obj->version < 70)
        {
          FIELD_RCd (version_history_flags_rc, 0);
        }
      else
        {
          FIELD_BL (version_history_flags, 0);
        }
    }
  if (_obj->version >= 60)
    {
      FIELD_BS (unknown_16e, 0);
      FIELD_BS (unknown_170, 0);
      FIELD_BS (unknown_172, 0);
      FIELD_BS (unknown_174, 0);
      if (_obj->unknown_16e >= 7)
        {
          FIELD_T (unknown_178, 0);
        }
    }
  if (_obj->version >= 70)
    {
      FIELD_B (is_geometry_sharing_enabled, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbVarsMunich)
  AEC_BASE (AECDbVars);
  SUBCLASS (AecDbVarsMunich)
  AEC_VERSION (AECDbVarsMunich, 1);
  FIELD_B (unknown_178, 64);
  FIELD_T (width_opening, 1);
  FIELD_T (height_opening, 1);
  FIELD_T (sill_height_opening, 1);
  FIELD_T (head_height_opening, 1);
  FIELD_T (width_window, 1);
  FIELD_T (height_window, 1);
  FIELD_T (sill_height_window, 1);
  FIELD_T (head_height_window, 1);
  FIELD_T (rough_width_opening, 1);
  FIELD_T (rough_height_opening, 1);
  FIELD_T (width_door, 1);
  FIELD_T (height_door, 1);
  FIELD_T (sill_height_door, 1);
  FIELD_T (head_height_door, 1);
  FIELD_T (rough_width_door, 1);
  FIELD_T (rough_height_door, 1);
  FIELD_T (stair_prefix, 1);
  FIELD_B (is_update_points_immediately, 65);
  FIELD_BL (num_scaled_dim_styles, 0);
  HANDLE_VECTOR (scaled_dim_styles, num_scaled_dim_styles, 4, 330);
  if (_obj->version >= 40)
    {
      FIELD_BS (underline_override, 0);
      FIELD_BS (is_display_door_label_in_cent, 0);
      FIELD_BS (is_display_window_label_in_cent, 0);
      FIELD_BS (is_display_opening_label_in_cent, 0);
      FIELD_BS (is_display_stair_label_in_cent, 0);
    }
  if (aec_version >= 70)
    {
      FIELD_B (unknown_184, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbWall)
  AEC_BASE (AECDbGeo);
  SUBCLASS (AecDbWall)
  AEC_VERSION (AECDbWall, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbWallModStyle)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbWallModStyle)
  AEC_VERSION (AECDbWallModStyle, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbWallStyle)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbWallStyle)
  AEC_VERSION (AECDbWallStyle, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbWindow)
  AEC_BASE (AECDbOpenFiller);
  SUBCLASS (AecDbWindow)
  AEC_VERSION (AECDbWindow, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbWindowAssembly)
  AEC_BASE (AECDbGridAssembly);
  SUBCLASS (AecDbWindowAssembly)
  AEC_VERSION (AECDbWindowAssembly, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbWindowAssemblyStyle)
  AEC_BASE (AECDbGridAssemblyStyle);
  SUBCLASS (AecDbWindowAssemblyStyle)
  AEC_VERSION (AECDbWindowAssemblyStyle, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbWindowStyle)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbWindowStyle)
  AEC_VERSION (AECDbWindowStyle, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbZone)
  AEC_BASE (AECDbGeo);
  SUBCLASS (AecDbZone)
  AEC_VERSION (AECDbZone, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbZoneDef)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbZoneDef)
  AEC_VERSION (AECDbZoneDef, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbZoneStyle)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbZoneStyle)
  AEC_VERSION (AECDbZoneStyle, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDimensionOverride)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecDimensionOverride)
  AEC_VERSION (AECDimensionOverride, 1);
  AEC_OBJ (obj_38);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDimensionOverrideData)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecDimensionOverrideData)
  AEC_VERSION (AECDimensionOverrideData, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDimensionOverrideDataOffset)
  AEC_BASE (AECDimensionOverrideData);
  SUBCLASS (AecDimensionOverrideDataOffset)
  AEC_VERSION (AECDimensionOverrideDataOffset, 1);
  FIELD_3BD (offset, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDimensionOverrideDataTargetExtLinePositions)
  AEC_BASE (AECDimensionOverrideData);
  SUBCLASS (AecDimensionOverrideDataTargetExtLinePositions)
  AEC_VERSION (AECDimensionOverrideDataTargetExtLinePositions, 1);
  FIELD_BS (target_mode_1, 0);
  FIELD_BS (target_mode_2, 0);
  FIELD_BS (target_mode_4, 0);
  FIELD_BS (facing_side, 0);
  FIELD_BL (num_components, 0);
  AEC_REPEAT (_obj->num_components, components, Dwg_AECDimensionOverrideDataTargetExtLinePositions_components, i1)
      FIELD_BS (components[i1].component_id, 0);
      FIELD_BS (components[i1].component_mode_1, 0);
      FIELD_BS (components[i1].component_mode_2, 0);
      FIELD_BS (components[i1].component_mode_4, 0);
  AEC_END_REPEAT (components)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDimensionOverrideDataText)
  AEC_BASE (AECDimensionOverrideData);
  SUBCLASS (AecDimensionOverrideDataText)
  AEC_VERSION (AECDimensionOverrideDataText, 1);
  FIELD_B (unknown_40, 0);
  FIELD_B (unknown_41, 0);
  FIELD_B (is_use_text_measurement, 0);
  FIELD_BD (measurement_d, 0);
  FIELD_B (is_visible, 0);
  FIELD_T (measurement_s, 0);
  FIELD_B (is_underline, 0);
  FIELD_T (prefix, 0);
  FIELD_T (suffix, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDimensionOverrideDataVisibility)
  AEC_BASE (AECDimensionOverrideData);
  SUBCLASS (AecDimensionOverrideDataVisibility)
  AEC_VERSION (AECDimensionOverrideDataVisibility, 1);
  FIELD_B (is_visible, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDimensionOverrideDimTarget)
  AEC_BASE (AECDimensionOverride);
  SUBCLASS (AECDimensionOverrideDimTarget)
  AEC_VERSION (AECDimensionOverrideDimTarget, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDimensionOverrideExtLine)
  AEC_BASE (AECDimensionOverride);
  SUBCLASS (AecDimensionOverrideExtLine)
  AEC_VERSION (AECDimensionOverrideExtLine, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDimensionOverrideKeyLogical)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecDimensionOverrideKeyLogical)
  AEC_VERSION (AECDimensionOverrideKeyLogical, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDimensionOverrideKeyDimTarget)
  AEC_BASE (AECDimensionOverrideKeyLogical);
  SUBCLASS (AECDimensionOverrideKeyDimTarget)
  AEC_VERSION (AECDimensionOverrideKeyDimTarget, 1);
  FIELD_RC (target_type, 0);
  if (_obj->target_type == 0 || _obj->target_type == 2)
    {
      FIELD_HANDLE (target_soft_target, 4, 0);
    }
  if (_obj->target_type == 1 || _obj->target_type == 3)
    {
      FIELD_HANDLE (target_target, 5, 0);
    }
  if (_obj->target_type == 3)
    {
      FIELD_RC (target_flag, 0);
    }
  if (_obj->target_type == 1 || _obj->target_type == 3)
    {
      FIELD_T (target_handle, 0);
    }
  if (_obj->target_type == 2 || _obj->target_type == 3)
    {
      FIELD_HANDLE (target_path, 5, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDimensionOverrideKeyDimTargetComponents)
  AEC_BASE (AECDimensionOverrideKeyDimTarget);
  SUBCLASS (AECDimensionOverrideKeyDimTargetComponents)
  AEC_VERSION (AECDimensionOverrideKeyDimTargetComponents, 1);
  FIELD_RC (target_style_type, 0);
  if (_obj->target_style_type == 0 || _obj->target_style_type == 2)
    {
      FIELD_HANDLE (target_style_soft_target, 4, 0);
    }
  if (_obj->target_style_type == 1 || _obj->target_style_type == 3)
    {
      FIELD_HANDLE (target_style_target, 5, 0);
    }
  if (_obj->target_style_type == 3)
    {
      FIELD_RC (target_style_flag, 0);
    }
  if (_obj->target_style_type == 1 || _obj->target_style_type == 3)
    {
      FIELD_T (target_style_handle, 0);
    }
  if (_obj->target_style_type == 2 || _obj->target_style_type == 3)
    {
      FIELD_HANDLE (target_style_path, 5, 0);
    }
  FIELD_BS (dimension_rule, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDimensionOverrideKeyExtensionLine)
  AEC_BASE (AECDimensionOverrideKeyLogical);
  SUBCLASS (AecDimensionOverrideKeyExtensionLine)
  AEC_VERSION (AECDimensionOverrideKeyExtensionLine, 1);
  FIELD_BL (num_points, 0);
  AEC_REPEAT (_obj->num_points, points, Dwg_AECDimensionOverrideKeyExtensionLine_points, i1)
      FIELD_3BD (points[i1].point_location, 0);
      if (_obj->version >= 50)
        {
          FIELD_BS (points[i1].point_type, 0);
          FIELD_BS (points[i1].point_category, 0);
          FIELD_BS (points[i1].point_index, 0);
        }
      else
        {
          FIELD_BL (points[i1].point_type_bl, 0);
          FIELD_BL (points[i1].point_category_bl, 0);
          FIELD_BL (points[i1].point_index_bl, 0);
        }
      FIELD_T (points[i1].point_group, 0);
      FIELD_RC (points[i1].point_primary_object_type, 0);
      if (_obj->points[i1].point_primary_object_type == 0 || _obj->points[i1].point_primary_object_type == 2)
        {
          FIELD_HANDLE (points[i1].point_primary_object_soft_target, 4, 0);
        }
      if (_obj->points[i1].point_primary_object_type == 1 || _obj->points[i1].point_primary_object_type == 3)
        {
          FIELD_HANDLE (points[i1].point_primary_object_target, 5, 0);
        }
      if (_obj->points[i1].point_primary_object_type == 3)
        {
          FIELD_RC (points[i1].point_primary_object_flag, 0);
        }
      if (_obj->points[i1].point_primary_object_type == 1 || _obj->points[i1].point_primary_object_type == 3)
        {
          FIELD_T (points[i1].point_primary_object_handle, 0);
        }
      if (_obj->points[i1].point_primary_object_type == 2 || _obj->points[i1].point_primary_object_type == 3)
        {
          FIELD_HANDLE (points[i1].point_primary_object_path, 5, 0);
        }
      FIELD_RC (points[i1].point_secondary_object_type, 0);
      if (_obj->points[i1].point_secondary_object_type == 0 || _obj->points[i1].point_secondary_object_type == 2)
        {
          FIELD_HANDLE (points[i1].point_secondary_object_soft_target, 4, 0);
        }
      if (_obj->points[i1].point_secondary_object_type == 1 || _obj->points[i1].point_secondary_object_type == 3)
        {
          FIELD_HANDLE (points[i1].point_secondary_object_target, 5, 0);
        }
      if (_obj->points[i1].point_secondary_object_type == 3)
        {
          FIELD_RC (points[i1].point_secondary_object_flag, 0);
        }
      if (_obj->points[i1].point_secondary_object_type == 1 || _obj->points[i1].point_secondary_object_type == 3)
        {
          FIELD_T (points[i1].point_secondary_object_handle, 0);
        }
      if (_obj->points[i1].point_secondary_object_type == 2 || _obj->points[i1].point_secondary_object_type == 3)
        {
          FIELD_HANDLE (points[i1].point_secondary_object_path, 5, 0);
        }
      FIELD_BS (points[i1].point_tag, 0);
  AEC_END_REPEAT (points)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDimensionOverrideKeySegment)
  AEC_BASE (AECDimensionOverrideKeyLogical);
  SUBCLASS (AecDimensionOverrideKeySegment)
  AEC_VERSION (AECDimensionOverrideKeySegment, 1);
  FIELD_BL (num_start_points, 0);
  AEC_REPEAT (_obj->num_start_points, start_points, Dwg_AECDimensionOverrideKeySegment_start_points, i1)
      FIELD_3BD (start_points[i1].start_point_location, 0);
      if (_obj->version >= 50)
        {
          FIELD_BS (start_points[i1].start_point_type, 0);
          FIELD_BS (start_points[i1].start_point_category, 0);
          FIELD_BS (start_points[i1].start_point_index, 0);
        }
      else
        {
          FIELD_BL (start_points[i1].start_point_type_bl, 0);
          FIELD_BL (start_points[i1].start_point_category_bl, 0);
          FIELD_BL (start_points[i1].start_point_index_bl, 0);
        }
      FIELD_T (start_points[i1].start_point_group, 0);
      FIELD_RC (start_points[i1].start_point_primary_object_type, 0);
      if (_obj->start_points[i1].start_point_primary_object_type == 0 || _obj->start_points[i1].start_point_primary_object_type == 2)
        {
          FIELD_HANDLE (start_points[i1].start_point_primary_object_soft_target, 4, 0);
        }
      if (_obj->start_points[i1].start_point_primary_object_type == 1 || _obj->start_points[i1].start_point_primary_object_type == 3)
        {
          FIELD_HANDLE (start_points[i1].start_point_primary_object_target, 5, 0);
        }
      if (_obj->start_points[i1].start_point_primary_object_type == 3)
        {
          FIELD_RC (start_points[i1].start_point_primary_object_flag, 0);
        }
      if (_obj->start_points[i1].start_point_primary_object_type == 1 || _obj->start_points[i1].start_point_primary_object_type == 3)
        {
          FIELD_T (start_points[i1].start_point_primary_object_handle, 0);
        }
      if (_obj->start_points[i1].start_point_primary_object_type == 2 || _obj->start_points[i1].start_point_primary_object_type == 3)
        {
          FIELD_HANDLE (start_points[i1].start_point_primary_object_path, 5, 0);
        }
      FIELD_RC (start_points[i1].start_point_secondary_object_type, 0);
      if (_obj->start_points[i1].start_point_secondary_object_type == 0 || _obj->start_points[i1].start_point_secondary_object_type == 2)
        {
          FIELD_HANDLE (start_points[i1].start_point_secondary_object_soft_target, 4, 0);
        }
      if (_obj->start_points[i1].start_point_secondary_object_type == 1 || _obj->start_points[i1].start_point_secondary_object_type == 3)
        {
          FIELD_HANDLE (start_points[i1].start_point_secondary_object_target, 5, 0);
        }
      if (_obj->start_points[i1].start_point_secondary_object_type == 3)
        {
          FIELD_RC (start_points[i1].start_point_secondary_object_flag, 0);
        }
      if (_obj->start_points[i1].start_point_secondary_object_type == 1 || _obj->start_points[i1].start_point_secondary_object_type == 3)
        {
          FIELD_T (start_points[i1].start_point_secondary_object_handle, 0);
        }
      if (_obj->start_points[i1].start_point_secondary_object_type == 2 || _obj->start_points[i1].start_point_secondary_object_type == 3)
        {
          FIELD_HANDLE (start_points[i1].start_point_secondary_object_path, 5, 0);
        }
      FIELD_BS (start_points[i1].start_point_tag, 0);
  AEC_END_REPEAT (start_points)
  FIELD_BL (num_end_points, 0);
  AEC_REPEAT (_obj->num_end_points, end_points, Dwg_AECDimensionOverrideKeySegment_end_points, i1)
      FIELD_3BD (end_points[i1].end_point_location, 0);
      if (_obj->version >= 50)
        {
          FIELD_BS (end_points[i1].end_point_type, 0);
          FIELD_BS (end_points[i1].end_point_category, 0);
          FIELD_BS (end_points[i1].end_point_index, 0);
        }
      else
        {
          FIELD_BL (end_points[i1].end_point_type_bl, 0);
          FIELD_BL (end_points[i1].end_point_category_bl, 0);
          FIELD_BL (end_points[i1].end_point_index_bl, 0);
        }
      FIELD_T (end_points[i1].end_point_group, 0);
      FIELD_RC (end_points[i1].end_point_primary_object_type, 0);
      if (_obj->end_points[i1].end_point_primary_object_type == 0 || _obj->end_points[i1].end_point_primary_object_type == 2)
        {
          FIELD_HANDLE (end_points[i1].end_point_primary_object_soft_target, 4, 0);
        }
      if (_obj->end_points[i1].end_point_primary_object_type == 1 || _obj->end_points[i1].end_point_primary_object_type == 3)
        {
          FIELD_HANDLE (end_points[i1].end_point_primary_object_target, 5, 0);
        }
      if (_obj->end_points[i1].end_point_primary_object_type == 3)
        {
          FIELD_RC (end_points[i1].end_point_primary_object_flag, 0);
        }
      if (_obj->end_points[i1].end_point_primary_object_type == 1 || _obj->end_points[i1].end_point_primary_object_type == 3)
        {
          FIELD_T (end_points[i1].end_point_primary_object_handle, 0);
        }
      if (_obj->end_points[i1].end_point_primary_object_type == 2 || _obj->end_points[i1].end_point_primary_object_type == 3)
        {
          FIELD_HANDLE (end_points[i1].end_point_primary_object_path, 5, 0);
        }
      FIELD_RC (end_points[i1].end_point_secondary_object_type, 0);
      if (_obj->end_points[i1].end_point_secondary_object_type == 0 || _obj->end_points[i1].end_point_secondary_object_type == 2)
        {
          FIELD_HANDLE (end_points[i1].end_point_secondary_object_soft_target, 4, 0);
        }
      if (_obj->end_points[i1].end_point_secondary_object_type == 1 || _obj->end_points[i1].end_point_secondary_object_type == 3)
        {
          FIELD_HANDLE (end_points[i1].end_point_secondary_object_target, 5, 0);
        }
      if (_obj->end_points[i1].end_point_secondary_object_type == 3)
        {
          FIELD_RC (end_points[i1].end_point_secondary_object_flag, 0);
        }
      if (_obj->end_points[i1].end_point_secondary_object_type == 1 || _obj->end_points[i1].end_point_secondary_object_type == 3)
        {
          FIELD_T (end_points[i1].end_point_secondary_object_handle, 0);
        }
      if (_obj->end_points[i1].end_point_secondary_object_type == 2 || _obj->end_points[i1].end_point_secondary_object_type == 3)
        {
          FIELD_HANDLE (end_points[i1].end_point_secondary_object_path, 5, 0);
        }
      FIELD_BS (end_points[i1].end_point_tag, 0);
  AEC_END_REPEAT (end_points)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDimensionOverrideKeySegmentAtIndex)
  AEC_BASE (AECDimensionOverrideKeySegment);
  SUBCLASS (AecDimensionOverrideKeySegmentAtIndex)
  AEC_VERSION (AECDimensionOverrideKeySegmentAtIndex, 1);
  FIELD_BL (index, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDimensionOverrideSegment)
  AEC_BASE (AECDimensionOverride);
  SUBCLASS (AecDimensionOverrideSegment)
  AEC_VERSION (AECDimensionOverrideSegment, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDispComp2dSection)
  AEC_BASE (AECDispCompEnt);
  SUBCLASS (AecDispComp2dSection)
  AEC_VERSION (AECDispComp2dSection, 1);
  FIELD_T (component_name, 3);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDispCompGaCustom)
  AEC_BASE (AECDispCompEnt);
  SUBCLASS (AecDispCompGaCustom)
  AEC_VERSION (AECDispCompGaCustom, 1);
  FIELD_BS (component_type, 70);
  FIELD_T (name, 3);
  AEC_OBJ (obj_d8);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDispCompHatch)
  AEC_BASE (AECDispCompEnt);
  SUBCLASS (AecDispCompHatch)
  AEC_VERSION (AECDispCompHatch, 1);
  FIELD_BS (hatch_type, 72);
  FIELD_T (name, 2);
  FIELD_BD (custom_spacing, 41);
  FIELD_BD (angle, 42);
  FIELD_B (orientation, 73);
  FIELD_BD (user_defined_spacing, 43);
  FIELD_B (is_double, 74);
  if (_obj->version >= 40)
    {
      FIELD_BD (offset_x, 0);
      FIELD_BD (offset_y, 0);
      if (_obj->version >= 70)
        {
          FIELD_B (unknown_110, 0);
          FIELD_BD (unknown_118, 0);
          FIELD_BD (unknown_120, 0);
        }
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDisplayThemeCellFormat)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecDisplayThemeCellFormat)
  AEC_VERSION (AECDisplayThemeCellFormat, 1);
  FIELD_HANDLE (text_style, 5, 0);
  FIELD_BD (height, 0);
  FIELD_BD (gap, 0);
  FIELD_BS (rotation, 0);
  FIELD_BS (symbol, 0);
  FIELD_RC (unknown_54, 0);
  FIELD_T (title, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDisplayThemeComponentBase)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecDisplayThemeComponentBase)
  AEC_VERSION (AECDisplayThemeComponentBase, 1);
  FIELD_T (name, 0);
  AEC_OBJ (obj_40);
  FIELD_RC (unknown_48, 0);
  AEC_OBJ (obj_50);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDisplayThemeRuleBase)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecDisplayThemeRuleBase)
  AEC_VERSION (AECDisplayThemeRuleBase, 1);
  FIELD_RC (unknown_38, 0);
  AEC_SUB (sub_rules, AECImpArray);
  FIELD_BS (type, 0);
  FIELD_BS (condition, 0);
  FIELD_BS (operator_, 0);
  FIELD_BS (value_type, 0);
  if (_obj->value_type == 3 || _obj->value_type == 19)
    {
      FIELD_BL (value_long, 0);
    }
  if (_obj->value_type == 5)
    {
      FIELD_BD (value_real, 0);
    }
  if (_obj->value_type == 8)
    {
      FIELD_T (value_text, 0);
    }
  if (_obj->value_type == 11)
    {
      FIELD_B (value_bool, 0);
    }
  if (_obj->value_type == 8204)
    {
      FIELD_BL (num_value_items, 0);
      AEC_REPEAT (_obj->num_value_items, value_items, Dwg_AECDisplayThemeRuleBase_value_items, i1)
          FIELD_BS (value_items[i1].value_item_type, 0);
          if (_obj->value_items[i1].value_item_type == 3 || _obj->value_items[i1].value_item_type == 19)
            {
              FIELD_BL (value_items[i1].value_item_long, 0);
            }
          if (_obj->value_items[i1].value_item_type == 5)
            {
              FIELD_BD (value_items[i1].value_item_real, 0);
            }
          if (_obj->value_items[i1].value_item_type == 8)
            {
              FIELD_T (value_items[i1].value_item_text, 0);
            }
          if (_obj->value_items[i1].value_item_type == 11)
            {
              FIELD_B (value_items[i1].value_item_bool, 0);
            }
          if (_obj->value_items[i1].value_item_type == 8204)
            {
              AEC_UNSUPPORTED (AECDisplayThemeRuleBase, "nested AECVariant array");
            }
      AEC_END_REPEAT (value_items)
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDisplayThemeScheduleDataRule)
  AEC_BASE (AECDisplayThemeRuleBase);
  SUBCLASS (AecDisplayThemeScheduleDataRule)
  AEC_VERSION (AECDisplayThemeScheduleDataRule, 1);
  FIELD_HANDLE (property_set_def, 5, 0);
  FIELD_BL (property_def_index, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECMuntinsBlock)
  AEC_BASE (AECDispCompEnt);
  SUBCLASS (AecMuntinsBlock)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDoorMuntinsBlock)
  AEC_BASE (AECMuntinsBlock);
  SUBCLASS (AecDoorMuntinsBlock)
  AEC_VERSION (AECDoorMuntinsBlock, 40);
  FIELD_T (t2, 2);
  FIELD_BD (bd40, 40);
  FIELD_BD (bd41, 41);
  FIELD_BD (bd42, 42);
  FIELD_B (b70, 70);
  FIELD_B (b71, 71);
  FIELD_BS (bs280, 280);
  FIELD_RCd (rc281, 281);
  FIELD_RCd (rc282, 282);
  FIELD_RCd (rc283, 283);
  FIELD_RCd (rc284, 284);
  FIELD_RCd (rc285, 285);
  FIELD_RCd (rc286, 286);
  FIELD_RCd (rc288, 288);
  FIELD_RCd (rc287, 287);
  FIELD_BD (unknown_108, 0);
  FIELD_BD (unknown_110, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECEdgeJointConnection)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecEdgeJointConnection)
  AEC_VERSION (AECEdgeJointConnection, 1);
  FIELD_2RD (direction, 40);
  FIELD_BS (bs70, 70);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECFormulaData)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecFormulaData)
  AEC_VERSION (AECFormulaData, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECFormulaDataProp)
  AEC_BASE (AECFormulaData);
  SUBCLASS (AecFormulaDataProp)
  AEC_VERSION (AECFormulaDataProp, 1);
  FIELD_HANDLE (data_format, 5, 0);
  FIELD_HANDLE (property_set_def, 5, 0);
  FIELD_BL (property_def_index, 0);
  FIELD_B (is_local, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECFormulaDataQuantity)
  AEC_BASE (AECFormulaData);
  SUBCLASS (AecFormulaDataQuantity)
  AEC_VERSION (AECFormulaDataQuantity, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSpaceSurfaceData)
  AEC_BASE (AECImpObj);
  SUBCLASS (AECImpObj)
  AEC_VERSION (AECSpaceSurfaceData, 1);
  FIELD_T (name, 0);
  FIELD_BL (surface_type, 0);
  FIELD_HANDLE (style, 5, 0);
  FIELD_HANDLE (properties, 5, 0);
  FIELD_BD (thickness, 0);
  AEC_SUB (array_60, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGeProfile)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecGeProfile)
  AEC_VERSION (AECGeProfile, 1);
  AEC_SUB (rings, AECImpArray);
  FIELD_BS (unknown_78, 70);
  if (_obj->version >= 50)
    {
      AEC_OBJ (attribute);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECFreeformSpaceSurface)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecFreeformSpaceSurface)
  AEC_VERSION (AECFreeformSpaceSurface, 1);
  FIELD_BL (face_id, 0);
  FIELD_3BD (ecs_origin, 0);
  FIELD_3BD (ecs_x_axis, 0);
  FIELD_3BD (ecs_y_axis, 0);
  FIELD_3BD (ecs_z_axis, 0);
  AEC_SUB (unknown_a0, AECSpaceSurfaceData);
  AEC_SUB (unknown_140, AECGeProfile);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSpaceSurfaceComponent)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecSpaceSurfaceComponent)
  AEC_VERSION (AECSpaceSurfaceComponent, 1);
  FIELD_BD (height, 0);
  FIELD_BD (width, 0);
  FIELD_BD (unknown_50, 0);
  FIELD_BD (location, 0);
  FIELD_T (name, 0);
  FIELD_BL (type, 0);
  FIELD_HANDLE (style, 5, 0);
  FIELD_B (const_1, 0);
  FIELD_RC (unknown_70, 0);
  FIELD_HANDLE (properties, 5, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECFreeformSpaceSurfaceComponent)
  AEC_BASE (AECSpaceSurfaceComponent);
  SUBCLASS (AecFreeformSpaceSurfaceComponent)
  AEC_VERSION (AECFreeformSpaceSurfaceComponent, 1);
  AEC_SUB (profile, AECGeProfile);
  AEC_SUB (unknown_component, AECSpaceSurfaceComponent);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECFreeformSpaceSurfaceCurved)
  AEC_BASE (AECFreeformSpaceSurface);
  SUBCLASS (AecFreeformSpaceSurfaceCurved)
  AEC_VERSION (AECFreeformSpaceSurfaceCurved, 1);
  FIELD_BD (deviation, 0);
  AEC_SUB (array_158, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECFreeformSpaceSurfaceCylinder)
  AEC_BASE (AECFreeformSpaceSurfaceCurved);
  SUBCLASS (AecFreeformSpaceSurfaceCylinder)
  AEC_VERSION (AECFreeformSpaceSurfaceCylinder, 1);
  FIELD_BD (radius, 0);
  FIELD_RC (is_ccw, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECFreeformSpaceSurfacePlane)
  AEC_BASE (AECFreeformSpaceSurface);
  SUBCLASS (AecFreeformSpaceSurfacePlane)
  AEC_VERSION (AECFreeformSpaceSurfacePlane, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGaCleanup)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecGaCleanup)
  AEC_VERSION (AECGaCleanup, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGaCleanupButt)
  AEC_BASE (AECGaCleanup);
  SUBCLASS (AecGaCleanupButt)
  AEC_VERSION (AECGaCleanupButt, 1);
  FIELD_BD (cut_offset, 40);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGaCleanupMitreDouble)
  AEC_BASE (AECGaCleanup);
  SUBCLASS (AecGaCleanupMitreDouble)
  AEC_VERSION (AECGaCleanupMitreDouble, 1);
  FIELD_BD (top_cut_offset, 40);
  FIELD_BD (bottom_cut_offset, 41);
  FIELD_2RD (middle_point_offset, 10);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGaCleanupMitreSingle)
  AEC_BASE (AECGaCleanup);
  SUBCLASS (AecGaCleanupMitreSingle)
  AEC_VERSION (AECGaCleanupMitreSingle, 1);
  FIELD_BD (top_cut_offset, 40);
  FIELD_BD (bottom_cut_offset, 41);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGaComponentSet)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecGaComponentSet)
  AEC_VERSION (AECGaComponentSet, 1);
  FIELD_BS (next_index, 70);
  AEC_SUB (array_40, AECImpArray);
  AEC_SUB (array_80, AECImpArray);
  AEC_SUB (array_c0, AECImpArray);
  AEC_SUB (array_100, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGaCustomBlock)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecGaCustomBlock)
  AEC_VERSION (AECGaCustomBlock, 1);
  FIELD_BS (x_position, 71);
  FIELD_HANDLE (block, 5, 341);
  FIELD_3BD (insertion_offset, 15);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGaInterference)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecGaInterference)
  AEC_VERSION (AECGaInterference, 1);
  FIELD_HANDLE (interference_object, 4, 330);
  FIELD_BS (bs70, 70);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGeCompCurve2d)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecGeCompCurve2d)
  AEC_VERSION (AECGeCompCurve2d, 1);
  FIELD_BS (segments_obj_version, 0);
  FIELD_T (segments_name, 0);
  FIELD_BS (segments_version, 0);
  FIELD_BL (num_segments, 0);
  AEC_OBJVEC (segments, num_segments, i1);
  FIELD_BS (unknown_78, 70);
  FIELD_B (is_closed, 0);
  AEC_REPEAT (_obj->num_segments, vertices, Dwg_AECGeCompCurve2d_vertices, i1)
      FIELD_B (vertices[i1].vertex_is_line, 0);
      FIELD_BD (vertices[i1].vertex_x, 0);
      FIELD_BD (vertices[i1].vertex_y, 0);
      if (!_obj->vertices[i1].vertex_is_line)
        {
          FIELD_BD (vertices[i1].vertex_bulge, 0);
        }
  AEC_END_REPEAT (vertices)
  if (!_obj->is_closed)
    {
      FIELD_BD (end_point_x, 0);
      FIELD_BD (end_point_y, 0);
    }
  if (_obj->version >= 50)
    {
      AEC_OBJ (attribute);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGeSegment2d)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecGeSegment2d)
  AEC_VERSION (AECGeSegment2d, 1);
  FIELD_BS (flags, 70);
  if (_obj->version >= 40)
    {
      FIELD_RC (position, 0);
    }
  if (_obj->version >= 50)
    {
      AEC_OBJ (attribute);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGeCompSegment)
  AEC_BASE (AECGeSegment2d);
  SUBCLASS (AecGeCompSegment)
  AEC_VERSION (AECGeCompSegment, 1);
  FIELD_BS (gs_marker, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGeGridAssemblyDef)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecGeGridAssemblyDef)
  AEC_VERSION (AECGeGridAssemblyDef, 1);
  AEC_SUB (array_38, AECImpArray);
  AEC_SUB (array_78, AECImpArray);
  AEC_SUB (array_b8, AECImpArray);
  AEC_OBJ (obj_f8);
  AEC_OBJ (obj_100);
  AEC_OBJ (obj_108);
  FIELD_T (name, 3);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGeCustomAssemblyDef)
  AEC_BASE (AECGeGridAssemblyDef);
  SUBCLASS (AecGeCustomAssemblyDef)
  AEC_VERSION (AECGeCustomAssemblyDef, 1);
  AEC_OBJ (obj_120);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGeCustomGrid)
  AEC_BASE (AECGeGridAssemblyDef);
  SUBCLASS (AecGeCustomGrid)
  AEC_VERSION (AECGeCustomGrid, 1);
  FIELD_BL (next_segment_index, 90);
  FIELD_BL (next_node_index, 91);
  FIELD_BL (bl92, 92);
  FIELD_BL (bl93, 93);
  AEC_SUB (segments, AECImpArray);
  AEC_SUB (nodes, AECImpArray);
  AEC_SUB (array_1b0, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGeCustomGridSegment)
  AEC_BASE (AECGeSegment2d);
  SUBCLASS (AecGeCustomGridSegment)
  AEC_VERSION (AECGeCustomGridSegment, 1);
  FIELD_BL (bl90, 90);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGeGridUV)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecGeGridUV)
  AEC_VERSION (AECGeGridUV, 1);
  FIELD_BD (x_dimension, 46);
  FIELD_BD (y_dimension, 47);
  FIELD_BD (x_bay_size, 44);
  FIELD_BD (y_bay_size, 45);
  FIELD_BD (x_start_offset, 40);
  FIELD_BD (x_end_offset, 42);
  FIELD_BD (y_start_offset, 41);
  FIELD_BD (y_end_offset, 43);
  FIELD_BS (x_spacing_type, 70);
  FIELD_BS (y_spacing_type, 71);
  FIELD_BL (next_index, 90);
  AEC_SUB (array_88, AECImpArray);
  AEC_SUB (array_c8, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGeGridUVRadial)
  AEC_BASE (AECGeGridUV);
  SUBCLASS (AecGeGridUVRadial)
  AEC_VERSION (AECGeGridUVRadial, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGeGridUVRect)
  AEC_BASE (AECGeGridUV);
  SUBCLASS (AecGeGridUVRect)
  AEC_VERSION (AECGeGridUVRect, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGeGridUVW)
  AEC_BASE (AECGeGridUV);
  SUBCLASS (AecGeGridUVW)
  AEC_VERSION (AECGeGridUVW, 1);
  FIELD_BD (z_dimension, 43);
  FIELD_BD (z_bay_size, 42);
  FIELD_BD (z_start_offset, 40);
  FIELD_BD (z_end_offset, 41);
  FIELD_BS (z_spacing_type, 70);
  AEC_SUB (array_138, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGeGridUVWRect)
  AEC_BASE (AECGeGridUVW);
  SUBCLASS (AecGeGridUVWRect)
  AEC_VERSION (AECGeGridUVWRect, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGeNestedGridDef)
  AEC_BASE (AECGeGridAssemblyDef);
  SUBCLASS (AecGeNestedGridDef)
  AEC_VERSION (AECGeNestedGridDef, 1);
  FIELD_BS (division_index, 70);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGeNestedGridDivision)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecGeNestedGridDivision)
  AEC_VERSION (AECGeNestedGridDivision, 1);
  FIELD_BS (orientation, 70);
  FIELD_BS (bs71, 71);
  FIELD_BD (start_offset, 40);
  FIELD_BD (end_offset, 41);
  FIELD_T (name, 3);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGeNestedGridDivisionByBaseHeights)
  AEC_BASE (AECGeNestedGridDivision);
  SUBCLASS (AecGeNestedGridDivisionByBaseHeights)
  AEC_VERSION (AECGeNestedGridDivisionByBaseHeights, 1);
  FIELD_BD (baseline_offset, 40);
  FIELD_BD (base_height_offset, 41);
  FIELD_RC (division_type, 280);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGeNestedGridDivisionByRise)
  AEC_BASE (AECGeNestedGridDivision);
  SUBCLASS (AecGeNestedGridDivisionByRise)
  AEC_VERSION (AECGeNestedGridDivisionByRise, 1);
  FIELD_BD (rise_offset, 40);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGeNestedGridDivisionDivideBy)
  AEC_BASE (AECGeNestedGridDivision);
  SUBCLASS (AecGeNestedGridDivisionDivideBy)
  AEC_VERSION (AECGeNestedGridDivisionDivideBy, 1);
  FIELD_BS (cell_count, 70);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGeNestedGridDivisionManual)
  AEC_BASE (AECGeNestedGridDivision);
  SUBCLASS (AecGeNestedGridDivisionManual)
  AEC_VERSION (AECGeNestedGridDivisionManual, 1);
  AEC_SUB (array_68, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGeNestedGridDivisionManualEdgeDef)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecGeNestedGridDivisionManualEdgeDef)
  AEC_VERSION (AECGeNestedGridDivisionManualEdgeDef, 1);
  FIELD_BS (offset_origin, 70);
  FIELD_BD (offset, 40);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGeNestedGridDivisionPline)
  AEC_BASE (AECGeNestedGridDivision);
  SUBCLASS (AecGeNestedGridDivisionPline)
  AEC_VERSION (AECGeNestedGridDivisionPline, 1);
  FIELD_RC (rc280, 280);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGeNestedGridDivisionRepeat)
  AEC_BASE (AECGeNestedGridDivision);
  SUBCLASS (AecGeNestedGridDivisionRepeat)
  AEC_VERSION (AECGeNestedGridDivisionRepeat, 1);
  FIELD_BD (cell_dimension, 40);
  FIELD_BS (adjustment_type, 70);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGeNestedGridEdgeDef)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecGeNestedGridEdgeDef)
  AEC_VERSION (AECGeNestedGridEdgeDef, 40);
  FIELD_T (name, 3);
  FIELD_BS (bs70, 70);
  FIELD_BS (is_auto_adjust_depth, 71);
  FIELD_BD (width, 40);
  FIELD_BD (depth, 41);
  FIELD_BD (y_offset, 42);
  FIELD_BD (x_offset, 43);
  FIELD_BD (start_offset, 44);
  FIELD_BD (end_offset, 45);
  FIELD_HANDLE (profile_definition, 5, 340);
  FIELD_BD (profile_rotation, 46);
  FIELD_HANDLE (material, 5, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGeNestedGridInfillDef)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecGeNestedGridInfillDef)
  AEC_VERSION (AECGeNestedGridInfillDef, 40);
  FIELD_T (name, 3);
  FIELD_BS (bs70, 70);
  FIELD_BD (offset, 40);
  FIELD_BS (alignment, 71);
  FIELD_HANDLE (material, 5, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGeNestedGridInfillArch)
  AEC_BASE (AECGeNestedGridInfillDef);
  SUBCLASS (AecGeNestedGridInfillArch)
  AEC_VERSION (AECGeNestedGridInfillArch, 1);
  FIELD_HANDLE (infill_style, 5, 340);
  FIELD_BD (panel_thickness, 40);
  FIELD_BS (bs70, 70);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGeNestedGridSegment)
  AEC_BASE (AECGeSegment2d);
  SUBCLASS (AecGeNestedGridSegment)
  AEC_VERSION (AECGeNestedGridSegment, 1);
  FIELD_RC (rc280, 280);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGeNgCellAssignment)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecGeNgCellAssignment)
  AEC_VERSION (AECGeNgCellAssignment, 1);
  AEC_OBJ (obj_38);
  AEC_OBJ (obj_40);
  FIELD_BS (bs71, 71);
  FIELD_BS (infill_index, 70);
  FIELD_T (name, 3);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGeNgCellMergeData)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecGeNgCellMergeData)
  AEC_VERSION (AECGeNgCellMergeData, 1);
  FIELD_BL (num_vec_38, 0);
  FIELD_VECTOR (vec_38, BS, num_vec_38, 0);
  FIELD_BL (num_vec_50, 0);
  FIELD_VECTOR (vec_50, BS, num_vec_50, 0);
  FIELD_RC (rc280, 280);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGeNgCellOverride)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecGeNgCellOverride)
  AEC_VERSION (AECGeNgCellOverride, 1);
  FIELD_BL (num_vec_38, 0);
  FIELD_VECTOR (vec_38, BS, num_vec_38, 0);
  FIELD_BS (infill_index, 70);
  FIELD_RC (frame_removal_location_flags, 280);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGeNgDivisionOverride)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecGeNgDivisionOverride)
  AEC_VERSION (AECGeNgDivisionOverride, 1);
  FIELD_BS (cell_as_index, 71);
  FIELD_BS (division_index, 70);
  FIELD_RC (rc280, 280);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGeNgEdgeAssignment)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecGeNgEdgeAssignment)
  AEC_VERSION (AECGeNgEdgeAssignment, 1);
  AEC_OBJ (obj_38);
  FIELD_BS (bs70, 70);
  FIELD_BS (edge_definition_index, 71);
  FIELD_BS (bs72, 72);
  FIELD_T (name, 3);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGeNgEdgeOverride)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecGeNgEdgeOverride)
  AEC_VERSION (AECGeNgEdgeOverride, 1);
  FIELD_BL (num_vec_38, 0);
  FIELD_VECTOR (vec_38, BS, num_vec_38, 0);
  FIELD_BS (edge_definition_index, 70);
  FIELD_RC (rc280, 280);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGeNgEdgeProfileOverride)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecGeNgEdgeProfileOverride)
  AEC_VERSION (AECGeNgEdgeProfileOverride, 1);
  FIELD_BL (num_vec_38, 0);
  FIELD_VECTOR (vec_38, BS, num_vec_38, 0);
  FIELD_HANDLE (profile_definition, 5, 340);
  FIELD_RC (rc280, 280);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGePolyline2d)
  AEC_BASE (AECGeCompCurve2d);
  SUBCLASS (AecGePolyline2d)
  AEC_VERSION (AECGePolyline2d, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGeRing)
  AEC_BASE (AECGeCompCurve2d);
  SUBCLASS (AecGeRing)
  AEC_VERSION (AECGeRing, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGeRoofBody)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecGeRoofBody)
  AEC_VERSION (AECGeRoofBody, 1);
  FIELD_BD (thickness, 0);
  FIELD_BS (normal_type, 0);
  AEC_OBJ (obj_48);
  AEC_OBJ (obj_50);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGeRoofFace)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecGeRoofFace)
  AEC_VERSION (AECGeRoofFace, 1);
  FIELD_BL (num_unknown_38, 0);
  AEC_3BD_VECTOR (unknown_38, num_unknown_38, 0);
  FIELD_BS (unknown_40, 0);
  FIELD_B (unknown_42, 0);
  FIELD_BL (num_unknown_48, 0);
  FIELD_VECTOR (unknown_48, BL, num_unknown_48, 0);
  FIELD_BS (unknown_50, 0);
  FIELD_BL (unknown_54, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGeRoofLine)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecGeRoofLine)
  AEC_VERSION (AECGeRoofLine, 1);
  FIELD_3BD (start_point, 0);
  FIELD_3BD (end_point, 0);
  FIELD_BS (face_type, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGeRoofProfile)
  AEC_BASE (AECGeProfile);
  SUBCLASS (AecGeRoofProfile)
  AEC_VERSION (AECGeRoofProfile, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGeRoofSegment)
  AEC_BASE (AECGeSegment2d);
  SUBCLASS (AecGeRoofSegment)
  AEC_VERSION (AECGeRoofSegment, 1);
  FIELD_BL (segment_count, 0);
  FIELD_BD (overhang, 40);
  FIELD_BL (num_face_heights, 0);
  FIELD_BL (face_heights_physical_length, 0);
  FIELD_BL (face_heights_grow_length, 0);
  AEC_REPEAT (_obj->num_face_heights, face_heights, Dwg_AECGeRoofSegment_face_heights, i1)
      FIELD_BD (face_heights[i1].face_height, 0);
  AEC_END_REPEAT (face_heights)
  FIELD_BL (num_face_slopes, 0);
  FIELD_BL (face_slopes_physical_length, 0);
  FIELD_BL (face_slopes_grow_length, 0);
  AEC_REPEAT (_obj->num_face_slopes, face_slopes, Dwg_AECGeRoofSegment_face_slopes, i1)
      FIELD_BD (face_slopes[i1].face_slope, 0);
  AEC_END_REPEAT (face_slopes)
  FIELD_BD (base_height, 43);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGeRoofSolution)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecGeRoofSolution)
  AEC_VERSION (AECGeRoofSolution, 1);
  FIELD_BS (measured_normal_to, 63);
  FIELD_BL (num_thickness, 0);
  FIELD_VECTOR (thickness, BD, num_thickness, 40);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGeSlabEdge)
  AEC_BASE (AECGeSegment2d);
  SUBCLASS (AecGeSlabEdge)
  AEC_VERSION (AECGeSlabEdge, 1);
  FIELD_BS (index, 70);
  FIELD_HANDLE (slab_edge_style, 5, 0);
  FIELD_BD (angle, 40);
  FIELD_BD (overhang, 41);
  FIELD_RC (orientation, 280);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGeSlabFace)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecGeSlabFace)
  AEC_VERSION (AECGeSlabFace, 1);
  AEC_OBJ (obj_38);
  FIELD_BS (id, 70);
  FIELD_BS (bs71, 71);
  FIELD_RC (is_update_needed, 280);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGeSlabLoop)
  AEC_BASE (AECGeRing);
  SUBCLASS (AecGeSlabLoop)
  AEC_VERSION (AECGeSlabLoop, 1);
  FIELD_BS (bs70, 70);
  FIELD_BS (bs71, 71);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGraphicsStorage)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecGraphicsStorage)
  AEC_VERSION (AECGraphicsStorage, 1);
  FIELD_BL (subdivision, 90);
  if (_obj->version >= 40)
    {
      FIELD_CMC (color, 0);
    }
  else
    {
      FIELD_BS (color_index, 0);
    }
  FIELD_HANDLE (layer, 5, 340);
  FIELD_HANDLE (linetype, 5, 341);
  FIELD_BS (line_weight, 173);
  FIELD_BD (lt_scale, 40);
  if (_obj->version >= 40)
    {
      FIELD_HANDLE (unknown_68, 5, 0);
    }
  if (_obj->version >= 50)
    {
      FIELD_HANDLE (unknown_70, 5, 0);
      FIELD_BS (unknown_78, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECLayoutCell)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecLayoutCell)
  AEC_VERSION (AECLayoutCell, 1);
  FIELD_BL (index, 90);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGridAssemblyCell)
  AEC_BASE (AECLayoutCell);
  SUBCLASS (AecGridAssemblyCell)
  AEC_VERSION (AECGridAssemblyCell, 1);
  FIELD_BS (flags, 70);
  FIELD_BS (cell_assignment_index, 71);
  FIELD_HANDLE (infill_style, 5, 340);
  if ((_obj->flags & 2) == 0)
    {
      FIELD_BD (interior_min_x, 40);
      FIELD_BD (interior_min_y, 41);
      FIELD_BD (interior_max_x, 42);
      FIELD_BD (interior_max_y, 43);
    }
  else
    {
      AEC_OBJ (interior_profile);
    }
  FIELD_BD (min_x, 44);
  FIELD_BD (min_y, 45);
  FIELD_BD (max_x, 46);
  FIELD_BD (max_y, 47);
  if ((_obj->flags & 8) != 0)
    {
      FIELD_BS (infill_index, 72);
    }
  FIELD_BL (num_unknown_a8, 0);
  FIELD_VECTOR (unknown_a8, BS, num_unknown_a8, 73);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AEC_OdGeCurve2d)
  FIELD_RCd (type, 280);
  if (_obj->type == 0 || _obj->type == 1)
    {
      FIELD_2RD (unknown_10, 10);
      FIELD_2RD (unknown_28, 10);
    }
  if (_obj->type == 1)
    {
      FIELD_BD (unknown_40, 40);
      FIELD_BD (unknown_48, 40);
      FIELD_BD (unknown_50, 40);
      FIELD_B (is_clockwise, 70);
      if (aec_version >= 70)
        {
          FIELD_BD (unknown_60, 0);
        }
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGridAssemblyEdge)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecGridAssemblyEdge)
  AEC_VERSION (AECGridAssemblyEdge, 1);
  FIELD_BS (flags, 70);
  FIELD_BS (edge_assignment_index, 71);
  FIELD_BL (index, 90);
  AEC_SUB (curve, AEC_OdGeCurve2d);
  FIELD_BL (num_edge_path, 0);
  FIELD_VECTOR (edge_path, BS, num_edge_path, 73);
  AEC_OBJ (start_cleanup);
  AEC_OBJ (end_cleanup);
  if ((_obj->flags & 128) != 0)
    {
      FIELD_BS (edge_definition_index, 72);
    }
  if ((_obj->flags & 4096) != 0)
    {
      FIELD_HANDLE (profile_definition, 5, 340);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImp2dSection)
  AEC_BASE (AECImpGeo);
  SUBCLASS (AecImp2dSection)
  AEC_VERSION (AECImp2dSection, 1);
  FIELD_HANDLE (style, 5, 340);
  FIELD_HANDLE (elevation_line, 4, 330);
  FIELD_BS (unknown_f8, 70);
  if (_obj->version >= 40)
    {
      AEC_SUB (segment_groups, AECImpArray);
      AEC_TOBJ (unknown_180, AECGeProfile);
      AEC_TOBJ (unknown_188, AEC2dSectionSegmentGroup);
      AEC_SUB (boundaries, AECImpArray);
      if (_obj->version >= 60)
        {
          FIELD_T (unknown_198, 0);
        }
      if (_obj->version >= 50)
        {
          AEC_OBJ (unknown_190);
        }
    }
  else
    {
      AEC_SUB (r18_segments, AECImpArray);
      AEC_SUB (r18_boundaries, AECImpArray);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImp2dSectionStyle)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AecImp2dSectionStyle)
  AEC_VERSION (AECImp2dSectionStyle, 1);
  AEC_SUB (components, AECImpArray);
  AEC_SUB (design_rules, AECImpArray);
  if (_obj->version >= 50)
    {
      FIELD_RC (is_keep_hidden_linework_set, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImp2dSectionUnkSubObj)
  AEC_BASE (AECImpObj);
  SUBCLASS (AECImp2dSectionUnkSubObj)
  AEC_VERSION (AECImp2dSectionUnkSubObj, 1);
  AEC_SUB (array_38, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpAnchor)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecImpAnchor)
  AEC_VERSION (AECImpAnchor, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpAnchorToRef)
  AEC_BASE (AECImpAnchor);
  SUBCLASS (AecImpAnchorToRef)
  AEC_VERSION (AECImpAnchorToRef, 1);
  FIELD_BL (num_refs, 0);
  if (_obj->num_refs == 0)
    {
      if (aec_version >= 80)
        {
          FIELD_HANDLE (unknown_null_id, 5, 0);
        }
    }
  AEC_REPEAT (_obj->num_refs, refs, Dwg_AECImpAnchorToRef_refs, i1)
      if (_obj->version >= 40)
        {
          FIELD_RC (refs[i1].ref_type, 0);
        }
      if ((_obj->version < 40 && aec_leaf_class == 5004) || (_obj->version >= 40 && ((aec_leaf_class == 528 || aec_leaf_class == 529) || _obj->refs[i1].ref_type == 0 || _obj->refs[i1].ref_type == 2)))
        {
          FIELD_HANDLE (refs[i1].target_id, 4, 345);
        }
      if ((_obj->version < 40 && aec_leaf_class != 5004) || (_obj->version >= 40 && (aec_leaf_class != 528 && aec_leaf_class != 529) && (_obj->refs[i1].ref_type == 1 || _obj->refs[i1].ref_type == 3)))
        {
          FIELD_HANDLE (refs[i1].target_id_hard, 5, 345);
        }
      if (_obj->version >= 40 && (aec_leaf_class != 528 && aec_leaf_class != 529) && _obj->refs[i1].ref_type == 3)
        {
          FIELD_RC (refs[i1].unknown_18, 0);
        }
      if (_obj->version >= 40 && (aec_leaf_class != 528 && aec_leaf_class != 529) && (_obj->refs[i1].ref_type == 1 || _obj->refs[i1].ref_type == 3))
        {
          FIELD_T (refs[i1].target_handle, 0);
        }
      if (_obj->version >= 40 && ((aec_leaf_class == 528 || aec_leaf_class == 529) || _obj->refs[i1].ref_type == 2 || _obj->refs[i1].ref_type == 3))
        {
          FIELD_HANDLE (refs[i1].path_id, 5, 0);
        }
      FIELD_BS (refs[i1].unknown_28, 65);
  AEC_END_REPEAT (refs)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpAnchorEntToLayoutNode)
  AEC_BASE (AECImpAnchorToRef);
  SUBCLASS (AecImpAnchorEntToLayoutNode)
  AEC_VERSION (AECImpAnchorEntToLayoutNode, 1);
  FIELD_BL (index, 90);
  FIELD_BD (x_rotation, 50);
  FIELD_BD (y_rotation, 50);
  FIELD_BD (z_rotation, 50);
  FIELD_3BD (insertion_offset, 15);
  FIELD_3BD (normal, 16);
  FIELD_BS (is_centered_to_node, 70);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpAnchorLeadEntToNode)
  AEC_BASE (AECImpAnchorEntToLayoutNode);
  SUBCLASS (AecImpAnchorLeadEntToNode)
  AEC_VERSION (AECImpAnchorLeadEntToNode, 1);
  FIELD_BD (first_extension, 40);
  FIELD_BD (second_extension, 41);
  FIELD_BD (angle_from_node, 50);
  FIELD_BL (num_vec_d8, 0);
  AEC_2RD_VECTOR (vec_d8, num_vec_d8, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpAnchorBubToColumnGrid)
  AEC_BASE (AECImpAnchorLeadEntToNode);
  SUBCLASS (AecImpAnchorBubToColumnGrid)
  AEC_VERSION (AECImpAnchorBubToColumnGrid, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpAnchorEntToCurve)
  AEC_BASE (AECImpAnchorToRef);
  SUBCLASS (AecImpAnchorEntToCurve)
  AEC_VERSION (AECImpAnchorEntToCurve, 1);
  AEC_SUB (x_params, AECAnchorToCurveX);
  AEC_SUB (y_params, AECAnchorToCurveY);
  AEC_SUB (z_params, AECAnchorToCurveZ);
  FIELD_BS (flip_flags, 70);
  FIELD_BD (z_rotation, 50);
  FIELD_BD (x_rotation, 51);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpAnchorEntToEnt)
  AEC_BASE (AECImpAnchorToRef);
  SUBCLASS (AecImpAnchorEntToEnt)
  AEC_VERSION (AECImpAnchorEntToEnt, 1);
  AEC_ECS (unknown_60);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpAnchorEntToGridAssembly)
  AEC_BASE (AECImpAnchorToRef);
  SUBCLASS (AecImpAnchorEntToGridAssembly)
  AEC_VERSION (AECImpAnchorEntToGridAssembly, 1);
  FIELD_BL (cell_index, 90);
  FIELD_BS (alignment, 70);
  if ((_obj->alignment & 64) != 0)
    {
      FIELD_BD (offset, 44);
    }
  if ((_obj->alignment & 32) != 0)
    {
      FIELD_BD (left_adjustment, 40);
      FIELD_BD (right_adjustment, 41);
      FIELD_BD (bottom_adjustment, 42);
      FIELD_BD (top_adjustment, 43);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpAnchorEntToLayoutCell)
  AEC_BASE (AECImpAnchorEntToLayoutNode);
  SUBCLASS (AecImpAnchorEntToLayoutCell)
  AEC_VERSION (AECImpAnchorEntToLayoutCell, 1);
  FIELD_BD (size_offset, 40);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpAnchorEntToLayoutVolume)
  AEC_BASE (AECImpAnchorEntToLayoutCell);
  SUBCLASS (AecImpAnchorEntToLayoutVolume)
  AEC_VERSION (AECImpAnchorEntToLayoutVolume, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpAnchorEntToSpaceBoundary)
  AEC_BASE (AECImpAnchorEntToCurve);
  SUBCLASS (AecImpAnchorEntToSpaceBoundary)
  AEC_VERSION (AECImpAnchorEntToSpaceBoundary, 1);
  FIELD_BL (edge_index, 70);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpAnchorEntToStairLanding)
  AEC_BASE (AECImpAnchorEntToCurve);
  SUBCLASS (AecImpAnchorEntToStairLanding)
  AEC_VERSION (AECImpAnchorEntToStairLanding, 1);
  FIELD_BS (bs70, 70);
  FIELD_BS (bs71, 71);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpAnchorEntToWall)
  AEC_BASE (AECImpAnchorEntToCurve);
  SUBCLASS (AecImpAnchorEntToWall)
  AEC_VERSION (AECImpAnchorEntToWall, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpAnchorTagToEnt)
  AEC_BASE (AECImpAnchorToRef);
  SUBCLASS (AecImpAnchorTagToEnt)
  AEC_VERSION (AECImpAnchorTagToEnt, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpAnchorExtendedTagToEnt)
  AEC_BASE (AECImpAnchorTagToEnt);
  SUBCLASS (AecImpAnchorExtendedTagToEnt)
  AEC_VERSION (AECImpAnchorExtendedTagToEnt, 1);
  AEC_ECS (unknown_68);
  FIELD_RC (unknown_c8, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpAnchorRailing)
  AEC_BASE (AECImpAnchorToRef);
  SUBCLASS (AecImpAnchorRailing)
  AEC_VERSION (AECImpAnchorRailing, 40);
  FIELD_BS (is_automatic_cleanup, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpAnchorFreeRailingToStair)
  AEC_BASE (AECImpAnchorRailing);
  SUBCLASS (AecImpAnchorFreeRailingToStair)
  AEC_VERSION (AECImpAnchorFreeRailingToStair, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpAnchorMVBToUCS)
  AEC_BASE (AECImpAnchorToRef);
  SUBCLASS (AecImpAnchorMVBToUCS)
  AEC_VERSION (AECImpAnchorMVBToUCS, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpAnchorOpeningBaseToWall)
  AEC_BASE (AECImpAnchorEntToWall);
  SUBCLASS (AecImpAnchorOpeningBaseToWall)
  AEC_VERSION (AECImpAnchorOpeningBaseToWall, 40);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpAnchorPointToEnt)
  AEC_BASE (AECImpAnchorEntToEnt);
  SUBCLASS (AecImpAnchorPointToEnt)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpAnchorRailingToObjects)
  AEC_BASE (AECImpAnchorRailing);
  SUBCLASS (AecImpAnchorRailingToObjects)
  AEC_VERSION (AECImpAnchorRailingToObjects, 1);
  FIELD_BS (calculation_type, 70);
  FIELD_BD (transform, 50);
  FIELD_BD (bd50, 50);
  FIELD_BD (bd50_2, 50);
  FIELD_BD (bd50_3, 50);
  FIELD_BD (bd50_4, 50);
  FIELD_BD (bd50_5, 50);
  FIELD_BD (bd50_6, 50);
  FIELD_BD (bd50_7, 50);
  FIELD_BD (bd50_8, 50);
  FIELD_BD (bd50_9, 50);
  FIELD_BD (bd50_10, 50);
  FIELD_BD (bd50_11, 50);
  FIELD_BD (bd50_12, 50);
  FIELD_BD (bd50_13, 50);
  FIELD_BD (bd50_14, 50);
  FIELD_BD (bd50_15, 50);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpAnchorRailingToStair)
  AEC_BASE (AECImpAnchorRailing);
  SUBCLASS (AecImpAnchorRailingToStair)
  AEC_VERSION (AECImpAnchorRailingToStair, 1);
  FIELD_BS (justification, 63);
  FIELD_BD (side_offset, 40);
  FIELD_BD (start_offset, 41);
  FIELD_BD (end_offset, 42);
  FIELD_BS (component_index, 72);
  FIELD_RC (is_automatic_placement, 280);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpAnchorToNRef)
  AEC_BASE (AECImpAnchorToRef);
  SUBCLASS (AecImpAnchorToNRef)
  AEC_VERSION (AECImpAnchorToNRef, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpAnchorWinAssemblyToWall)
  AEC_BASE (AECImpAnchorOpeningBaseToWall);
  SUBCLASS (AecImpAnchorWinAssemblyToWall)
  AEC_VERSION (AECImpAnchorWinAssemblyToWall, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpArea)
  AEC_BASE (AECImpGeo);
  SUBCLASS (AecImpArea)
  AEC_VERSION (AECImpArea, 1);
  FIELD_HANDLE (style, 5, 341);
  AEC_OBJ (obj_f0);
  FIELD_T (name, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpAreaGroup)
  AEC_BASE (AECImpGeo);
  SUBCLASS (AecImpAreaGroup)
  AEC_VERSION (AECImpAreaGroup, 1);
  FIELD_HANDLE (style, 5, 341);
  if (_obj->version >= 40)
    {
      FIELD_T (name, 1);
    }
  FIELD_BL (num_areas, 0);
  HANDLE_VECTOR (areas, num_areas, 4, 330);
  FIELD_BL (num_area_groups, 0);
  HANDLE_VECTOR (area_groups, num_area_groups, 5, 340);
  if (_obj->version < 40)
    {
      FIELD_T (name_r30, 1);
      FIELD_BS (unknown_128, 0);
    }
  FIELD_BS (may_include_area_groups, 171);
  FIELD_HANDLE (proposal_names, 5, 0);
  FIELD_BL (num_unknown_138, 0);
  AEC_T_VECTOR (unknown_138, num_unknown_138, 3);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpAreaGroupDef)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AecImpAreaGroupDef)
  AEC_VERSION (AECImpAreaGroupDef, 1);
  AEC_SUB (area_group_def_node_58, AECAreaGroupDefNode);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpAreaGroupStyle)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AecImpAreaGroupStyle)
  AEC_VERSION (AECImpAreaGroupStyle, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpAreaModifier)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AecImpAreaModifier)
  AEC_VERSION (AECImpAreaModifier, 1);
  FIELD_T (formula, 1);
  FIELD_BL (num_params, 0);
  AEC_REPEAT (_obj->num_params, params, Dwg_AECImpAreaModifier_params, i1)
      FIELD_T (params[i1].param_name, 2);
      FIELD_BD (params[i1].param_value, 40);
  AEC_END_REPEAT (params)
  FIELD_BL (num_algorithms, 0);
  AEC_T_VECTOR (algorithms, num_algorithms, 3);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpAreaProposalNames)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AecImpAreaProposalNames)
  AEC_VERSION (AECImpAreaProposalNames, 1);
  FIELD_BL (num_proposal_names, 0);
  AEC_T_VECTOR (proposal_names, num_proposal_names, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpAreaStyle)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AecImpAreaStyle)
  AEC_VERSION (AECImpAreaStyle, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpDimensionChain)
  AEC_BASE (AECImpGeo);
  SUBCLASS (AecImpDimensionChain)
  AEC_VERSION (AECImpDimensionChain, 1);
  FIELD_BL (num_non_associative_points, 91);
  if (_obj->version >= 50)
    {
      AEC_REPEAT (_obj->num_non_associative_points, non_associative_points, Dwg_AECImpDimensionChain_non_associative_points, i1)
          FIELD_3BD (non_associative_points[i1].non_associative_point_location, 0);
          if (_obj->version >= 50)
            {
              FIELD_BS (non_associative_points[i1].non_associative_point_type, 0);
              FIELD_BS (non_associative_points[i1].non_associative_point_category, 0);
              FIELD_BS (non_associative_points[i1].non_associative_point_index, 0);
            }
          else
            {
              FIELD_BL (non_associative_points[i1].non_associative_point_type_bl, 0);
              FIELD_BL (non_associative_points[i1].non_associative_point_category_bl, 0);
              FIELD_BL (non_associative_points[i1].non_associative_point_index_bl, 0);
            }
          FIELD_T (non_associative_points[i1].non_associative_point_group, 0);
          FIELD_RC (non_associative_points[i1].non_associative_point_primary_object_type, 0);
          if (_obj->non_associative_points[i1].non_associative_point_primary_object_type == 0 || _obj->non_associative_points[i1].non_associative_point_primary_object_type == 2)
            {
              FIELD_HANDLE (non_associative_points[i1].non_associative_point_primary_object_soft_target, 4, 0);
            }
          if (_obj->non_associative_points[i1].non_associative_point_primary_object_type == 1 || _obj->non_associative_points[i1].non_associative_point_primary_object_type == 3)
            {
              FIELD_HANDLE (non_associative_points[i1].non_associative_point_primary_object_target, 5, 0);
            }
          if (_obj->non_associative_points[i1].non_associative_point_primary_object_type == 3)
            {
              FIELD_RC (non_associative_points[i1].non_associative_point_primary_object_flag, 0);
            }
          if (_obj->non_associative_points[i1].non_associative_point_primary_object_type == 1 || _obj->non_associative_points[i1].non_associative_point_primary_object_type == 3)
            {
              FIELD_T (non_associative_points[i1].non_associative_point_primary_object_handle, 0);
            }
          if (_obj->non_associative_points[i1].non_associative_point_primary_object_type == 2 || _obj->non_associative_points[i1].non_associative_point_primary_object_type == 3)
            {
              FIELD_HANDLE (non_associative_points[i1].non_associative_point_primary_object_path, 5, 0);
            }
          FIELD_RC (non_associative_points[i1].non_associative_point_secondary_object_type, 0);
          if (_obj->non_associative_points[i1].non_associative_point_secondary_object_type == 0 || _obj->non_associative_points[i1].non_associative_point_secondary_object_type == 2)
            {
              FIELD_HANDLE (non_associative_points[i1].non_associative_point_secondary_object_soft_target, 4, 0);
            }
          if (_obj->non_associative_points[i1].non_associative_point_secondary_object_type == 1 || _obj->non_associative_points[i1].non_associative_point_secondary_object_type == 3)
            {
              FIELD_HANDLE (non_associative_points[i1].non_associative_point_secondary_object_target, 5, 0);
            }
          if (_obj->non_associative_points[i1].non_associative_point_secondary_object_type == 3)
            {
              FIELD_RC (non_associative_points[i1].non_associative_point_secondary_object_flag, 0);
            }
          if (_obj->non_associative_points[i1].non_associative_point_secondary_object_type == 1 || _obj->non_associative_points[i1].non_associative_point_secondary_object_type == 3)
            {
              FIELD_T (non_associative_points[i1].non_associative_point_secondary_object_handle, 0);
            }
          if (_obj->non_associative_points[i1].non_associative_point_secondary_object_type == 2 || _obj->non_associative_points[i1].non_associative_point_secondary_object_type == 3)
            {
              FIELD_HANDLE (non_associative_points[i1].non_associative_point_secondary_object_path, 5, 0);
            }
          FIELD_BS (non_associative_points[i1].non_associative_point_tag, 0);
      AEC_END_REPEAT (non_associative_points)
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpAssociativeDimensionChain)
  AEC_BASE (AECImpDimensionChain);
  SUBCLASS (AecImpAssociativeDimensionChain)
  AEC_VERSION (AECImpAssociativeDimensionChain, 1);
  FIELD_BS (num_references, 0);
  if (_obj->version >= 40)
    {
      AEC_REPEAT (_obj->num_references, references, Dwg_AECImpAssociativeDimensionChain_references, i1)
          FIELD_RC (references[i1].reference_type, 0);
          if (_obj->references[i1].reference_type == 0 || _obj->references[i1].reference_type == 2)
            {
              FIELD_HANDLE (references[i1].reference_soft_target, 4, 0);
            }
          if (_obj->references[i1].reference_type == 1 || _obj->references[i1].reference_type == 3)
            {
              FIELD_HANDLE (references[i1].reference_target, 5, 0);
            }
          if (_obj->references[i1].reference_type == 3)
            {
              FIELD_RC (references[i1].reference_flag, 0);
            }
          if (_obj->references[i1].reference_type == 1 || _obj->references[i1].reference_type == 3)
            {
              FIELD_T (references[i1].reference_handle, 0);
            }
          if (_obj->references[i1].reference_type == 2 || _obj->references[i1].reference_type == 3)
            {
              FIELD_HANDLE (references[i1].reference_path, 5, 0);
            }
      AEC_END_REPEAT (references)
    }
  else
    {
      AEC_REPEAT (_obj->num_references, reference_ids, Dwg_AECImpAssociativeDimensionChain_reference_ids, i1)
          FIELD_HANDLE (reference_ids[i1].reference_id, 4, 340);
      AEC_END_REPEAT (reference_ids)
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpBlockRef)
  AEC_BASE (AECImpGeo);
  SUBCLASS (AecImpBlockRef)
  AEC_VERSION (AECImpBlockRef, 1);
  FIELD_HANDLE (h341, 5, 341);
  FIELD_BD (scale, 15);
  FIELD_BD (unknown_f8, 0);
  FIELD_BD (unknown_100, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpBlockRefPathDictRec)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AecImpBlockRefPathDictRec)
  AEC_VERSION (AECImpBlockRefPathDictRec, 1);
  FIELD_BL (num_vec_58, 0);
  HANDLE_VECTOR (vec_58, num_vec_58, 3, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpBody)
  AEC_BASE (AECImpGeo);
  SUBCLASS (AecImpBody)
  AEC_VERSION (AECImpBody, 1);
  FIELD_T (t4, 4);
  FIELD_BD (bd140, 140);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpCamera)
  AEC_BASE (AECImpGeo);
  SUBCLASS (AecImpCamera)
  AEC_VERSION (AECImpCamera, 40);
  FIELD_T (name, 2);
  FIELD_BD (zoom_length, 40);
  FIELD_BD (focal_length, 41);
  FIELD_HANDLE (view, 5, 340);
  FIELD_BS (bs71, 71);
  FIELD_BS (is_corner_deceleration, 72);
  FIELD_HANDLE (camera_path, 4, 332);
  FIELD_HANDLE (target_path, 4, 331);
  FIELD_3BD (camera_point, 12);
  FIELD_3BD (target_point, 13);
  FIELD_BS (video_regen_type, 75);
  FIELD_BS (frame_count, 73);
  FIELD_BS (frame_rate, 74);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpLayoutTool)
  AEC_BASE (AECImpGeo);
  SUBCLASS (AecImpLayoutTool)
  AEC_VERSION (AECImpLayoutTool, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpCellLayoutTool)
  AEC_BASE (AECImpLayoutTool);
  SUBCLASS (AecImpCellLayoutTool)
  AEC_VERSION (AECImpCellLayoutTool, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpClassificationDef)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AecImpClassificationDef)
  AEC_VERSION (AECImpClassificationDef, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpClassificationSystemDef)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AecImpClassificationSystemDef)
  AEC_VERSION (AECImpClassificationSystemDef, 1);
  if (_obj->version >= 50)
    {
      AEC_SUB (unknown_58, AECClassificationTree);
    }
  else
    {
      FIELD_BL (num_unknown_58_items, 0);
      HANDLE_VECTOR (unknown_58_items, num_unknown_58_items, 5, 0);
    }
  FIELD_BS (num_unknown_f0, 0);
  AEC_REPEAT (_obj->num_unknown_f0, unknown_f0s, Dwg_AECImpClassificationSystemDef_unknown_f0s, i1)
      FIELD_T (unknown_f0s[i1].unknown_f0, 0);
  AEC_END_REPEAT (unknown_f0s)
  FIELD_RC (unknown_108, 0);
  if (_obj->version >= 50)
    {
      FIELD_BS (unknown_10a, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpCleanupGroupDef)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AecImpCleanupGroupDef)
  AEC_VERSION (AECImpCleanupGroupDef, 31);
  FIELD_BS (is_cross_group_migration_allowed, 70);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpClipVol)
  AEC_BASE (AECImpLayoutTool);
  SUBCLASS (AecImpClipVol)
  AEC_VERSION (AECImpClipVol, 1);
  FIELD_BL (num_unknown_f0, 0);
  AEC_2RD_VECTOR (unknown_f0, num_unknown_f0, 10);
  FIELD_BL (num_unknown_108, 0);
  HANDLE_VECTOR (unknown_108, num_unknown_108, 4, 331);
  FIELD_BL (num_unknown_120, 0);
  FIELD_VECTOR (unknown_120, BD, num_unknown_120, 45);
  FIELD_BD (start_angle, 50);
  FIELD_BD (end_angle, 51);
  FIELD_BD (start_height, 40);
  FIELD_BD (end_height, 41);
  FIELD_BD (height, 42);
  FIELD_BD (lower_extension, 43);
  FIELD_BS (is_use_model_extents_for_height, 70);
  FIELD_HANDLE (display_set, 5, 340);
  if (_obj->version >= 50)
    {
      FIELD_T (name, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpClipVolRes)
  AEC_BASE (AECImpGeo);
  SUBCLASS (AecImpClipVolRes)
  AEC_VERSION (AECImpClipVolRes, 1);
  AEC_SUB (graphics_stores, AECImpArray);
  FIELD_HANDLE (section_line, 4, 330);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpGridAssembly)
  AEC_BASE (AECImpCellLayoutTool);
  SUBCLASS (AecImpGridAssembly)
  AEC_VERSION (AECImpGridAssembly, 1);
  FIELD_BS (flags, 70);
  FIELD_HANDLE (style, 5, 340);
  FIELD_BL (next_cell_index, 90);
  FIELD_BL (next_edge_index, 91);
  FIELD_BS (markers_depth, 71);
  AEC_SUB (cells, AECImpArray);
  AEC_SUB (edges, AECImpArray);
  AEC_SUB (interferences, AECImpArray);
  AEC_SUB (merge_data, AECImpArray);
  AEC_SUB (cell_overrides, AECImpArray);
  AEC_SUB (edge_overrides, AECImpArray);
  AEC_SUB (edge_profile_overrides, AECImpArray);
  if ((_obj->flags & 8) != 0)
    {
      FIELD_BS (next_cell_assignment_index, 72);
      FIELD_BS (next_edge_assignment_index, 73);
      AEC_OBJ (unknown_310);
      AEC_OBJ (unknown_318);
    }
  if ((_obj->flags & 16) != 0)
    {
      FIELD_BD (unknown_2d8, 40);
    }
  if ((_obj->flags & 32) != 0)
    {
      FIELD_BD (unknown_2e0, 41);
    }
  if ((_obj->flags & 4) != 0)
    {
      FIELD_BD (unknown_2e8, 42);
      FIELD_BD (unknown_2f0, 43);
      FIELD_BD (unknown_2f8, 44);
      FIELD_BD (unknown_300, 45);
    }
  AEC_OBJ (unknown_320);
  if ((_obj->flags & 2) != 0)
    {
      AEC_OBJ (unknown_328);
    }
  if (_obj->version >= 40)
    {
      AEC_SUB (division_overrides, AECImpArray);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpCurtainWallLayout)
  AEC_BASE (AECImpGridAssembly);
  SUBCLASS (AecImpCurtainWallLayout)
  AEC_VERSION (AECImpCurtainWallLayout, 1);
  FIELD_BD (height, 40);
  FIELD_BS (unknown_398, 70);
  FIELD_HANDLE (referenced_curve, 5, 340);
  FIELD_B (is_simple_curve, 0);
  if (_obj->is_simple_curve)
    {
      AEC_SUB (base_curve, AEC_OdGeCurve2d);
    }
  AEC_OBJ (top_cut_line);
  AEC_OBJ (bottom_cut_line);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpGridAssemblyStyle)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AecImpGridAssemblyStyle)
  AEC_VERSION (AECImpGridAssemblyStyle, 40);
  AEC_OBJ (obj_58);
  AEC_OBJ (obj_60);
  FIELD_BS (next_cell_assignment_index, 70);
  FIELD_BS (next_edge_assignment_index, 71);
  AEC_SUB (merge_datas, AECImpArray);
  AEC_SUB (cell_overrides, AECImpArray);
  AEC_SUB (edge_overrides, AECImpArray);
  AEC_SUB (edge_profile_overrides, AECImpArray);
  AEC_SUB (division_overrides, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpCurtainWallLayoutStyle)
  AEC_BASE (AECImpGridAssemblyStyle);
  SUBCLASS (AecImpCurtainWallLayoutStyle)
  AEC_VERSION (AECImpCurtainWallLayoutStyle, 1);
  FIELD_BD (bd42, 42);
  FIELD_BD (bd43, 43);
  FIELD_BD (bd44, 44);
  FIELD_BS (bs70, 70);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpCurtainWallUnit)
  AEC_BASE (AECImpGridAssembly);
  SUBCLASS (AecImpCurtainWallUnit)
  AEC_VERSION (AECImpCurtainWallUnit, 1);
  FIELD_BD (width, 41);
  FIELD_BD (height, 40);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpCurtainWallUnitStyle)
  AEC_BASE (AECImpGridAssemblyStyle);
  SUBCLASS (AecImpCurtainWallUnitStyle)
  AEC_VERSION (AECImpCurtainWallUnitStyle, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpDcContent)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AecImpDcContent)
  AEC_VERSION (AECImpDcContent, 1);
  FIELD_BL (bl90, 90);
  FIELD_T (t2, 2);
  FIELD_T (t3, 3);
  FIELD_BD (bd40, 40);
  FIELD_BD (bd41, 41);
  FIELD_BD (bd42, 42);
  FIELD_BL (bl91, 91);
  FIELD_B (b70, 70);
  FIELD_BD (bd43, 43);
  FIELD_B (b71, 71);
  FIELD_BL (bl92, 92);
  FIELD_BL (bl93, 93);
  FIELD_BL (bl94, 94);
  FIELD_BL (num_vec_a8, 0);
  FIELD_VECTOR (vec_a8, BS, num_vec_a8, 0);
  FIELD_T (t7, 7);
  FIELD_T (t9, 9);
  AEC_SUB (array_d0, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpDimensionGroup)
  AEC_BASE (AECImpGeo);
  SUBCLASS (AecImpDimensionGroup)
  AEC_VERSION (AECImpDimensionGroup, 1);
  FIELD_HANDLE (style, 5, 341);
  AEC_SUB (dimension_chains, AECImpArray);
  if (_obj->version >= 40)
    {
      FIELD_B (unknown_130, 0);
      FIELD_B (unknown_131, 0);
      FIELD_3BD (unknown_138, 0);
    }
  if (_obj->version >= 50)
    {
      FIELD_BD (unknown_150, 0);
      FIELD_BD (unknown_158, 0);
      FIELD_BD (unknown_160, 0);
    }
  if (_obj->version >= 60)
    {
      FIELD_RC (unknown_169, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpDimensionStyle)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AecImpDimensionStyle)
  AEC_VERSION (AECImpDimensionStyle, 1);
  FIELD_BL (bl91, 91);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpDispRepConfig)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AecImpDispRepConfig)
  AEC_VERSION (AECImpDispRepConfig, 1);
  FIELD_B (is_viewport_dependent, 70);
  FIELD_HANDLE (default_display_set, 5, 340);
  FIELD_BL (display_set_count, 0);
  AEC_REPEAT (_obj->display_set_count, display_sets, Dwg_AECImpDispRepConfig_display_sets, i1)
      FIELD_HANDLE (display_sets[i1].display_set, 5, 341);
  AEC_END_REPEAT (display_sets)
  FIELD_BL (num_view_directions, 0);
  FIELD_BL (num_view_directions2, 0);
  FIELD_BL (view_directions_grow, 0);
  AEC_REPEAT (_obj->display_set_count, view_directions, Dwg_AECImpDispRepConfig_view_directions, i1)
      FIELD_3BD (view_directions[i1].view_direction, 14);
  AEC_END_REPEAT (view_directions)
  FIELD_HANDLE (fixed_display_set, 5, 342);
  FIELD_B (is_use_fixed_view_direction, 71);
  FIELD_3BD (fixed_view_direction, 15);
  if (_obj->version >= 2)
    {
      FIELD_RC (unknown_a0, 280);
    }
  if (_obj->version >= 40)
    {
      FIELD_BD (cut_plane, 0);
      FIELD_BD (above_range, 0);
      FIELD_BD (below_range, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpDispRepSet)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AecImpDispRepSet)
  AEC_VERSION (AECImpDispRepSet, 1);
  FIELD_BL (num_unknown_58, 0);
  HANDLE_VECTOR (unknown_58, num_unknown_58, 5, 340);
  if (_obj->version >= 2)
    {
      FIELD_RC (unknown_70, 280);
    }
  if (_obj->version >= 41)
    {
      FIELD_BL (num_unknown_78, 0);
      HANDLE_VECTOR (unknown_78, num_unknown_78, 5, 0);
      if (_obj->version >= 50)
        {
          AEC_TOBJ (unknown_90, AECClassificationArray);
        }
      else
        {
          FIELD_BL (num_classification_defs, 0);
          HANDLE_VECTOR (classification_defs, num_classification_defs, 5, 0);
          FIELD_BL (num_classification_ids, 0);
          HANDLE_VECTOR (classification_ids, num_classification_ids, 5, 0);
        }
      FIELD_BS (unknown_98, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpDisplayTheme)
  AEC_BASE (AECImpGeo);
  SUBCLASS (AecImpDisplayTheme)
  AEC_VERSION (AECImpDisplayTheme, 1);
  FIELD_HANDLE (style, 5, 0);
  FIELD_BD (scale, 0);
  FIELD_RC (unknown_f8, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpDisplayThemeStyle)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AecImpDisplayThemeStyle)
  AEC_VERSION (AECImpDisplayThemeStyle, 1);
  AEC_SUB (components, AECImpArray);
  FIELD_RC (unknown_98, 0);
  AEC_OBJ (obj_a0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpOpeningBase)
  AEC_BASE (AECImpGeo);
  SUBCLASS (AecImpOpeningBase)
  AEC_VERSION (AECImpOpeningBase, 1);
  FIELD_BD (width, 40);
  FIELD_BD (height, 41);
  FIELD_BD (rise, 42);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpOpenFiller)
  AEC_BASE (AECImpOpeningBase);
  SUBCLASS (AecImpOpenFiller)
  AEC_VERSION (AECImpOpenFiller, 1);
  if (_obj->version < 41)
    {
      FIELD_BS (open_percent_bs, 70);
    }
  else
    {
      FIELD_BD (open_percent, 70);
    }
  FIELD_BD (leaf, 43);
  FIELD_BS (measure_to, 71);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpDoor)
  AEC_BASE (AECImpOpenFiller);
  SUBCLASS (AecImpDoor)
  AEC_VERSION (AECImpDoor, 1);
  FIELD_HANDLE (style, 5, 345);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpDoorStyle)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AecImpDoorStyle)
  AEC_VERSION (AECImpDoorStyle, 40);
  FIELD_B (auto_adjust_to_width_of_wall, 72);
  FIELD_BD (frame_width, 42);
  FIELD_BD (frame_depth, 43);
  FIELD_BD (stop_width, 40);
  FIELD_BD (stop_depth, 41);
  FIELD_BD (door_thickness, 44);
  FIELD_BS (door_type, 70);
  FIELD_BS (door_shape, 71);
  FIELD_HANDLE (profile, 5, 346);
  FIELD_HANDLE (frame_material, 5, 0);
  FIELD_HANDLE (stop_material, 5, 0);
  FIELD_HANDLE (panel_material, 5, 0);
  FIELD_HANDLE (glass_material, 5, 0);
  FIELD_HANDLE (muntins_material, 5, 0);
  FIELD_BD (glass_thickness, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpEndcapStyle)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AecImpEndcapStyle)
  AEC_VERSION (AECImpEndcapStyle, 1);
  FIELD_BD (return_offset, 40);
  AEC_SUB (polylines, AECImpArray);
  FIELD_BL (num_components, 0);
  FIELD_BL (components_physical_length, 0);
  FIELD_BL (components_grow_length, 0);
  AEC_REPEAT (_obj->num_components, components, Dwg_AECImpEndcapStyle_components, i1)
      FIELD_BL (components[i1].component, 0);
  AEC_END_REPEAT (components)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpEntRef)
  AEC_BASE (AECImpBlockRef);
  SUBCLASS (AecImpEntRef)
  AEC_VERSION (AECImpEntRef, 1);
  FIELD_B (b73, 73);
  FIELD_3BD (offset, 15);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpLayerKeyStyle)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AecImpLayerKeyStyle)
  AEC_VERSION (AECImpLayerKeyStyle, 1);
  FIELD_T (name, 4);
  FIELD_B (unknown_60, 90);
  AEC_SUB (definitions, AECImpArray);
  FIELD_BL (num_overrides, 70);
  AEC_REPEAT (_obj->num_overrides, overrides, Dwg_AECImpLayerKeyStyle_overrides, i1)
      FIELD_T (overrides[i1].override_by_index, 2);
      FIELD_T (overrides[i1].new_name_by_index, 3);
  AEC_END_REPEAT (overrides)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpLayoutCurve)
  AEC_BASE (AECImpLayoutTool);
  SUBCLASS (AecImpLayoutCurve)
  AEC_VERSION (AECImpLayoutCurve, 1);
  FIELD_HANDLE (curve, 5, 341);
  FIELD_BD (start_offset, 40);
  FIELD_BD (end_offset, 41);
  FIELD_BD (spacing, 42);
  FIELD_BL (next_node_index, 90);
  FIELD_BS (spacing_type, 70);
  AEC_SUB (nodes, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpLayoutGrid2d)
  AEC_BASE (AECImpCellLayoutTool);
  SUBCLASS (AecImpLayoutGrid2d)
  AEC_VERSION (AECImpLayoutGrid2d, 1);
  AEC_OBJ (obj_f8);
  FIELD_HANDLE (clip, 4, 331);
  FIELD_BL (num_vec_108, 0);
  HANDLE_VECTOR (vec_108, num_vec_108, 4, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpVolumeLayoutTool)
  AEC_BASE (AECImpCellLayoutTool);
  SUBCLASS (AecImpVolumeLayoutTool)
  AEC_VERSION (AECImpVolumeLayoutTool, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpLayoutGrid3d)
  AEC_BASE (AECImpVolumeLayoutTool);
  SUBCLASS (AecImpLayoutGrid3d)
  AEC_VERSION (AECImpLayoutGrid3d, 1);
  AEC_OBJ (obj_100);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpListDefinition)
  AEC_BASE (AECImpClassificationSystemDef);
  SUBCLASS (AecImpListDefinition)
  AEC_VERSION (AECImpListDefinition, 1);
  FIELD_RC (unknown_108, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpMaskBlockDef)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AecImpMaskBlockDef)
  AEC_VERSION (AECImpMaskBlockDef, 1);
  AEC_OBJ (obj_58);
  FIELD_HANDLE (additional_graphics, 5, 341);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpMaskBlockRef)
  AEC_BASE (AECImpBlockRef);
  SUBCLASS (AecImpMaskBlockRef)
  AEC_VERSION (AECImpMaskBlockRef, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpMassElem)
  AEC_BASE (AECImpBody);
  SUBCLASS (AecImpMassElem)
  AEC_VERSION (AECImpMassElem, 40);
  FIELD_HANDLE (style, 5, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpMassElemArch)
  AEC_BASE (AECImpMassElem);
  SUBCLASS (AecImpMassElemArch)
  AEC_VERSION (AECImpMassElemArch, 1);
  FIELD_BD (width, 42);
  FIELD_BD (depth, 44);
  FIELD_BD (radius, 43);
  FIELD_BD (height, 41);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpMassElemBRep)
  AEC_BASE (AECImpMassElem);
  SUBCLASS (AecImpMassElemBRep)
  AEC_VERSION (AECImpMassElemBRep, 1);
  if (_obj->version >= 60)
    {
      FIELD_RC (unknown_1b8, 0);
      FIELD_B (unknown_1b9, 0);
    }
  if (_obj->version >= 40)
    {
      AEC_UNSUPPORTED (AECImpMassElemBRep, "wrModelerData (AModeler::Body::Read)");
    }
  else
    {
      AEC_OBJ (unknown_brep_facets);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpMassElemBarrelVault)
  AEC_BASE (AECImpMassElem);
  SUBCLASS (AecImpMassElemBarrelVault)
  AEC_VERSION (AECImpMassElemBarrelVault, 1);
  FIELD_BD (depth, 43);
  FIELD_BD (width, 42);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpMassElemBox)
  AEC_BASE (AECImpMassElem);
  SUBCLASS (AecImpMassElemBox)
  AEC_VERSION (AECImpMassElemBox, 1);
  FIELD_BD (width, 42);
  FIELD_BD (depth, 44);
  FIELD_BD (height, 41);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpMassElemCone)
  AEC_BASE (AECImpMassElem);
  SUBCLASS (AecImpMassElemCone)
  AEC_VERSION (AECImpMassElemCone, 1);
  FIELD_BD (radius, 43);
  FIELD_BD (bd44, 44);
  FIELD_BD (height, 41);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpMassElemCylinder)
  AEC_BASE (AECImpMassElem);
  SUBCLASS (AecImpMassElemCylinder)
  AEC_VERSION (AECImpMassElemCylinder, 1);
  FIELD_BD (depth, 43);
  FIELD_BD (height, 41);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpMassElemDome)
  AEC_BASE (AECImpMassElem);
  SUBCLASS (AecImpMassElemDome)
  AEC_VERSION (AECImpMassElemDome, 1);
  FIELD_BD (radius, 43);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpMassElemDoric)
  AEC_BASE (AECImpMassElem);
  SUBCLASS (AecImpMassElemDoric)
  AEC_VERSION (AECImpMassElemDoric, 1);
  FIELD_BD (radius, 43);
  FIELD_BD (height, 41);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpMassElemExtrusion)
  AEC_BASE (AECImpMassElem);
  SUBCLASS (AecImpMassElemExtrusion)
  AEC_VERSION (AECImpMassElemExtrusion, 1);
  FIELD_HANDLE (profile, 5, 341);
  FIELD_BD (width, 42);
  FIELD_BD (depth, 44);
  FIELD_BD (height, 41);
  if (_obj->version >= 40 && AEC_ISNULL (_obj->profile))
    {
      AEC_OBJ (unknown_140);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpMassElemGable)
  AEC_BASE (AECImpMassElem);
  SUBCLASS (AecImpMassElemGable)
  AEC_VERSION (AECImpMassElemGable, 1);
  FIELD_BD (width, 42);
  FIELD_BD (depth, 44);
  FIELD_BD (height, 41);
  FIELD_BD (rise, 45);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpMassElemIsoc)
  AEC_BASE (AECImpMassElem);
  SUBCLASS (AecImpMassElemIsoc)
  AEC_VERSION (AECImpMassElemIsoc, 1);
  FIELD_BD (width, 42);
  FIELD_BD (depth, 44);
  FIELD_BD (height, 41);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpMassElemPyramid)
  AEC_BASE (AECImpMassElem);
  SUBCLASS (AecImpMassElemPyramid)
  AEC_VERSION (AECImpMassElemPyramid, 1);
  FIELD_BD (width, 42);
  FIELD_BD (depth, 44);
  FIELD_BD (height, 41);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpMassElemRevolution)
  AEC_BASE (AECImpMassElem);
  SUBCLASS (AecImpMassElemRevolution)
  AEC_VERSION (AECImpMassElemRevolution, 1);
  FIELD_HANDLE (profile, 5, 341);
  FIELD_BD (radius, 43);
  FIELD_BD (height, 41);
  if (AEC_ISNULL (_obj->profile))
    {
      AEC_OBJ (unknown_138);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpMassElemRightTriangle)
  AEC_BASE (AECImpMassElem);
  SUBCLASS (AecImpMassElemRightTriangle)
  AEC_VERSION (AECImpMassElemRightTriangle, 1);
  FIELD_BD (width, 42);
  FIELD_BD (depth, 44);
  FIELD_BD (height, 41);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpMassElemSphere)
  AEC_BASE (AECImpMassElem);
  SUBCLASS (AecImpMassElemSphere)
  AEC_VERSION (AECImpMassElemSphere, 1);
  FIELD_BD (radius, 43);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpMassElemStyle)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AecImpMassElemStyle)
  AEC_VERSION (AECImpMassElemStyle, 1);
  FIELD_HANDLE (material, 5, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpMassGroup)
  AEC_BASE (AECImpBody);
  SUBCLASS (AecImpMassGroup)
  AEC_VERSION (AECImpMassGroup, 1);
  FIELD_BL (num_unknown_100, 0);
  AEC_REPEAT (_obj->num_unknown_100, unknown_100s, Dwg_AECImpMassGroup_unknown_100s, i1)
      FIELD_BS (unknown_100s[i1].unknown_100, 70);
      FIELD_HANDLE (unknown_100s[i1].unknown_118, 5, 340);
  AEC_END_REPEAT (unknown_100s)
  if (_obj->version >= 60)
    {
      FIELD_B (unknown_138, 0);
    }
  if (_obj->version >= 40)
    {
      FIELD_HANDLE (material, 5, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpMaterialDef)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AecImpMaterialDef)
  AEC_VERSION (AECImpMaterialDef, 1);
  FIELD_BL (unknown_58, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpMvBlockDef)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AecImpMvBlockDef)
  AEC_VERSION (AECImpMvBlockDef, 40);
  AEC_SUB (disp_rep_definitions, AECImpArray);
  FIELD_B (unknown_98, 0);
  FIELD_HANDLE (unknown_a0, 5, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpMvBlockRef)
  AEC_BASE (AECImpBlockRef);
  SUBCLASS (AecImpMvBlockRef)
  AEC_VERSION (AECImpMvBlockRef, 1);
  AEC_SUB (view_instances, AECImpArray);
  if (_obj->version >= 60)
    {
      FIELD_BD (unused_1, 0);
      FIELD_BD (unused_2, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpOpening)
  AEC_BASE (AECImpOpeningBase);
  SUBCLASS (AecImpOpening)
  AEC_VERSION (AECImpOpening, 1);
  FIELD_BS (shape_type, 75);
  FIELD_HANDLE (profile, 5, 345);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpOpeningEndcapStyle)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AecImpOpeningEndcapStyle)
  AEC_VERSION (AECImpOpeningEndcapStyle, 1);
  FIELD_HANDLE (start_jamb_endcap, 5, 0);
  FIELD_HANDLE (end_jamb_endcap, 5, 0);
  FIELD_HANDLE (sill_endcap, 5, 0);
  FIELD_HANDLE (head_endcap, 5, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpPoint)
  AEC_BASE (AECImpGeo);
  SUBCLASS (AecImpPoint)
  AEC_VERSION (AECImpPoint, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpPolygon)
  AEC_BASE (AECImpCellLayoutTool);
  SUBCLASS (AecImpPolygon)
  AEC_VERSION (AECImpPolygon, 1);
  AEC_TOBJ (obj_f8, AECGeProfile);
  FIELD_HANDLE (style, 5, 341);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpPolygonStyle)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AecImpPolygonStyle)
  AEC_VERSION (AECImpPolygonStyle, 1);
  FIELD_BD (edge_width, 41);
  FIELD_RC (justification, 280);
  if (_obj->version >= 60)
    {
      FIELD_B (unknown_64, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpProfileDef)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AecImpProfileDef)
  AEC_VERSION (AECImpProfileDef, 40);
  AEC_OBJ (obj_58);
  FIELD_2RD (insertion_point, 0);
  FIELD_RC (extrusion_direction, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpPropSetOverrideContainer)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecImpPropSetOverrideContainer)
  AEC_VERSION (AECImpPropSetOverrideContainer, 1);
  FIELD_BL (num_overrides, 0);
  AEC_REPEAT (_obj->num_overrides, override_property_sets, Dwg_AECImpPropSetOverrideContainer_override_property_sets, i1)
      FIELD_HANDLE (override_property_sets[i1].override_property_set, 3, 0);
  AEC_END_REPEAT (override_property_sets)
  AEC_REPEAT (_obj->num_overrides, override_objects, Dwg_AECImpPropSetOverrideContainer_override_objects, i1)
      FIELD_RC (override_objects[i1].override_object_type, 0);
      if (_obj->override_objects[i1].override_object_type == 0 || _obj->override_objects[i1].override_object_type == 2)
        {
          FIELD_HANDLE (override_objects[i1].override_object_soft_target, 4, 0);
        }
      if (_obj->override_objects[i1].override_object_type == 1 || _obj->override_objects[i1].override_object_type == 3)
        {
          FIELD_HANDLE (override_objects[i1].override_object_target, 5, 0);
          FIELD_RC (override_objects[i1].override_object_flag, 0);
          FIELD_T (override_objects[i1].override_object_handle, 0);
        }
      if (_obj->override_objects[i1].override_object_type == 2 || _obj->override_objects[i1].override_object_type == 3)
        {
          FIELD_HANDLE (override_objects[i1].override_object_path, 5, 0);
        }
  AEC_END_REPEAT (override_objects)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpPropertySet)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AecImpPropertySet)
  AEC_VERSION (AECImpPropertySet, 1);
  FIELD_HANDLE (object_ref, 5, 340);
  FIELD_HANDLE (property_set_def, 5, 341);
  AEC_SUB (array_68, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpPropertySetDef)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AecImpPropertySetDef)
  AEC_VERSION (AECImpPropertySetDef, 1);
  FIELD_BL (last_property_index, 0);
  AEC_SUB (property_defs, AECImpArray);
  FIELD_BS (num_applies_to, 0);
  AEC_REPEAT (_obj->num_applies_to, applies_tos, Dwg_AECImpPropertySetDef_applies_tos, i1)
      FIELD_T (applies_tos[i1].applies_to, 3);
  AEC_END_REPEAT (applies_tos)
  FIELD_BS (unknown_b8, 70);
  FIELD_B (is_applied_to_objects, 72);
  if (_obj->version >= 50)
    {
      AEC_TOBJ (unknown_c0, AECClassificationArray);
      FIELD_RC (unknown_48, 0);
    }
  else
    {
      if (_obj->version >= 40)
        {
          FIELD_BL (num_unknown_c0_defs, 0);
          HANDLE_VECTOR (unknown_c0_defs, num_unknown_c0_defs, 5, 0);
          FIELD_BL (num_unknown_c0_ids, 0);
          HANDLE_VECTOR (unknown_c0_ids, num_unknown_c0_ids, 5, 0);
        }
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpRail)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecImpRail)
  AEC_VERSION (AECImpRail, 40);
  FIELD_HANDLE (profile, 5, 0);
  FIELD_BL (unknown_40, 0);
  FIELD_BS (profile_type, 63);
  FIELD_BD (width, 40);
  FIELD_BD (depth, 41);
  FIELD_BS (justification, 0);
  FIELD_BS (profile_scaling, 0);
  FIELD_HANDLE (material, 5, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpRailing)
  AEC_BASE (AECImpGeo);
  SUBCLASS (AecImpRailing)
  AEC_VERSION (AECImpRailing, 1);
  FIELD_BD (handrail_horizontal_height, 40);
  FIELD_BD (guardrail_horizontal_height, 41);
  FIELD_BD (bottomrail_horizontal_height, 42);
  FIELD_BD (unknown_150, 43);
  FIELD_BD (handrail_offset_from_post, 44);
  AEC_OBJ (lower_profile);
  AEC_OBJ (handrail);
  AEC_OBJ (guardrail);
  AEC_OBJ (bottomrail);
  FIELD_BD (balusters_max_distance, 45);
  AEC_OBJ (baluster);
  FIELD_BD (unknown_198, 47);
  FIELD_BD (dynamic_posts_max_distance, 49);
  AEC_OBJ (fixed_post);
  AEC_OBJ (dynamic_post);
  FIELD_BS (handrail_offset_side, 63);
  FIELD_BL (flags, 90);
  AEC_SUB (posts, AECImpArray);
  FIELD_HANDLE (style, 5, 340);
  FIELD_BD (guardrail_sloping_height, 50);
  FIELD_BD (handrail_sloping_height, 51);
  FIELD_BD (bottomrail_sloping_height, 52);
  FIELD_BD (bottomrail_spacing, 54);
  FIELD_BS (bottomrail_count, 66);
  FIELD_BS (balusters_per_tread, 65);
  FIELD_BD (guardrail_offset_from_post, 53);
  FIELD_BS (guardrail_offset_side, 64);
  AEC_OBJ (baluster_profile);
  FIELD_BD (guardrail_entire_top_extension, 144);
  FIELD_BD (guardrail_entire_bottom_extension, 145);
  FIELD_BD (guardrail_flight_top_extension, 146);
  FIELD_BD (guardrail_flight_bottom_extension, 147);
  FIELD_BD (handrail_entire_top_extension, 140);
  FIELD_BD (handrail_entire_bottom_extension, 141);
  FIELD_BD (handrail_flight_top_extension, 142);
  FIELD_BD (handrail_flight_bottom_extension, 143);
  FIELD_B (is_add_to_guardrail_entire_top_extension, 0);
  FIELD_B (is_add_to_guardrail_entire_bottom_extension, 0);
  FIELD_B (is_add_to_guardrail_flight_top_extension, 0);
  FIELD_B (is_add_to_guardrail_flight_bottom_extension, 0);
  FIELD_B (is_add_to_handrail_entire_top_extension, 0);
  FIELD_B (is_add_to_handrail_entire_bottom_extension, 0);
  FIELD_B (is_add_to_handrail_flight_top_extension, 0);
  FIELD_B (is_add_to_handrail_flight_bottom_extension, 0);
  FIELD_B (is_use_stair_landing_extensions_at_floors, 0);
  FIELD_B (is_use_stair_landing_extensions_at_flights, 0);
  if (_obj->version >= 40)
    {
      FIELD_BD (bottomrail_offset_from_post, 0);
      FIELD_BS (bottomrail_offset_side, 0);
      if (_obj->version >= 50)
        {
          AEC_OBJ (first_fixed_post);
          AEC_OBJ (last_fixed_post);
        }
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpRailingPostDef)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecImpRailingPostDef)
  AEC_VERSION (AECImpRailingPostDef, 1);
  FIELD_BD (linear_offset, 40);
  FIELD_BS (is_hidden, 70);
  FIELD_BS (bs71, 71);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpRailingStyle)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AecImpRailingStyle)
  AEC_VERSION (AECImpRailingStyle, 1);
  FIELD_BS (flags, 72);
  FIELD_BD (guardrail_horizontal_height, 41);
  FIELD_BD (guardrail_sloping_height, 50);
  FIELD_BD (guardrail_offset_from_post, 53);
  FIELD_BS (guardrail_offset_side, 64);
  FIELD_BD (handrail_horizontal_height, 40);
  FIELD_BD (handrail_sloping_height, 51);
  FIELD_BD (handrail_offset_from_post, 44);
  FIELD_BS (handrail_offset_side, 63);
  FIELD_BD (bottomrail_horizontal_height, 42);
  FIELD_BD (bottomrail_sloping_height, 52);
  FIELD_BD (bottomrail_spacing, 54);
  FIELD_BS (bottomrail_count, 66);
  FIELD_BD (dynamic_posts_max_distance, 49);
  FIELD_BD (balusters_max_distance, 45);
  FIELD_BS (balusters_per_tread, 65);
  AEC_OBJ (handrail);
  AEC_OBJ (guardrail);
  AEC_OBJ (bottomrail);
  AEC_OBJ (baluster);
  AEC_OBJ (fixed_post);
  AEC_OBJ (dynamic_post);
  FIELD_BD (guardrail_entire_top_extension, 144);
  FIELD_BD (guardrail_entire_bottom_extension, 145);
  FIELD_BD (guardrail_flight_top_extension, 146);
  FIELD_BD (guardrail_flight_bottom_extension, 147);
  FIELD_BD (handrail_entire_top_extension, 140);
  FIELD_BD (handrail_entire_bottom_extension, 141);
  FIELD_BD (handrail_flight_top_extension, 142);
  FIELD_BD (handrail_flight_bottom_extension, 143);
  FIELD_B (is_add_to_guardrail_entire_top_extension, 0);
  FIELD_B (is_add_to_guardrail_entire_bottom_extension, 0);
  FIELD_B (is_add_to_guardrail_flight_top_extension, 0);
  FIELD_B (is_add_to_guardrail_flight_bottom_extension, 0);
  FIELD_B (is_add_to_handrail_entire_top_extension, 0);
  FIELD_B (is_add_to_handrail_entire_bottom_extension, 0);
  FIELD_B (is_add_to_handrail_flight_top_extension, 0);
  FIELD_B (is_add_to_handrail_flight_bottom_extension, 0);
  FIELD_B (is_use_stair_landing_extensions_at_floors, 0);
  FIELD_B (is_use_stair_landing_extensions_at_flights, 0);
  if (_obj->version >= 40)
    {
      FIELD_BD (bottomrail_offset_from_post, 0);
      FIELD_BS (bottomrail_offset_side, 0);
      if (_obj->version >= 50)
        {
          AEC_OBJ (first_fixed_post);
          AEC_OBJ (last_fixed_post);
        }
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpRailingVerticalComponent)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecImpRailingVerticalComponent)
  AEC_VERSION (AECImpRailingVerticalComponent, 40);
  FIELD_BD (rotation, 40);
  FIELD_BD (top_extension, 41);
  FIELD_BS (justification, 0);
  FIELD_BS (profile_scaling, 0);
  FIELD_BD (bottom_extension, 0);
  FIELD_HANDLE (material, 5, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpRailingVerticalCompMassing)
  AEC_BASE (AECImpRailingVerticalComponent);
  SUBCLASS (AecImpRailingVerticalCompMassing)
  AEC_VERSION (AECImpRailingVerticalCompMassing, 1);
  AEC_OBJ (obj_68);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpRoof)
  AEC_BASE (AECImpGeo);
  SUBCLASS (AecImpRoof)
  AEC_VERSION (AECImpRoof, 40);
  AEC_OBJ (obj_e8);
  FIELD_HANDLE (material, 5, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECUnitType)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecUnitType)
  AEC_VERSION (AECUnitType, 1);
  FIELD_BL (num_factors, 0);
  AEC_REPEAT (_obj->num_factors, factors, Dwg_AECUnitType_factors, i1)
      FIELD_BL (factors[i1].factor_unit, 0);
      FIELD_BL (factors[i1].factor_exponent, 0);
  AEC_END_REPEAT (factors)
  FIELD_BS (status, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpScheduleDataFormat)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AecImpScheduleDataFormat)
  AEC_VERSION (AECImpScheduleDataFormat, 1);
  FIELD_T (prefix, 1);
  FIELD_T (suffix, 2);
  FIELD_BS (case_, 70);
  FIELD_BS (unit_format, 71);
  FIELD_BS (precision, 72);
  FIELD_BS (decimal_separator, 73);
  FIELD_BS (fraction_format, 74);
  FIELD_B (is_suppress_leading_zeros, 75);
  FIELD_B (is_suppress_trailing_zeros, 76);
  FIELD_B (is_suppress0_feet, 77);
  FIELD_B (is_suppress0_inches, 78);
  FIELD_BD (round_off, 40);
  FIELD_BS (zero_padding, 79);
  FIELD_T (undefined_symbol, 3);
  FIELD_T (false_text, 6);
  FIELD_T (true_text, 4);
  if (_obj->version >= 40)
    {
      FIELD_BS (whole_number_separator, 0);
      FIELD_BS (round_off_type, 0);
      FIELD_BD (scale, 0);
      FIELD_T (not_applicable, 0);
    }
  if (_obj->version >= 50)
    {
      AEC_SUB (unit_type, AECUnitType);
      FIELD_T (unknown_130, 0);
      FIELD_BL (unknown_138, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpScheduleTable)
  AEC_BASE (AECImpGeo);
  SUBCLASS (AecImpScheduleTable)
  AEC_VERSION (AECImpScheduleTable, 1);
  FIELD_HANDLE (style, 5, 345);
  FIELD_BL (num_entries, 0);
  HANDLE_VECTOR (entries, num_entries, 4, 330);
  FIELD_B (is_automatic_update, 70);
  FIELD_B (is_add_new_objects_automatically, 71);
  FIELD_B (is_scan_block_references, 72);
  FIELD_B (is_scan_scan_x_refs, 73);
  FIELD_T (layer_wildcard, 1);
  FIELD_BD (scale, 40);
  if (_obj->version >= 40)
    {
      FIELD_B (is_down_direction, 0);
      FIELD_B (is_repeat_title, 0);
      FIELD_B (is_repeat_headers, 0);
      FIELD_B (is_manual_heights, 0);
      FIELD_BD (spacing, 0);
      FIELD_BD (maximum_height, 0);
      FIELD_BL (num_manual_heights, 0);
      FIELD_VECTOR (manual_heights, BD, num_manual_heights, 0);
      FIELD_B (is_schedule_external_drawing, 0);
      FIELD_T (reference_path, 0);
      FIELD_B (unknown_160, 0);
      if (_obj->unknown_160)
        {
          FIELD_BL (unknown_164, 0);
          FIELD_BL (unknown_168, 0);
          AEC_REPEAT (_obj->unknown_164, rows, Dwg_AECImpScheduleTable_rows, i1)
              AEC_REPEAT (_obj->unknown_168, rows[i1].cells, Dwg_AECImpScheduleTable_cells, i2)
                  FIELD_BS (rows[i1].cells[i2].cell_type, 0);
                  if (_obj->rows[i1].cells[i2].cell_type == 3 || _obj->rows[i1].cells[i2].cell_type == 19)
                    {
                      FIELD_BL (rows[i1].cells[i2].cell_bl, 0);
                    }
                  if (_obj->rows[i1].cells[i2].cell_type == 5)
                    {
                      FIELD_BD (rows[i1].cells[i2].cell_bd, 0);
                    }
                  if (_obj->rows[i1].cells[i2].cell_type == 8)
                    {
                      FIELD_T (rows[i1].cells[i2].cell_t, 0);
                    }
                  if (_obj->rows[i1].cells[i2].cell_type == 11)
                    {
                      FIELD_B (rows[i1].cells[i2].cell_b, 0);
                    }
                  if (_obj->rows[i1].cells[i2].cell_type == 0x200c)
                    {
                      FIELD_BL (rows[i1].cells[i2].cell_num_items, 0);
                      AEC_REPEAT (_obj->rows[i1].cells[i2].cell_num_items, rows[i1].cells[i2].cell_items, Dwg_AECImpScheduleTable_cell_items, i3)
                          FIELD_BS (rows[i1].cells[i2].cell_items[i3].cell_item_type, 0);
                          if (_obj->rows[i1].cells[i2].cell_items[i3].cell_item_type == 3 || _obj->rows[i1].cells[i2].cell_items[i3].cell_item_type == 19)
                            {
                              FIELD_BL (rows[i1].cells[i2].cell_items[i3].cell_item_bl, 0);
                            }
                          if (_obj->rows[i1].cells[i2].cell_items[i3].cell_item_type == 5)
                            {
                              FIELD_BD (rows[i1].cells[i2].cell_items[i3].cell_item_bd, 0);
                            }
                          if (_obj->rows[i1].cells[i2].cell_items[i3].cell_item_type == 8)
                            {
                              FIELD_T (rows[i1].cells[i2].cell_items[i3].cell_item_t, 0);
                            }
                          if (_obj->rows[i1].cells[i2].cell_items[i3].cell_item_type == 11)
                            {
                              FIELD_B (rows[i1].cells[i2].cell_items[i3].cell_item_b, 0);
                            }
                          if (_obj->rows[i1].cells[i2].cell_items[i3].cell_item_type == 0x200c)
                            {
                              AEC_UNSUPPORTED (AECImpScheduleTable, "nested AECVariant array");
                            }
                      AEC_END_REPEAT (rows[i1].cells[i2].cell_items)
                    }
              AEC_END_REPEAT (rows[i1].cells)
          AEC_END_REPEAT (rows)
        }
      FIELD_RC (unknown_178, 0);
      if (_obj->version >= 50)
        {
          FIELD_T (title, 0);
        }
    }
  if (aec_version >= 70)
    {
      FIELD_B (unknown_188, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpScheduleTableStyle)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AecImpScheduleTableStyle)
  AEC_VERSION (AECImpScheduleTableStyle, 1);
  FIELD_T (title, 1);
  FIELD_B (is_include_quantity_column, 72);
  FIELD_T (unknown_68, 300);
  FIELD_HANDLE (quantity_column_data_format, 5, 340);
  if (_obj->version < 50)
    {
      FIELD_B (obsolete_73, 73);
      FIELD_T (obsolete_301, 301);
      FIELD_HANDLE (obsolete_341, 5, 341);
      FIELD_HANDLE (obsolete_342, 5, 342);
      FIELD_BL (obsolete_92, 92);
    }
  AEC_OBJ (title_override);
  AEC_OBJ (column_override);
  AEC_OBJ (matrix_override);
  AEC_OBJ (unknown_90);
  AEC_OBJ (unknown_98);
  AEC_OBJ (header_tree);
  AEC_OBJ (default_format);
  AEC_SUB (sortings, AECImpArray);
  FIELD_BS (num_applies_to, 0);
  AEC_REPEAT (_obj->num_applies_to, applies_tos, Dwg_AECImpScheduleTableStyle_applies_tos, i1)
      FIELD_T (applies_tos[i1].applies_to, 3);
  AEC_END_REPEAT (applies_tos)
  FIELD_B (is_repeat_first_column, 70);
  if (_obj->version >= 50)
    {
      AEC_TOBJ (unknown_110, AECClassificationArray);
    }
  else
    {
      if (_obj->version >= 40)
        {
          FIELD_BL (num_unknown_110_defs, 0);
          HANDLE_VECTOR (unknown_110_defs, num_unknown_110_defs, 5, 0);
          FIELD_BL (num_unknown_110_ids, 0);
          HANDLE_VECTOR (unknown_110_ids, num_unknown_110_ids, 5, 0);
        }
    }
  if (_obj->version >= 40)
    {
      FIELD_RC (unknown_118, 0);
    }
  if (_obj->version >= 50)
    {
      FIELD_B (unknown_119, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpSlab)
  AEC_BASE (AECImpGeo);
  SUBCLASS (AecImpSlab)
  AEC_VERSION (AECImpSlab, 1);
  AEC_OBJ (slab_face);
  FIELD_HANDLE (style, 5, 340);
  FIELD_BD (horizontal_offset, 40);
  FIELD_BD (vertical_offset, 41);
  FIELD_BD (thickness, 42);
  FIELD_3BD (pivot_point, 10);
  FIELD_RC (unknown_128, 280);
  AEC_SUB (interferences, AECImpArray);
  if (_obj->version >= 50)
    {
      AEC_SUB (custom_geometries, AECImpArray);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpSlabEdgeStyle)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AecImpSlabEdgeStyle)
  AEC_VERSION (AECImpSlabEdgeStyle, 40);
  FIELD_HANDLE (fascia, 5, 0);
  FIELD_HANDLE (soffit, 5, 0);
  FIELD_RC (orientation, 70);
  FIELD_BD (angle, 40);
  FIELD_BD (soffit_angle, 41);
  FIELD_BD (overhang, 42);
  FIELD_BD (soffit_offset, 43);
  FIELD_BD (bd44, 44);
  FIELD_BD (horizontal_offset_from_slab_baseline, 45);
  FIELD_HANDLE (fascia_material, 5, 0);
  FIELD_HANDLE (soffit_material, 5, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpSlabStyle)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AecImpSlabStyle)
  AEC_VERSION (AECImpSlabStyle, 1);
  AEC_SUB (components, AECImpArray);
  if (_obj->version >= 40 && _obj->version < 50)
    {
      FIELD_HANDLE (material_v40, 5, 0);
    }
  FIELD_HANDLE (internal_edge_style, 5, 340);
  FIELD_HANDLE (perimeter_edge_style, 5, 341);
  FIELD_BD (slope_angle, 40);
  FIELD_BD (vertical_offset, 41);
  FIELD_BD (horizontal_offset, 42);
  FIELD_BD (thickness, 43);
  FIELD_RC (flags, 70);
  if (_obj->version >= 50)
    {
      FIELD_HANDLE (material, 5, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpSlice)
  AEC_BASE (AECImpLayoutTool);
  SUBCLASS (AecImpSlice)
  AEC_VERSION (AECImpSlice, 1);
  FIELD_BL (num_unknown_100, 0);
  HANDLE_VECTOR (unknown_100, num_unknown_100, 4, 330);
  FIELD_BD (width, 40);
  FIELD_BD (height, 41);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpSpace)
  AEC_BASE (AECImpCellLayoutTool);
  SUBCLASS (AecImpSpace)
  AEC_VERSION (AECImpSpace, 1);
  if (_obj->version < 50)
    {
      FIELD_HANDLE (owner_boundary, 5, 341);
    }
  FIELD_HANDLE (style, 5, 342);
  AEC_TOBJ (base_profile, AECGeProfile);
  FIELD_BD (base_height, 40);
  FIELD_BD (ceiling_boundary_thickness, 41);
  FIELD_BD (floor_boundary_thickness, 42);
  FIELD_BD (height_of_space_above_ceiling_boundary, 43);
  if (_obj->version < 50)
    {
      FIELD_BL (num_interference_ids, 0);
      HANDLE_VECTOR (interference_ids, num_interference_ids, 4, 331);
    }
  else
    {
      FIELD_RC (edit_boundary_flags, 0);
      AEC_TOBJ (usable_profile, AECGeProfile);
      AEC_TOBJ (gross_profile, AECGeProfile);
      AEC_TOBJ (net_profile, AECGeProfile);
      if (_obj->version < 60)
        {
          FIELD_BS (geometry_type, 0);
        }
      FIELD_BD (height_below_floor, 0);
      FIELD_BD (calculation_plane1, 0);
      FIELD_BD (calculation_plane2, 0);
      FIELD_BS (justification, 0);
      FIELD_RC (assoc_flags, 0);
      FIELD_BS (offset_boundaries, 0);
      FIELD_T (name, 0);
      FIELD_HANDLE (name_item, 5, 0);
      if (_obj->version < 60 && _obj->geometry_type == 2)
        {
          if (_obj->version >= 60)
            {
              FIELD_B (unknown_188_b, 0);
              FIELD_RC (unknown_188_rc, 0);
            }
          FIELD_B (has_body_188, 0);
          if (_obj->has_body_188)
            {
              AEC_UNSUPPORTED (AECImpSpace, "ModelerData (AModeler::Body::Read)");
            }
          if (_obj->version < 60)
            {
              FIELD_BL (unknown_218, 0);
              FIELD_BL (unknown_21c, 0);
            }
          if (_obj->version >= 60)
            {
              FIELD_B (unknown_220_b, 0);
              FIELD_RC (unknown_220_rc, 0);
            }
          FIELD_B (has_body_220, 0);
          if (_obj->has_body_220)
            {
              AEC_UNSUPPORTED (AECImpSpace, "ModelerData (AModeler::Body::Read)");
            }
          if (_obj->version >= 60)
            {
              FIELD_B (unknown_2b0_b, 0);
              FIELD_RC (unknown_2b0_rc, 0);
            }
          FIELD_B (has_body_2b0, 0);
          if (_obj->has_body_2b0)
            {
              AEC_UNSUPPORTED (AECImpSpace, "ModelerData (AModeler::Body::Read)");
            }
          if (_obj->version >= 60)
            {
              FIELD_B (unknown_340_b, 0);
              FIELD_RC (unknown_340_rc, 0);
            }
          FIELD_B (has_body_340, 0);
          if (_obj->has_body_340)
            {
              AEC_UNSUPPORTED (AECImpSpace, "ModelerData (AModeler::Body::Read)");
            }
        }
      AEC_SUB (interferences, AECImpArray);
      if (_obj->version >= 60)
        {
          FIELD_BL (unknown_tail_type, 0);
          if (_obj->unknown_tail_type == 1)
            {
              FIELD_BS (unknown_tail_bs, 0);
            }
          if (_obj->unknown_tail_type == 2)
            {
              FIELD_BL (unknown_tail_bl1, 0);
              FIELD_BL (unknown_tail_bl2, 0);
            }
        }
      else
        {
          AEC_TOBJ (floor_surface, AECSpaceSurface);
          AEC_TOBJ (ceiling_surface, AECSpaceSurface);
        }
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpSpaceProfileBased)
  AEC_BASE (AECImpSpace);
  SUBCLASS (AecImpSpaceProfileBased)
  AEC_VERSION (AECImpSpaceProfileBased, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpSpace2d)
  AEC_BASE (AECImpSpaceProfileBased);
  SUBCLASS (AecImpSpace2d)
  AEC_VERSION (AECImpSpace2d, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSpaceGraph)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecSpaceGraph)
  AEC_VERSION (AECSpaceGraph, 1);
  FIELD_BL (last_edge_index, 90);
  FIELD_BS (edges_obj_version, 0);
  FIELD_T (edges_name, 0);
  FIELD_BS (edges_version, 0);
  FIELD_BL (num_edges, 0);
  AEC_OBJVEC (edges, num_edges, i1);
  AEC_SUB (joints, AECImpArray);
  AEC_SUB (spaces, AECImpArray);
  AEC_REPEAT (_obj->num_edges, boundary_rels, Dwg_AECSpaceGraph_boundary_rels, i1)
      AEC_REPEAT (6, boundary_rels[i1].edge_rels, Dwg_AECSpaceGraph_edge_rels, i2)
          FIELD_BL (boundary_rels[i1].edge_rels[i2].boundary_rel, 91);
      AEC_END_REPEAT (boundary_rels[i1].edge_rels)
  AEC_END_REPEAT (boundary_rels)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpSpaceBoundary)
  AEC_BASE (AECImpGeo);
  SUBCLASS (AecImpSpaceBoundary)
  AEC_VERSION (AECImpSpaceBoundary, 1);
  AEC_SUB (space_graph, AECSpaceGraph);
  FIELD_BS (is_manage_contained_spaces, 70);
  if (_obj->version >= 40)
    {
      FIELD_HANDLE (interior_material, 5, 0);
      FIELD_HANDLE (exterior_material, 5, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpSpaceExtrusion)
  AEC_BASE (AECImpSpaceProfileBased);
  SUBCLASS (AecImpSpaceExtrusion)
  AEC_VERSION (AECImpSpaceExtrusion, 1);
  AEC_TOBJ (floor_surface, AECSpaceSurface);
  AEC_TOBJ (ceiling_surface, AECSpaceSurface);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpSpaceFreeform)
  AEC_BASE (AECImpCellLayoutTool);
  SUBCLASS (AecImpSpaceFreeform)
  FIELD_BS (space_version, 170);
  if (_obj->space_version < 50)
    {
      FIELD_HANDLE (owner_boundary, 5, 341);
    }
  FIELD_HANDLE (style, 5, 342);
  AEC_TOBJ (base_profile, AECGeProfile);
  FIELD_BD (base_height, 40);
  FIELD_BD (ceiling_boundary_thickness, 41);
  FIELD_BD (floor_boundary_thickness, 42);
  FIELD_BD (height_of_space_above_ceiling_boundary, 43);
  if (_obj->space_version < 50)
    {
      FIELD_BL (num_interference_ids, 0);
      HANDLE_VECTOR (interference_ids, num_interference_ids, 4, 331);
    }
  else
    {
      FIELD_RC (edit_boundary_flags, 0);
      AEC_TOBJ (usable_profile, AECGeProfile);
      AEC_TOBJ (gross_profile, AECGeProfile);
      AEC_TOBJ (net_profile, AECGeProfile);
      if (_obj->space_version < 60)
        {
          FIELD_BS (geometry_type, 0);
        }
      FIELD_BD (height_below_floor, 0);
      FIELD_BD (calculation_plane1, 0);
      FIELD_BD (calculation_plane2, 0);
      FIELD_BS (justification, 0);
      FIELD_RC (assoc_flags, 0);
      FIELD_BS (offset_boundaries, 0);
      FIELD_T (name, 0);
      FIELD_HANDLE (name_item, 5, 0);
      if (_obj->space_version >= 60)
        {
          FIELD_B (unknown_188_b, 0);
          FIELD_RC (unknown_188_rc, 0);
        }
      FIELD_B (has_body_188, 0);
      if (_obj->has_body_188)
        {
          AEC_UNSUPPORTED (AECImpSpaceFreeform, "ModelerData (AModeler::Body::Read)");
        }
      if (_obj->space_version < 60)
        {
          FIELD_BL (unknown_218, 0);
          FIELD_BL (unknown_21c, 0);
        }
      if (_obj->space_version >= 60)
        {
          FIELD_B (unknown_220_b, 0);
          FIELD_RC (unknown_220_rc, 0);
        }
      FIELD_B (has_body_220, 0);
      if (_obj->has_body_220)
        {
          AEC_UNSUPPORTED (AECImpSpaceFreeform, "ModelerData (AModeler::Body::Read)");
        }
      if (_obj->space_version >= 60)
        {
          FIELD_B (unknown_2b0_b, 0);
          FIELD_RC (unknown_2b0_rc, 0);
        }
      FIELD_B (has_body_2b0, 0);
      if (_obj->has_body_2b0)
        {
          AEC_UNSUPPORTED (AECImpSpaceFreeform, "ModelerData (AModeler::Body::Read)");
        }
      if (_obj->space_version >= 60)
        {
          FIELD_B (unknown_340_b, 0);
          FIELD_RC (unknown_340_rc, 0);
        }
      FIELD_B (has_body_340, 0);
      if (_obj->has_body_340)
        {
          AEC_UNSUPPORTED (AECImpSpaceFreeform, "ModelerData (AModeler::Body::Read)");
        }
      AEC_SUB (interferences, AECImpArray);
      if (_obj->space_version >= 60)
        {
          FIELD_BL (unknown_tail_type, 0);
          if (_obj->unknown_tail_type == 1)
            {
              FIELD_BS (unknown_tail_bs, 0);
            }
          if (_obj->unknown_tail_type == 2)
            {
              FIELD_BL (unknown_tail_bl1, 0);
              FIELD_BL (unknown_tail_bl2, 0);
            }
        }
      else
        {
          AEC_TOBJ (floor_surface, AECSpaceSurface);
          AEC_TOBJ (ceiling_surface, AECSpaceSurface);
        }
    }
  AEC_VERSION (AECImpSpaceFreeform, 1);
  FIELD_BL (unknown_468, 0);
  FIELD_BL (unknown_46c, 0);
  if (_obj->unknown_468 == 30)
    {
      FIELD_BL (unknown_470, 0);
      FIELD_RCd (unknown_474, 0);
      FIELD_HANDLE (unknown_478, 4, 0);
    }
  AEC_SUB (unknown_428, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpSpaceModifier)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AecImpSpaceModifier)
  AEC_VERSION (AECImpSpaceModifier, 1);
  FIELD_T (formula, 1);
  FIELD_BL (num_params, 0);
  AEC_REPEAT (_obj->num_params, params, Dwg_AECImpSpaceModifier_params, i1)
      FIELD_T (params[i1].param_name, 2);
      FIELD_BD (params[i1].param_value, 40);
  AEC_END_REPEAT (params)
  FIELD_BL (num_algorithms, 0);
  AEC_T_VECTOR (algorithms, num_algorithms, 3);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpSpaceStyle)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AecImpSpaceStyle)
  AEC_VERSION (AECImpSpaceStyle, 1);
  FIELD_T (unknown_58, 2);
  FIELD_BL (unknown_60, 90);
  FIELD_BL (unknown_64, 91);
  FIELD_BD (unknown_68, 40);
  FIELD_BD (target_area, 41);
  FIELD_BD (min_area, 42);
  FIELD_BD (max_area, 43);
  FIELD_BD (target_length, 44);
  FIELD_BD (min_length, 45);
  FIELD_BD (max_length, 46);
  FIELD_BD (target_width, 47);
  FIELD_BD (min_width, 48);
  FIELD_BD (max_width, 49);
  FIELD_BD (gross_offset, 50);
  if (_obj->version >= 40)
    {
      FIELD_HANDLE (floor_material, 5, 0);
      FIELD_HANDLE (ceiling_material, 5, 0);
      if (_obj->version >= 50)
        {
          FIELD_BD (usable_offset, 0);
          FIELD_HANDLE (name_definition, 5, 0);
          FIELD_BD (net_offset, 0);
        }
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpStair)
  AEC_BASE (AECImpGeo);
  SUBCLASS (AecImpStair)
  AEC_VERSION (AECImpStair, 1);
  AEC_OBJ (calculator_data);
  AEC_OBJ (stair_creator);
  FIELD_HANDLE (style, 5, 340);
  FIELD_BD (distance_to_first_tread_bottom, 40);
  FIELD_BD (distance_to_first_tread_top, 41);
  FIELD_B (is_add_tread_depth_bottom, 71);
  FIELD_B (is_add_tread_depth_top, 72);
  FIELD_BS (justification, 73);
  FIELD_BL (flags, 90);
  AEC_SUB (components, AECImpArray);
  FIELD_BS (terminate_with, 74);
  FIELD_BS (min_flight_limit_type, 75);
  FIELD_BS (min_flight_limit, 76);
  FIELD_BD (min_flight_height, 42);
  FIELD_BS (is_sloping_risers, 77);
  FIELD_BD (unknown_180, 43);
  FIELD_BD (additional_width, 44);
  FIELD_BD (nosing_length, 45);
  if (_obj->version >= 40)
    {
      FIELD_HANDLE (winder_style, 5, 0);
      FIELD_BL (num_tread_angles, 0);
      FIELD_VECTOR (tread_angles, BD, num_tread_angles, 0);
      FIELD_BS (max_flight_limit_type, 0);
      FIELD_BS (max_flight_limit, 0);
      FIELD_BD (max_flight_height, 0);
      AEC_SUB (spans, AECImpArray);
      FIELD_BD (graphics_path_offset, 0);
      if (_obj->version >= 50)
        {
          AEC_SUB (body_modifiers, AECImpArray);
          AEC_SUB (interferences, AECImpArray);
          AEC_OBJ (unknown_290);
          AEC_OBJ (unknown_298);
          AEC_OBJ (unknown_2a0);
        }
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpStairCalculatorData)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecImpStairCalculatorData)
  AEC_VERSION (AECImpStairCalculatorData, 1);
  FIELD_BD (unknown_38, 40);
  FIELD_BD (height, 41);
  FIELD_BD (length, 42);
  FIELD_BD (riser, 43);
  FIELD_BD (tread, 44);
  FIELD_BD (calc_value, 45);
  FIELD_BD (tread_thickness, 46);
  FIELD_BD (floor_top_offset, 47);
  FIELD_BD (unknown_78, 140);
  FIELD_BD (floor_top_depth, 141);
  FIELD_BD (floor_bottom_offset, 142);
  FIELD_BD (unknown_90, 143);
  FIELD_BD (floor_bottom_depth, 144);
  FIELD_BD (headroom_height, 145);
  FIELD_BD (unknown_a8, 146);
  FIELD_BD (nosing_length, 147);
  FIELD_BD (riser_thickness, 49);
  FIELD_BD (unknown_c0, 148);
  FIELD_BD (unknown_c8, 149);
  FIELD_BL (riser_count, 90);
  FIELD_BL (type, 93);
  AEC_OBJ (unknown_d8);
  FIELD_B (is_display_risers, 70);
  FIELD_B (is_display_treads, 71);
  FIELD_BD (landing_thickness, 50);
  FIELD_BD (side_clearance, 51);
  FIELD_BD (unknown_f8, 52);
  if (_obj->version >= 50)
    {
      FIELD_BD (unknown_100, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpStairCalculatorLimits)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecImpStairCalculatorLimits)
  AEC_VERSION (AECImpStairCalculatorLimits, 1);
  FIELD_BD (bd40, 40);
  FIELD_BD (unknown_40, 0);
  FIELD_BD (bd41, 41);
  FIELD_BD (bd42, 42);
  FIELD_BD (unknown_58, 0);
  FIELD_BD (bd43, 43);
  FIELD_BD (unknown_68, 0);
  FIELD_BD (unknown_70, 0);
  FIELD_BD (unknown_78, 0);
  FIELD_BD (unknown_80, 0);
  FIELD_BD (unknown_88, 0);
  FIELD_BD (unknown_90, 0);
  FIELD_BD (unknown_98, 0);
  FIELD_BD (unknown_a0, 0);
  FIELD_BD (unknown_a8, 0);
  FIELD_BD (unknown_b0, 0);
  FIELD_BD (unknown_b8, 0);
  FIELD_BD (unknown_c0, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpStairComponent)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecImpStairComponent)
  AEC_VERSION (AECImpStairComponent, 1);
  AEC_OBJ (left_side);
  AEC_OBJ (right_side);
  if (_obj->version >= 50)
    {
      AEC_OBJ (unknown_48);
      AEC_OBJ (unknown_50);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpStairCustomComponent)
  AEC_BASE (AECImpStairComponent);
  SUBCLASS (AecImpStairCustomComponent)
  AEC_VERSION (AECImpStairCustomComponent, 1);
  FIELD_BS (unknown_60, 0);
  AEC_OBJ (obj_68);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpStairFlight)
  AEC_BASE (AECImpStairComponent);
  SUBCLASS (AecImpStairFlight)
  AEC_VERSION (AECImpStairFlight, 1);
  FIELD_BD (start_left_offset, 40);
  FIELD_BD (start_right_offset, 41);
  FIELD_BD (end_left_offset, 42);
  FIELD_BD (end_right_offset, 43);
  FIELD_BD (bd44, 44);
  FIELD_BD (bd45, 45);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpStairFlightArc)
  AEC_BASE (AECImpStairFlight);
  SUBCLASS (AecImpStairFlightArc)
  AEC_VERSION (AECImpStairFlightArc, 40);
  AEC_SUB (_od_ge_curve2d_98, AEC_OdGeCurve2d);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpStairFlightLinear)
  AEC_BASE (AECImpStairFlight);
  SUBCLASS (AecImpStairFlightLinear)
  AEC_VERSION (AECImpStairFlightLinear, 1);
  FIELD_2RD (start_point, 10);
  FIELD_2RD (end_point, 11);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpStairStyle)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AecImpStairStyle)
  AEC_VERSION (AECImpStairStyle, 40);
  FIELD_BD (nosing_length, 40);
  AEC_SUB (components, AECImpArray);
  FIELD_BL (is_allow_vary_components, 90);
  FIELD_BD (tread_thickness, 42);
  FIELD_BD (riser_thickness, 43);
  FIELD_BD (landing_thickness, 44);
  FIELD_BD (additional_width, 45);
  FIELD_BD (distance_to_first_tread_top, 46);
  FIELD_BD (distance_to_first_tread_bottom, 47);
  FIELD_B (is_use_rule_based_calculator, 73);
  FIELD_BD (rule_min_limit, 48);
  FIELD_BD (rule_max_limit, 49);
  FIELD_BD (riser_height_mult, 50);
  FIELD_BD (tread_depth_mult, 51);
  FIELD_BD (min_slope_riser_height, 52);
  FIELD_BD (opt_slope_riser_height, 53);
  FIELD_BD (max_slope_riser_height, 54);
  FIELD_BD (max_slope_tread_depth, 55);
  FIELD_BD (opt_slope_tread_depth, 56);
  FIELD_BD (min_slope_tread_depth, 57);
  FIELD_BD (landing_length, 0);
  FIELD_BS (landing_location, 0);
  FIELD_HANDLE (tread_material, 5, 0);
  FIELD_HANDLE (riser_material, 5, 0);
  FIELD_HANDLE (landing_material, 5, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpStairTurn)
  AEC_BASE (AECImpStairComponent);
  SUBCLASS (AecImpStairTurn)
  AEC_VERSION (AECImpStairTurn, 1);
  FIELD_BS (type, 70);
  FIELD_BD (left_offset, 40);
  FIELD_BD (right_offset, 41);
  FIELD_BL (num_points, 0);
  AEC_2RD_VECTOR (points, num_points, 10);
  if (_obj->version >= 40)
    {
      FIELD_2RD (center_point, 0);
      FIELD_BD (unknown_90, 0);
      FIELD_BD (unknown_98, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpStdSizeOpeningList)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AecImpStdSizeOpeningList)
  AEC_VERSION (AECImpStdSizeOpeningList, 1);
  AEC_SUB (std_size_openings, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpWall)
  AEC_BASE (AECImpGeo);
  SUBCLASS (AecImpWall)
  AEC_VERSION (AECImpWall, 1);
  FIELD_HANDLE (style, 5, 341);
  FIELD_HANDLE (cleanup_group_def, 5, 343);
  FIELD_BD (height, 40);
  FIELD_BD (justification, 0);
  FIELD_BD (width, 42);
  FIELD_BD (cleanup_radius, 43);
  AEC_OBJ (top_cut_line);
  AEC_OBJ (bottom_cut_line);
  AEC_SUB (modifiers, AECImpArray);
  AEC_SUB (style_overrides, AECImpArray);
  AEC_SUB (interferences, AECImpArray);
  AEC_SUB (merge_infos, AECImpArray);
  AEC_SUB (custom_geometries, AECImpArray);
  FIELD_BS (graph_line_position, 74);
  if (_obj->version >= 60)
    {
      AEC_SUB (wall_comp_overrides, AECImpArray);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpWallArc)
  AEC_BASE (AECImpWall);
  SUBCLASS (AecImpWallArc)
  AEC_VERSION (AECImpWallArc, 1);
  FIELD_BD (arc_center, 0);
  FIELD_BD (delta_angle, 0);
  FIELD_B (is_clockwise, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpWallLinear)
  AEC_BASE (AECImpWall);
  SUBCLASS (AecImpWallLinear)
  AEC_VERSION (AECImpWallLinear, 1);
  FIELD_BD (length, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpWallModStyle)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AecImpWallModStyle)
  AEC_VERSION (AECImpWallModStyle, 1);
  AEC_OBJ (obj_58);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpWallStyle)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AecImpWallStyle)
  AEC_VERSION (AECImpWallStyle, 1);
  FIELD_HANDLE (endcap_style, 5, 340);
  if (_obj->version >= 40)
    {
      FIELD_HANDLE (opening_endcap_style, 5, 0);
      FIELD_HANDLE (window_endcap_style, 5, 0);
    }
  FIELD_HANDLE (door_endcap_style, 5, 0);
  if (_obj->version >= 40)
    {
      FIELD_HANDLE (window_assembly_endcap_style, 5, 0);
      FIELD_HANDLE (shrinkwrap_material, 5, 0);
    }
  AEC_SUB (components, AECImpArray);
  FIELD_BS (flags, 70);
  FIELD_BD (wall_width, 40);
  FIELD_BD (base_height, 41);
  FIELD_BD (roof_line_offset, 42);
  FIELD_BD (floor_line_offset, 43);
  FIELD_BD (cleanup_radius, 44);
  FIELD_B (automatic_cleanups, 71);
  FIELD_HANDLE (cleanup_group_def, 5, 342);
  FIELD_RCd (justification, 280);
  if (_obj->version >= 50)
    {
      FIELD_B (is_left_side_exterior, 0);
      FIELD_B (is_right_side_exterior, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpWindow)
  AEC_BASE (AECImpOpenFiller);
  SUBCLASS (AecImpWindow)
  AEC_VERSION (AECImpWindow, 1);
  FIELD_HANDLE (style, 5, 345);
  if (_obj->version >= 70)
    {
      FIELD_B (unknown_130, 0);
      FIELD_BS (unknown_134, 0);
      FIELD_BD (unknown_138, 0);
      FIELD_BD (unknown_140, 0);
      FIELD_BD (unknown_148, 0);
      FIELD_B (unknown_150, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpWindowAssembly)
  AEC_BASE (AECImpGridAssembly);
  SUBCLASS (AecImpWindowAssembly)
  AEC_VERSION (AECImpWindowAssembly, 1);
  FIELD_BD (width, 41);
  FIELD_BD (height, 40);
  FIELD_BD (rise, 42);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpWindowAssemblyStyle)
  AEC_BASE (AECImpGridAssemblyStyle);
  SUBCLASS (AecImpWindowAssemblyStyle)
  AEC_VERSION (AECImpWindowAssemblyStyle, 1);
  FIELD_BD (bd43, 43);
  FIELD_BD (bd42, 42);
  FIELD_BD (bd44, 44);
  FIELD_BS (bs70, 70);
  FIELD_BS (shape_type, 71);
  FIELD_HANDLE (profile, 5, 340);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpWindowStyle)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AecImpWindowStyle)
  AEC_VERSION (AECImpWindowStyle, 1);
  FIELD_B (auto_adjust_to_width_of_wall, 72);
  FIELD_BD (frame_width, 42);
  FIELD_BD (frame_depth, 43);
  FIELD_BD (sash_width, 40);
  FIELD_BD (sash_depth, 41);
  FIELD_BD (glass_thickness, 44);
  FIELD_BS (window_type, 70);
  FIELD_BS (window_shape, 71);
  FIELD_HANDLE (profile, 5, 346);
  if (_obj->version >= 40)
    {
      FIELD_HANDLE (frame_material, 5, 0);
      FIELD_HANDLE (sash_material, 5, 0);
      FIELD_HANDLE (glass_material, 5, 0);
      FIELD_HANDLE (muntins_material, 5, 0);
      if (_obj->version >= 70)
        {
          FIELD_B (unknown_b8, 0);
          FIELD_B (is_butt_glazing_at_corner, 0);
          FIELD_BD (corner_frame_width, 0);
        }
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpZone)
  AEC_BASE (AECImpGeo);
  SUBCLASS (AecImpZone)
  AEC_VERSION (AECImpZone, 1);
  FIELD_HANDLE (style, 5, 0);
  FIELD_T (name, 0);
  FIELD_HANDLE (name_definition, 5, 0);
  FIELD_BD (boundary_offset, 0);
  FIELD_RC (unknown_108, 0);
  AEC_SUB (spaces, AECImpArray);
  AEC_SUB (zones, AECImpArray);
  FIELD_B (may_include_areas, 0);
  FIELD_B (may_include_area_groups, 0);
  FIELD_BL (num_calculation_types, 0);
  AEC_T_VECTOR (calculation_types, num_calculation_types, 0);
  if (_obj->version >= 60)
    {
      FIELD_B (has_unknown_198, 0);
      if (_obj->has_unknown_198)
        {
          AEC_SUB (unknown_198, AECGeProfile);
        }
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpZoneDefNode)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecImpZoneDefNode)
  AEC_VERSION (AECImpZoneDefNode, 1);
  FIELD_T (name, 0);
  FIELD_T (node_description, 0);
  FIELD_BS (can_include_flags, 0);
  FIELD_HANDLE (zone_style, 5, 0);
  FIELD_BL (num_calculation_types, 0);
  AEC_T_VECTOR (calculation_types, num_calculation_types, 0);
  FIELD_BL (num_modifiers, 0);
  HANDLE_VECTOR (modifiers, num_modifiers, 5, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECZoneDefNode)
  AEC_BASE (AECAbstractTreeNodeSpace);
  SUBCLASS (AecZoneDefNode)
  AEC_VERSION (AECZoneDefNode, 1);
  AEC_SUB (imp, AECImpZoneDefNode);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpZoneDef)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AecImpZoneDef)
  AEC_VERSION (AECImpZoneDef, 1);
  AEC_SUB (zone_def_node_58, AECZoneDefNode);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpZoneStyle)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AecImpZoneStyle)
  AEC_VERSION (AECImpZoneStyle, 1);
  FIELD_B (is_space_exclusive, 0);
  FIELD_B (is_zone_exclusive, 0);
  FIELD_HANDLE (name_definition, 5, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECIndexSpecifier)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecIndexSpecifier)
  AEC_VERSION (AECIndexSpecifier, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECIndexSpecifierBoundaryEdge)
  AEC_BASE (AECIndexSpecifier);
  SUBCLASS (AecIndexSpecifierBoundaryEdge)
  AEC_VERSION (AECIndexSpecifierBoundaryEdge, 1);
  FIELD_BS (is_bottom, 70);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECIndexSpecifierExplicit)
  AEC_BASE (AECIndexSpecifier);
  SUBCLASS (AecIndexSpecifierExplicit)
  AEC_VERSION (AECIndexSpecifierExplicit, 1);
  FIELD_BL (num_vec_40, 0);
  FIELD_VECTOR (vec_40, BS, num_vec_40, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECIndexSpecifierLocation)
  AEC_BASE (AECIndexSpecifier);
  SUBCLASS (AecIndexSpecifierLocation)
  AEC_VERSION (AECIndexSpecifierLocation, 1);
  FIELD_BS (is_end, 70);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECInstanceBasedValue)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecInstanceBasedValue)
  AEC_VERSION (AECInstanceBasedValue, 1);
  FIELD_BD (base_value, 40);
  FIELD_BD (operand, 41);
  FIELD_BS (operator_, 70);
  FIELD_B (use_base_value, 71);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECInterferenceEntityData)
  AEC_BASE (AECDbObjectIdNotificationData);
  SUBCLASS (AecInterferenceEntityData)
  AEC_VERSION (AECInterferenceEntityData, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECInterferenceEntityProfileData)
  AEC_BASE (AECDbObjectIdNotificationData);
  SUBCLASS (AecInterferenceEntityProfileData)
  AEC_VERSION (AECInterferenceEntityProfileData, 1);
  FIELD_RC (unknown_110, 0);
  AEC_SUB (ge_profile_78, AECGeProfile);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECLayerKeyDefinition)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecLayerKeyDefinition)
  AEC_VERSION (AECLayerKeyDefinition, 1);
  FIELD_T (key, 1);
  FIELD_T (layer_name, 2);
  FIELD_T (lk_description, 3);
  FIELD_T (line_type, 4);
  FIELD_T (plot_style, 5);
  if (_obj->version >= 40)
    {
      FIELD_CMC (color, 70);
    }
  else
    {
      FIELD_BS (color_index, 70);
    }
  FIELD_BL (line_weight, 90);
  FIELD_B (is_plotted, 280);
  FIELD_BL (num_overrides, 71);
  AEC_REPEAT (_obj->num_overrides, overrides, Dwg_AECLayerKeyDefinition_overrides, i1)
      FIELD_T (overrides[i1].override_by_index, 6);
  AEC_END_REPEAT (overrides)
  if (aec_version >= 70)
    {
      FIELD_BL (unknown_a0, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECLayoutCurveNode)
  AEC_BASE (AECLayoutNode);
  SUBCLASS (AecLayoutCurveNode)
  AEC_VERSION (AECLayoutCurveNode, 1);
  FIELD_BD (offset_x, 40);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECLayoutGrid2dCell)
  AEC_BASE (AECLayoutCell);
  SUBCLASS (AecLayoutGrid2dCell)
  AEC_VERSION (AECLayoutGrid2dCell, 1);
  FIELD_BL (cell_number_along_x, 91);
  FIELD_BL (cell_number_along_y, 92);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECLayoutGrid2dNode)
  AEC_BASE (AECLayoutCurveNode);
  SUBCLASS (AecLayoutGrid2dNode)
  AEC_VERSION (AECLayoutGrid2dNode, 1);
  FIELD_BD (offset_y, 40);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECLayoutGrid3dCell)
  AEC_BASE (AECLayoutGrid2dCell);
  SUBCLASS (AecLayoutGrid3dCell)
  AEC_VERSION (AECLayoutGrid3dCell, 1);
  FIELD_BL (cell_number_along_z, 91);
  FIELD_BL (cell_plane, 92);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECLayoutGrid3dNode)
  AEC_BASE (AECLayoutGrid2dNode);
  SUBCLASS (AecLayoutGrid3dNode)
  AEC_VERSION (AECLayoutGrid3dNode, 1);
  FIELD_BD (offset_z, 40);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECLayoutVolume)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecLayoutVolume)
  AEC_VERSION (AECLayoutVolume, 1);
  FIELD_BL (index, 90);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECLayoutGrid3dVolume)
  AEC_BASE (AECLayoutVolume);
  SUBCLASS (AecLayoutGrid3dVolume)
  AEC_VERSION (AECLayoutGrid3dVolume, 1);
  FIELD_BL (x_position, 91);
  FIELD_BL (y_position, 92);
  FIELD_BL (z_position, 93);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECLineWorkComponent)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecLineWorkComponent)
  AEC_VERSION (AECLineWorkComponent, 1);
  FIELD_BS (index, 70);
  FIELD_T (name, 3);
  FIELD_T (lw_comp_description, 4);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECLineWorkRule)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecLineWorkRule)
  AEC_VERSION (AECLineWorkRule, 1);
  FIELD_BS (component_index, 70);
  FIELD_BL (unknown_60, 90);
  if (_obj->version >= 40)
    {
      FIELD_CMC (color, 0);
    }
  else
    {
      FIELD_BS (color_index, 0);
    }
  FIELD_T (lw_rule_description, 3);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECMvBlockAttribute)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecMvBlockAttribute)
  AEC_VERSION (AECMvBlockAttribute, 1);
  FIELD_T (prompt, 305);
  FIELD_HANDLE (layer, 5, 340);
  if (_obj->version >= 40)
    {
      FIELD_CMC (color, 0);
    }
  else
    {
      FIELD_BS (color_index, 0);
    }
  FIELD_HANDLE (linetype, 5, 341);
  FIELD_RC (text_horz_alignment, 72);
  FIELD_RC (text_vert_alignment, 73);
  FIELD_3BD (position, 10);
  FIELD_3BD (alignment_point, 11);
  FIELD_3BD (normal, 210);
  FIELD_BD (thickness, 149);
  FIELD_BD (oblique, 51);
  FIELD_BD (rotation, 50);
  FIELD_BD (height, 40);
  FIELD_BD (width_factor, 41);
  FIELD_T (value, 1);
  FIELD_HANDLE (text_style, 5, 342);
  FIELD_B (is_backward, 0);
  FIELD_B (is_upside_down, 0);
  FIELD_T (tag, 2);
  FIELD_B (is_invisible, 70);
  FIELD_BS (unknown_10a, 74);
  FIELD_BS (line_weight, 173);
  FIELD_BD (linetype_scale, 0);
  FIELD_BS (unknown_118, 174);
  FIELD_HANDLE (unknown_120, 5, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECMvBlockDispRepDef)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecMvBlockDispRepDef)
  AEC_VERSION (AECMvBlockDispRepDef, 1);
  FIELD_HANDLE (display_representation, 5, 340);
  AEC_SUB (array_40, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECMvBlockViewDefinition)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecMvBlockViewDefinition)
  AEC_VERSION (AECMvBlockViewDefinition, 1);
  FIELD_HANDLE (block, 5, 341);
  FIELD_BS (bs90, 90);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECMvBlockViewInstance)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecMvBlockViewInstance)
  AEC_VERSION (AECMvBlockViewInstance, 1);
  FIELD_HANDLE (block, 5, 341);
  FIELD_3BD (offset, 15);
  AEC_SUB (array_58, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECOverride)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecOverride)
  AEC_VERSION (AECOverride, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECOverrideCalculationModifier)
  AEC_BASE (AECOverride);
  SUBCLASS (AecOverrideCalculationModifier)
  AEC_VERSION (AECOverrideCalculationModifier, 1);
  FIELD_BL (num_modifiers, 0);
  HANDLE_VECTOR (modifiers, num_modifiers, 5, 340);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECOverrideCanBoundSpaces)
  AEC_BASE (AECOverride);
  SUBCLASS (AecOverrideCanBoundSpaces)
  AEC_VERSION (AECOverrideCanBoundSpaces, 1);
  FIELD_BS (bound_spaces, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECOverrideDispProps)
  AEC_BASE (AECOverride);
  SUBCLASS (AecOverrideDispProps)
  AEC_VERSION (AECOverrideDispProps, 1);
  FIELD_HANDLE (disp_rep, 5, 340);
  FIELD_HANDLE (disp_props, 5, 341);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECOverrideHatchAlignment)
  AEC_BASE (AECOverride);
  SUBCLASS (AecOverrideHatchAlignment)
  AEC_VERSION (AECOverrideHatchAlignment, 1);
  FIELD_HANDLE (disp_rep, 5, 0);
  FIELD_HANDLE (material, 5, 0);
  FIELD_BS (unknown_50, 0);
  FIELD_BS (is_apply_by_orientation, 0);
  FIELD_BD (unknown_58, 0);
  FIELD_BD (unknown_60, 0);
  FIELD_BD (rotation, 0);
  FIELD_3BD (plane_origin, 0);
  FIELD_3BD (plane_normal, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECOverrideMask)
  AEC_BASE (AECOverride);
  SUBCLASS (AecOverrideMask)
  AEC_VERSION (AECOverrideMask, 1);
  FIELD_HANDLE (display_representation, 5, 340);
  FIELD_HANDLE (mask_block, 5, 341);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECOverrideMaterialAssignment)
  AEC_BASE (AECOverride);
  SUBCLASS (AecOverrideMaterialAssignment)
  AEC_VERSION (AECOverrideMaterialAssignment, 1);
  FIELD_HANDLE (material, 5, 0);
  FIELD_BS (component_id, 0);
  FIELD_BL (location_id, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECOverrideScheduleDataLocation)
  AEC_BASE (AECOverride);
  SUBCLASS (AecOverrideScheduleDataLocation)
  AEC_VERSION (AECOverrideScheduleDataLocation, 1);
  FIELD_3BD (location, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECProperty)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecProperty)
  AEC_VERSION (AECProperty, 1);
  FIELD_BL (property_def_index, 92);
  FIELD_BS (type, 70);
  FIELD_BS (value_type, 0);
  if (_obj->value_type == 3 || _obj->value_type == 19)
    {
      FIELD_BL (value_bl, 0);
    }
  if (_obj->value_type == 5)
    {
      FIELD_BD (value_bd, 0);
    }
  if (_obj->value_type == 8)
    {
      FIELD_T (value_t, 0);
    }
  if (_obj->value_type == 11)
    {
      FIELD_B (value_b, 0);
    }
  if (_obj->value_type == 0x200c)
    {
      FIELD_BL (value_num_items, 0);
      AEC_REPEAT (_obj->value_num_items, value_items, Dwg_AECProperty_value_items, i1)
          FIELD_BS (value_items[i1].value_item_type, 0);
          if (_obj->value_items[i1].value_item_type == 3 || _obj->value_items[i1].value_item_type == 19)
            {
              FIELD_BL (value_items[i1].value_item_bl, 0);
            }
          if (_obj->value_items[i1].value_item_type == 5)
            {
              FIELD_BD (value_items[i1].value_item_bd, 0);
            }
          if (_obj->value_items[i1].value_item_type == 8)
            {
              FIELD_T (value_items[i1].value_item_t, 0);
            }
          if (_obj->value_items[i1].value_item_type == 11)
            {
              FIELD_B (value_items[i1].value_item_b, 0);
            }
          if (_obj->value_items[i1].value_item_type == 0x200c)
            {
              AEC_UNSUPPORTED (AECProperty, "nested AECVariant array");
            }
      AEC_END_REPEAT (value_items)
    }
  FIELD_B (is_unspecified, 71);
  if (_obj->version >= 50)
    {
      if (_obj->type == 6)
        {
          FIELD_HANDLE (list_item_hard_pointer_id, 5, 0);
        }
      AEC_SUB (unit_type, AECUnitType);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECPropertyDef)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecPropertyDef)
  AEC_VERSION (AECPropertyDef, 1);
  FIELD_BL (index, 92);
  FIELD_T (name, 1);
  FIELD_BS (type, 70);
  FIELD_B (is_automatic, 0);
  if (_obj->is_automatic)
    {
      FIELD_BL (num_query_infos, 0);
      AEC_REPEAT (_obj->num_query_infos, query_infos, Dwg_AEC_QueryInfo, i1)
          AEC_QUERYINFO (query_infos[i1]);
      AEC_END_REPEAT (query_infos)
    }
  FIELD_HANDLE (data_format, 5, 340);
  FIELD_BS (default_value_type, 0);
  if (_obj->default_value_type == 3 || _obj->default_value_type == 19)
    {
      FIELD_BL (default_value_bl, 0);
    }
  if (_obj->default_value_type == 5)
    {
      FIELD_BD (default_value_bd, 0);
    }
  if (_obj->default_value_type == 8)
    {
      FIELD_T (default_value_t, 0);
    }
  if (_obj->default_value_type == 11)
    {
      FIELD_B (default_value_b, 0);
    }
  if (_obj->default_value_type == 0x200c)
    {
      FIELD_BL (default_value_num_items, 0);
      AEC_REPEAT (_obj->default_value_num_items, default_value_items, Dwg_AECPropertyDef_default_value_items, i1)
          FIELD_BS (default_value_items[i1].default_value_item_type, 0);
          if (_obj->default_value_items[i1].default_value_item_type == 3 || _obj->default_value_items[i1].default_value_item_type == 19)
            {
              FIELD_BL (default_value_items[i1].default_value_item_bl, 0);
            }
          if (_obj->default_value_items[i1].default_value_item_type == 5)
            {
              FIELD_BD (default_value_items[i1].default_value_item_bd, 0);
            }
          if (_obj->default_value_items[i1].default_value_item_type == 8)
            {
              FIELD_T (default_value_items[i1].default_value_item_t, 0);
            }
          if (_obj->default_value_items[i1].default_value_item_type == 11)
            {
              FIELD_B (default_value_items[i1].default_value_item_b, 0);
            }
          if (_obj->default_value_items[i1].default_value_item_type == 0x200c)
            {
              AEC_UNSUPPORTED (AECPropertyDef, "nested AECVariant array");
            }
      AEC_END_REPEAT (default_value_items)
    }
  FIELD_B (is_default_unspecified, 71);
  if (_obj->version >= 50)
    {
      AEC_SUB (unit_type, AECUnitType);
      if (_obj->type == 6)
        {
          FIELD_HANDLE (list_hard_id, 5, 0);
          FIELD_HANDLE (list_item_hard_id, 5, 0);
        }
      FIELD_T (global_name, 0);
      FIELD_RC (is_locked, 0);
      FIELD_BL (order, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECPropertyDefAnchor)
  AEC_BASE (AECPropertyDef);
  SUBCLASS (AecPropertyDefAnchor)
  AEC_VERSION (AECPropertyDefAnchor, 1);
  FIELD_HANDLE (property_set_def, 5, 0);
  FIELD_BL (propery_def_index, 0);
  FIELD_RC (unknown_120, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECPropertyDefClassification)
  AEC_BASE (AECPropertyDef);
  SUBCLASS (AecPropertyDefClassification)
  AEC_VERSION (AECPropertyDefClassification, 40);
  FIELD_HANDLE (classification_system, 5, 0);
  FIELD_HANDLE (property_set_def, 5, 0);
  FIELD_BL (property_def_index, 0);
  FIELD_RC (unknown_120, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECPropertyDefFormula)
  AEC_BASE (AECPropertyDef);
  SUBCLASS (AecPropertyDefFormula)
  AEC_VERSION (AECPropertyDefFormula, 1);
  FIELD_T (operators, 0);
  FIELD_RCd (use_name_as_desctiption, 0);
  FIELD_BL (num_variables, 0);
  AEC_REPEAT (_obj->num_variables, variables, Dwg_AECPropertyDefFormula_variables, i1)
      FIELD_BL (variables[i1].variable_id, 0);
      if (_obj->version >= 50)
        {
          AEC_OBJ (variables[i1].variable_data);
        }
      else
        {
          FIELD_HANDLE (variables[i1].variable_property_set_def, 5, 0);
          FIELD_BL (variables[i1].variable_property_def_index, 0);
          FIELD_B (variables[i1].variable_is_local, 0);
        }
  AEC_END_REPEAT (variables)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECPropertyDefGraphic)
  AEC_BASE (AECPropertyDef);
  SUBCLASS (AecPropertyDefGraphic)
  AEC_VERSION (AECPropertyDefGraphic, 1);
  FIELD_BL (type, 0);
  FIELD_T (block_name, 0);
  FIELD_T (path, 0);
  FIELD_BD (rotation, 0);
  FIELD_T (layer_key, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECPropertyDefLocation)
  AEC_BASE (AECPropertyDef);
  SUBCLASS (AecPropertyDefLocation)
  AEC_VERSION (AECPropertyDefLocation, 1);
  FIELD_T (aec_class_name, 0);
  FIELD_HANDLE (property_set_def, 5, 0);
  FIELD_BL (propery_def_index, 0);
  FIELD_RC (unknown_120, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECPropertyDefMaterial)
  AEC_BASE (AECPropertyDef);
  SUBCLASS (AecPropertyDefMaterial)
  AEC_VERSION (AECPropertyDefMaterial, 1);
  if (_obj->version >= 40)
    {
      FIELD_BL (num_classes, 0);
      AEC_REPEAT (_obj->num_classes, classes, Dwg_AECPropertyDefMaterial_classes, i1)
          FIELD_T (classes[i1].aec_class_name, 0);
          FIELD_BL (classes[i1].material, 0);
      AEC_END_REPEAT (classes)
      FIELD_BL (num_unknown_160, 0);
      AEC_REPEAT (_obj->num_unknown_160, unknown_160s, Dwg_AECPropertyDefMaterial_unknown_160s, i1)
          FIELD_T (unknown_160s[i1].unknown_160, 0);
          FIELD_BL (unknown_160s[i1].unknown_178, 0);
      AEC_END_REPEAT (unknown_160s)
      FIELD_HANDLE (property_set_def, 5, 0);
      FIELD_BL (property_def_index, 0);
      FIELD_RC (use_name_as_desctiption, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECPropertyDefProject)
  AEC_BASE (AECPropertyDef);
  SUBCLASS (AecPropertyDefProject)
  AEC_VERSION (AECPropertyDefProject, 1);
  FIELD_BL (project_info_index, 0);
  FIELD_T (project_name, 0);
  FIELD_T (project_part, 0);
  FIELD_RC (unknown_120, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECRailing)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecRailing)
  AEC_VERSION (AECRailing, 1);
  AEC_OBJ (obj_38);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECRailingHeightInfo)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecRailingHeightInfo)
  AEC_VERSION (AECRailingHeightInfo, 1);
  FIELD_BL (num_vec_38, 0);
  FIELD_VECTOR (vec_38, BD, num_vec_38, 0);
  FIELD_BL (num_vec_50, 0);
  FIELD_VECTOR (vec_50, BD, num_vec_50, 0);
  FIELD_BL (num_vec_68, 0);
  FIELD_VECTOR (vec_68, BD, num_vec_68, 0);
  FIELD_BS (bs71, 71);
  AEC_OBJ (obj_80);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECRailingLowerProfile)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecRailingLowerProfile)
  AEC_VERSION (AECRailingLowerProfile, 1);
  AEC_OBJ (polyline);
  FIELD_BL (num_node_offsets, 0);
  FIELD_VECTOR (node_offsets, BD, num_node_offsets, 40);
  FIELD_BL (num_node_elevations, 0);
  FIELD_VECTOR (node_elevations, BD, num_node_elevations, 41);
  FIELD_BD (unknown_70, 42);
  FIELD_BD (base_elevation, 43);
  FIELD_BL (num_node_slope_infos, 0);
  FIELD_VECTOR (node_slope_infos, BS, num_node_slope_infos, 73);
  if (_obj->version >= 40)
    {
      AEC_SUB (height_info, AECRailingHeightInfo);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECRailingPost)
  AEC_BASE (AECRailingVerticalComponent);
  SUBCLASS (AecRailingPost)
  AEC_VERSION (AECRailingPost, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECRoofComp)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecRoofComp)
  AEC_VERSION (AECRoofComp, 1);
  AEC_OBJ (obj_38);
  AEC_SUB (normal_type, AECGeRoofSolution);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSDbDispPropsMember)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecsDbDispPropsMember)
  AEC_VERSION (AECSDbDispPropsMember, 1);
  AEC_SUB (components, AECImpArray);
  AEC_SUB (custom_blocks, AECImpArray);
  FIELD_RC (is_disable_cusom_blocks, 71);
  if (_obj->version >= 50)
    {
      FIELD_RC (unknown_c9, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSDbDispPropsMemberLogical)
  AEC_BASE (AECSDbDispPropsMember);
  SUBCLASS (AecsDbDispPropsMemberLogical)
  AEC_VERSION (AECSDbDispPropsMemberLogical, 1);
  AEC_SUB (array_d8, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSDbDispPropsMemberProjected)
  AEC_BASE (AECSDbDispPropsMember);
  SUBCLASS (AecsDbDispPropsMemberProjected)
  AEC_VERSION (AECSDbDispPropsMemberProjected, 1);
  AEC_SUB (array_d8, AECImpArray);
  AEC_SUB (array_118, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSDbDispPropsMemberPlan)
  AEC_BASE (AECSDbDispPropsMemberProjected);
  SUBCLASS (AecsDbDispPropsMemberPlan)
  AEC_VERSION (AECSDbDispPropsMemberPlan, 40);
  AEC_SUB (array_160, AECImpArray);
  AEC_SUB (array_1a0, AECImpArray);
  FIELD_BD (cut_plane, 40);
  FIELD_RC (rc72, 72);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSDbDispPropsMemberPlanSketch)
  AEC_BASE (AECSDbDispPropsMemberPlan);
  SUBCLASS (AecsDbDispPropsMemberPlanSketch)
  AEC_VERSION (AECSDbDispPropsMemberPlanSketch, 1);
  AEC_SUB (array_1f8, AECImpArray);
  FIELD_BD (start_offset, 41);
  FIELD_BD (end_offset, 42);
  FIELD_BD (offset, 43);
  FIELD_RC (rc73, 73);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSDbDispRepMemberProjected)
  AEC_BASE (AECSDbDispRepMember);
  SUBCLASS (AecsDbDispRepMemberProjected)
  AEC_VERSION (AECSDbDispRepMemberProjected, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSDbDispRepMemberElevationDesign)
  AEC_BASE (AECSDbDispRepMemberProjected);
  SUBCLASS (AecsDbDispRepMemberElevationDesign)
  AEC_VERSION (AECSDbDispRepMemberElevationDesign, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSDbDispRepMemberElevationDetail)
  AEC_BASE (AECSDbDispRepMemberProjected);
  SUBCLASS (AecsDbDispRepMemberElevationDetail)
  AEC_VERSION (AECSDbDispRepMemberElevationDetail, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSDbDispRepMemberLogical)
  AEC_BASE (AECSDbDispRepMember);
  SUBCLASS (AecsDbDispRepMemberLogical)
  AEC_VERSION (AECSDbDispRepMemberLogical, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSDbDispRepMemberModel)
  AEC_BASE (AECSDbDispRepMember);
  SUBCLASS (AecsDbDispRepMemberModel)
  AEC_VERSION (AECSDbDispRepMemberModel, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSDbDispRepMemberModelDesign)
  AEC_BASE (AECSDbDispRepMemberModel);
  SUBCLASS (AecsDbDispRepMemberModelDesign)
  AEC_VERSION (AECSDbDispRepMemberModelDesign, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSDbDispRepMemberModelDetail)
  AEC_BASE (AECSDbDispRepMemberModel);
  SUBCLASS (AecsDbDispRepMemberModelDetail)
  AEC_VERSION (AECSDbDispRepMemberModelDetail, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSDbDispRepMemberPlan)
  AEC_BASE (AECSDbDispRepMemberProjected);
  SUBCLASS (AecsDbDispRepMemberPlan)
  AEC_VERSION (AECSDbDispRepMemberPlan, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSDbDispRepMemberPlan100)
  AEC_BASE (AECSDbDispRepMemberPlan);
  AEC_VERSION (AECSDbDispRepMemberPlan100, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSDbDispRepMemberPlan50)
  AEC_BASE (AECSDbDispRepMemberPlan);
  AEC_VERSION (AECSDbDispRepMemberPlan50, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSDbDispRepMemberPlanDesign)
  AEC_BASE (AECSDbDispRepMemberPlan);
  SUBCLASS (AecsDbDispRepMemberPlanDesign)
  AEC_VERSION (AECSDbDispRepMemberPlanDesign, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSDbDispRepMemberPlanDetail)
  AEC_BASE (AECSDbDispRepMemberPlan);
  SUBCLASS (AecsDbDispRepMemberPlanDetail)
  AEC_VERSION (AECSDbDispRepMemberPlanDetail, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSDbDispRepMemberPlanSketch)
  AEC_BASE (AECSDbDispRepMemberPlan);
  SUBCLASS (AecsDbDispRepMemberPlanSketch)
  AEC_VERSION (AECSDbDispRepMemberPlanSketch, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSDbMember)
  AEC_BASE (AECDbLayoutTool);
  SUBCLASS (AecsDbMember)
  AEC_VERSION (AECSDbMember, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSDbMemberNodeShape)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecsDbMemberNodeShape)
  AEC_VERSION (AECSDbMemberNodeShape, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSDbMemberStyle)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecsDbMemberStyle)
  AEC_VERSION (AECSDbMemberStyle, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSDbVarsStructureBase)
  AEC_BASE (AECDbVars);
  SUBCLASS (AecsDbVarsStructureBase)
  AEC_VERSION (AECSDbVarsStructureBase, 1);
  FIELD_BD (connection_marker_size, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSImpMember)
  AEC_BASE (AECImpLayoutTool);
  SUBCLASS (AecsImpMember)
  AEC_VERSION (AECSImpMember, 1);
  FIELD_HANDLE (style, 5, 341);
  AEC_SUB (path, AECGePolyline2d);
  FIELD_BS (justification, 73);
  FIELD_BS (member_type, 75);
  FIELD_BD (start_offset, 40);
  FIELD_BD (end_offset, 41);
  FIELD_BD (unknown_118, 42);
  FIELD_BD (unknown_120, 43);
  AEC_SUB (trim_planes, AECImpArray);
  FIELD_RC (is_overall_extents, 74);
  if (_obj->version >= 50)
    {
      AEC_SUB (body_modifiers, AECImpArray);
      AEC_SUB (interferences, AECImpArray);
    }
  if (_obj->version >= 60)
    {
      FIELD_BL (unknown_1f0, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSImpMemberNodeShape)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AecsImpMemberNodeShape)
  AEC_VERSION (AECSImpMemberNodeShape, 1);
  AEC_SUB (array_58, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSImpMemberStyle)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AecsImpMemberStyle)
  AEC_VERSION (AECSImpMemberStyle, 1);
  AEC_SUB (components, AECImpArray);
  FIELD_BL (next_component_index, 90);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSMemberBodyModifier)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecsMemberBodyModifier)
  AEC_VERSION (AECSMemberBodyModifier, 1);
  FIELD_BS (component_index, 0);
  FIELD_RC (operation, 0);
  AEC_OBJ (body);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSMemberComponent)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecsMemberComponent)
  AEC_VERSION (AECSMemberComponent, 40);
  AEC_OBJ (obj_20_20);
  AEC_OBJ (obj_20_28);
  FIELD_BL (bl73, 73);
  FIELD_BS (bs74, 74);
  FIELD_T (t1, 1);
  FIELD_BD (bd41, 41);
  FIELD_BD (bd42, 42);
  FIELD_HANDLE (unknown_20_50, 5, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSMemberInterference)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecsMemberInterference)
  AEC_VERSION (AECSMemberInterference, 1);
  AEC_OBJ (obj_38);
  FIELD_BS (unknown_40, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSMemberNodeComponent)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecsMemberNodeComponent)
  AEC_VERSION (AECSMemberNodeComponent, 1);
  FIELD_HANDLE (node_shape, 5, 341);
  FIELD_BD (scale, 40);
  FIELD_BD (rotation, 41);
  FIELD_2RD (offset, 10);
  FIELD_B (is_mirror, 70);
  AEC_OBJ (node_id);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSMemberNodeId)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecsMemberNodeId)
  AEC_VERSION (AECSMemberNodeId, 1);
  FIELD_BS (is_relative_to_start, 70);
  FIELD_BS (node_index, 71);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSMemberNodeShapeDef)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecsMemberNodeShapeDef)
  AEC_VERSION (AECSMemberNodeShapeDef, 1);
  AEC_OBJ (profile);
  FIELD_BL (num_curves, 0);
  AEC_REPEAT (_obj->num_curves, curves, Dwg_AECSMemberNodeShapeDef_curves, i1)
      AEC_SUB (curves[i1].curve, AEC_OdGeCurve2d);
  AEC_END_REPEAT (curves)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSTrimPlane)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecsTrimPlane)
  AEC_VERSION (AECSTrimPlane, 1);
  AEC_PLANE (plane);
  FIELD_BS (origin, 68);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECScheduleTableCellFormat)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecScheduleTableCellFormat)
  AEC_VERSION (AECScheduleTableCellFormat, 1);
  FIELD_HANDLE (unknown_38, 5, 341);
  FIELD_HANDLE (text_style, 5, 340);
  FIELD_BS (justification, 70);
  FIELD_BD (text_height, 41);
  FIELD_BD (text_gap, 42);
  FIELD_BD (fixed_cell_width, 40);
  FIELD_BS (orientation, 71);
  FIELD_BS (matrix_symbol, 72);
  FIELD_B (is_use_matrix_symbol_for_true_false, 73);
  if (aec_version >= 70)
    {
      FIELD_B (unknown_71, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECScheduleTableCellFormatOverride)
  AEC_BASE (AECScheduleTableCellFormat);
  SUBCLASS (AecScheduleTableCellFormatOverride)
  AEC_VERSION (AECScheduleTableCellFormatOverride, 1);
  FIELD_BS (is_override_fixed_cell_width, 75);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECScheduleTableSorting)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecScheduleTableSorting)
  AEC_VERSION (AECScheduleTableSorting, 1);
  FIELD_HANDLE (property_set_def, 5, 341);
  FIELD_BL (property_def_index, 92);
  FIELD_B (use_group_header, 71);
  if (_obj->use_group_header)
    {
      FIELD_T (group_header, 2);
    }
  FIELD_B (use_subtotal_header, 73);
  if (_obj->use_subtotal_header)
    {
      FIELD_T (subtotal_header, 3);
    }
  FIELD_BS (order, 70);
  if (_obj->version >= 40)
    {
      FIELD_RC (formula_column, 0);
    }
  if (aec_version >= 70)
    {
      FIELD_B (group, 0);
      FIELD_B (display_subtotals_for_group, 0);
      FIELD_BS (unknown_64, 0);
      FIELD_B (unknown_66, 0);
      FIELD_BD (unknown_68, 0);
      FIELD_BS (unknown_70, 0);
      AEC_OBJ (unknown_72);
      FIELD_B (unknown_73, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECScheduleTableStyleHeaderNode)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecScheduleTableStyleHeaderNode)
  AEC_VERSION (AECScheduleTableStyleHeaderNode, 1);
  if (_obj->version >= 50)
    {
      AEC_OBJ (header_format_override);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECScheduleTableStyleColumn)
  AEC_BASE (AECScheduleTableStyleHeaderNode);
  SUBCLASS (AecScheduleTableStyleColumn)
  AEC_VERSION (AECScheduleTableStyleColumn, 1);
  FIELD_HANDLE (schedule_data_format, 5, 340);
  FIELD_HANDLE (property_set_def, 5, 341);
  FIELD_BL (property_def_index, 92);
  FIELD_T (header, 1);
  FIELD_B (is_matrix, 70);
  FIELD_BS (max_columns, 71);
  FIELD_B (is_total, 73);
  FIELD_BS (type, 74);
  AEC_OBJ (format_override);
  FIELD_BS (example_value_type, 0);
  if (_obj->example_value_type == 3 || _obj->example_value_type == 19)
    {
      FIELD_BL (example_value_bl, 0);
    }
  if (_obj->example_value_type == 5)
    {
      FIELD_BD (example_value_bd, 0);
    }
  if (_obj->example_value_type == 8)
    {
      FIELD_T (example_value_t, 0);
    }
  if (_obj->example_value_type == 11)
    {
      FIELD_B (example_value_b, 0);
    }
  if (_obj->example_value_type == 0x200c)
    {
      FIELD_BL (example_value_num_items, 0);
      AEC_REPEAT (_obj->example_value_num_items, example_value_items, Dwg_AECScheduleTableStyleColumn_example_value_items, i1)
          FIELD_BS (example_value_items[i1].example_value_item_type, 0);
          if (_obj->example_value_items[i1].example_value_item_type == 3 || _obj->example_value_items[i1].example_value_item_type == 19)
            {
              FIELD_BL (example_value_items[i1].example_value_item_bl, 0);
            }
          if (_obj->example_value_items[i1].example_value_item_type == 5)
            {
              FIELD_BD (example_value_items[i1].example_value_item_bd, 0);
            }
          if (_obj->example_value_items[i1].example_value_item_type == 8)
            {
              FIELD_T (example_value_items[i1].example_value_item_t, 0);
            }
          if (_obj->example_value_items[i1].example_value_item_type == 11)
            {
              FIELD_B (example_value_items[i1].example_value_item_b, 0);
            }
          if (_obj->example_value_items[i1].example_value_item_type == 0x200c)
            {
              AEC_UNSUPPORTED (AECScheduleTableStyleColumn, "nested AECVariant array");
            }
      AEC_END_REPEAT (example_value_items)
    }
  if (_obj->version >= 40)
    {
      FIELD_RC (is_hidden, 0);
    }
  if (_obj->version >= 50)
    {
      AEC_TOBJ (unknown_98, AECPropertyDefFormula);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECScheduleTableStyleHeaderTreeNode)
  AEC_BASE (AECScheduleTableStyleHeaderNode);
  SUBCLASS (AecScheduleTableStyleHeaderTreeNode)
  AEC_VERSION (AECScheduleTableStyleHeaderTreeNode, 1);
  FIELD_T (header, 1);
  AEC_SUB (child_nodes, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECScheduleTableStyleHeaderTree)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecScheduleTableStyleHeaderTree)
  AEC_VERSION (AECScheduleTableStyleHeaderTree, 1);
  AEC_SUB (schedule_table_style_header_tree_node_38, AECScheduleTableStyleHeaderTreeNode);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSectionSegment)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecSectionSegment)
  AEC_VERSION (AECSectionSegment, 1);
  FIELD_BS (component_index, 70);
  if (_obj->version >= 40)
    {
      FIELD_2RD (unknown_20_30, 0);
      FIELD_2RD (unknown_20_40, 0);
    }
  else
    {
      FIELD_BL (unknown_20_24, 90);
      FIELD_BL (unknown_20_28, 91);
    }
  FIELD_BS (unknown_20_22, 71);
  if (_obj->version >= 50)
    {
      FIELD_BL (unknown_20_50, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSectionVertex)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecSectionVertex)
  AEC_VERSION (AECSectionVertex, 1);
  FIELD_2RD (position, 10);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSlabCustomGeometry)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecSlabCustomGeometry)
  AEC_VERSION (AECSlabCustomGeometry, 40);
  FIELD_BS (component_index, 70);
  FIELD_BS (operation, 71);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSlabCustomGeometryBody)
  AEC_BASE (AECSlabCustomGeometry);
  SUBCLASS (AecSlabCustomGeometryBody)
  AEC_VERSION (AECSlabCustomGeometryBody, 1);
  AEC_OBJ (obj_48);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSlabInterference)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecSlabInterference)
  AEC_VERSION (AECSlabInterference, 1);
  if (_obj->version >= 50)
    {
      AEC_OBJ (interference_object);
    }
  else
    {
      FIELD_HANDLE (interference_object_id, 4, 331);
    }
  FIELD_RC (operation_type, 70);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSlabStyleComp)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecSlabStyleComp)
  AEC_VERSION (AECSlabStyleComp, 1);
  FIELD_T (name, 2);
  if (_obj->version >= 50)
    {
      AEC_OBJ (position);
      FIELD_BS (index, 0);
      FIELD_HANDLE (material, 5, 0);
    }
  else
    {
      FIELD_BS (unused_bs, 0);
      FIELD_BD (thickness_offset, 0);
      FIELD_BD (thickness, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSlabStyleCompInstanceBasedValue)
  AEC_BASE (AECInstanceBasedValue);
  SUBCLASS (AecSlabStyleCompInstanceBasedValue)
  AEC_VERSION (AECSlabStyleCompInstanceBasedValue, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSlabStyleCompPos)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecSlabStyleCompPos)
  AEC_VERSION (AECSlabStyleCompPos, 1);
  AEC_SUB (slab_style_comp_instance_based_value_38, AECSlabStyleCompInstanceBasedValue);
  AEC_SUB (slab_style_comp_instance_based_value_90, AECSlabStyleCompInstanceBasedValue);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSpaceEdge)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecSpaceEdge)
  AEC_VERSION (AECSpaceEdge, 1);
  AEC_SUB (segment, AEC_OdGeCurve2d);
  FIELD_BS (flags, 90);
  FIELD_BD (width, 41);
  FIELD_BD (base_height, 40);
  FIELD_BD (lower_extension, 44);
  FIELD_BD (upper_extension, 43);
  FIELD_BD (justification, 42);
  FIELD_BL (index, 91);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSpaceJoint)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecSpaceJoint)
  AEC_VERSION (AECSpaceJoint, 1);
  FIELD_2RD (location, 40);
  AEC_SUB (array_48, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSpaceObject)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecSpaceObject)
  AEC_VERSION (AECSpaceObject, 1);
  FIELD_BS (bs70, 70);
  FIELD_BD (bd40, 40);
  FIELD_HANDLE (space, 5, 341);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSpaceOverrideCalculationModifier)
  AEC_BASE (AECOverride);
  SUBCLASS (AecSpaceOverrideCalculationModifier)
  AEC_VERSION (AECSpaceOverrideCalculationModifier, 1);
  FIELD_BL (num_modifiers, 0);
  HANDLE_VECTOR (modifiers, num_modifiers, 5, 340);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSpaceSurface)
  AEC_BASE (AECGeSegment2d);
  SUBCLASS (AecSpaceSurface)
  AEC_VERSION (AECSpaceSurface, 1);
  FIELD_BD (height_override, 0);
  if (_obj->version >= 60)
    {
      AEC_SUB (surface_data, AECSpaceSurfaceData);
      FIELD_RC (is_override_height, 0);
    }
  else
    {
      AEC_SUB (openings, AECImpArray);
      FIELD_T (name, 0);
      FIELD_BL (surface_type, 0);
      FIELD_HANDLE (style, 5, 0);
      FIELD_BD (thickness, 0);
      FIELD_BD (unused_bd, 0);
      FIELD_RC (is_override_height, 0);
      FIELD_HANDLE (properties, 5, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECStairBodyModifier)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecStairBodyModifier)
  AEC_VERSION (AECStairBodyModifier, 1);
  FIELD_BS (component, 0);
  FIELD_RC (operation, 0);
  AEC_OBJ (obj_40);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECStairCalculatorData)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecStairCalculatorData)
  AEC_VERSION (AECStairCalculatorData, 1);
  AEC_OBJ (obj_38);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECStairCalculatorLimits)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecStairCalculatorLimits)
  AEC_VERSION (AECStairCalculatorLimits, 1);
  AEC_OBJ (obj_38);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECStairCompDef)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecStairCompDef)
  AEC_VERSION (AECStairCompDef, 40);
  FIELD_BS (index, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECStairComponent)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecStairComponent)
  AEC_VERSION (AECStairComponent, 1);
  AEC_OBJ (obj_38);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECStairCreator)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecStairCreator)
  AEC_VERSION (AECStairCreator, 1);
  FIELD_BS (unknown_impl_20, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECStairCreatorCustom)
  AEC_BASE (AECStairCreator);
  SUBCLASS (AecStairCreatorCustom)
  AEC_VERSION (AECStairCreatorCustom, 1);
  AEC_SUB (array_impl_30, AECImpArray);
  AEC_OBJ (obj_impl_70);
  AEC_OBJ (obj_impl_78);
  AEC_OBJ (obj_impl_80);
  AEC_OBJ (obj_impl_88);
  AEC_OBJ (obj_impl_90);
  FIELD_B (unknown_impl_98, 0);
  FIELD_B (unknown_impl_99, 0);
  FIELD_B (unknown_impl_9a, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECStairCreatorMultiLanding)
  AEC_BASE (AECStairCreator);
  SUBCLASS (AecStairCreatorMultiLanding)
  AEC_VERSION (AECStairCreatorMultiLanding, 1);
  FIELD_BL (num_vertices, 0);
  AEC_REPEAT (_obj->num_vertices, vertices, Dwg_AECStairCreatorMultiLanding_vertices, i1)
      FIELD_2RD (vertices[i1].vertex, 10);
      FIELD_BS (vertices[i1].vertex_type, 70);
  AEC_END_REPEAT (vertices)
  FIELD_BD (base_width, 40);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECStairCreatorSpiral)
  AEC_BASE (AECStairCreator);
  SUBCLASS (AecStairCreatorSpiral)
  AEC_VERSION (AECStairCreatorSpiral, 1);
  FIELD_2RD (unknown_impl_30, 0);
  FIELD_2RD (unknown_impl_40, 0);
  FIELD_BD (unknown_impl_28, 0);
  FIELD_BD (unknown_impl_50, 0);
  FIELD_B (unknown_impl_58, 0);
  FIELD_BS (unknown_impl_5c, 0);
  FIELD_BD (unknown_impl_60, 0);
  FIELD_BD (unknown_impl_68, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECStairCreatorUShaped)
  AEC_BASE (AECStairCreator);
  SUBCLASS (AecStairCreatorUShaped)
  AEC_VERSION (AECStairCreatorUShaped, 1);
  FIELD_2RD (start_point, 11);
  FIELD_2RD (end_point, 12);
  FIELD_BL (num_turn_types, 0);
  FIELD_VECTOR (turn_types, BS, num_turn_types, 70);
  FIELD_BD (base_width, 40);
  FIELD_BD (unknown_impl_68, 41);
  FIELD_BS (is_clockwise, 71);
  FIELD_BS (alignment, 72);
  FIELD_BD (alignment_offset, 42);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECStairCustomComponent)
  AEC_BASE (AECStairComponent);
  SUBCLASS (AecStairCustomComponent)
  AEC_VERSION (AECStairCustomComponent, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECStairCustomTreadDef)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecStairCustomTreadDef)
  AEC_VERSION (AECStairCustomTreadDef, 1);
  AEC_OBJ (obj_38);
  FIELD_BS (is_landing, 0);
  FIELD_BD (baseline_offset, 0);
  FIELD_BD (rotation_angle, 0);
  FIELD_BD (left_offset, 0);
  FIELD_BD (right_offset, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECStairFlight)
  AEC_BASE (AECStairComponent);
  SUBCLASS (AecStairFlight)
  AEC_VERSION (AECStairFlight, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECStairFlightSpan)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecStairFlightSpan)
  AEC_VERSION (AECStairFlightSpan, 1);
  FIELD_BD (unknown_20_20, 0);
  FIELD_BS (unknown_20_28, 0);
  FIELD_BS (unknown_20_2a, 0);
  FIELD_BL (num_vec_20_30, 0);
  FIELD_VECTOR (vec_20_30, BS, num_vec_20_30, 0);
  FIELD_BS (unknown_20_48, 0);
  FIELD_BS (unknown_20_4a, 0);
  FIELD_BS (unknown_20_4c, 0);
  FIELD_BS (unknown_20_4e, 0);
  FIELD_BD (unknown_20_50, 0);
  FIELD_BD (unknown_20_58, 0);
  FIELD_BS (unknown_20_60, 0);
  FIELD_BD (unknown_20_68, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECStairInterference)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecStairInterference)
  AEC_VERSION (AECStairInterference, 1);
  AEC_OBJ (obj_impl_20);
  FIELD_BS (unknown_impl_b8, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECStairStringerCompDef)
  AEC_BASE (AECStairCompDef);
  SUBCLASS (AecStairStringerCompDef)
  AEC_VERSION (AECStairStringerCompDef, 40);
  FIELD_T (name, 2);
  FIELD_BL (alignment_type, 90);
  FIELD_BD (offset, 40);
  FIELD_BD (width, 41);
  FIELD_BL (stringer_type, 91);
  FIELD_BD (flight_total, 42);
  FIELD_BD (flight_waist, 43);
  FIELD_BD (landing_total, 44);
  FIELD_BD (landing_waist, 45);
  FIELD_HANDLE (material, 5, 0);
  FIELD_BS (cleanup_type, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECStairTurn)
  AEC_BASE (AECStairComponent);
  SUBCLASS (AecStairTurn)
  AEC_VERSION (AECStairTurn, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECStdSizeOpening)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecStdSizeOpening)
  AEC_VERSION (AECStdSizeOpening, 1);
  FIELD_BD (width, 40);
  FIELD_BD (height, 41);
  FIELD_BD (rise, 42);
  FIELD_BD (leaf, 43);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AEC_OdGeCurve3d)
  FIELD_RCd (type, 280);
  FIELD_3BD (unknown_10, 10);
  FIELD_3BD (unknown_28, 10);
  if (_obj->type == 4)
    {
      FIELD_3BD (unknown_40, 10);
      FIELD_BD (unknown_58, 40);
      FIELD_BD (unknown_60, 40);
      FIELD_BD (unknown_68, 40);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECStorageArc)
  AEC_BASE (AECGraphicsStorage);
  SUBCLASS (AecStorageArc)
  AEC_VERSION (AECStorageArc, 1);
  AEC_SUB (_od_ge_curve3d_20, AEC_OdGeCurve3d);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECStorageFace)
  AEC_BASE (AECGraphicsStorage);
  SUBCLASS (AecStorageFace)
  AEC_VERSION (AECStorageFace, 1);
  FIELD_BL (num_unknown_40, 0);
  AEC_3BD_VECTOR (unknown_40, num_unknown_40, 0);
  FIELD_BL (unknown_48, 92);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECStorageHatch)
  AEC_BASE (AECGraphicsStorage);
  SUBCLASS (AecStorageHatch)
  AEC_VERSION (AECStorageHatch, 1);
  FIELD_BL (num_vec_20_80, 0);
  AEC_3BD_VECTOR (vec_20_80, num_vec_20_80, 0);
  FIELD_BL (num_vec_20_98, 0);
  AEC_3BD_VECTOR (vec_20_98, num_vec_20_98, 0);
  FIELD_BS (unknown_20_b0, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECStoragePline)
  AEC_BASE (AECGraphicsStorage);
  SUBCLASS (AecStoragePline)
  AEC_VERSION (AECStoragePline, 1);
  FIELD_BL (num_vec_20, 0);
  AEC_3BD_VECTOR (vec_20, num_vec_20, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECStoragePoint)
  AEC_BASE (AECGraphicsStorage);
  SUBCLASS (AecStoragePoint)
  AEC_VERSION (AECStoragePoint, 1);
  FIELD_3BD (unknown_40, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECStorageShell)
  AEC_BASE (AECGraphicsStorage);
  SUBCLASS (AecStorageShell)
  AEC_VERSION (AECStorageShell, 1);
  FIELD_BL (num_unknown_20_80, 92);
  FIELD_BL (num_unknown_20_98, 94);
  AEC_REPEAT (_obj->num_unknown_20_80, unknown_20_80s, Dwg_AECStorageShell_unknown_20_80s, i1)
      FIELD_3BD (unknown_20_80s[i1].unknown_20_80, 10);
  AEC_END_REPEAT (unknown_20_80s)
  AEC_REPEAT (_obj->num_unknown_20_98, unknown_20_98s, Dwg_AECStorageShell_unknown_20_98s, i1)
      FIELD_BL (unknown_20_98s[i1].unknown_20_98, 95);
  AEC_END_REPEAT (unknown_20_98s)
  FIELD_BL (unknown_20_b0, 93);
  if ((_obj->unknown_20_b0 & 522) != 0)
    {
      AEC_UNSUPPORTED (AECStorageShell, "edge visibility (RC), edge tags (BL), face tags (BL): counts are not in the stream");
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSubObj)
  SUBCLASS (AECSubObj)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECUnitVar)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecUnitVar)
  AEC_VERSION (AECUnitVar, 1);
  FIELD_BD (value, 0);
  AEC_SUB (unit_type, AECUnitType);
  FIELD_BS (unknown_b0, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECViewRelatedOverride)
  AEC_BASE (AECOverride);
  SUBCLASS (AecViewRelatedOverride)
  AEC_VERSION (AECViewRelatedOverride, 1);
  FIELD_HANDLE (dimgroup_override, 5, 0);
  FIELD_HANDLE (disp_rep, 5, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECWallStyleOverride)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecWallStyleOverride)
  AEC_VERSION (AECWallStyleOverride, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECWallCleanupRadiusOverride)
  AEC_BASE (AECWallStyleOverride);
  SUBCLASS (AecWallCleanupRadiusOverride)
  AEC_VERSION (AECWallCleanupRadiusOverride, 1);
  FIELD_BS (bs72, 72);
  FIELD_BD (radius, 42);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECWallCompOverride)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecImpWallCompOverride)
  AEC_VERSION (AECWallCompOverride, 1);
  FIELD_BS (component_index, 0);
  FIELD_BS (applied_to_faces, 0);
  FIELD_BS (unknown_40, 0);
  FIELD_B (unknown_42, 0);
  FIELD_B (unknown_43, 0);
  FIELD_BL (unknown_44, 0);
  FIELD_BL (unknown_48, 0);
  FIELD_2RD (unknown_50, 0);
  FIELD_BD (ref_angle, 0);
  FIELD_B (is_edit_at_start, 0);
  FIELD_B (is_edit_at_end, 0);
  FIELD_B (unknown_6a, 0);
  FIELD_B (unknown_6b, 0);
  FIELD_BL (unknown_6c, 0);
  FIELD_2RD (unknown_70, 0);
  AEC_OBJ (obj_80);
  AEC_OBJ (obj_88);
  AEC_OBJ (obj_90);
  AEC_OBJ (obj_98);
  AEC_OBJ (obj_a0);
  FIELD_B (unknown_a8, 0);
  FIELD_B (unknown_a9, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECWallCustomGeometry)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecWallCustomGeometry)
  AEC_VERSION (AECWallCustomGeometry, 40);
  FIELD_BS (unknown_20_20, 0);
  FIELD_BS (bs71, 71);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECWallCustomGeometryBody)
  AEC_BASE (AECWallCustomGeometry);
  SUBCLASS (AecWallCustomGeometryBody)
  AEC_VERSION (AECWallCustomGeometryBody, 40);
  AEC_OBJ (obj_40);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECWallCustomGeometrySweep)
  AEC_BASE (AECWallCustomGeometry);
  SUBCLASS (AecWallCustomGeometrySweep)
  AEC_VERSION (AECWallCustomGeometrySweep, 1);
  FIELD_HANDLE (profile, 5, 0);
  FIELD_BS (unknown_48, 0);
  FIELD_BD (start_miter, 0);
  FIELD_BD (end_miter, 0);
  FIELD_BD (offset_within, 0);
  FIELD_BD (offset_vertical, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECWallCutLine)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecWallCutLine)
  AEC_VERSION (AECWallCutLine, 1);
  FIELD_BS (side, 71);
  AEC_SUB (array_40, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECWallCutLineAnchor)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecWallCutLineAnchor)
  AEC_VERSION (AECWallCutLineAnchor, 1);
  FIELD_BD (horizontal_offset, 40);
  FIELD_BD (vertical_offset, 41);
  FIELD_BS (horizontal_relation, 70);
  FIELD_BS (vertical_relation, 71);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECWallElev)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecWallElev)
  AEC_VERSION (AECWallElev, 1);
  FIELD_BD (elevation_offset, 40);
  FIELD_BS (measure_from, 70);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECWallInterference)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecWallInterference)
  AEC_VERSION (AECWallInterference, 1);
  if (_obj->version >= 50)
    {
      AEC_OBJ (interference_object);
    }
  else
    {
      FIELD_HANDLE (interference_object_id, 4, 331);
    }
  FIELD_BS (shrinkwrap_effect, 70);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECWallMergeInfo)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecWallMergeInfo)
  AEC_VERSION (AECWallMergeInfo, 1);
  FIELD_HANDLE (merger_object, 4, 330);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECWallModifier)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecWallModifier)
  AEC_VERSION (AECWallModifier, 40);
  FIELD_BS (unknown_20_28, 0);
  FIELD_HANDLE (h341, 5, 341);
  FIELD_BD (bd40, 40);
  FIELD_BD (bd41, 41);
  FIELD_BS (bs70, 70);
  FIELD_BS (bs71, 71);
  AEC_OBJ (obj_20_50);
  AEC_OBJ (obj_20_58);
  AEC_OBJ (obj_20_60);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECWallStyleComp)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecWallStyleComp)
  AEC_VERSION (AECWallStyleComp, 1);
  FIELD_T (name, 2);
  FIELD_BS (priority, 71);
  AEC_OBJ (position);
  if (_obj->version >= 40)
    {
      FIELD_BS (index, 0);
      FIELD_HANDLE (material, 5, 0);
    }
  if (_obj->version >= 50)
    {
      FIELD_BS (function, 0);
      FIELD_RC (dimension_flags, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECWallStyleCompPos)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecWallStyleCompPos)
  AEC_VERSION (AECWallStyleCompPos, 1);
  AEC_SUB (wall_elev_38, AECWallElev);
  AEC_SUB (wall_elev_80, AECWallElev);
  AEC_SUB (instance_based_value_c8, AECInstanceBasedValue);
  AEC_SUB (instance_based_value_118, AECInstanceBasedValue);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECWallStyleEndcapOverride)
  AEC_BASE (AECWallStyleOverride);
  SUBCLASS (AecWallStyleEndcapOverride)
  AEC_VERSION (AECWallStyleEndcapOverride, 1);
  FIELD_BS (bs72, 72);
  FIELD_HANDLE (endcap_style, 5, 341);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECWallStylePriorityOverride)
  AEC_BASE (AECWallStyleOverride);
  SUBCLASS (AecWallStylePriorityOverride)
  AEC_VERSION (AECWallStylePriorityOverride, 1);
  if (_obj->version >= 50)
    {
      FIELD_BS (component_id, 0);
    }
  else
    {
      FIELD_T (component_name, 2);
    }
  FIELD_BS (position, 72);
  FIELD_BS (priority, 73);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECWindowMuntinsBlock)
  AEC_BASE (AECDispCompEnt);
  SUBCLASS (AecWindowMuntinsBlock)
  AEC_VERSION (AECWindowMuntinsBlock, 40);
  FIELD_T (t2, 2);
  FIELD_BD (bd40, 40);
  FIELD_BD (bd41, 41);
  FIELD_BD (bd42, 42);
  FIELD_B (b70, 70);
  FIELD_B (b71, 71);
  FIELD_BS (bs280, 280);
  FIELD_RCd (rc281, 281);
  FIELD_RCd (rc282, 282);
  FIELD_RCd (rc283, 283);
  FIELD_RCd (rc284, 284);
  FIELD_RCd (rc285, 285);
  FIELD_RCd (rc286, 286);
  FIELD_RCd (rc287, 287);
  FIELD_BD (unknown_108, 0);
  FIELD_BD (unknown_110, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECZoneInterferenceData)
  AEC_BASE (AECInterferenceEntityProfileData);
  SUBCLASS (AecZoneInterferenceData)
  AEC_VERSION (AECZoneInterferenceData, 1);
  FIELD_BS (unknown_120, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AecCvViewSection)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AecCivilBase)
  AEC_VERSION (AecCvViewSection, 1);
DWG_AEC_CLASS_END

// AecCivilBase
DWG_ENTITY (AECC_CONTOUR)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECCDbContour);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecCivilBase
DWG_OBJECT (AECC_CONTOURVIEW)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECCDbViewContour);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecCivilBase
DWG_OBJECT (AECC_CONTOUR_STYLE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECCDbContourStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecCivilBase
DWG_OBJECT (AECC_GRADEVIEW)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECCViewGrade);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecCivilBase
DWG_ENTITY (AECC_POINT)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECCDbPoint);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecCivilBase
DWG_OBJECT (AECC_POINTVIEW)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECCDbViewPoint);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepDimGroup
DWG_OBJECT (AECMX_DB_DISP_REP_DIM_GROUP)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepDimGroup);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecsDbDispPropsMember
DWG_OBJECT (AECS_DISP_PROPS_MEMBER)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECSDbDispPropsMember);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecsDbDispPropsMemberLogical
DWG_OBJECT (AECS_DISP_PROPS_MEMBER_LOGICAL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECSDbDispPropsMemberLogical);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecsDbDispPropsMemberPlan
DWG_OBJECT (AECS_DISP_PROPS_MEMBER_PLAN)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECSDbDispPropsMemberPlan);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecsDbDispPropsMemberPlanSketch
DWG_OBJECT (AECS_DISP_PROPS_MEMBER_PLAN_SKETCH)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECSDbDispPropsMemberPlanSketch);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecsDbDispPropsMemberProjected
DWG_OBJECT (AECS_DISP_PROPS_MEMBER_PROJECTED)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECSDbDispPropsMemberProjected);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecsDbDispRepMember
DWG_OBJECT (AECS_DISP_REP_MEMBER)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECSDbDispRepMember);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecsDbDispRepMemberElevationDesign
DWG_OBJECT (AECS_DISP_REP_MEMBER_ELEVATION_DESIGN)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECSDbDispRepMemberElevationDesign);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecsDbDispRepMemberElevationDetail
DWG_OBJECT (AECS_DISP_REP_MEMBER_ELEVATION_DETAIL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECSDbDispRepMemberElevationDetail);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecsDbDispRepMemberLogical
DWG_OBJECT (AECS_DISP_REP_MEMBER_LOGICAL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECSDbDispRepMemberLogical);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecsDbDispRepMemberModel
DWG_OBJECT (AECS_DISP_REP_MEMBER_MODEL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECSDbDispRepMemberModel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecsDbDispRepMemberModelDesign
DWG_OBJECT (AECS_DISP_REP_MEMBER_MODEL_DESIGN)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECSDbDispRepMemberModelDesign);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecsDbDispRepMemberModelDetail
DWG_OBJECT (AECS_DISP_REP_MEMBER_MODEL_DETAIL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECSDbDispRepMemberModelDetail);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecsDbDispRepMemberPlan
DWG_OBJECT (AECS_DISP_REP_MEMBER_PLAN)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECSDbDispRepMemberPlan);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecsDbDispRepMemberPlanDesign
DWG_OBJECT (AECS_DISP_REP_MEMBER_PLAN_DESIGN)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECSDbDispRepMemberPlanDesign);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecsDbDispRepMemberPlanDetail
DWG_OBJECT (AECS_DISP_REP_MEMBER_PLAN_DETAIL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECSDbDispRepMemberPlanDetail);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecsDbDispRepMemberPlanSketch
DWG_OBJECT (AECS_DISP_REP_MEMBER_PLAN_SKETCH)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECSDbDispRepMemberPlanSketch);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecsDbDispRepMemberProjected
DWG_OBJECT (AECS_DISP_REP_MEMBER_PROJECTED)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECSDbDispRepMemberProjected);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecsDbMember
DWG_ENTITY (AECS_MEMBER)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECSDbMember);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecsDbMemberNodeShape
DWG_OBJECT (AECS_MEMBER_NODE_SHAPE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECSDbMemberNodeShape);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecsDbMemberStyle
DWG_OBJECT (AECS_MEMBER_STYLE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECSDbMemberStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDb2dSectionStyle
DWG_OBJECT (AEC_2DSECTION_STYLE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDb2dSectionStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDb2dSection
DWG_ENTITY (AEC_2D_SECTION)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDb2dSection);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbAreaGroupDef
DWG_OBJECT (AEC_AECDBAREAGROUPDEF)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbAreaGroupDef);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbAreaGroupStyle
DWG_OBJECT (AEC_AECDBAREAGROUPSTYLE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbAreaGroupStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbAreaModifier
DWG_OBJECT (AEC_AECDBAREAMODIFIER)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbAreaModifier);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbAreaProposalNames
DWG_OBJECT (AEC_AECDBAREAPROPOSALNAMES)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbAreaProposalNames);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbAreaStyle
DWG_OBJECT (AEC_AECDBAREASTYLE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbAreaStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_AECDBDISPREPAREA100)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepArea100);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_AECDBDISPREPAREA50)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepArea50);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_AECDBDISPREPAREAGROUP100)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepAreaGroup100);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_AECDBDISPREPAREAGROUP50)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepAreaGroup50);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_AECDBDISPREPBDGELEVLINEPLAN100)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepBdgElevLinePlan100);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_AECDBDISPREPBDGELEVLINEPLAN50)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepBdgElevLinePlan50);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_AECDBDISPREPBDGSECTIONLINEPLAN100)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepBdgSectionLinePlan100);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_AECDBDISPREPBDGSECTIONLINEPLAN50)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepBdgSectionLinePlan50);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_AECDBDISPREPCEILINGGRIDPLAN100)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepCeilingGridPlan100);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_AECDBDISPREPCEILINGGRIDPLAN50)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepCeilingGridPlan50);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_AECDBDISPREPCOLUMNGRIDPLAN100)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepColumnGridPlan100);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_AECDBDISPREPCOLUMNGRIDPLAN50)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepColumnGridPlan50);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_AECDBDISPREPCURTAINWALLLAYOUTPLAN100)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepCurtainWallLayoutPlan100);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_AECDBDISPREPCURTAINWALLLAYOUTPLAN50)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepCurtainWallLayoutPlan50);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepCurtainWallLayoutXSection
DWG_OBJECT (AEC_AECDBDISPREPCURTAINWALLLAYOUTXSECTION)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepCurtainWallLayoutXSection);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_AECDBDISPREPCURTAINWALLUNITPLAN100)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepCurtainWallUnitPlan100);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_AECDBDISPREPCURTAINWALLUNITPLAN50)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepCurtainWallUnitPlan50);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepCurtainWallUnitXSection
DWG_OBJECT (AEC_AECDBDISPREPCURTAINWALLUNITXSECTION)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepCurtainWallUnitXSection);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepDoorXSection
DWG_OBJECT (AEC_AECDBDISPREPDOORXSECTION)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepDoorXSection);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepMassElemXSection
DWG_OBJECT (AEC_AECDBDISPREPMASSELEMXSECTION)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepMassElemXSection);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepMemberXSection
DWG_OBJECT (AEC_AECDBDISPREPMEMBERXSECTION)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepMemberXSection);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_AECDBDISPREPMVBLOCKREFPLAN100)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepMvBlockRefPlan100);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_AECDBDISPREPMVBLOCKREFPLAN50)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepMvBlockRefPlan50);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_AECDBDISPREPROOFPLAN100)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepRoofPlan100);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_AECDBDISPREPROOFPLAN50)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepRoofPlan50);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_AECDBDISPREPROOFSLABPLAN100)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepRoofSlabPlan100);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_AECDBDISPREPROOFSLABPLAN50)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepRoofSlabPlan50);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepRoofSlabXSection
DWG_OBJECT (AEC_AECDBDISPREPROOFSLABXSECTION)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepRoofSlabXSection);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepRoofXSection
DWG_OBJECT (AEC_AECDBDISPREPROOFXSECTION)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepRoofXSection);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_AECDBDISPREPSLABPLAN100)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepSlabPlan100);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_AECDBDISPREPSLABPLAN50)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepSlabPlan50);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepSlabXSection
DWG_OBJECT (AEC_AECDBDISPREPSLABXSECTION)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepSlabXSection);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_AECDBDISPREPSPACEBOUNDARYPLAN100)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepSpaceBoundaryPlan100);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_AECDBDISPREPSPACEBOUNDARYPLAN50)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepSpaceBoundaryPlan50);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepSpaceBoundaryXSection
DWG_OBJECT (AEC_AECDBDISPREPSPACEBOUNDARYXSECTION)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepSpaceBoundaryXSection);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_AECDBDISPREPSPACEPLAN100)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepSpacePlan100);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_AECDBDISPREPSPACEPLAN50)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepSpacePlan50);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepSpaceXSection
DWG_OBJECT (AEC_AECDBDISPREPSPACEXSECTION)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepSpaceXSection);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_AECDBDISPREPWALLPLAN100)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepWallPlan100);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_AECDBDISPREPWALLPLAN50)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepWallPlan50);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_AECDBDISPREPWINDOWASSEMBLYPLAN100)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepWindowAssemblyPlan100);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_AECDBDISPREPWINDOWASSEMBLYPLAN50)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepWindowAssemblyPlan50);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepWindowAssemblyXSection
DWG_OBJECT (AEC_AECDBDISPREPWINDOWASSEMBLYXSECTION)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepWindowAssemblyXSection);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepWindowXSection
DWG_OBJECT (AEC_AECDBDISPREPWINDOWXSECTION)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepWindowXSection);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_AECDBDISPREPZONE100)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepZonePlan100);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_AECDBDISPREPZONE50)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepZonePlan50);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbZoneDef
DWG_OBJECT (AEC_AECDBZONEDEF)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbZoneDef);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbZoneStyle
DWG_OBJECT (AEC_AECDBZONESTYLE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbZoneStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_AECSDBDISPREPMEMBERPLAN100)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECSDbDispRepMemberPlan100);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_AECSDBDISPREPMEMBERPLAN50)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECSDbDispRepMemberPlan50);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbAnchor
DWG_OBJECT (AEC_ANCHOR)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbAnchor);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbAnchorToRefFreeTrans
DWG_OBJECT (AEC_ANCHORTOREFFREETRANS)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbAnchorToRefFreeTrans);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbAnchorToRefFreeTransOpening
DWG_OBJECT (AEC_ANCHORTOREFFREETRANSOPENING)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbAnchorToRefFreeTransOpening);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbAnchorBubToColumnGrid
DWG_OBJECT (AEC_ANCHOR_BUB_TO_COLGRID)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbAnchorBubToColumnGrid);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbAnchorEntToCurve
DWG_OBJECT (AEC_ANCHOR_ENT_TO_CURVE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbAnchorEntToCurve);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbAnchorEntToEnt
DWG_OBJECT (AEC_ANCHOR_ENT_TO_ENT)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbAnchorEntToEnt);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbAnchorEntToGridAssembly
DWG_OBJECT (AEC_ANCHOR_ENT_TO_GRID_ASSEMBLY)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbAnchorEntToGridAssembly);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbAnchorEntToLayoutCell
DWG_OBJECT (AEC_ANCHOR_ENT_TO_LAYOUT_CELL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbAnchorEntToLayoutCell);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbAnchorEntToLayoutNode
DWG_OBJECT (AEC_ANCHOR_ENT_TO_LAYOUT_NODE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbAnchorEntToLayoutNode);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbAnchorEntToLayoutVolume
DWG_OBJECT (AEC_ANCHOR_ENT_TO_LAYOUT_VOLUME)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbAnchorEntToLayoutVolume);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbAnchorToSpaceBoundary
DWG_OBJECT (AEC_ANCHOR_ENT_TO_SPACEBOUNDARY)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbAnchorToSpaceBoundary);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbAnchorEntToStairLanding
DWG_OBJECT (AEC_ANCHOR_ENT_TO_STAIR_LANDING)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbAnchorEntToStairLanding);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbAnchorEntToWall
DWG_OBJECT (AEC_ANCHOR_ENT_TO_WALL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbAnchorEntToWall);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbAnchorExtendedTagToEnt
DWG_OBJECT (AEC_ANCHOR_EXTENDED_TAG_TO_ENT)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbAnchorExtendedTagToEnt);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbAnchorFreeRailingToStair
DWG_OBJECT (AEC_ANCHOR_FREE_RAILING_TO_STAIR)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbAnchorFreeRailingToStair);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbAnchorLeadEntToNode
DWG_OBJECT (AEC_ANCHOR_LEAD_ENT_TO_NODE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbAnchorLeadEntToNode);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbAnchorMVBToUCS
DWG_OBJECT (AEC_ANCHOR_MVB_TO_UCS)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbAnchorMVBToUCS);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbAnchorOpeningBaseToWall
DWG_OBJECT (AEC_ANCHOR_OPENINGBASE_TO_WALL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbAnchorOpeningBaseToWall);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbAnchorPointToEnt
DWG_OBJECT (AEC_ANCHOR_POINT_TO_ENT)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbAnchorPointToEnt);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbAnchorRailing
DWG_OBJECT (AEC_ANCHOR_RAILING)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbAnchorRailing);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbAnchorRailingToStair
DWG_OBJECT (AEC_ANCHOR_RAILING_TO_STAIR)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbAnchorRailingToStair);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbAnchorTagToEnt
DWG_OBJECT (AEC_ANCHOR_TAG_TO_ENT)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbAnchorTagToEnt);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbAnchorToNRef
DWG_OBJECT (AEC_ANCHOR_TO_N_REF)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbAnchorToNRef);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbAnchorToRef
DWG_OBJECT (AEC_ANCHOR_TO_REF)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbAnchorToRef);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbAnchorWinAssemblyToWall
DWG_OBJECT (AEC_ANCHOR_WINASSEMBLY_TO_WALL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbAnchorWinAssemblyToWall);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbArea
DWG_ENTITY (AEC_AREA)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbArea);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbAreaGroup
DWG_ENTITY (AEC_AREAGROUP)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbAreaGroup);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbBdgElevLine
DWG_ENTITY (AEC_BDG_ELEVLINE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbBdgElevLine);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbBdgSection
DWG_ENTITY (AEC_BDG_SECTION)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbBdgSection);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbBdgSectionLine
DWG_ENTITY (AEC_BDG_SECTIONLINE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbBdgSectionLine);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbBlockRef
DWG_ENTITY (AEC_BLOCK_REF)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbBlockRef);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbBlockRefPath
DWG_OBJECT (AEC_BLOCK_REF_PATH)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbBlockRefPath);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbBlockRefPathDictRec
DWG_OBJECT (AEC_BLOCK_REF_PATH_DICT_REC)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbBlockRefPathDictRec);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbCamera
DWG_ENTITY (AEC_CAMERA)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbCamera);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbCeilingGrid
DWG_ENTITY (AEC_CEILING_GRID)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbCeilingGrid);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbCellLayoutTool
DWG_ENTITY (AEC_CELL_LAYOUT_TOOL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbCellLayoutTool);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbClassificationDef
DWG_OBJECT (AEC_CLASSIFICATION_DEF)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbClassificationDef);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbClassificationSystemDef
DWG_OBJECT (AEC_CLASSIFICATION_SYSTEM_DEF)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbClassificationSystemDef);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbCleanupGroupDef
DWG_OBJECT (AEC_CLEANUP_GROUP_DEF)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbCleanupGroupDef);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbClipVol
DWG_ENTITY (AEC_CLIP_VOLUME)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbClipVol);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbClipVolRes
DWG_ENTITY (AEC_CLIP_VOLUME_RESULT)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbClipVolRes);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbColumnGrid
DWG_ENTITY (AEC_COLUMN_GRID)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbColumnGrid);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbCurtainWallLayout
DWG_ENTITY (AEC_CURTAIN_WALL_LAYOUT)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbCurtainWallLayout);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbCurtainWallLayoutStyle
DWG_OBJECT (AEC_CURTAIN_WALL_LAYOUT_STYLE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbCurtainWallLayoutStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbCurtainWallUnit
DWG_ENTITY (AEC_CURTAIN_WALL_UNIT)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbCurtainWallUnit);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbCurtainWallUnitStyle
DWG_OBJECT (AEC_CURTAIN_WALL_UNIT_STYLE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbCurtainWallUnitStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecCivilBase
DWG_OBJECT (AEC_CVSECTIONVIEW)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AecCvViewSection);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepDimGroupPlan
DWG_OBJECT (AEC_DB_DISP_REP_DIM_GROUP_PLAN)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepDimGroupPlan);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_DB_DISP_REP_DIM_GROUP_PLAN100)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepDimGroupPlan100);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_DB_DISP_REP_DIM_GROUP_PLAN50)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepDimGroupPlan50);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDcContent
DWG_OBJECT (AEC_DC_CONTENT)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDcContent);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDictRecord
DWG_OBJECT (AEC_DICT_RECORD)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDictRecord);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDimensionGroup
DWG_ENTITY (AEC_DIMENSION_GROUP)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDimensionGroup);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbDimensionGroupOverride
DWG_OBJECT (AEC_DIMGROUP_OVERRIDE_CONTAINER)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDimensionGroupOverride);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDimensionStyle
DWG_OBJECT (AEC_DIM_STYLE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDimensionStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDisplayTheme
DWG_ENTITY (AEC_DISPLAYTHEME)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDisplayTheme);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbDisplayThemeStyle
DWG_OBJECT (AEC_DISPLAYTHEME_STYLE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDisplayThemeStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_DISPREPAECDBDISPREPMASSELEMPLAN100)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepMassElemPlan100);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_DISPREPAECDBDISPREPMASSELEMPLAN50)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepMassElemPlan50);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepMassElemPlanCommon
DWG_OBJECT (AEC_DISPREPAECDBDISPREPMASSELEMPLANCOMMON)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepMassElemPlanCommon);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_DISPREPAECDBDISPREPMASSGROUPPLAN100)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepMassGroupPlan100);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_DISPREPAECDBDISPREPMASSGROUPPLAN50)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepMassGroupPlan50);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_DISPREPAECDBDISPREPOPENINGPLAN100)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepOpeningPlan100);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_DISPREPAECDBDISPREPOPENINGPLAN50)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepOpeningPlan50);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepOpeningPlanCommon
DWG_OBJECT (AEC_DISPREPAECDBDISPREPOPENINGPLANCOMMON)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepOpeningPlanCommon);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepOpeningPlanCommonHatched
DWG_OBJECT (AEC_DISPREPAECDBDISPREPOPENINGPLANCOMMONHATCHED)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepOpeningPlanCommonHatched);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepOpeningPlanReflected
DWG_OBJECT (AEC_DISPREPAECDBDISPREPOPENINGPLANREFLECTED)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepOpeningPlanReflected);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepOpeningSillPlan
DWG_OBJECT (AEC_DISPREPAECDBDISPREPOPENINGSILLPLAN)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepOpeningSillPlan);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepMassGroupXSection
DWG_OBJECT (AEC_DISPREPMASSGROUPXSECTION)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepMassGroupXSection);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepRailingXSection
DWG_OBJECT (AEC_DISPREPRAILINGXSECTION)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepRailingXSection);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepStairXSection
DWG_OBJECT (AEC_DISPREPSTAIRXSECTION)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepStairXSection);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepWallXSection
DWG_OBJECT (AEC_DISPREPWALLXSECTION)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepWallXSection);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsMassElemPlanCommon
DWG_OBJECT (AEC_DISPROPSMASSELEMPLANCOMMON)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsMassElemPlanCommon);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsMassGroupPlanCommon
DWG_OBJECT (AEC_DISPROPSMASSGROUPPLANCOMMON)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsMassGroupPlanCommon);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsOpeningPlanCommon
DWG_OBJECT (AEC_DISPROPSOPENINGPLANCOMMON)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsOpeningPlanCommon);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsOpeningPlanCommonHatched
DWG_OBJECT (AEC_DISPROPSOPENINGPLANCOMMONHATCHED)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsOpeningPlanCommonHatched);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsOpeningSillPlan
DWG_OBJECT (AEC_DISPROPSOPENINGSILLPLAN)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsOpeningSillPlan);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsXSectionCmn
DWG_OBJECT (AEC_DISPROPSXSECTIONCOMMON)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsXSectionCmn);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsWallXSection
DWG_OBJECT (AEC_DISPROPSXSECTIONWALL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsWallXSection);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispProps
DWG_OBJECT (AEC_DISP_PROPS)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispProps);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispProps2dSection
DWG_OBJECT (AEC_DISP_PROPS_2D_SECTION)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispProps2dSection);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsArea
DWG_OBJECT (AEC_DISP_PROPS_AREA)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsArea);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsAreaGroup
DWG_OBJECT (AEC_DISP_PROPS_AREAGROUP)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsAreaGroup);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsAreaDecomposed
DWG_OBJECT (AEC_DISP_PROPS_AREA_DECOMPOSED)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsAreaDecomposed);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsCamera
DWG_OBJECT (AEC_DISP_PROPS_CAMERA)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsCamera);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsClipVol
DWG_OBJECT (AEC_DISP_PROPS_CLIP_VOLUME)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsClipVol);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsClipVolResSubDiv
DWG_OBJECT (AEC_DISP_PROPS_CLIP_VOLUME_RESULT)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsClipVolResSubDiv);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsDimGroup
DWG_OBJECT (AEC_DISP_PROPS_DIM)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsDimGroup);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsDisplayTheme
DWG_OBJECT (AEC_DISP_PROPS_DISPLAYTHEME)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsDisplayTheme);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsDoor
DWG_OBJECT (AEC_DISP_PROPS_DOOR)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsDoor);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsDoorNominal
DWG_OBJECT (AEC_DISP_PROPS_DOOR_NOMINAL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsDoorNominal);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_DISP_PROPS_DOOR_PLAN_100)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsDoorPlan100);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_DISP_PROPS_DOOR_PLAN_50)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsDoorPlan50);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsDoorPlanGer
DWG_OBJECT (AEC_DISP_PROPS_DOOR_PLAN_GER)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsDoorPlanGer);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsDoorThresholdPlan
DWG_OBJECT (AEC_DISP_PROPS_DOOR_THRESHOLD_PLAN)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsDoorThresholdPlan);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsDoorThresholdSymbolPlan
DWG_OBJECT (AEC_DISP_PROPS_DOOR_THRESHOLD_SYMBOL_PLAN)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsDoorThresholdSymbolPlan);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsEditInPlaceProfile
DWG_OBJECT (AEC_DISP_PROPS_EDITINPLACEPROFILE_MODEL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsEditInPlaceProfile);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsEnt
DWG_OBJECT (AEC_DISP_PROPS_ENT)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsEnt);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsEntRef
DWG_OBJECT (AEC_DISP_PROPS_ENT_REF)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsEntRef);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsGridAssemblyModel
DWG_OBJECT (AEC_DISP_PROPS_GRID_ASSEMBLY_MODEL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsGridAssemblyModel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsGridAssemblyPlan
DWG_OBJECT (AEC_DISP_PROPS_GRID_ASSEMBLY_PLAN)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsGridAssemblyPlan);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsLayoutCurve
DWG_OBJECT (AEC_DISP_PROPS_LAYOUT_CURVE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsLayoutCurve);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsLayoutGrid2d
DWG_OBJECT (AEC_DISP_PROPS_LAYOUT_GRID2D)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsLayoutGrid2d);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsLayoutGrid3d
DWG_OBJECT (AEC_DISP_PROPS_LAYOUT_GRID3D)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsLayoutGrid3d);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsMaskBlock
DWG_OBJECT (AEC_DISP_PROPS_MASKBLOCK)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsMaskBlock);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsMassElem
DWG_OBJECT (AEC_DISP_PROPS_MASS_ELEM_MODEL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsMassElem);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsMassGroup
DWG_OBJECT (AEC_DISP_PROPS_MASS_GROUP)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsMassGroup);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsMaterial
DWG_OBJECT (AEC_DISP_PROPS_MATERIAL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsMaterial);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsOpening
DWG_OBJECT (AEC_DISP_PROPS_OPENING)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsOpening);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsOpeningBase
DWG_OBJECT (AEC_DISP_PROPS_OPENINGBASE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsOpeningBase);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsPolygonModel
DWG_OBJECT (AEC_DISP_PROPS_POLYGON_MODEL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsPolygonModel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsPolygonTrueColour
DWG_OBJECT (AEC_DISP_PROPS_POLYGON_TRUECOLOUR)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsPolygonTrueColour);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsProfileBased
DWG_OBJECT (AEC_DISP_PROPS_PROFILEBASED)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsProfileBased);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsRailingModel
DWG_OBJECT (AEC_DISP_PROPS_RAILING_MODEL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsRailingModel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsRailingPlan
DWG_OBJECT (AEC_DISP_PROPS_RAILING_PLAN)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsRailingPlan);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsRoof
DWG_OBJECT (AEC_DISP_PROPS_ROOF)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsRoof);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsRoofSlab
DWG_OBJECT (AEC_DISP_PROPS_ROOFSLAB)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsRoofSlab);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsRoofSlabPlan
DWG_OBJECT (AEC_DISP_PROPS_ROOFSLAB_PLAN)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsRoofSlabPlan);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsScheduleTable
DWG_OBJECT (AEC_DISP_PROPS_SCHEDULE_TABLE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsScheduleTable);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsSlab
DWG_OBJECT (AEC_DISP_PROPS_SLAB)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsSlab);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsSlabPlan
DWG_OBJECT (AEC_DISP_PROPS_SLAB_PLAN)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsSlabPlan);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsSlice
DWG_OBJECT (AEC_DISP_PROPS_SLICE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsSlice);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsSpaceBoundary
DWG_OBJECT (AEC_DISP_PROPS_SPACE_BOUNDARY)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsSpaceBoundary);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsSpaceDecomposed
DWG_OBJECT (AEC_DISP_PROPS_SPACE_DECOMPOSED)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsSpaceDecomposed);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsSpaceModel
DWG_OBJECT (AEC_DISP_PROPS_SPACE_MODEL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsSpaceModel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsSpacePlan
DWG_OBJECT (AEC_DISP_PROPS_SPACE_PLAN)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsSpacePlan);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsStairModel
DWG_OBJECT (AEC_DISP_PROPS_STAIR_MODEL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsStairModel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsStairPlan
DWG_OBJECT (AEC_DISP_PROPS_STAIR_PLAN)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsStairPlan);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsStairPlanOverlapping
DWG_OBJECT (AEC_DISP_PROPS_STAIR_PLAN_OVERLAPPING)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsStairPlanOverlapping);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsWall
DWG_OBJECT (AEC_DISP_PROPS_WALL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsWall);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsWallGraph
DWG_OBJECT (AEC_DISP_PROPS_WALL_GRAPH)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsWallGraph);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsWallModel
DWG_OBJECT (AEC_DISP_PROPS_WALL_MODEL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsWallModel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsWallPlan
DWG_OBJECT (AEC_DISP_PROPS_WALL_PLAN)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsWallPlan);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsWallSchem
DWG_OBJECT (AEC_DISP_PROPS_WALL_SCHEM)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsWallSchem);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsWindow
DWG_OBJECT (AEC_DISP_PROPS_WINDOW)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsWindow);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsWindowAssemblySillPlan
DWG_OBJECT (AEC_DISP_PROPS_WINDOW_ASSEMBLY_SILL_PLAN)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsWindowAssemblySillPlan);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsWindowNominal
DWG_OBJECT (AEC_DISP_PROPS_WINDOW_NOMINAL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsWindowNominal);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_DISP_PROPS_WINDOW_PLAN_100)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsWindowPlan100);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_DISP_PROPS_WINDOW_PLAN_50)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsWindowPlan50);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsWindowSillPlan
DWG_OBJECT (AEC_DISP_PROPS_WINDOW_SILL_PLAN)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsWindowSillPlan);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsZone
DWG_OBJECT (AEC_DISP_PROPS_ZONE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsZone);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRep
DWG_OBJECT (AEC_DISP_REP)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRep);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRep2dSection
DWG_OBJECT (AEC_DISP_REP_2D_SECTION)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRep2dSection);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepAnchor
DWG_OBJECT (AEC_DISP_REP_ANCHOR)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepAnchor);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepAnchorBubToGrid
DWG_OBJECT (AEC_DISP_REP_ANCHOR_BUB_TO_GRID)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepAnchorBubToGrid);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepAnchorBubToGridMdl
DWG_OBJECT (AEC_DISP_REP_ANCHOR_BUB_TO_GRID_MODEL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepAnchorBubToGridMdl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepAnchorBubToGridRcp
DWG_OBJECT (AEC_DISP_REP_ANCHOR_BUB_TO_GRID_RCP)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepAnchorBubToGridRcp);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepAnchorEntToNode
DWG_OBJECT (AEC_DISP_REP_ANCHOR_ENT_TO_NODE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepAnchorEntToNode);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepAnchorExtendedTagToEnt
DWG_OBJECT (AEC_DISP_REP_ANCHOR_EXT_TAG_TO_ENT)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepAnchorExtendedTagToEnt);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepAnchorTagToEnt
DWG_OBJECT (AEC_DISP_REP_ANCHOR_TAG_TO_ENT)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepAnchorTagToEnt);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepArea
DWG_OBJECT (AEC_DISP_REP_AREA)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepArea);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepAreaGroup
DWG_OBJECT (AEC_DISP_REP_AREAGROUP)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepAreaGroup);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepAreaDecomposed
DWG_OBJECT (AEC_DISP_REP_AREA_DECOMPOSED)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepAreaDecomposed);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepBdgElevLineModel
DWG_OBJECT (AEC_DISP_REP_BDG_ELEVLINE_MODEL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepBdgElevLineModel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepBdgElevLinePlan
DWG_OBJECT (AEC_DISP_REP_BDG_ELEVLINE_PLAN)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepBdgElevLinePlan);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepBdgElevLineRcp
DWG_OBJECT (AEC_DISP_REP_BDG_ELEVLINE_RCP)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepBdgElevLineRcp);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepBdgSectionLineModel
DWG_OBJECT (AEC_DISP_REP_BDG_SECTIONLINE_MODEL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepBdgSectionLineModel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepBdgSectionLinePlan
DWG_OBJECT (AEC_DISP_REP_BDG_SECTIONLINE_PLAN)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepBdgSectionLinePlan);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepBdgSectionLineRcp
DWG_OBJECT (AEC_DISP_REP_BDG_SECTIONLINE_RCP)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepBdgSectionLineRcp);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepBdgSectionModel
DWG_OBJECT (AEC_DISP_REP_BDG_SECTION_MODEL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepBdgSectionModel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepBdgSectionSubDiv
DWG_OBJECT (AEC_DISP_REP_BDG_SECTION_SUBDIV)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepBdgSectionSubDiv);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepCamera
DWG_OBJECT (AEC_DISP_REP_CAMERA)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepCamera);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepCeilingGrid
DWG_OBJECT (AEC_DISP_REP_CEILING_GRID)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepCeilingGrid);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepCeilingGridModel
DWG_OBJECT (AEC_DISP_REP_CEILING_GRID_MODEL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepCeilingGridModel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepCeilingGridRcp
DWG_OBJECT (AEC_DISP_REP_CEILING_GRID_RCP)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepCeilingGridRcp);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepClipVol
DWG_OBJECT (AEC_DISP_REP_CLIP_VOLUME)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepClipVol);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepClipVolModel
DWG_OBJECT (AEC_DISP_REP_CLIP_VOLUME_MODEL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepClipVolModel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepClipVolPlan
DWG_OBJECT (AEC_DISP_REP_CLIP_VOLUME_PLAN)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepClipVolPlan);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepClipVolResult
DWG_OBJECT (AEC_DISP_REP_CLIP_VOLUME_RESULT)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepClipVolResult);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepClipVolResSubDiv
DWG_OBJECT (AEC_DISP_REP_CLIP_VOLUME_RESULT_SUBDIV)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepClipVolResSubDiv);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepColumnGrid
DWG_OBJECT (AEC_DISP_REP_COLUMN_GRID)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepColumnGrid);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepColumnGridModel
DWG_OBJECT (AEC_DISP_REP_COLUMN_GRID_MODEL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepColumnGridModel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepColumnGridRcp
DWG_OBJECT (AEC_DISP_REP_COLUMN_GRID_RCP)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepColumnGridRcp);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepConfig
DWG_OBJECT (AEC_DISP_REP_CONFIG)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepConfig);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepCurtainWallLayout
DWG_OBJECT (AEC_DISP_REP_CURTAIN_WALL_LAYOUT)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepCurtainWallLayout);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepCurtainWallLayoutModel
DWG_OBJECT (AEC_DISP_REP_CURTAIN_WALL_LAYOUT_MODEL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepCurtainWallLayoutModel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepCurtainWallLayoutPlan
DWG_OBJECT (AEC_DISP_REP_CURTAIN_WALL_LAYOUT_PLAN)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepCurtainWallLayoutPlan);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepCurtainWallUnit
DWG_OBJECT (AEC_DISP_REP_CURTAIN_WALL_UNIT)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepCurtainWallUnit);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepCurtainWallUnitModel
DWG_OBJECT (AEC_DISP_REP_CURTAIN_WALL_UNIT_MODEL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepCurtainWallUnitModel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepCurtainWallUnitPlan
DWG_OBJECT (AEC_DISP_REP_CURTAIN_WALL_UNIT_PLAN)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepCurtainWallUnitPlan);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepDisplayTheme
DWG_OBJECT (AEC_DISP_REP_DISPLAYTHEME)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepDisplayTheme);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepDoor
DWG_OBJECT (AEC_DISP_REP_DOOR)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepDoor);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepDoorElev
DWG_OBJECT (AEC_DISP_REP_DOOR_ELEV)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepDoorElev);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepDoorModel
DWG_OBJECT (AEC_DISP_REP_DOOR_MODEL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepDoorModel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepDoorNominal
DWG_OBJECT (AEC_DISP_REP_DOOR_NOMINAL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepDoorNominal);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepDoorPlan
DWG_OBJECT (AEC_DISP_REP_DOOR_PLAN)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepDoorPlan);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_DISP_REP_DOOR_PLAN_50)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepDoorPlan50);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepDoorPlanHekto
DWG_OBJECT (AEC_DISP_REP_DOOR_PLAN_HEKTO)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepDoorPlanHekto);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepDoorRcp
DWG_OBJECT (AEC_DISP_REP_DOOR_RCP)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepDoorRcp);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepDoorThresholdPlan
DWG_OBJECT (AEC_DISP_REP_DOOR_THRESHOLD_PLAN)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepDoorThresholdPlan);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepDoorThresholdSymbolPlan
DWG_OBJECT (AEC_DISP_REP_DOOR_THRESHOLD_SYMBOL_PLAN)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepDoorThresholdSymbolPlan);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepEditInPlaceProfile
DWG_OBJECT (AEC_DISP_REP_EDITINPLACEPROFILE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepEditInPlaceProfile);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepEntRef
DWG_OBJECT (AEC_DISP_REP_ENT_REF)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepEntRef);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepGridAssembly
DWG_OBJECT (AEC_DISP_REP_GRID_ASSEMBLY)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepGridAssembly);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepLayoutCurve
DWG_OBJECT (AEC_DISP_REP_LAYOUT_CURVE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepLayoutCurve);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepLayoutGrid2d
DWG_OBJECT (AEC_DISP_REP_LAYOUT_GRID2D)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepLayoutGrid2d);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepLayoutGrid3d
DWG_OBJECT (AEC_DISP_REP_LAYOUT_GRID3D)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepLayoutGrid3d);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepMaskBlockRef
DWG_OBJECT (AEC_DISP_REP_MASKBLOCK_REF)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepMaskBlockRef);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepMaskBlockRefRcp
DWG_OBJECT (AEC_DISP_REP_MASKBLOCK_REF_RCP)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepMaskBlockRefRcp);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepMassElem
DWG_OBJECT (AEC_DISP_REP_MASS_ELEM)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepMassElem);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepMassElemModel
DWG_OBJECT (AEC_DISP_REP_MASS_ELEM_MODEL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepMassElemModel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepMassElemRcp
DWG_OBJECT (AEC_DISP_REP_MASS_ELEM_RCP)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepMassElemRcp);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepMassElemSchem
DWG_OBJECT (AEC_DISP_REP_MASS_ELEM_SCHEM)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepMassElemSchem);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepMassGroup
DWG_OBJECT (AEC_DISP_REP_MASS_GROUP)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepMassGroup);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepMassGroupModel
DWG_OBJECT (AEC_DISP_REP_MASS_GROUP_MODEL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepMassGroupModel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepMassGroupPlan
DWG_OBJECT (AEC_DISP_REP_MASS_GROUP_PLAN)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepMassGroupPlan);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepMassGroupPlanRcp
DWG_OBJECT (AEC_DISP_REP_MASS_GROUP_RCP)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepMassGroupPlanRcp);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepMaterial
DWG_OBJECT (AEC_DISP_REP_MATERIAL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepMaterial);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepMvBlockRef
DWG_OBJECT (AEC_DISP_REP_MVBLOCK_REF)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepMvBlockRef);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepMvBlockRefModel
DWG_OBJECT (AEC_DISP_REP_MVBLOCK_REF_MODEL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepMvBlockRefModel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepMvBlockRefRcp
DWG_OBJECT (AEC_DISP_REP_MVBLOCK_REF_RCP)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepMvBlockRefRcp);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepOpening
DWG_OBJECT (AEC_DISP_REP_OPENING)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepOpening);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepOpeningBase
DWG_OBJECT (AEC_DISP_REP_OPENINGBASE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepOpeningBase);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepOpeningModel
DWG_OBJECT (AEC_DISP_REP_OPENING_MODEL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepOpeningModel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepPolygon
DWG_OBJECT (AEC_DISP_REP_POLYGON)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepPolygon);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepPolygonModel
DWG_OBJECT (AEC_DISP_REP_POLYGON_MODEL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepPolygonModel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepPolygonTrueColour
DWG_OBJECT (AEC_DISP_REP_POLYGON_TRUECOLOUR)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepPolygonTrueColour);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepProfileBased
DWG_OBJECT (AEC_DISP_REP_PROFILEBASED)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepProfileBased);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepRailing
DWG_OBJECT (AEC_DISP_REP_RAILING)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepRailing);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepRailingModel
DWG_OBJECT (AEC_DISP_REP_RAILING_MODEL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepRailingModel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepRailingPlan
DWG_OBJECT (AEC_DISP_REP_RAILING_PLAN)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepRailingPlan);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_DISP_REP_RAILING_PLAN_100)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepRailingPlan100);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_DISP_REP_RAILING_PLAN_50)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepRailingPlan50);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepRailingPlanCommon
DWG_OBJECT (AEC_DISP_REP_RAILING_PLAN_COMMON)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepRailingPlanCommon);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepRoof
DWG_OBJECT (AEC_DISP_REP_ROOF)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepRoof);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepRoofSlab
DWG_OBJECT (AEC_DISP_REP_ROOFSLAB)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepRoofSlab);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepRoofSlabModel
DWG_OBJECT (AEC_DISP_REP_ROOFSLAB_MODEL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepRoofSlabModel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepRoofSlabPlan
DWG_OBJECT (AEC_DISP_REP_ROOFSLAB_PLAN)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepRoofSlabPlan);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepRoofModel
DWG_OBJECT (AEC_DISP_REP_ROOF_MODEL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepRoofModel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepRoofPlan
DWG_OBJECT (AEC_DISP_REP_ROOF_PLAN)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepRoofPlan);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepRoofPlanRcp
DWG_OBJECT (AEC_DISP_REP_ROOF_RCP)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepRoofPlanRcp);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepScheduleTable
DWG_OBJECT (AEC_DISP_REP_SCHEDULE_TABLE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepScheduleTable);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepSet
DWG_OBJECT (AEC_DISP_REP_SET)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepSet);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepSlab
DWG_OBJECT (AEC_DISP_REP_SLAB)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepSlab);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepSlabModel
DWG_OBJECT (AEC_DISP_REP_SLAB_MODEL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepSlabModel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepSlabPlan
DWG_OBJECT (AEC_DISP_REP_SLAB_PLAN)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepSlabPlan);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepSlice
DWG_OBJECT (AEC_DISP_REP_SLICE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepSlice);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepSpace
DWG_OBJECT (AEC_DISP_REP_SPACE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepSpace);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepSpaceBoundary
DWG_OBJECT (AEC_DISP_REP_SPACE_BOUNDARY)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepSpaceBoundary);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepSpaceBoundaryDgrm
DWG_OBJECT (AEC_DISP_REP_SPACE_BOUNDARY_DIAGRAM)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepSpaceBoundaryDgrm);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepSpaceBoundaryModel
DWG_OBJECT (AEC_DISP_REP_SPACE_BOUNDARY_MODEL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepSpaceBoundaryModel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepSpaceBoundaryPlan
DWG_OBJECT (AEC_DISP_REP_SPACE_BOUNDARY_PLAN)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepSpaceBoundaryPlan);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepSpaceBoundarySketch
DWG_OBJECT (AEC_DISP_REP_SPACE_BOUNDARY_SCHEM)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepSpaceBoundarySketch);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepSpaceDecomposed
DWG_OBJECT (AEC_DISP_REP_SPACE_DECOMPOSED)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepSpaceDecomposed);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepSpaceModel
DWG_OBJECT (AEC_DISP_REP_SPACE_MODEL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepSpaceModel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepSpacePlan
DWG_OBJECT (AEC_DISP_REP_SPACE_PLAN)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepSpacePlan);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepSpaceRcp
DWG_OBJECT (AEC_DISP_REP_SPACE_RCP)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepSpaceRcp);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepSpaceVolume
DWG_OBJECT (AEC_DISP_REP_SPACE_VOLUME)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepSpaceVolume);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepStair
DWG_OBJECT (AEC_DISP_REP_STAIR)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepStair);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepStairModel
DWG_OBJECT (AEC_DISP_REP_STAIR_MODEL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepStairModel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepStairPlan
DWG_OBJECT (AEC_DISP_REP_STAIR_PLAN)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepStairPlan);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_DISP_REP_STAIR_PLAN_100)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepStairPlan100);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_DISP_REP_STAIR_PLAN_50)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepStairPlan50);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepStairPlanCommon
DWG_OBJECT (AEC_DISP_REP_STAIR_PLAN_COMMON)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepStairPlanCommon);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepStairPlanOverlapping
DWG_OBJECT (AEC_DISP_REP_STAIR_PLAN_OVERLAPPING)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepStairPlanOverlapping);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepStairRcp
DWG_OBJECT (AEC_DISP_REP_STAIR_RCP)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepStairRcp);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepWall
DWG_OBJECT (AEC_DISP_REP_WALL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepWall);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepWallGraph
DWG_OBJECT (AEC_DISP_REP_WALL_GRAPH)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepWallGraph);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepWallModel
DWG_OBJECT (AEC_DISP_REP_WALL_MODEL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepWallModel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepWallPlan
DWG_OBJECT (AEC_DISP_REP_WALL_PLAN)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepWallPlan);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepWallRcp
DWG_OBJECT (AEC_DISP_REP_WALL_RCP)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepWallRcp);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepWallSchem
DWG_OBJECT (AEC_DISP_REP_WALL_SCHEM)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepWallSchem);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepWindow
DWG_OBJECT (AEC_DISP_REP_WINDOW)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepWindow);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepWindowAssemblySillPlan
DWG_OBJECT (AEC_DISP_REP_WINDOWASSEMBLY_SILL_PLAN)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepWindowAssemblySillPlan);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepWindowAssembly
DWG_OBJECT (AEC_DISP_REP_WINDOW_ASSEMBLY)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepWindowAssembly);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepWindowAssemblyModel
DWG_OBJECT (AEC_DISP_REP_WINDOW_ASSEMBLY_MODEL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepWindowAssemblyModel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepWindowAssemblyPlan
DWG_OBJECT (AEC_DISP_REP_WINDOW_ASSEMBLY_PLAN)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepWindowAssemblyPlan);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepWindowElev
DWG_OBJECT (AEC_DISP_REP_WINDOW_ELEV)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepWindowElev);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepWindowModel
DWG_OBJECT (AEC_DISP_REP_WINDOW_MODEL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepWindowModel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepWindowNominal
DWG_OBJECT (AEC_DISP_REP_WINDOW_NOMINAL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepWindowNominal);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepWindowPlan
DWG_OBJECT (AEC_DISP_REP_WINDOW_PLAN)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepWindowPlan);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_DISP_REP_WINDOW_PLAN_100)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepWindowPlan100);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_DISP_REP_WINDOW_PLAN_50)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepWindowPlan50);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepWindowRcp
DWG_OBJECT (AEC_DISP_REP_WINDOW_RCP)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepWindowRcp);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepWindowSillPlan
DWG_OBJECT (AEC_DISP_REP_WINDOW_SILL_PLAN)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepWindowSillPlan);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepZone
DWG_OBJECT (AEC_DISP_REP_ZONE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepZone);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_DISP_ROPS_RAILING_PLAN_100)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsRailingPlan100);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_DISP_ROPS_RAILING_PLAN_50)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsRailingPlan50);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsRailingPlanCommon
DWG_OBJECT (AEC_DISP_ROPS_RAILING_PLAN_COMMON)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsRailingPlanCommon);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_DISP_ROPS_STAIR_PLAN_100)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsStairPlan100);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_DISP_ROPS_STAIR_PLAN_50)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsStairPlan50);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsStairPlanCommon
DWG_OBJECT (AEC_DISP_ROPS_STAIR_PLAN_COMMON)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsStairPlanCommon);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDoor
DWG_ENTITY (AEC_DOOR)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDoor);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbDoorStyle
DWG_OBJECT (AEC_DOOR_STYLE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDoorStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbEndcapStyle
DWG_OBJECT (AEC_ENDCAP_STYLE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbEndcapStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbEntity
DWG_ENTITY (AEC_ENTITY)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbEntity);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbEntRef
DWG_ENTITY (AEC_ENT_REF)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbEntRef);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbOpeningEndcapStyle
DWG_OBJECT (AEC_FRAME_DEF)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbOpeningEndcapStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbGeo
DWG_ENTITY (AEC_GEO)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbGeo);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbGridAssembly
DWG_ENTITY (AEC_GRID_ASSEMBLY)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbGridAssembly);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbGridAssemblyStyle
DWG_OBJECT (AEC_GRID_ASSEMBLY_STYLE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbGridAssemblyStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbLayerKeyStyle
DWG_OBJECT (AEC_LAYERKEY_STYLE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbLayerKeyStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbLayoutCurve
DWG_ENTITY (AEC_LAYOUT_CURVE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbLayoutCurve);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbLayoutGrid2d
DWG_ENTITY (AEC_LAYOUT_GRID2D)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbLayoutGrid2d);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbLayoutGrid3d
DWG_ENTITY (AEC_LAYOUT_GRID3D)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbLayoutGrid3d);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbLayoutTool
DWG_ENTITY (AEC_LAYOUT_TOOL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbLayoutTool);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbListDefinition
DWG_OBJECT (AEC_LIST_DEF)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbListDefinition);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbListItem
DWG_OBJECT (AEC_LIST_ITEM)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbListItem);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbMaskBlockDef
DWG_OBJECT (AEC_MASKBLOCK_DEF)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbMaskBlockDef);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbMaskBlockRef
DWG_ENTITY (AEC_MASKBLOCK_REF)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbMaskBlockRef);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbMassElem
DWG_ENTITY (AEC_MASS_ELEM)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbMassElem);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbMassElemStyle
DWG_OBJECT (AEC_MASS_ELEM_STYLE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbMassElemStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbMassGroup
DWG_ENTITY (AEC_MASS_GROUP)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbMassGroup);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbMaterialDef
DWG_OBJECT (AEC_MATERIAL_DEF)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbMaterialDef);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbMvBlockDef
DWG_OBJECT (AEC_MVBLOCK_DEF)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbMvBlockDef);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbMvBlockRef
DWG_ENTITY (AEC_MVBLOCK_REF)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbMvBlockRef);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbObject
DWG_OBJECT (AEC_OBJECT)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbObject);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbObjectGeometryVersionContainer
DWG_OBJECT (AEC_OBJECT_GEOMETRY_VERSION_CONTAINER)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbObjectGeometryVersionContainer);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbOpenFiller
DWG_ENTITY (AEC_OPENFILLER)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbOpenFiller);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbOpening
DWG_ENTITY (AEC_OPENING)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbOpening);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbOpeningBase
DWG_ENTITY (AEC_OPENINGBASE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbOpeningBase);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbPoint
DWG_ENTITY (AEC_POINT)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbPoint);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbPolygon
DWG_ENTITY (AEC_POLYGON)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbPolygon);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbPolygonStyle
DWG_OBJECT (AEC_POLYGON_STYLE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbPolygonStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbProfileDef
DWG_OBJECT (AEC_PROFILE_DEF)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbProfileDef);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbPropertySetDef
DWG_OBJECT (AEC_PROPERTY_SET_DEF)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbPropertySetDef);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbPropSetOverrideContainer
DWG_OBJECT (AEC_PROP_SET_OVERRIDE_CONTAINER)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbPropSetOverrideContainer);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbRailing
DWG_ENTITY (AEC_RAILING)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbRailing);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbRailingStyle
DWG_OBJECT (AEC_RAILING_STYLE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbRailingStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbRefDoc
DWG_OBJECT (AEC_REF_DOC)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbRefDoc);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbRoof
DWG_ENTITY (AEC_ROOF)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbRoof);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbRoofSlab
DWG_ENTITY (AEC_ROOFSLAB)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbRoofSlab);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbRoofSlabEdgeStyle
DWG_OBJECT (AEC_ROOFSLABEDGE_STYLE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbRoofSlabEdgeStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbRoofSlabStyle
DWG_OBJECT (AEC_ROOFSLAB_STYLE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbRoofSlabStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbScheduleDataFormat
DWG_OBJECT (AEC_SCHEDULE_DATA_FORMAT)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbScheduleDataFormat);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbScheduleTable
DWG_ENTITY (AEC_SCHEDULE_TABLE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbScheduleTable);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbScheduleTableStyle
DWG_OBJECT (AEC_SCHEDULE_TABLE_STYLE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbScheduleTableStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbSlab
DWG_ENTITY (AEC_SLAB)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbSlab);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbSlabBase
DWG_ENTITY (AEC_SLABBASE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbSlabBase);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbSlabEdgeStyle
DWG_OBJECT (AEC_SLABEDGE_STYLE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbSlabEdgeStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbSlabStyle
DWG_OBJECT (AEC_SLAB_STYLE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbSlabStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbSlice
DWG_ENTITY (AEC_SLICE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbSlice);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbSpace
DWG_ENTITY (AEC_SPACE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbSpace);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbSpaceBoundary
DWG_ENTITY (AEC_SPACE_BOUNDARY)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbSpaceBoundary);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbSpaceStyle
DWG_OBJECT (AEC_SPACE_STYLES)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbSpaceStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbStair
DWG_ENTITY (AEC_STAIR)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbStair);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbStairStyle
DWG_OBJECT (AEC_STAIR_STYLE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbStairStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbStairWinderStyle
DWG_OBJECT (AEC_STAIR_WINDER_STYLE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbStairWinderStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbStairWinderType
DWG_OBJECT (AEC_STAIR_WINDER_TYPE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbStairWinderType);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbStairWinderTypeBalanced
DWG_OBJECT (AEC_STAIR_WINDER_TYPE_BALANCED)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbStairWinderTypeBalanced);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbStairWinderTypeManual
DWG_OBJECT (AEC_STAIR_WINDER_TYPE_MANUAL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbStairWinderTypeManual);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbStairWinderTypeSinglePoint
DWG_OBJECT (AEC_STAIR_WINDER_TYPE_SINGLE_POINT)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbStairWinderTypeSinglePoint);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbStdSizeOpeningList
DWG_OBJECT (AEC_STDSIZE_OPENINGS)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbStdSizeOpeningList);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbTextNote
DWG_OBJECT (AEC_TEXT_NOTE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbTextNote);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbVars
DWG_OBJECT (AEC_VARS)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbVars);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbVarsArchBase
DWG_OBJECT (AEC_VARS_ARCHBASE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbVarsArchBase);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbVarsDwgSetup
DWG_OBJECT (AEC_VARS_DWG_SETUP)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbVarsDwgSetup);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbVarsMunich
DWG_OBJECT (AEC_VARS_MUNICH)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbVarsMunich);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecsDbVarsStructureBase
DWG_OBJECT (AEC_VARS_STRUCTUREBASE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECSDbVarsStructureBase);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbVolumeLayoutTool
DWG_ENTITY (AEC_VOLUME_LAYOUT_TOOL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbVolumeLayoutTool);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbWall
DWG_ENTITY (AEC_WALL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbWall);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbWallModStyle
DWG_OBJECT (AEC_WALLMOD_STYLE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbWallModStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbWallStyle
DWG_OBJECT (AEC_WALL_STYLE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbWallStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbWindow
DWG_ENTITY (AEC_WINDOW)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbWindow);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbWindowAssembly
DWG_ENTITY (AEC_WINDOW_ASSEMBLY)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbWindowAssembly);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbWindowAssemblyStyle
DWG_OBJECT (AEC_WINDOW_ASSEMBLY_STYLE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbWindowAssemblyStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbWindowStyle
DWG_OBJECT (AEC_WINDOW_STYLE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbWindowStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbZone
DWG_ENTITY (AEC_ZONE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbZone);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

#endif /* DEBUG_CLASSES || IS_FREE */
/* End of the AEC classes */
