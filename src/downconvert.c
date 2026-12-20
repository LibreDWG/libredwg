/*****************************************************************************/
/*  LibreDWG - free implementation of the DWG file format                    */
/*                                                                           */
/*  Copyright (C) 2009-2026 Free Software Foundation, Inc.                   */
/*                                                                           */
/*  This library is free software, licensed under the terms of the GNU       */
/*  General Public License as published by the Free Software Foundation,     */
/*  either version 3 of the License, or (at your option) any later version.  */
/*  You should have received a copy of the GNU General Public License        */
/*  along with this program.  If not, see <http://www.gnu.org/licenses/>.    */
/*****************************************************************************/

/*
 * downconvert.c: DWG version conversion helpers shared by the DWG encoder
 * and the DXF/DXFB writers, which need some of them even in --disable-write
 * builds.
 */

#include "config.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#include "common.h"
#include "bits.h"
#include "dwg.h"
#include "encode.h"
#include "classes.h"
#include "dynapi.h"
#include "free.h"
#include "decode.h"
#include "hash.h"
#include "geom.h"

#define DWG_LOGLEVEL loglevel
#include "logging.h"

// Internal table lookup from dwg.c.
BITCODE_H
dwg_find_tablehandle_silent (Dwg_Data *restrict dwg, const char *restrict name,
                             const char *restrict table);

// Internal add API used while constructing conversion metadata.
void dwg_set_handle_size (Dwg_Handle *restrict hdl);
Dwg_Object_APPID *dwg_add_APPID (Dwg_Data *restrict dwg,
                                 const char *restrict name);
BITCODE_RLL dwg_obj_generic_handlevalue (void *_obj);
Dwg_Object_BLOCK_HEADER *dwg_add_BLOCK_HEADER (Dwg_Data *restrict dwg,
                                               const char *restrict name);
Dwg_Entity_BLOCK *dwg_add_BLOCK (Dwg_Object_BLOCK_HEADER *restrict hdr,
                                 const char *restrict name);
Dwg_Entity_ENDBLK *dwg_add_ENDBLK (Dwg_Object_BLOCK_HEADER *restrict hdr);
int dwg_insert_entity (Dwg_Object_BLOCK_HEADER *restrict hdr,
                       Dwg_Object *restrict obj);

/* Restore the linked list used by R13-R2000 after moving owned entities. */
static int
repeat_relink_block (Dwg_Data *restrict dwg,
                     Dwg_Object_BLOCK_HEADER *restrict hdr)
{
  BITCODE_BL i;
  hdr->first_entity = hdr->last_entity = NULL;
  for (i = 0; i < hdr->num_owned; i++)
    {
      Dwg_Object_Ref *ref = hdr->entities[i];
      Dwg_Object *obj = ref ? dwg_ref_object (dwg, ref) : NULL;
      BITCODE_RLL prev
          = i && hdr->entities[i - 1] ? hdr->entities[i - 1]->absolute_ref : 0;
      BITCODE_RLL next = i + 1 < hdr->num_owned && hdr->entities[i + 1]
                             ? hdr->entities[i + 1]->absolute_ref
                             : 0;
      if (!obj || obj->supertype != DWG_SUPERTYPE_ENTITY || !obj->tio.entity)
        return DWG_ERR_INVALIDHANDLE;
      if (!i)
        hdr->first_entity
            = dwg_add_handleref (dwg, 4, ref->absolute_ref, NULL);
      if (i + 1 == hdr->num_owned)
        hdr->last_entity = dwg_add_handleref (dwg, 4, ref->absolute_ref, NULL);
      obj->tio.entity->prev_entity = dwg_add_handleref (dwg, 4, prev, obj);
      obj->tio.entity->next_entity = dwg_add_handleref (dwg, 4, next, obj);
      obj->tio.entity->nolinks = 0;
    }
  return 0;
}

/* Turn legacy REPEAT spans into arrayed block inserts.  Nested spans are
   converted inside out; their inserts then become members of the outer block.
 */
int
upgrade_REPEAT (Dwg_Data *restrict dwg, Bit_Chain *restrict dat,
                bool *restrict converted)
{
  typedef struct
  {
    BITCODE_BL first, last;
  } Repeat_Span;
  Repeat_Span *spans;
  BITCODE_BL *stack, depth = 0, count = 0, repeats = 0, i, n;
  int error = 0;
  *converted = false;

  if (dat->from_version >= R_13b1)
    return 0;
  n = dwg->num_objects;
  for (i = 0; i < n; i++)
    {
      Dwg_Object *obj = &dwg->object[i];
      if (obj->supertype != DWG_SUPERTYPE_ENTITY || !obj->tio.entity)
        continue;
      if (obj->fixedtype == DWG_TYPE_REPEAT)
        repeats++;
      else if (obj->fixedtype == DWG_TYPE_INSERT
               || obj->fixedtype == DWG_TYPE_MINSERT)
        *converted = true;
    }
  if (!repeats)
    return 0;
  *converted = true;
  spans = (Repeat_Span *)calloc (repeats, sizeof (*spans));
  stack = (BITCODE_BL *)calloc (repeats, sizeof (*stack));
  if (!spans || !stack)
    {
      free (spans);
      free (stack);
      return DWG_ERR_OUTOFMEM;
    }
  for (i = 0; i < n; i++)
    {
      Dwg_Object *obj = &dwg->object[i];
      if (obj->supertype != DWG_SUPERTYPE_ENTITY || !obj->tio.entity)
        continue;
      /* JSON/DXF imports of pre-R13 files carry no entity handles, but the
         block ownership lists below are keyed by handle. */
      if (!obj->handle.value)
        {
          obj->handle.value = dwg_next_handseed (dwg);
          dwg_add_handle (&obj->handle, 0, obj->handle.value, obj);
        }
      if (obj->fixedtype == DWG_TYPE_REPEAT)
        stack[depth++] = i;
      else if (obj->fixedtype == DWG_TYPE_ENDREP)
        {
          if (!depth)
            {
              LOG_ERROR ("ENDREP without REPEAT");
              error = DWG_ERR_INVALIDDWG;
              goto done;
            }
          spans[count].first = stack[--depth];
          spans[count++].last = i;
        }
    }
  if (depth)
    {
      LOG_ERROR ("REPEAT without ENDREP");
      error = DWG_ERR_INVALIDDWG;
      goto done;
    }
  /* R1.x DXF output has no BLOCKS section. R2.10 supports arrayed INSERT. */
  if (dat->version < R_2_20b)
    {
      LOG_WARN ("Upgrading DXF to R2.10 to preserve REPEAT arrays");
      dat->version = dwg->header.version = R_2_10;
    }
  for (i = 0; i < count; i++)
    {
      BITCODE_BL first = spans[i].first, last = spans[i].last, j, out;
      Dwg_Object *repeat = &dwg->object[first];
      Dwg_Object *end = &dwg->object[last];
      Dwg_Entity_ENDREP values;
      Dwg_Object *owner;
      Dwg_Object_BLOCK_HEADER *oldhdr, *newhdr;
      Dwg_Object_Entity *ent;
      BITCODE_RLL owner_handle, block_handle;
      char name[32];
      unsigned serial = first;
      int err;
      void *insert;
      char *insert_name, *insert_dxfname;
      BITCODE_H blockref;

      if (!repeat->tio.entity || !end->tio.entity
          || !end->tio.entity->tio.ENDREP)
        {
          error = DWG_ERR_INVALIDDWG;
          goto done;
        }
      values = *end->tio.entity->tio.ENDREP;
      ent = repeat->tio.entity;
      owner_handle = ent->ownerhandle ? ent->ownerhandle->absolute_ref : 0;
      owner = owner_handle ? dwg_resolve_handle (dwg, owner_handle)
                           : dwg_model_space_object (dwg);
      if (!owner || owner->fixedtype != DWG_TYPE_BLOCK_HEADER
          || !owner->tio.object || !owner->tio.object->tio.BLOCK_HEADER)
        {
          error = DWG_ERR_INVALIDDWG;
          goto done;
        }
      oldhdr = owner->tio.object->tio.BLOCK_HEADER;
      owner_handle = owner->handle.value;
      if (end->tio.entity->ownerhandle
          && end->tio.entity->ownerhandle->absolute_ref
          && end->tio.entity->ownerhandle->absolute_ref != owner_handle)
        {
          error = DWG_ERR_INVALIDDWG;
          goto done;
        }
      do
        snprintf (name, sizeof (name), "*U%u", serial++);
      while (dwg_find_tablehandle_silent (dwg, name, "BLOCK"));
      newhdr = dwg_add_BLOCK_HEADER (dwg, name);
      if (!newhdr)
        {
          error = DWG_ERR_OUTOFMEM;
          goto done;
        }
      newhdr->anonymous = 1;
      newhdr->flag |= 1;
      {
        Dwg_Object *ctrl = dwg_get_first_object (dwg, DWG_TYPE_BLOCK_CONTROL);
        if (ctrl && ctrl->tio.object && ctrl->tio.object->tio.BLOCK_CONTROL)
          dwg->block_control = *ctrl->tio.object->tio.BLOCK_CONTROL;
      }
      block_handle = dwg_obj_generic_handlevalue (newhdr);
      if (!block_handle || !dwg_add_BLOCK (newhdr, name))
        {
          error = DWG_ERR_OUTOFMEM;
          goto done;
        }
      /* dwg_add_BLOCK may have moved dwg->object. */
      for (j = first + 1; j < last; j++)
        {
          Dwg_Object *child = &dwg->object[j];
          Dwg_Object_Ref *ref;
          if (child->supertype != DWG_SUPERTYPE_ENTITY || !child->tio.entity
              || child->type == DWG_TYPE_FREED
              || child->fixedtype == DWG_TYPE_JUMP
              || dwg_obj_is_subentity (child))
            continue;
          ref = child->tio.entity->ownerhandle;
          if (ref && ref->absolute_ref && ref->absolute_ref != owner_handle)
            continue;
          child->tio.entity->entmode = 0;
          if (dwg_insert_entity (newhdr, child))
            {
              error = DWG_ERR_INVALIDDWG;
              goto done;
            }
        }
      if (!dwg_add_ENDBLK (newhdr))
        {
          error = DWG_ERR_OUTOFMEM;
          goto done;
        }
      /* INSERT and MINSERT may have the same size, so allocate the larger. */
      insert
          = calloc (1, sizeof (Dwg_Entity_MINSERT) > sizeof (Dwg_Entity_INSERT)
                           ? sizeof (Dwg_Entity_MINSERT)
                           : sizeof (Dwg_Entity_INSERT));
      insert_name
          = dat->version < R_13b1 ? (char *)"INSERT" : (char *)"MINSERT";
      if (dwg->opts & DWG_OPTS_INJSON)
        insert_name = strdup (insert_name);
      insert_dxfname
          = (dwg->opts & DWG_OPTS_IN) ? strdup ("INSERT") : (char *)"INSERT";
      blockref = dwg_add_handleref (dwg, 5, block_handle, NULL);
      if (!insert || !insert_name || !insert_dxfname || !blockref)
        {
          free (insert);
          if (dwg->opts & DWG_OPTS_INJSON)
            free (insert_name);
          if (dwg->opts & DWG_OPTS_IN)
            free (insert_dxfname);
          error = DWG_ERR_OUTOFMEM;
          goto done;
        }
      repeat = &dwg->object[first];
      ent = repeat->tio.entity;
      if (dwg->opts & DWG_OPTS_IN)
        free (repeat->dxfname);
      if (dwg->opts & DWG_OPTS_INJSON)
        free (repeat->name);
      free (ent->tio.REPEAT);
      repeat->name = insert_name;
      repeat->dxfname = insert_dxfname;
      if (dat->version < R_13b1)
        {
          Dwg_Entity_INSERT *ins = (Dwg_Entity_INSERT *)insert;
          ent->tio.INSERT = ins;
          ins->parent = ent;
          ins->scale.x = ins->scale.y = ins->scale.z = 1.0;
          ins->extrusion.z = 1.0;
          ins->num_cols = values.numcols;
          ins->num_rows = values.numrows;
          ins->col_spacing = values.colspacing;
          ins->row_spacing = values.rowspacing;
          ins->block_header = blockref;
          ent->opts_r11 = 16 | 32 | 64 | 128;
          repeat->type = DWG_TYPE_INSERT_r11;
          repeat->fixedtype = DWG_TYPE_INSERT;
        }
      else
        {
          Dwg_Entity_MINSERT *ins = (Dwg_Entity_MINSERT *)insert;
          ent->tio.MINSERT = ins;
          ins->parent = ent;
          ins->scale.x = ins->scale.y = ins->scale.z = 1.0;
          ins->extrusion.z = 1.0;
          ins->num_cols = values.numcols;
          ins->num_rows = values.numrows;
          ins->col_spacing = values.colspacing;
          ins->row_spacing = values.rowspacing;
          ins->block_header = blockref;
          repeat->type = repeat->fixedtype = DWG_TYPE_MINSERT;
        }
      /* Keep the INSERT in the original owner but remove its body and ENDREP.
       */
      for (j = out = 0; j < oldhdr->num_owned; j++)
        {
          Dwg_Object_Ref *ref = oldhdr->entities[j];
          Dwg_Object *o = ref ? dwg_ref_object (dwg, ref) : NULL;
          if (o
              && (o->index == last
                  || (o->index > first && o->index < last && o->tio.entity
                      && o->tio.entity->ownerhandle
                      && o->tio.entity->ownerhandle->absolute_ref
                             == block_handle)))
            continue;
          oldhdr->entities[out++] = ref;
        }
      oldhdr->num_owned = out;
      err = repeat_relink_block (dwg, oldhdr);
      err |= repeat_relink_block (dwg, newhdr);
      if (err)
        {
          error = DWG_ERR_INVALIDDWG;
          goto done;
        }
      end = &dwg->object[last];
      {
        Dwg_Version_Type version = dwg->header.version;
        dwg->header.version = dat->from_version;
        dwg_free_object (end);
        dwg->header.version = version;
      }
      dwg_resolve_objectrefs_silent (dwg);
    }
done:
  free (spans);
  free (stack);
  return error;
}

// The displayed text of a table cell value (20.4.99). Strings are stored as
// UTF-16LE bytes in data_date (data_size includes the terminating NUL),
// numbers use the formatted value_string, or are printed plain.
static BITCODE_T
table_value_text (const Dwg_TABLE_value *restrict value)
{
  if ((value->data_type == 4 || value->data_type == 512) && value->data_date
      && value->data_size >= 2)
    {
      const unsigned char *b = (const unsigned char *)value->data_date;
      size_t n = value->data_size / 2;
      BITCODE_RS *tu = (BITCODE_RS *)calloc (n + 1, sizeof (BITCODE_RS));
      BITCODE_T s;
      if (!tu)
        return NULL;
      for (size_t i = 0; i < n; i++)
        tu[i] = (BITCODE_RS)(b[2 * i] | (b[2 * i + 1] << 8));
      s = bit_TU_to_T ((BITCODE_TU)tu);
      free (tu);
      return s;
    }
  if (!bit_empty_T (value->value_string))
    return bit_dup_T (value->value_string);
  if (value->data_type == 1 || value->data_type == 2)
    {
      char buf[48];
      if (value->data_type == 1)
        snprintf (buf, sizeof (buf), "%u", (unsigned)value->data_long);
      else
        snprintf (buf, sizeof (buf), "%g", value->data_double);
      return bit_utf8_to_T (buf);
    }
  return NULL;
}

// R2007+ also needs the text as value, as AutoCAD writes it: format flags 6,
// type string with UTF-16LE data, and the same string as value string.
static void
table_cell_string_value (Dwg_TABLE_Cell *restrict cell)
{
  BITCODE_TU tu;
  unsigned char *b;
  size_t n = 0;
  if (!cell->text_value)
    return;
  tu = bit_T_to_TU (cell->text_value);
  while (tu && tu[n])
    n++;
  if (!n)
    {
      free (tu);
      return;
    }
  b = (unsigned char *)calloc (n * 2 + 2, 1);
  if (b)
    {
      for (size_t i = 0; i < n; i++)
        {
          b[2 * i] = tu[i] & 0xff;
          b[2 * i + 1] = tu[i] >> 8;
        }
      cell->value.data_date = (BITCODE_TF)b;
      cell->value.data_size = (BITCODE_BL)(n * 2 + 2);
      cell->value.format_flags = 6;
      cell->value.data_type = 4;
      cell->value.value_string = bit_dup_T (cell->text_value);
    }
  free (tu);
}

// Project the overridden rotation and text height of a R2010+ content
// format onto a pre-R2010 cell. An explicit rotation of 0 overrides too.
static void
table_cell_apply_format (Dwg_TABLE_Cell *restrict cell,
                         const Dwg_ContentFormat *restrict cf,
                         const BITCODE_BL flags)
{
  if (flags & 0x4)
    cell->rotation = cf->rotation;
  if ((flags & 0x80) && cf->text_height > 0.0)
    {
      cell->text_height = cf->text_height;
      cell->cell_flag_override |= 0x20;
      cell->additional_data_flag = 1;
    }
}

// from >2010 to 2000: build the pre-R2010 ACAD_TABLE fields from the
// R2010+ TABLECONTENT (LinkedTableData).  Column widths, row heights, the
// cell text (or block, with its attribute texts) of the first content of
// each cell, and merged cells are kept. Cell styles, formats, borders and
// additional contents are lost.
void
downconvert_TABLE (Dwg_Object *restrict obj)
{
  Dwg_Entity_TABLE *_obj;
  Dwg_LinkedTableData *tdata;
  Dwg_FormattedTableData *fdata;
  unsigned long idx;
  if (!obj || obj->fixedtype != DWG_TYPE_TABLE || !obj->tio.entity
      || !obj->tio.entity->tio.TABLE)
    {
      LOG_ERROR ("Invalid type %u for downconvert_TABLE",
                 obj ? obj->fixedtype : 0);
      return;
    }
  _obj = obj->tio.entity->tio.TABLE;
  tdata = &_obj->tdata;
  fdata = &_obj->fdata;
  // already pre-R2010 content, e.g. read from DXF
  if (_obj->cells || _obj->col_widths || _obj->row_heights)
    return;
  if (!tdata->num_cols || !tdata->num_rows || !tdata->cols || !tdata->rows
      || tdata->num_cols > 5000 || tdata->num_rows > 5000)
    {
      LOG_WARN ("downconvert_TABLE: no table content to downconvert");
      return;
    }
  // The old layout needs all rows * cols cells. Allocate them only when the
  // rows really have that many, or the product is small: a few bytes per
  // row and column must not expand to millions of cells.
  {
    unsigned long present = 0;
    for (BITCODE_BL r = 0; r < tdata->num_rows; r++)
      if (tdata->rows[r].cells)
        present += tdata->rows[r].num_cells < tdata->num_cols
                       ? tdata->rows[r].num_cells
                       : tdata->num_cols;
    idx = (unsigned long)tdata->num_cols * tdata->num_rows;
    if (idx > 0x10000 && present < idx)
      {
        LOG_ERROR ("downconvert_TABLE: only %lu of %lu cells", present, idx);
        return;
      }
  }
  LOG_WARN ("Downconverting TABLE with losing information");
  _obj->num_cols = tdata->num_cols;
  _obj->num_rows = tdata->num_rows;
  _obj->num_cells = (unsigned long)tdata->num_cols * tdata->num_rows;
  _obj->col_widths
      = (BITCODE_BD *)calloc (tdata->num_cols, sizeof (BITCODE_BD));
  _obj->row_heights
      = (BITCODE_BD *)calloc (tdata->num_rows, sizeof (BITCODE_BD));
  _obj->cells
      = (Dwg_TABLE_Cell *)calloc (_obj->num_cells, sizeof (Dwg_TABLE_Cell));
  if (!_obj->col_widths || !_obj->row_heights || !_obj->cells)
    {
      LOG_ERROR ("Out of memory");
      free (_obj->col_widths);
      free (_obj->row_heights);
      free (_obj->cells);
      _obj->col_widths = NULL;
      _obj->row_heights = NULL;
      _obj->cells = NULL;
      _obj->num_cols = _obj->num_rows = 0;
      _obj->num_cells = 0;
      return;
    }
  for (BITCODE_BL c = 0; c < tdata->num_cols; c++)
    _obj->col_widths[c] = tdata->cols[c].width;
  for (BITCODE_BL r = 0; r < tdata->num_rows; r++)
    _obj->row_heights[r] = tdata->rows[r].height;
  for (idx = 0; idx < _obj->num_cells; idx++)
    {
      Dwg_TABLE_Cell *cell = &_obj->cells[idx];
      cell->parent = _obj;
      cell->type = 1; /* text cell */
      cell->merged_width_flag = 1;
      cell->merged_height_flag = 1;
    }
  for (BITCODE_BL r = 0; r < tdata->num_rows; r++)
    {
      Dwg_TableRow *row = &tdata->rows[r];
      BITCODE_BL ncols = row->num_cells < tdata->num_cols ? row->num_cells
                                                          : tdata->num_cols;
      for (BITCODE_BL c = 0; row->cells && c < ncols; c++)
        {
          Dwg_TableCell *tc = &row->cells[c];
          Dwg_TABLE_Cell *cell
              = &_obj->cells[(unsigned long)r * tdata->num_cols + c];
          Dwg_TableCellContent *cc;
          // the cell format first, then the explicit content overrides.
          // AcCellProperty bits: 0x4 rotation, 0x80 text height
          table_cell_apply_format (
              cell, &tc->cellstyle.content_format,
              tc->cellstyle.property_override_flags
                  | tc->cellstyle.content_format.property_override_flags);
          if (!tc->cell_contents || !tc->num_cell_contents)
            continue;
          cc = &tc->cell_contents[0];
          table_cell_apply_format (cell, &cc->content_format,
                                   cc->content_format.property_override_flags);
          if (cc->type == 4 /* Block */)
            {
              cell->type = 2;
              cell->block_handle = cc->handle;
              cell->block_scale = 1.0;
              if ((cc->content_format.property_override_flags & 0x8)
                  && cc->content_format.block_scale != 0.0)
                cell->block_scale = cc->content_format.block_scale;
              if (cc->attrs && cc->num_attrs && cc->num_attrs < 1000)
                {
                  cell->attr_defs = (Dwg_TABLE_AttrDef *)calloc (
                      cc->num_attrs, sizeof (Dwg_TABLE_AttrDef));
                  if (cell->attr_defs)
                    {
                      cell->additional_data_flag = 1;
                      cell->num_attr_defs = cc->num_attrs;
                      for (BITCODE_BL i = 0; i < cc->num_attrs; i++)
                        {
                          Dwg_TABLE_AttrDef *ad = &cell->attr_defs[i];
                          ad->parent = cell;
                          ad->attdef = cc->attrs[i].attdef;
                          ad->index = (BITCODE_BS)cc->attrs[i].index;
                          ad->text = bit_dup_T (cc->attrs[i].value);
                        }
                    }
                }
            }
          else
            {
              cell->text_value = table_value_text (&cc->value);
              table_cell_string_value (cell);
            }
        }
    }
  // Merged regions: the top left cell has the extent, covered cells are
  // marked as merged.
  for (BITCODE_BL i = 0; fdata->merged_cells && i < fdata->num_merged_cells;
       i++)
    {
      Dwg_FormattedTableMerged *m = &fdata->merged_cells[i];
      if (m->top_row > m->bottom_row || m->left_col > m->right_col
          || m->bottom_row >= tdata->num_rows
          || m->right_col >= tdata->num_cols)
        continue;
      for (BITCODE_BL r = m->top_row; r <= m->bottom_row; r++)
        for (BITCODE_BL c = m->left_col; c <= m->right_col; c++)
          _obj->cells[(unsigned long)r * tdata->num_cols + c].is_merged_value
              = 1;
      idx = (unsigned long)m->top_row * tdata->num_cols + m->left_col;
      _obj->cells[idx].is_merged_value = 0;
      _obj->cells[idx].merged_width_flag = m->right_col - m->left_col + 1;
      _obj->cells[idx].merged_height_flag = m->bottom_row - m->top_row + 1;
    }
  // horizontal direction from the rotation, 0x06: has block, 0x10: down
  if (_obj->horiz_direction.x == 0.0 && _obj->horiz_direction.y == 0.0
      && _obj->horiz_direction.z == 0.0)
    {
      _obj->horiz_direction.x = cos (_obj->rotation);
      _obj->horiz_direction.y = sin (_obj->rotation);
    }
  if (!_obj->flag_for_table_value)
    _obj->flag_for_table_value = 0x16;
  return;
}

/* The names of the upconverted cell styles are static strings, layout
   compatible to a Dwg_String. They are never freed, see
   free_TABLESTYLE_upconverted. */
#define STATIC_T(var, text)                                                   \
  static struct                                                               \
  {                                                                           \
    BITCODE_RL len;                                                           \
    BITCODE_RS codepage;                                                      \
    BITCODE_RC width;                                                         \
    BITCODE_RC _padding;                                                      \
    char str[sizeof (text)];                                                  \
  } var = { sizeof (text) - 1, CP_UTF8, 1, 0, text }
STATIC_T (cellstyle_name_table, "Table");
STATIC_T (cellstyle_name_title, "_TITLE");
STATIC_T (cellstyle_name_header, "_HEADER");
STATIC_T (cellstyle_name_data, "_DATA");
#undef STATIC_T

// The names set by upconvert_TABLESTYLE are static, and must not be freed.
bool
dwg_tablestyle_static_name (const void *restrict name)
{
  return name == (const void *)&cellstyle_name_table
         || name == (const void *)&cellstyle_name_title
         || name == (const void *)&cellstyle_name_header
         || name == (const void *)&cellstyle_name_data;
}

// The cell style borders by edge flags 1: top, 2: right, 4: bottom, 8: left,
// 0x10: inside vertical, 0x20: inside horizontal. The pre-R2010 rowstyle
// borders are: top, horizontal inside, bottom, left, vertical inside, right.
static const BITCODE_BL tablestyle_border_edge[6] = { 1, 0x20, 4, 8, 0x10, 2 };

// A color without its strings and handle, so that it needs no extra free.
static void
tablestyle_copy_color (Dwg_Color *restrict dest, const Dwg_Color *restrict src)
{
  *dest = *src;
  dest->name = NULL;
  dest->book_name = NULL;
  dest->handle = NULL;
}

static void
tablestyle_set_color (Dwg_Color *restrict c, const BITCODE_BSd index,
                      const BITCODE_BL rgb)
{
  memset (c, 0, sizeof (Dwg_Color));
  c->index = index;
  c->rgb = rgb;
  c->method = (Dwg_Color_Method)(rgb >> 24);
}

// The owner of a handle ref frees non-global ones, so do not share these.
static BITCODE_H
tablestyle_copy_ref (const BITCODE_H ref)
{
  if (!ref || ref->handleref.is_global)
    return ref;
  return dwg_add_handleref_free (ref->handleref.code, ref->absolute_ref);
}

static Dwg_TABLESTYLE_cellstyle *
tablestyle_find_cellstyle (const Dwg_Object_TABLESTYLE *restrict _obj,
                           const BITCODE_BL id)
{
  for (BITCODE_BL i = 0; _obj->cellstyles && i < _obj->num_cellstyles; i++)
    if (_obj->cellstyles[i].id == id)
      return &_obj->cellstyles[i];
  return NULL;
}

// the six borders of a rowstyle by index: top, horizontal inside, bottom,
// left, vertical inside, right
static Dwg_TABLESTYLE_border *
rowstyle_border (Dwg_TABLESTYLE_rowstyle *restrict rs, const unsigned i)
{
  switch (i)
    {
    case 0:
      return &rs->top_border;
    case 1:
      return &rs->hor_border;
    case 2:
      return &rs->bot_border;
    case 3:
      return &rs->left_border;
    case 4:
      return &rs->vert_border;
    default:
      return &rs->right_border;
    }
}

static void
rowstyle_from_cellstyle (Dwg_TABLESTYLE_rowstyle *restrict rs,
                         const Dwg_CellStyle *restrict cs)
{
  const Dwg_ContentFormat *cf = &cs->content_format;
  rs->text_style = tablestyle_copy_ref (cf->text_style);
  rs->text_height = cf->text_height;
  rs->text_alignment = cf->cell_alignment;
  tablestyle_copy_color (&rs->text_color, &cf->content_color);
  // no background: AutoCAD writes an indexed white as fill color
  rs->has_bgcolor = cs->bg_color.rgb && (cs->bg_color.rgb >> 24) != 0xc8;
  if (rs->has_bgcolor)
    tablestyle_copy_color (&rs->fill_color, &cs->bg_color);
  else
    tablestyle_set_color (&rs->fill_color, 256, 0xc3000007);
  rs->data_type = cf->value_data_type;
  rs->unit_type = cf->value_unit_type;
  // the r2007 spec writes the format string, an empty one when missing
  rs->format_string = bit_new_T (0, CP_UTF16);
  for (unsigned i = 0; i < 6; i++)
    {
      Dwg_TABLESTYLE_border *b = rowstyle_border (rs, i);
      b->parent = rs;
      b->linewt = -2; // ByBlock
      b->visible = 1;
      tablestyle_set_color (&b->color, 0, 0xc1000000);
    }
  for (BITCODE_BL j = 0; cs->borders && j < cs->num_borders; j++)
    for (unsigned i = 0; i < 6; i++)
      if (cs->borders[j].index_mask == tablestyle_border_edge[i])
        {
          Dwg_TABLESTYLE_border *b = rowstyle_border (rs, i);
          b->linewt = cs->borders[j].linewt;
          b->visible = cs->borders[j].visible ? 0 : 1;
          tablestyle_copy_color (&b->color, &cs->borders[j].color);
        }
}

// from >2007 to 2000: the three cell styles (title, header, data) become the
// rowstyles 0: data, 1: title, 2: header, the margins come from the table
// cell style. Custom cell styles, content formats and borders with line type
// or double lines are lost.
void
downconvert_TABLESTYLE (Dwg_Object *restrict obj)
{
  Dwg_Object_TABLESTYLE *_obj
      = obj && obj->tio.object ? obj->tio.object->tio.TABLESTYLE : NULL;
  const Dwg_CellStyle *data, *title, *header;
  Dwg_TABLESTYLE_cellstyle *cs;
  if (!obj || obj->fixedtype != DWG_TYPE_TABLESTYLE || !_obj)
    {
      LOG_ERROR ("Invalid type %u for downconvert_TABLESTYLE",
                 obj ? obj->fixedtype : 0);
      return;
    }
  // already pre-R2010 content, e.g. read from DXF: no cell styles
  if (!_obj->cellstyles || !_obj->num_cellstyles)
    return;
  LOG_WARN ("Downconverting TABLESTYLE with loosing information");
  // The pre-R2010 format has only the 3 row styles. Without the standard
  // data style, the first custom cell style is the closest. The other custom
  // cell styles are lost.
  if (!(cs = tablestyle_find_cellstyle (_obj, 3)))
    for (BITCODE_BL i = 0; i < _obj->num_cellstyles; i++)
      if (_obj->cellstyles[i].id > 3)
        {
          cs = &_obj->cellstyles[i];
          break;
        }
  for (BITCODE_BL i = 0; i < _obj->num_cellstyles; i++)
    if (_obj->cellstyles[i].id > 3 && &_obj->cellstyles[i] != cs)
      LOG_WARN ("Dropping custom TABLESTYLE cell style %u",
                _obj->cellstyles[i].id);
  data = cs ? &cs->cellstyle : &_obj->sty.cellstyle;
  title = (cs = tablestyle_find_cellstyle (_obj, 1)) ? &cs->cellstyle : data;
  header = (cs = tablestyle_find_cellstyle (_obj, 2)) ? &cs->cellstyle : data;
  _obj->data_rowstyle.parent = _obj;
  _obj->title_rowstyle.parent = _obj;
  _obj->header_rowstyle.parent = _obj;
  rowstyle_from_cellstyle (&_obj->data_rowstyle, data);
  rowstyle_from_cellstyle (&_obj->title_rowstyle, title);
  rowstyle_from_cellstyle (&_obj->header_rowstyle, header);
  if (_obj->sty.cellstyle.margin_override_flags & 1)
    {
      _obj->horiz_cell_margin = _obj->sty.cellstyle.horiz_margin;
      _obj->vert_cell_margin = _obj->sty.cellstyle.vert_margin;
    }
  else
    {
      // not overridden: AutoCAD writes its default cell margin
      _obj->horiz_cell_margin = 0.06;
      _obj->vert_cell_margin = 0.06;
    }
}

// Fill a R2010 cell style from a pre-R2010 rowstyle.
static void
cellstyle_from_rowstyle (Dwg_TABLESTYLE_cellstyle *restrict cs,
                         Dwg_Object_TABLESTYLE *restrict parent,
                         const Dwg_TABLESTYLE_rowstyle *restrict rs,
                         const BITCODE_BL id, const BITCODE_BL class,
                         const BITCODE_BL merge_flags, const BITCODE_T name,
                         const BITCODE_BD spacing)
{
  Dwg_CellStyle *c = &cs->cellstyle;
  cs->parent = parent;
  cs->id = id;
  cs->type = class;
  cs->name = name;
  c->type = 5; // as AutoCAD does
  c->data_flags = 1;
  c->merge_flags = merge_flags;
  c->content_layout = 1; // flow
  if (rs->has_bgcolor)
    tablestyle_copy_color (&c->bg_color, &rs->fill_color);
  else
    tablestyle_set_color (&c->bg_color, 0, 0xc8000000); // none
  c->content_format.value_data_type = rs->data_type ? rs->data_type : 0x200;
  c->content_format.value_unit_type = rs->unit_type;
  c->content_format.block_scale = 1.0;
  c->content_format.cell_alignment = rs->text_alignment;
  tablestyle_copy_color (&c->content_format.content_color, &rs->text_color);
  c->content_format.text_style = rs->text_style;
  c->content_format.text_height = rs->text_height;
  c->margin_override_flags = 1;
  c->vert_margin = c->bottom_margin = parent->vert_cell_margin;
  c->horiz_margin = c->right_margin = parent->horiz_cell_margin;
  c->margin_horiz_spacing = c->margin_vert_spacing = spacing;
  c->borders = (Dwg_GridFormat *)calloc (6, sizeof (Dwg_GridFormat));
  if (!c->borders)
    return;
  c->num_borders = 6;
  for (unsigned i = 0; i < 6; i++)
    {
      Dwg_GridFormat *b = &c->borders[i];
      b->parent = c;
      b->index_mask = 1U << i;
      b->border_type = 1; // single
      b->double_line_spacing = 1.125;
      b->linewt = -2;
      b->visible = 0;
      b->ltype = dwg_add_handleref_free (5, 0); // NULL, as AutoCAD
      tablestyle_set_color (&b->color, 0, 0xc1000000);
      for (unsigned k = 0; k < 6; k++)
        if (tablestyle_border_edge[k] == b->index_mask)
          {
            const Dwg_TABLESTYLE_border *rb
                = rowstyle_border ((Dwg_TABLESTYLE_rowstyle *)rs, k);
            b->linewt = rb->linewt;
            b->visible = rb->visible ? 0 : 1;
            tablestyle_copy_color (&b->color, &rb->color);
          }
    }
}

// from <=2007 to >2007, need to populate sty.cellstyle and the three cell
// styles from rowstyles. The cell styles are freed in free_TABLESTYLE_r2010,
// which free() needs, because it follows from_version.
void
upconvert_TABLESTYLE (Dwg_Object *restrict obj)
{
  Dwg_Object_TABLESTYLE *_obj
      = obj->tio.object ? obj->tio.object->tio.TABLESTYLE : NULL;
  if (!obj || obj->fixedtype != DWG_TYPE_TABLESTYLE || !_obj)
    {
      LOG_ERROR ("Invalid type %u for upconvert_TABLESTYLE",
                 obj ? obj->fixedtype : 0);
      return;
    }
  LOG_TRACE ("Upconverting TABLESTYLE\n");

  // sty: the table cell style
  if (!_obj->sty.id)
    {
      _obj->sty.id = 4;   // table
      _obj->sty.type = 2; // label
      _obj->sty.name = (BITCODE_T)&cellstyle_name_table;
    }
  if (!_obj->cellstyles || !_obj->num_cellstyles)
    {
      Dwg_TABLESTYLE_rowstyle *data = &_obj->data_rowstyle;
      Dwg_CellStyle *sty = &_obj->sty.cellstyle;
      sty->type = 5; // table
      sty->data_flags = 1;
      sty->property_override_flags = 0;
      sty->merge_flags = 0;
      sty->content_layout = 1; // flow
      // the defaults of the table cell style as written by AutoCAD, the
      // title, header and data cell styles have the actual values
      tablestyle_set_color (&sty->bg_color, 0, 0xc8000000); // none
      sty->content_format.value_data_type = 0x200;
      sty->content_format.block_scale = 1.0;
      sty->content_format.text_style = dwg_add_handleref_free (5, 0); // NULL
      sty->content_format.cell_alignment = 1;
      tablestyle_copy_color (&sty->content_format.content_color,
                             &data->text_color);
      sty->content_format.text_height = 0.18;
      sty->margin_horiz_spacing = sty->margin_vert_spacing = 0.18;
      sty->margin_override_flags = 1;
      sty->vert_margin = sty->bottom_margin = _obj->vert_cell_margin;
      sty->horiz_margin = sty->right_margin = _obj->horiz_cell_margin;
      // borders: populate if already allocated (don't allocate new ones,
      // the free path won't handle them since spec macros own the lifecycle)
      if (sty->borders)
        {
          for (unsigned i = 0; i < sty->num_borders && i < 6; i++)
            {
              const Dwg_TABLESTYLE_border *b = rowstyle_border (data, i);
              sty->borders[i].linewt = b->linewt;
              sty->borders[i].visible = b->visible;
              sty->borders[i].color = b->color;
            }
        }
      // the non-custom cell styles: title, header, data
      _obj->cellstyles = (Dwg_TABLESTYLE_cellstyle *)calloc (
          3, sizeof (Dwg_TABLESTYLE_cellstyle));
      if (!_obj->cellstyles)
        return;
      _obj->num_cellstyles = 3;
      cellstyle_from_rowstyle (
          &_obj->cellstyles[0], _obj, &_obj->title_rowstyle, 1, 1, 0x8000,
          (BITCODE_T)&cellstyle_name_title, _obj->data_rowstyle.text_height);
      cellstyle_from_rowstyle (
          &_obj->cellstyles[1], _obj, &_obj->header_rowstyle, 2, 1, 0,
          (BITCODE_T)&cellstyle_name_header, _obj->data_rowstyle.text_height);
      cellstyle_from_rowstyle (
          &_obj->cellstyles[2], _obj, &_obj->data_rowstyle, 3, 2, 0,
          (BITCODE_T)&cellstyle_name_data, _obj->data_rowstyle.text_height);
    }
}
// class_version
void
downconvert_MLEADERSTYLE (Dwg_Object *restrict obj)
{
  Dwg_Data *dwg = obj->parent;
  Dwg_Object_MLEADERSTYLE *_obj;
  Dwg_Object_Object *oo;
  Dwg_Object_APPID *appid;
  BITCODE_H hdl;
  BITCODE_RLL eedhdl;
  BITCODE_BL oindex;
  unsigned int idx;

  if (!obj || obj->fixedtype != DWG_TYPE_MLEADERSTYLE || !obj->tio.object)
    {
      LOG_ERROR ("Invalid type %u for downconvert_MLEADERSTYLE",
                 obj ? obj->fixedtype : 0);
      return;
    }
  oindex = obj->index;
  hdl = dwg_find_tablehandle_silent (dwg, "ACAD_MLEADERVER", "APPID");
  if (hdl)
    {
      eedhdl = hdl->handleref.value;
      LOG_TRACE ("Use APPID.ACAD_MLEADERVER (" FORMAT_HV ")\n", eedhdl);
    }
  else
    {
      appid = dwg_add_APPID (dwg, "ACAD_MLEADERVER");
      eedhdl = dwg_obj_generic_handlevalue (appid);
      LOG_TRACE ("Added APPID.ACAD_MLEADERVER (" FORMAT_HV ")\n", eedhdl);
    }
  // obj may have moved, but dirty_refs is 0 (a dirty_objs is useless)
  obj = &dwg->object[oindex];
  if (obj->fixedtype != DWG_TYPE_MLEADERSTYLE || !obj->tio.object)
    {
      LOG_ERROR ("Invalid type %u for downconvert_MLEADERSTYLE",
                 obj ? obj->fixedtype : 0);
      return;
    }
  oo = obj->tio.object;
  idx = oo->num_eed;
  if (dwg_has_eed_appid (oo, eedhdl))
    return;
  oo->num_eed += 1;
  if (idx)
    oo->eed
        = (Dwg_Eed *)realloc (oo->eed, (oo->num_eed + 1) * sizeof (Dwg_Eed));
  else
    oo->eed = (Dwg_Eed *)calloc (2, sizeof (Dwg_Eed));
  dwg_add_handle (&oo->eed[idx].handle, 5, eedhdl, NULL);
  oo->eed[idx].size = 3;
  oo->eed[idx].raw = NULL;
#define EED_SZ(n) MAX(n, sizeof(Dwg_Eed_Data))
  oo->eed[idx].data = (Dwg_Eed_Data *)calloc (EED_SZ (3), 1);
  oo->eed[idx].data->code = 70;
  _obj = oo->tio.MLEADERSTYLE;
  oo->eed[idx].data->u.eed_70.rs
      = _obj->class_version ? _obj->class_version : 2;
  idx++;
  oo->eed[idx].size = 0;
  oo->eed[idx].raw = NULL;
  oo->eed[idx].data = NULL;
}

/* R13/R14 have the standard names upper case: BYBLOCK, BYLAYER, CONTINUOUS,
   STANDARD, *ACTIVE. AutoCAD writes them as ByBlock, ByLayer, Continuous,
   Standard and *Active since R2000, also as dictionary keys. */
static const char *
standard_name_r2000 (const BITCODE_T name)
{
  if (!name)
    return NULL;
  if (bit_eq_T (name, "BYBLOCK"))
    return "ByBlock";
  if (bit_eq_T (name, "BYLAYER"))
    return "ByLayer";
  if (bit_eq_T (name, "CONTINUOUS"))
    return "Continuous";
  if (bit_eq_T (name, "STANDARD"))
    return "Standard";
  if (bit_eq_T (name, "*ACTIVE"))
    return "*Active";
  return NULL;
}

// MTEXT line breaks as \P. Returns a new string in the same encoding, or
// NULL if there are none.
static BITCODE_T
mtext_lf_to_P (const BITCODE_T s)
{
  BITCODE_T nw;
  size_t len = 0, n = 0;
  if (!s)
    return NULL;
  if (s->width == 2)
    {
      const BITCODE_TU q = (BITCODE_TU)s->str;
      BITCODE_TU d;
      for (; len < s->len && q[len]; len++)
        if (q[len] == 0x0A)
          n++;
      if (!n || !(nw = bit_new_T (len + n, CP_UTF16)))
        return NULL;
      d = (BITCODE_TU)nw->str;
      for (size_t i = 0; i < len; i++)
        {
          if (q[i] == 0x0A)
            {
              *d++ = '\\';
              *d++ = 'P';
            }
          else
            *d++ = q[i];
        }
    }
  else
    {
      const char *q = s->str;
      char *d;
      for (; len < s->len && q[len]; len++)
        if (q[len] == '\n')
          n++;
      if (!n || !(nw = bit_new_T (len + n, s->codepage)))
        return NULL;
      d = nw->str;
      for (size_t i = 0; i < len; i++)
        {
          if (q[i] == '\n')
            {
              *d++ = '\\';
              *d++ = 'P';
            }
          else
            *d++ = q[i];
        }
    }
  return nw;
}

// Write R2000 as AutoCAD does: MTEXT line breaks as \P, gradients as a
// solid fill in the first gradient color. R2000 has no gradients.
void
fix_mtext_hatch (Dwg_Data *restrict dwg)
{
  for (BITCODE_BL i = 0; i < dwg->num_objects; i++)
    {
      Dwg_Object *obj = &dwg->object[i];
      Dwg_Object_Entity *_ent;
      if (obj->supertype != DWG_SUPERTYPE_ENTITY || !obj->tio.entity)
        continue;
      _ent = obj->tio.entity;
      if (obj->fixedtype == DWG_TYPE_MTEXT)
        {
          Dwg_Entity_MTEXT *mt = _ent->tio.MTEXT;
          BITCODE_T nw = mtext_lf_to_P (mt->text);
          if (nw)
            {
              LOG_TRACE ("MTEXT.text: converted LF to \\P\n");
              free (mt->text);
              mt->text = nw;
            }
        }
      else if (obj->fixedtype == DWG_TYPE_HATCH)
        {
          Dwg_Entity_HATCH *h = _ent->tio.HATCH;
          if (h->is_gradient_fill)
            {
              // R2000 has no gradients. A solid fill in the first gradient
              // color, as AutoCAD's own R2000 save.
              if (h->num_colors && h->colors)
                {
                  // the entity color: R2000 has no fill color
                  Dwg_Color *c = &_ent->color;
                  if (h->colors[0].color.index > 0
                      && h->colors[0].color.index < 256)
                    {
                      c->index = h->colors[0].color.index;
                      c->flag = 0;
                      c->method = 0;
                      c->rgb = 0;
                      c->raw = c->index;
                    }
                  h->is_gradient_fill = 0;
                  h->is_solid_fill = 1;
                  LOG_TRACE ("HATCH: gradient written as solid fill\n");
                }
              else
                h->is_gradient_fill = 0;
            }
        }
    }
}

/* R2004+ keep the owned VERTEXes and ATTRIBs of a POLYLINE or INSERT in a
   handle list, R13-R2000 in a chain with the first and last handle. Without
   this the VERTEXes and ATTRIBs are lost in the older versions. */
void
link_owned_entities (Dwg_Data *restrict dwg)
{
  static const struct
  {
    Dwg_Object_Type type;
    const char *list, *first, *last;
  } map[] = {
    { DWG_TYPE_POLYLINE_2D, "vertex", "first_vertex", "last_vertex" },
    { DWG_TYPE_POLYLINE_3D, "vertex", "first_vertex", "last_vertex" },
    { DWG_TYPE_POLYLINE_MESH, "vertex", "first_vertex", "last_vertex" },
    { DWG_TYPE_POLYLINE_PFACE, "vertex", "first_vertex", "last_vertex" },
    { DWG_TYPE_INSERT, "attribs", "first_attrib", "last_attrib" },
    { DWG_TYPE_MINSERT, "attribs", "first_attrib", "last_attrib" },
  };
  for (BITCODE_BL i = 0; i < dwg->num_objects; i++)
    {
      Dwg_Object *obj = &dwg->object[i];
      if (obj->supertype != DWG_SUPERTYPE_ENTITY || !obj->tio.entity)
        continue;
      for (unsigned m = 0; m < ARRAY_SIZE (map); m++)
        {
          BITCODE_BL num_owned = 0;
          BITCODE_H *list = NULL;
          BITCODE_H first = NULL, last = NULL;
          Dwg_Object_Entity *_ent = obj->tio.entity;
          if (obj->fixedtype != map[m].type)
            continue;
          if (!dwg_dynapi_entity_value (_ent->tio.INSERT, obj->name,
                                        "num_owned", &num_owned, NULL)
              || !num_owned
              || !dwg_dynapi_entity_value (_ent->tio.INSERT, obj->name,
                                           map[m].list, &list, NULL)
              || !list)
            break;
          dwg_dynapi_entity_value (_ent->tio.INSERT, obj->name, map[m].first,
                                   &first, NULL);
          if (first && first->absolute_ref)
            break; // already linked
          if (list[0] && list[num_owned - 1])
            {
              // absolute (code 4), not relative to the entity as with obj
              BITCODE_H lo
                  = dwg_add_handleref (dwg, 4, list[0]->absolute_ref, NULL);
              BITCODE_H hi = dwg_add_handleref (
                  dwg, 4, list[num_owned - 1]->absolute_ref, NULL);
              if (!lo || !hi)
                return;
              first = lo;
              last = hi;
              dwg_dynapi_entity_set_value (_ent->tio.INSERT, obj->name,
                                           map[m].first, &first, 0);
              dwg_dynapi_entity_set_value (_ent->tio.INSERT, obj->name,
                                           map[m].last, &last, 0);
              LOG_TRACE ("%s.%s = " FORMAT_REF ", %s = " FORMAT_REF "\n",
                         obj->name, map[m].first, ARGS_REF (first),
                         map[m].last, ARGS_REF (last));
            }
          break;
        }
    }
}

void
upconvert_standard_names (Dwg_Data *restrict dwg)
{
  for (BITCODE_BL i = 0; i < dwg->num_objects; i++)
    {
      Dwg_Object *obj = &dwg->object[i];
      if (!obj->tio.object || obj->supertype != DWG_SUPERTYPE_OBJECT)
        continue;
      if (obj->fixedtype == DWG_TYPE_LTYPE || obj->fixedtype == DWG_TYPE_STYLE
          || obj->fixedtype == DWG_TYPE_DIMSTYLE
          || obj->fixedtype == DWG_TYPE_VPORT
          || obj->fixedtype == DWG_TYPE_MLINESTYLE)
        {
          BITCODE_T name = NULL;
          const char *newname;
          if (dwg_dynapi_entity_value (obj->tio.object->tio.APPID, obj->name,
                                       "name", &name, NULL)
              && (newname = standard_name_r2000 (name)))
            {
              LOG_TRACE ("%s.name => %s\n", obj->name, newname);
              dwg_dynapi_entity_set_value (obj->tio.object->tio.APPID,
                                           obj->name, "name", &newname, 1);
            }
        }
      else if (obj->fixedtype == DWG_TYPE_DICTIONARY
               && obj->tio.object->tio.DICTIONARY)
        {
          Dwg_Object_DICTIONARY *_dict = obj->tio.object->tio.DICTIONARY;
          for (BITCODE_BL j = 0; _dict->texts && j < _dict->numitems; j++)
            {
              const char *newname = standard_name_r2000 (_dict->texts[j]);
              if (newname)
                {
                  BITCODE_T dup = bit_utf8_to_T (newname);
                  if (!dup)
                    return;
                  LOG_TRACE ("DICTIONARY.texts[%u] => %s\n", j, newname);
                  free (_dict->texts[j]);
                  _dict->texts[j] = dup;
                }
            }
        }
    }
}

void
downconvert_DIMSTYLE (Bit_Chain *restrict dat, Dwg_Object *restrict obj)
{
  Dwg_Data *dwg = obj->parent;
  Dwg_Object_DIMSTYLE *_obj;
  Dwg_Object_Object *oo;
  Dwg_Object_APPID *appid;
  BITCODE_RLL eedhdl1;
  BITCODE_BL oindex;
  BITCODE_H hdl;
  unsigned int idx;

  if (!obj || obj->fixedtype != DWG_TYPE_DIMSTYLE || !obj->tio.object)
    {
      LOG_ERROR ("Invalid type %u for downconvert_DIMSTYLE",
                 obj ? obj->fixedtype : 0);
      return;
    }
  _obj = obj->tio.object->tio.DIMSTYLE;
  if (!bit_eq_T (_obj->name, "Annotative"))
    return;

  oindex = obj->index;
  hdl = dwg_find_tablehandle_silent (dwg, "AcadAnnotative", "APPID");
  if (hdl)
    {
      eedhdl1 = hdl->handleref.value;
      LOG_TRACE ("Use APPID.AcadAnnotative (" FORMAT_HV ")\n", eedhdl1);
    }
  else
    {
      appid = dwg_add_APPID (dwg, "AcadAnnotative");
      eedhdl1 = dwg_obj_generic_handlevalue (appid);
      LOG_TRACE ("Added APPID.AcadAnnotative (" FORMAT_HV ")\n", eedhdl1);
    }
  // obj may have moved, but dirty_refs is 0 (a dirty_objs is useless)
  obj = &dwg->object[oindex];
  if (obj->fixedtype != DWG_TYPE_DIMSTYLE || !obj->tio.object)
    {
      LOG_ERROR ("Invalid type %u for downconvert_DIMSTYLE",
                 obj ? obj->fixedtype : 0);
      return;
    }
  oo = obj->tio.object;
  idx = oo->num_eed;
  if (!dwg_has_eed_appid (oo, eedhdl1))
    {
      LOG_TRACE ("Add EED for AcadAnnotative to " FORMAT_HV "\n",
                 obj->handle.value);
      oo->num_eed += 5;
      if (idx)
        oo->eed = (Dwg_Eed *)realloc (oo->eed,
                                      (oo->num_eed + 1) * sizeof (Dwg_Eed));
      else
        oo->eed = (Dwg_Eed *)calloc (6, sizeof (Dwg_Eed));
      // AnnotativeData
      dwg_add_handle (&oo->eed[idx].handle, 5, eedhdl1, NULL);
      oo->eed[idx].size = 28;
      oo->eed[idx].raw = NULL;
      oo->eed[idx].data = (Dwg_Eed_Data *)calloc (EED_SZ (20), 1);
      oo->eed[idx].data->code = 0;
      oo->eed[idx].data->u.eed_0.length = 14; // sizeof ("AnnotativeData") - 1;
      oo->eed[idx].data->u.eed_0.codepage = 30;
      memcpy (oo->eed[idx].data->u.eed_0.string, "AnnotativeData", 15);
      idx++;
      oo->eed[idx].size = 0;
      oo->eed[idx].raw = NULL;
      oo->eed[idx].data = (Dwg_Eed_Data *)calloc (EED_SZ (2), 1);
      oo->eed[idx].data->code = 2; // open
      idx++;
      oo->eed[idx].size = 0;
      oo->eed[idx].raw = NULL;
      oo->eed[idx].data = (Dwg_Eed_Data *)calloc (EED_SZ (3), 1);
      oo->eed[idx].data->code = 70;
      oo->eed[idx].data->u.eed_70.rs = 1;
      idx++;
      oo->eed[idx].size = 0;
      oo->eed[idx].raw = NULL;
      oo->eed[idx].data = (Dwg_Eed_Data *)calloc (EED_SZ (3), 1);
      oo->eed[idx].data->code = 70;
      oo->eed[idx].data->u.eed_70.rs = 1;
      idx++;
      oo->eed[idx].size = 0;
      oo->eed[idx].raw = NULL;
      oo->eed[idx].data = (Dwg_Eed_Data *)calloc (EED_SZ (2), 1);
      oo->eed[idx].data->code = 2;
      oo->eed[idx].data->u.eed_2.close = 1;
      idx++;
      oo->eed[idx].size = 0;
      oo->eed[idx].data = NULL;
      oo->eed[idx].raw = NULL;
    }
#undef EED_SZ
  if (idx != oo->num_eed)
    {
      // eg. when the EED already had AcadAnnotative
      LOG_WARN ("Already DIMSTYLE(" FORMAT_HV ") eed idx %u vs num_eed %u\n",
                obj->handle.value, idx, oo->num_eed);
      oo->eed[idx].data = NULL;
      oo->num_eed = idx;
      oo->eed = (Dwg_Eed *)realloc (oo->eed, oo->num_eed * sizeof (Dwg_Eed));
    }
}
/* from 2018 to earlier */
void
dwg_downgrade_MLINESTYLE (Dwg_Object_MLINESTYLE *o)
{
  BITCODE_BSd lt_index
      = bit_eq_T (o->name, "CONTINUOUS") || bit_eq_T (o->name, "Continuous")
            ? 0
            : 32767; // or 32766 for BYBLOCK
  for (BITCODE_RC j = 0; j < o->num_lines; j++)
    {
      // TODO lookup lt_ltype
      o->lines[j].lt_index = lt_index;
    }
}

/* to 2018 */
void
dwg_upgrade_MLINESTYLE (Dwg_Data *restrict dwg,
                        Dwg_Object_MLINESTYLE *restrict o)
{
  // lookup on LTYPE_CONTROL list
  for (BITCODE_RC j = 0; j < o->num_lines; j++)
    {
      BITCODE_BSd lt_index = o->lines[j].lt_index;
      LOG_TRACE ("MLINESTYLE.lines[%d].lt_index = %d [BSd 6]\n", j,
                 (int)lt_index);
      if (lt_index == 0)
        o->lines[j].lt_ltype = dwg->header_vars.LTYPE_CONTINUOUS;
      else if (lt_index == 32767)
        o->lines[j].lt_ltype = dwg->header_vars.LTYPE_BYLAYER;
      else if (lt_index == 32766)
        o->lines[j].lt_ltype = dwg->header_vars.LTYPE_BYBLOCK;
      else if (lt_index > 0)
        {
          BITCODE_H hdl
              = dwg_find_tablehandle_index (dwg, (int)lt_index, "LTYPE");
          o->lines[j].lt_ltype
              = dwg_add_handleref (dwg, 5, hdl ? hdl->absolute_ref : 0, NULL);
          if (hdl && DWG_LOGLEVEL >= DWG_LOGLEVEL_TRACE)
            {
              char *u8 = bit_T_to_utf8 (o->name);
              LOG_TRACE ("MLINESTYLE.lines[%d].lt_ltype %s => " FORMAT_REF
                         " [H]\n",
                         j, u8 ? u8 : "", ARGS_REF (hdl));
              bit_free_T_utf8 (u8, o->name);
            }
        }
      else
        o->lines[j].lt_ltype = dwg_add_handleref (dwg, 5, 0, NULL);
    }
}

/* The layout of a GEODATA follows the version written, not the object: class
   version 1 until r2007 (by r2009), 2 for r2010 and 3 since r2013, in the
   DWG and in the DXF. Set the class version, and the fields which only the
   new layout has. Class version 1 has the north direction as angle, clockwise
   from the y axis. */
void
dwg_convert_GEODATA (Dwg_Object_GEODATA *restrict o,
                     const Dwg_Version_Type version)
{
  const BITCODE_BL class_version = version <= R_2007   ? 1
                                   : version >= R_2013 ? 3
                                                       : 2;
  if (class_version == 1 && o->class_version != 1)
    {
      o->north_dir_angle_rad = atan2 (o->north_dir.x, o->north_dir.y);
      o->north_dir_angle_deg = rad2deg (o->north_dir_angle_rad);
      o->scale_vec.x = o->scale_vec.y = o->scale_vec.z = 1.0;
      o->ref_pt2d.x = o->ref_pt.y;
      o->ref_pt2d.y = o->ref_pt.x;
      o->has_civil_data = 1;
    }
  else if (class_version != 1 && o->class_version == 1)
    {
      o->north_dir.x = sin (o->north_dir_angle_rad);
      o->north_dir.y = cos (o->north_dir_angle_rad);
      o->unit_scale_vert = o->unit_scale_horiz;
      o->units_value_vert = o->units_value_horiz;
    }
  o->class_version = class_version;
}

/* Public add API, see dwg_add_POLYLINE_2D() in dwg_api.h. The layout of
   dwg_point_2d is that of BITCODE_2RD. */
Dwg_Entity_POLYLINE_2D *
dwg_add_POLYLINE_2D (Dwg_Object_BLOCK_HEADER *restrict blkhdr,
                     const int num_pts, const BITCODE_2RD *restrict pts);

/* Copy the common entity properties which the pre-R13 formats know. The
   source is freed afterwards, so share none of its pointers: the handles
   become new global refs, the color drops its names and book handle. */
static void
copy_entity_props (Dwg_Data *restrict dwg, Dwg_Object_Entity *restrict dst,
                   const Dwg_Object_Entity *restrict src)
{
  dst->layer = src->layer
                   ? dwg_add_handleref (dwg, 5, src->layer->absolute_ref, NULL)
                   : NULL;
  dst->ltype = src->ltype
                   ? dwg_add_handleref (dwg, 5, src->ltype->absolute_ref, NULL)
                   : NULL;
  dst->color = src->color;
  dst->color.name = NULL;
  dst->color.book_name = NULL;
  dst->color.handle = NULL;
  dst->color.flag &= ~(BITCODE_BS)0x43; // no names, no book handle
  dst->ltype_scale = src->ltype_scale;
  dst->ltype_flags = src->ltype_flags;
  dst->isbylayerlt = src->isbylayerlt;
  dst->linewt = src->linewt;
  dst->invisible = src->invisible;
}

/* Convert the LWPOLYLINE at dwg->object[idx] to a POLYLINE_2D with its
   VERTEX_2Ds and SEQEND, at the same position. */
static int
lwpolyline_to_polyline (Dwg_Data *restrict dwg, const BITCODE_BL idx)
{
  Dwg_Object *lw = &dwg->object[idx];
  Dwg_Object_Entity *ent = lw->tio.entity;
  Dwg_Entity_LWPOLYLINE *_lw = ent->tio.LWPOLYLINE;
  Dwg_Object *owner
      = ent->ownerhandle ? dwg_ref_object (dwg, ent->ownerhandle) : NULL;
  Dwg_Object_BLOCK_HEADER *hdr;
  Dwg_Entity_POLYLINE_2D *pl;
  const BITCODE_RLL lw_handle = lw->handle.value;
  BITCODE_BL first_new, m, c, j, i, n = _lw->num_points;
  BITCODE_BL num_objects = dwg->num_objects;
  Dwg_Object *tmp;

  if (!owner || owner->fixedtype != DWG_TYPE_BLOCK_HEADER)
    owner = dwg_model_space_object (dwg);
  /* dwg_insert_entity() requires the model space. A fuzzed DWG may have none.
   */
  if (!owner || !owner->tio.object || !owner->tio.object->tio.BLOCK_HEADER
      || !dwg_model_space_ref (dwg) || !dwg_paper_space_ref (dwg))
    {
      LOG_ERROR ("LWPOLYLINE to POLYLINE: no model or paper space");
      return DWG_ERR_INVALIDDWG;
    }
  hdr = owner->tio.object->tio.BLOCK_HEADER;
  if (n && !_lw->points)
    n = 0;

  first_new = dwg->num_objects;
  /* With the pre-R13 target version the API would set the r11 types, which
     the free functions and the encoder do not expect for an R13+ source. */
  {
    Dwg_Version_Type version = dwg->header.version;
    dwg->header.version = dwg->header.from_version;
    pl = n ? dwg_add_POLYLINE_2D (hdr, (int)n, _lw->points) : NULL;
    dwg->header.version = version;
  }
  /* The add API may have moved dwg->object. */
  lw = &dwg->object[idx];
  ent = lw->tio.entity;
  _lw = ent->tio.LWPOLYLINE;
  if (n && !pl)
    return DWG_ERR_OUTOFMEM;

  if (pl)
    {
      Dwg_Object *pobj = &dwg->object[first_new];
      m = dwg->num_objects - first_new; /* POLYLINE, n VERTEX, SEQEND */
      if (m != n + 2)
        return DWG_ERR_INVALIDDWG;
      copy_entity_props (dwg, pobj->tio.entity, ent);
      pobj->tio.entity->entmode = ent->entmode;
      pl->flag &= ~1;
      if (_lw->flag & 512)
        pl->flag |= 1; /* closed */
      if (_lw->flag & 4)
        pl->start_width = pl->end_width = _lw->const_width;
      pl->thickness = _lw->thickness;
      pl->elevation = _lw->elevation;
      pl->extrusion = _lw->extrusion;
      for (j = 0; j < m; j++)
        {
          Dwg_Object *o = &dwg->object[first_new + j];
          if (j)
            {
              copy_entity_props (dwg, o->tio.entity, ent);
              o->tio.entity->entmode = 0; /* owned by the POLYLINE */
            }
          if (j >= 1 && j <= n)
            {
              Dwg_Entity_VERTEX_2D *v = o->tio.entity->tio.VERTEX_2D;
              v->point.z = _lw->elevation;
              if (j - 1 < _lw->num_bulges && _lw->bulges)
                v->bulge = _lw->bulges[j - 1];
              if (j - 1 < _lw->num_widths && _lw->widths)
                {
                  v->start_width = _lw->widths[j - 1].start;
                  v->end_width = _lw->widths[j - 1].end;
                }
            }
        }
      /* keep the order in the owner */
      for (j = 0; j < hdr->num_owned; j++)
        if (hdr->entities && hdr->entities[j]
            && hdr->entities[j]->absolute_ref == lw_handle)
          {
            if (hdr->num_owned > 1 && hdr->entities[hdr->num_owned - 1])
              {
                hdr->entities[j] = hdr->entities[hdr->num_owned - 1];
                hdr->num_owned--;
              }
            break;
          }
    }
  else
    m = 0; /* no points, just drop it */

  /* Free the LWPOLYLINE. The free functions depend on the source version. */
  {
    Dwg_Version_Type version = dwg->header.version;
    dwg->header.version = dwg->header.from_version;
    dwg_free_object (lw);
    dwg->header.version = version;
  }
  /* New order: [0, idx), the new objects, (idx, first_new) */
  c = first_new - idx - 1;
  if (m)
    {
      tmp = (Dwg_Object *)malloc (m * sizeof (Dwg_Object));
      if (!tmp)
        return DWG_ERR_OUTOFMEM;
      memcpy (tmp, &dwg->object[first_new], m * sizeof (Dwg_Object));
      memmove (&dwg->object[idx + m], &dwg->object[idx + 1],
               c * sizeof (Dwg_Object));
      memcpy (&dwg->object[idx], tmp, m * sizeof (Dwg_Object));
      free (tmp);
    }
  else
    memmove (&dwg->object[idx], &dwg->object[idx + 1],
             c * sizeof (Dwg_Object));
  dwg->num_objects = num_objects - 1 + m;
  /* Both the objects and the handle map need the new indices. */
  for (i = idx; i < dwg->num_objects; i++)
    {
      Dwg_Object *o = &dwg->object[i];
      o->index = i;
      if (o->supertype == DWG_SUPERTYPE_ENTITY && o->tio.entity)
        o->tio.entity->objid = i;
      else if (o->supertype == DWG_SUPERTYPE_OBJECT && o->tio.object)
        o->tio.object->objid = i;
      if (o->handle.value && dwg->object_map)
        hash_set (dwg->object_map, o->handle.value, i);
    }
  /* The refs point to the old positions. */
  dwg_resolve_objectrefs_silent (dwg);
  return 0;
}

/* Pre-R13 has no LWPOLYLINE. Convert them to POLYLINE_2D, instead of writing
   them as invalid objects. */
int
downconvert_LWPOLYLINE (Dwg_Data *restrict dwg)
{
  int error = 0;
  for (BITCODE_BL k = dwg->num_objects; k > 0; k--)
    {
      Dwg_Object *obj = &dwg->object[k - 1];
      if (obj->fixedtype == DWG_TYPE_LWPOLYLINE
          && obj->supertype == DWG_SUPERTYPE_ENTITY && obj->tio.entity
          && obj->tio.entity->tio.LWPOLYLINE)
        {
          error |= lwpolyline_to_polyline (dwg, k - 1);
          if (error >= DWG_ERR_CRITICAL)
            break;
        }
    }
  return error;
}

/* R13-R2000 DWGs only have the entity chain, not the BLOCK_HEADER.entities
   list which the pre-R13 DXF output walks. Build it from the chain, without
   the sub-entities (VERTEX, ATTRIB) and SEQEND. */
int
fill_owned_entities (Dwg_Data *restrict dwg)
{
  /* dwg_next_entity follows the chain only with the version of the source */
  const Dwg_Version_Type version = dwg->header.version;
  dwg->header.version = dwg->header.from_version;
  for (BITCODE_BL i = 0; i < dwg->num_objects; i++)
    {
      Dwg_Object *obj = &dwg->object[i];
      Dwg_Object_BLOCK_HEADER *hdr;
      Dwg_Object *o;
      BITCODE_BL steps = 0;
      if (obj->fixedtype != DWG_TYPE_BLOCK_HEADER || !obj->tio.object
          || !(hdr = obj->tio.object->tio.BLOCK_HEADER) || hdr->num_owned
          || hdr->entities || !hdr->first_entity || !hdr->last_entity
          || !hdr->last_entity->absolute_ref)
        continue;
      o = dwg_ref_object (dwg, hdr->first_entity);
      while (o && o->supertype == DWG_SUPERTYPE_ENTITY && o->tio.entity
             && steps++ <= dwg->num_objects)
        {
          if (!is_attrib_vertex (o->fixedtype)
              && o->fixedtype != DWG_TYPE_SEQEND)
            {
              BITCODE_H *tmp = (BITCODE_H *)realloc (
                  hdr->entities, (hdr->num_owned + 1) * sizeof (BITCODE_H));
              if (!tmp)
                {
                  dwg->header.version = version;
                  return DWG_ERR_OUTOFMEM;
                }
              hdr->entities = tmp;
              hdr->entities[hdr->num_owned++]
                  = dwg_add_handleref (dwg, 4, o->handle.value, NULL);
            }
          if (o->handle.value == hdr->last_entity->absolute_ref)
            break;
          o = dwg_next_entity (o);
        }
    }
  dwg->header.version = version;
  return 0;
}

/* R13-R2000 keep the owned entities of a block, and the VERTEXes and ATTRIBs
   of a POLYLINE or INSERT, in a chain from the first to the last handle,
   R2004+ in a handle list. The reverse of link_owned_entities: without this
   a R13-R2000 source written as R2004+ loses all of them (GH #1714). */
int
list_owned_entities (Dwg_Data *restrict dwg)
{
  static const struct
  {
    Dwg_Object_Type type;
    const char *list, *first, *last;
    BITCODE_RC code;
  } map[] = {
    { DWG_TYPE_POLYLINE_2D, "vertex", "first_vertex", "last_vertex", 3 },
    { DWG_TYPE_POLYLINE_3D, "vertex", "first_vertex", "last_vertex", 3 },
    { DWG_TYPE_POLYLINE_MESH, "vertex", "first_vertex", "last_vertex", 3 },
    { DWG_TYPE_POLYLINE_PFACE, "vertex", "first_vertex", "last_vertex", 3 },
    { DWG_TYPE_INSERT, "attribs", "first_attrib", "last_attrib", 4 },
    { DWG_TYPE_MINSERT, "attribs", "first_attrib", "last_attrib", 4 },
  };
  const Dwg_Version_Type version = dwg->header.version;
  int error = fill_owned_entities (dwg);
  if (error >= DWG_ERR_CRITICAL)
    return error;
  /* dwg_next_entity follows the chain only with the version of the source */
  dwg->header.version = dwg->header.from_version;
  for (BITCODE_BL i = 0; i < dwg->num_objects; i++)
    {
      Dwg_Object *obj = &dwg->object[i];
      if (obj->supertype != DWG_SUPERTYPE_ENTITY || !obj->tio.entity)
        continue;
      for (unsigned m = 0; m < ARRAY_SIZE (map); m++)
        {
          BITCODE_BL num_owned = 0, steps = 0;
          BITCODE_H *list = NULL;
          BITCODE_H first = NULL, last = NULL;
          void *_o = obj->tio.entity->tio.INSERT;
          Dwg_Object *sub;
          if (obj->fixedtype != map[m].type)
            continue;
          dwg_dynapi_entity_value (_o, obj->name, "num_owned", &num_owned,
                                   NULL);
          dwg_dynapi_entity_value (_o, obj->name, map[m].list, &list, NULL);
          dwg_dynapi_entity_value (_o, obj->name, map[m].first, &first, NULL);
          dwg_dynapi_entity_value (_o, obj->name, map[m].last, &last, NULL);
          if (num_owned || list || !first || !first->absolute_ref || !last
              || !last->absolute_ref)
            break; // already listed, or nothing owned
          sub = dwg_ref_object (dwg, first);
          while (sub && is_attrib_vertex (sub->fixedtype)
                 && steps++ < dwg->num_objects)
            {
              BITCODE_H *tmp = (BITCODE_H *)realloc (
                  list, (num_owned + 1) * sizeof (BITCODE_H));
              if (!tmp)
                {
                  free (list);
                  dwg->header.version = version;
                  return DWG_ERR_OUTOFMEM;
                }
              list = tmp;
              list[num_owned] = dwg_add_handleref (dwg, map[m].code,
                                                   sub->handle.value, NULL);
              // the DXF writers take the obj of the list
              list[num_owned++]->obj = sub;
              if (sub->handle.value == last->absolute_ref)
                break;
              sub = dwg_next_entity (sub);
            }
          if (num_owned)
            {
              dwg_dynapi_entity_set_value (_o, obj->name, map[m].list, &list,
                                           0);
              dwg_dynapi_entity_set_value (_o, obj->name, "num_owned",
                                           &num_owned, 0);
              LOG_TRACE ("%s.%s: %u\n", obj->name, map[m].list,
                         (unsigned)num_owned);
            }
          break;
        }
    }
  dwg->header.version = version;
  return error;
}

/* Public add API, see dwg_add_TEXT() in dwg_api.h. The layout of
   dwg_point_3d is that of BITCODE_3BD. */
Dwg_Entity_TEXT *dwg_add_TEXT (Dwg_Object_BLOCK_HEADER *restrict blkhdr,
                               const char *restrict text_value,
                               const BITCODE_3BD *restrict ins_pt,
                               const double height);

/* The lines of buf without the format codes, at most 250 bytes: AutoCAD
   rejects a DXF with the value of a TEXT continued in group 3. Wrapped at a
   space, else before a UTF-8 lead byte. Returns their number, -1 without
   memory. */
static int
mtext_lines (char *restrict buf, char ***restrict linesp)
{
  char **lines = NULL, *s, *e, *line;
  int i, n = 0;

  for (s = buf; s; s = e ? e + 1 : NULL)
    {
      e = strchr (s, '\n');
      if (e)
        *e = '\0';
      line = dwg_strip_mtext (s);
      if (!line)
        goto fail;
      while (line)
        {
          char **tmp = (char **)realloc (lines, (n + 1) * sizeof (char *));
          size_t cut = strlen (line);
          if (!tmp)
            {
              free (line);
              goto fail;
            }
          lines = tmp;
          lines[n++] = line;
          if (cut <= 250)
            break;
          cut = 250;
          while (cut > 125 && line[cut] != ' ')
            cut--;
          if (line[cut] != ' ')
            {
              cut = 250;
              while (cut > 1 && ((unsigned char)line[cut] & 0xC0) == 0x80)
                cut--;
            }
          line = strdup (&line[line[cut] == ' ' ? cut + 1 : cut]);
          lines[n - 1][cut] = '\0';
          if (!line)
            goto fail;
        }
    }
  *linesp = lines;
  return n;
fail:
  for (i = 0; i < n; i++)
    free (lines[i]);
  free (lines);
  *linesp = NULL;
  return -1;
}

/* Add a TEXT for each line of the MTEXT at dwg->object[idx] to its block,
   see mtext_lines, not wrapped at the width. The lines are 5/3 of the text
   height apart. The MTEXT stays, the pre-R13 writers skip it. */
static int
mtext_to_texts (Dwg_Data *restrict dwg, const BITCODE_BL idx)
{
  Dwg_Object_Entity *ent = dwg->object[idx].tio.entity;
  const Dwg_Entity_MTEXT *mt = ent->tio.MTEXT;
  Dwg_Object *owner
      = ent->ownerhandle ? dwg_ref_object (dwg, ent->ownerhandle) : NULL;
  const double height = mt->text_height;
  const double dist
      = height * 5.0 / 3.0
        * (mt->linespace_factor > 0.0 ? mt->linespace_factor : 1.0);
  /* top, middle, bottom and left, center, right */
  const int attachment
      = mt->attachment >= 1 && mt->attachment <= 9 ? mt->attachment - 1 : 0;
  const int vert = attachment / 3, horiz = attachment % 3;
  /* the axes of the OCS in the WCS, the directions of the text there */
  BITCODE_3BD ax = { 1.0, 0.0, 0.0 }, ay = { 0.0, 1.0, 0.0 },
              az = { 0.0, 0.0, 1.0 };
  BITCODE_3BD xdir = mt->x_axis_dir, ydir;
  Dwg_Object_BLOCK_HEADER *hdr;
  char *u8, *buf, *s, *d, **lines;
  double len, rotation;
  int i, n, error = 0;

  if (!owner || owner->fixedtype != DWG_TYPE_BLOCK_HEADER)
    owner = ent->entmode == 1 ? dwg_paper_space_object (dwg)
                              : dwg_model_space_object (dwg);
  /* dwg_insert_entity() requires the model space */
  if (!owner || !owner->tio.object || !owner->tio.object->tio.BLOCK_HEADER
      || !dwg_model_space_ref (dwg))
    {
      LOG_ERROR ("MTEXT to TEXT: no model or paper space");
      return DWG_ERR_INVALIDDWG;
    }
  hdr = owner->tio.object->tio.BLOCK_HEADER;
  u8 = bit_T_to_utf8 (mt->text);
  buf = u8 ? strdup (u8) : NULL;
  bit_free_T_utf8 (u8, mt->text);
  if (!buf)
    return 0;
  /* the paragraphs as lines */
  for (s = d = buf; *s; s++)
    {
      if (s[0] == '\\' && s[1] == '\\')
        *d++ = *s++;
      else if ((s[0] == '\\' && s[1] == 'P') || (s[0] == '\r' && s[1] == '\n'))
        {
          *d++ = '\n';
          s++;
          continue;
        }
      *d++ = *s;
    }
  *d = '\0';
  n = mtext_lines (buf, &lines);
  free (buf);
  if (n < 0)
    return DWG_ERR_OUTOFMEM;

  transform_OCS (&ax, ax, mt->extrusion);
  transform_OCS (&ay, ay, mt->extrusion);
  transform_OCS (&az, az, mt->extrusion);
  len = sqrt (xdir.x * xdir.x + xdir.y * xdir.y + xdir.z * xdir.z);
  if (len > 1e-12)
    {
      xdir.x /= len;
      xdir.y /= len;
      xdir.z /= len;
    }
  else
    xdir = ax;
  ydir.x = az.y * xdir.z - az.z * xdir.y;
  ydir.y = az.z * xdir.x - az.x * xdir.z;
  ydir.z = az.x * xdir.y - az.y * xdir.x;
  rotation = atan2 (xdir.x * ay.x + xdir.y * ay.y + xdir.z * ay.z,
                    xdir.x * ax.x + xdir.y * ax.y + xdir.z * ax.z);

  for (i = 0; i < n && !error; i++)
    {
      /* the baseline of the line above the insertion point */
      const double off = vert == 0 ? -(height + i * dist)
                         : vert == 1
                             ? ((n - 1) / 2.0 - i) * dist - height / 2.0
                             : (n - 1 - i) * dist;
      const BITCODE_3BD wcs
          = { mt->ins_pt.x + off * ydir.x, mt->ins_pt.y + off * ydir.y,
              mt->ins_pt.z + off * ydir.z };
      const BITCODE_3BD pt = { wcs.x * ax.x + wcs.y * ax.y + wcs.z * ax.z,
                               wcs.x * ay.x + wcs.y * ay.y + wcs.z * ay.z,
                               wcs.x * az.x + wcs.y * az.y + wcs.z * az.z };
      const char *line = lines[i];

      /* the add API rejects NaN only after it added the entity */
      if (*line && !isnan (pt.x + pt.y + pt.z + height + rotation))
        {
          /* With the pre-R13 target version the API would set the r11 types,
             as in lwpolyline_to_polyline(). */
          const Dwg_Version_Type version = dwg->header.version;
          Dwg_Entity_TEXT *text;
          dwg->header.version = dwg->header.from_version;
          text = dwg_add_TEXT (hdr, line, &pt, height);
          dwg->header.version = version;
          if (!text)
            error = DWG_ERR_OUTOFMEM;
          else
            {
              /* The add API may have moved dwg->object. */
              Dwg_Object_Entity *tent
                  = dwg->object[dwg->num_objects - 1].tio.entity;
              copy_entity_props (dwg, tent, ent);
              text->rotation = rotation;
              text->extrusion = mt->extrusion;
              text->horiz_alignment = (BITCODE_BS)horiz;
              if (horiz)
                text->alignment_pt = text->ins_pt;
              if (mt->style && mt->style->absolute_ref)
                text->style = dwg_add_handleref (
                    dwg, 5, mt->style->absolute_ref, NULL);
              /* the optional fields of the pre-R13 TEXT */
              tent->elevation_r11 = pt.z;
              if (pt.z != 0.0)
                tent->flag_r11 |= FLAG_R11_HAS_ELEVATION;
              tent->opts_r11 = (rotation != 0.0 ? 1 : 0)
                               | (text->style ? 8 : 0) | (horiz ? 32 | 64 : 0)
                               | (az.z != 1.0 ? 128 : 0);
            }
        }
    }
  for (i = 0; i < n; i++)
    free (lines[i]);
  free (lines);
  LOG_TRACE ("MTEXT " FORMAT_HV " to %d TEXT lines\n",
             dwg->object[idx].handle.value, n);
  return error;
}

/* Pre-R13 has no MTEXT. Add its lines as TEXT. */
int
downconvert_MTEXT (Dwg_Data *restrict dwg)
{
  /* without the TEXTs added */
  const BITCODE_BL num_objects = dwg->num_objects;
  int error = 0;
  for (BITCODE_BL i = 0; i < num_objects; i++)
    {
      const Dwg_Object *obj = &dwg->object[i];
      if (obj->fixedtype == DWG_TYPE_MTEXT
          && obj->supertype == DWG_SUPERTYPE_ENTITY && obj->tio.entity
          && obj->tio.entity->tio.MTEXT)
        {
          error |= mtext_to_texts (dwg, i);
          if (error >= DWG_ERR_CRITICAL)
            break;
        }
    }
  return error;
}

/* The pre-R13 entity type of a fixedtype, DWG_TYPE_UNKNOWN_r11 for the
   entities which pre-R13 DWG and DXF do not have. */
Dwg_Object_Type_r11
fixedtype_to_r11_type (enum DWG_OBJECT_TYPE fixedtype)
{
  switch (fixedtype)
    {
    case DWG_TYPE_LINE:
      return DWG_TYPE_LINE_r11;
    case DWG_TYPE_POINT:
      return DWG_TYPE_POINT_r11;
    case DWG_TYPE_CIRCLE:
      return DWG_TYPE_CIRCLE_r11;
    case DWG_TYPE_SHAPE:
      return DWG_TYPE_SHAPE_r11;
    case DWG_TYPE_REPEAT:
      return DWG_TYPE_REPEAT_r11;
    case DWG_TYPE_ENDREP:
      return DWG_TYPE_ENDREP_r11;
    case DWG_TYPE_TEXT:
      return DWG_TYPE_TEXT_r11;
    case DWG_TYPE_ARC:
      return DWG_TYPE_ARC_r11;
    case DWG_TYPE_TRACE:
      return DWG_TYPE_TRACE_r11;
    case DWG_TYPE_LOAD:
      return DWG_TYPE_LOAD_r11;
    case DWG_TYPE_SOLID:
      return DWG_TYPE_SOLID_r11;
    case DWG_TYPE_BLOCK:
      return DWG_TYPE_BLOCK_r11;
    case DWG_TYPE_ENDBLK:
      return DWG_TYPE_ENDBLK_r11;
    case DWG_TYPE_INSERT:
    case DWG_TYPE_MINSERT:
      return DWG_TYPE_INSERT_r11;
    case DWG_TYPE_ATTDEF:
      return DWG_TYPE_ATTDEF_r11;
    case DWG_TYPE_ATTRIB:
      return DWG_TYPE_ATTRIB_r11;
    case DWG_TYPE_SEQEND:
      return DWG_TYPE_SEQEND_r11;
    case DWG_TYPE_JUMP:
      return DWG_TYPE_JUMP_r11;
    case DWG_TYPE_POLYLINE_2D:
    case DWG_TYPE_POLYLINE_3D:
    case DWG_TYPE_POLYLINE_PFACE:
    case DWG_TYPE_POLYLINE_MESH:
      return DWG_TYPE_POLYLINE_r11;
    case DWG_TYPE_VERTEX_2D:
    case DWG_TYPE_VERTEX_3D:
    case DWG_TYPE_VERTEX_MESH:
    case DWG_TYPE_VERTEX_PFACE:
    case DWG_TYPE_VERTEX_PFACE_FACE:
      return DWG_TYPE_VERTEX_r11;
    case DWG_TYPE__3DLINE:
      return DWG_TYPE_3DLINE_r11;
    case DWG_TYPE__3DFACE:
      return DWG_TYPE_3DFACE_r11;
    case DWG_TYPE_DIMENSION_ORDINATE:
    case DWG_TYPE_DIMENSION_LINEAR:
    case DWG_TYPE_DIMENSION_ALIGNED:
    case DWG_TYPE_DIMENSION_ANG2LN:
    case DWG_TYPE_DIMENSION_ANG3PT:
    case DWG_TYPE_DIMENSION_DIAMETER:
    case DWG_TYPE_DIMENSION_RADIUS:
      return DWG_TYPE_DIMENSION_r11;
    case DWG_TYPE_VIEWPORT:
      return DWG_TYPE_VIEWPORT_r11;
    case DWG_TYPE_UNUSED:
      return DWG_TYPE_UNUSED_r11;
    default:
      return DWG_TYPE_UNKNOWN_r11;
    }
}

// The extrusion of a preR13 entity is optional, stored only with its option
// bit. Set the bit for each normal other than the default 0,0,1, also when
// the other option bits are already set (GH #1638).
static void
preR13_extrusion_opts (Dwg_Object *restrict obj)
{
  const BITCODE_3BD *ext;
  BITCODE_RS opt;
  Dwg_Object_Entity *_ent = obj->tio.entity;
  switch (obj->fixedtype)
    {
#define EXTRUSION_OPT(token, bit)                                             \
  case DWG_TYPE_##token:                                                      \
    ext = &_ent->tio.token->extrusion;                                        \
    opt = bit;                                                                \
    break
      EXTRUSION_OPT (TEXT, OPTS_R11_TEXT_HAS_EXTRUSION);
      EXTRUSION_OPT (ATTRIB, OPTS_R11_ATTRIB_HAS_EXTRUSION);
      EXTRUSION_OPT (ATTDEF, OPTS_R11_ATTDEF_HAS_EXTRUSION);
      EXTRUSION_OPT (INSERT, OPTS_R11_INSERT_HAS_EXTRUSION);
      EXTRUSION_OPT (POLYLINE_2D, OPTS_R11_POLYLINE_HAS_EXTRUSION);
      EXTRUSION_OPT (POLYLINE_3D, OPTS_R11_POLYLINE_HAS_EXTRUSION);
      EXTRUSION_OPT (ARC, OPTS_R11_ARC_HAS_EXTRUSION);
      EXTRUSION_OPT (CIRCLE, OPTS_R11_CIRCLE_HAS_EXTRUSION);
      EXTRUSION_OPT (LINE, OPTS_R11_LINE_HAS_EXTRUSION);
      EXTRUSION_OPT (POINT, OPTS_R11_POINT_HAS_EXTRUSION);
      EXTRUSION_OPT (SOLID, OPTS_R11_SOLID_HAS_EXTRUSION);
      EXTRUSION_OPT (TRACE, OPTS_R11_SOLID_HAS_EXTRUSION);
      EXTRUSION_OPT (DIMENSION_LINEAR, OPTS_R11_DIMENSION_HAS_EXTRUSION);
      EXTRUSION_OPT (DIMENSION_RADIUS, OPTS_R11_DIMENSION_HAS_EXTRUSION);
      EXTRUSION_OPT (DIMENSION_DIAMETER, OPTS_R11_DIMENSION_HAS_EXTRUSION);
#undef EXTRUSION_OPT
    default:
      return;
    }
  // neither the default nor an unset one
  if (ext->x != 0.0 || ext->y != 0.0 || (ext->z != 0.0 && ext->z != 1.0))
    {
      _ent->opts_r11 |= opt;
      LOG_TRACE ("%s.opts_r11 |= 0x%x (extrusion)\n", obj->name,
                 (unsigned)opt);
    }
}

/* The common fields of a pre-R13 entity, which a r13+ entity has elsewhere:
   the elevation, thickness, color, linetype and the paperspace flag. */
static void
preR13_common_from_later (Dwg_Object *restrict obj)
{
  Dwg_Object_Entity *_ent = obj->tio.entity;
  const Dwg_Data *dwg = obj->parent;
  const Dwg_Object_Ref *pspace = dwg->header_vars.BLOCK_RECORD_PSPACE;
  double thickness = 0.0;
  // the elevation written by the entity itself as 30, or else as common 38
  double z = 0.0;
  bool is_common_z = false;

  switch (obj->fixedtype)
    {
    case DWG_TYPE_TEXT:
      z = _ent->tio.TEXT->elevation;
      thickness = _ent->tio.TEXT->thickness;
      break;
    case DWG_TYPE_ATTRIB:
      z = _ent->tio.ATTRIB->elevation;
      thickness = _ent->tio.ATTRIB->thickness;
      is_common_z = true;
      break;
    case DWG_TYPE_ATTDEF:
      z = _ent->tio.ATTDEF->elevation;
      thickness = _ent->tio.ATTDEF->thickness;
      is_common_z = true;
      break;
    case DWG_TYPE_INSERT:
      z = _ent->tio.INSERT->ins_pt.z;
      break;
    case DWG_TYPE_ARC:
      z = _ent->tio.ARC->center.z;
      thickness = _ent->tio.ARC->thickness;
      break;
    case DWG_TYPE_CIRCLE:
      z = _ent->tio.CIRCLE->center.z;
      thickness = _ent->tio.CIRCLE->thickness;
      break;
    case DWG_TYPE_LINE:
      thickness = _ent->tio.LINE->thickness;
      break;
    case DWG_TYPE_POINT:
      thickness = _ent->tio.POINT->thickness;
      break;
    case DWG_TYPE_SOLID:
    case DWG_TYPE_TRACE:
      thickness = _ent->tio.TRACE->thickness;
      break;
    case DWG_TYPE_SHAPE:
      z = _ent->tio.SHAPE->ins_pt.z;
      thickness = _ent->tio.SHAPE->thickness;
      is_common_z = true;
      break;
    case DWG_TYPE_POLYLINE_2D:
      z = _ent->tio.POLYLINE_2D->elevation;
      thickness = _ent->tio.POLYLINE_2D->thickness;
      is_common_z = true;
      break;
    case DWG_TYPE_VERTEX_3D:
    case DWG_TYPE_VERTEX_MESH:
    case DWG_TYPE_VERTEX_PFACE:
      z = _ent->tio.VERTEX_3D->point.z;
      break;
    default:
      break;
    }
  if (z != 0.0 && !_ent->elevation_r11)
    {
      _ent->elevation_r11 = z;
      if (is_common_z)
        _ent->flag_r11 |= FLAG_R11_HAS_ELEVATION;
    }
  if (thickness != 0.0 && !_ent->thickness_r11)
    {
      _ent->thickness_r11 = thickness;
      _ent->flag_r11 |= FLAG_R11_HAS_THICKNESS;
    }
  // an index color, not ByLayer (256, or 0 with the method of r2004+) and no
  // true color
  if (!(_ent->flag_r11 & FLAG_R11_HAS_COLOR) && _ent->color.index >= 0
      && _ent->color.index < 256 && _ent->color.method != 0xc2
      && (_ent->color.index || _ent->color.method != 0xc0))
    {
      _ent->color_r11 = (BITCODE_RCd)_ent->color.index;
      _ent->flag_r11 |= FLAG_R11_HAS_COLOR;
    }
  // 0 is ByLayer. ByBlock and Continuous have no handle since r2000
  if (_ent->ltype_flags == 1 && dwg->header_vars.LTYPE_BYBLOCK)
    _ent->ltype = dwg->header_vars.LTYPE_BYBLOCK;
  else if (_ent->ltype_flags == 2 && dwg->header_vars.LTYPE_CONTINUOUS)
    _ent->ltype = dwg->header_vars.LTYPE_CONTINUOUS;
  if (_ent->ltype_flags && _ent->ltype && _ent->ltype->absolute_ref)
    _ent->flag_r11 |= FLAG_R11_HAS_LTYPE;
  if (_ent->entmode == 1
      || (pspace && pspace->absolute_ref && _ent->ownerhandle
          && _ent->ownerhandle->absolute_ref == pspace->absolute_ref))
    _ent->flag_r11 |= FLAG_R11_HAS_PSPACE;
}

/* The option bits which the DWG encoder does not set yet. */
static void
preR13_opts_from_later (Dwg_Object *restrict obj)
{
  Dwg_Object_Entity *_ent = obj->tio.entity;
  switch (obj->fixedtype)
    {
    // The alignment point is only used with an alignment, a r13+ text
    // always has it.
    case DWG_TYPE_TEXT:
      if (_ent->tio.TEXT->style && _ent->tio.TEXT->style->absolute_ref)
        _ent->opts_r11 |= OPTS_R11_TEXT_HAS_STYLE;
      if (!_ent->tio.TEXT->horiz_alignment && !_ent->tio.TEXT->vert_alignment)
        _ent->opts_r11 &= ~OPTS_R11_TEXT_HAS_ALIGNMENT_POINT;
      break;
    case DWG_TYPE_ATTRIB:
      if (_ent->tio.ATTRIB->style && _ent->tio.ATTRIB->style->absolute_ref)
        _ent->opts_r11 |= OPTS_R11_ATTRIB_HAS_STYLE;
      if (!_ent->tio.ATTRIB->horiz_alignment
          && !_ent->tio.ATTRIB->vert_alignment)
        _ent->opts_r11 &= ~OPTS_R11_ATTRIB_HAS_ALIGNMENT_POINT;
      break;
    case DWG_TYPE_ATTDEF:
      if (_ent->tio.ATTDEF->style && _ent->tio.ATTDEF->style->absolute_ref)
        _ent->opts_r11 |= OPTS_R11_ATTDEF_HAS_STYLE;
      if (!_ent->tio.ATTDEF->horiz_alignment
          && !_ent->tio.ATTDEF->vert_alignment)
        _ent->opts_r11 &= ~OPTS_R11_ATTDEF_HAS_ALIGNMENT_POINT;
      break;
    case DWG_TYPE_POINT:
      if (_ent->tio.POINT->x_ang != 0.0)
        _ent->opts_r11 |= OPTS_R11_POINT_HAS_X_ANG;
      break;
    case DWG_TYPE__3DFACE:
      if (_ent->tio._3DFACE->invis_flags)
        _ent->opts_r11 |= 1;
      break;
    case DWG_TYPE_VERTEX_2D:
      {
        const Dwg_Entity_VERTEX_2D *_v = _ent->tio.VERTEX_2D;
        if (_v->start_width != 0.0)
          _ent->opts_r11 |= OPTS_R11_VERTEX_HAS_START_WIDTH;
        if (_v->end_width != 0.0)
          _ent->opts_r11 |= OPTS_R11_VERTEX_HAS_END_WIDTH;
        if (_v->bulge != 0.0)
          _ent->opts_r11 |= OPTS_R11_VERTEX_HAS_BULGE;
        if (_v->tangent_dir != 0.0)
          _ent->opts_r11 |= OPTS_R11_VERTEX_HAS_TANGENT_DIR;
        break;
      }
    case DWG_TYPE_POLYLINE_2D:
      {
        const Dwg_Entity_POLYLINE_2D *_p = _ent->tio.POLYLINE_2D;
        if (_p->start_width != 0.0)
          _ent->opts_r11 |= OPTS_R11_POLYLINE_HAS_START_WIDTH;
        if (_p->end_width != 0.0)
          _ent->opts_r11 |= OPTS_R11_POLYLINE_HAS_END_WIDTH;
        if (_p->curve_type)
          _ent->opts_r11 |= OPTS_R11_POLYLINE_HAS_CURVETYPE;
        break;
      }
    case DWG_TYPE_POLYLINE_3D:
      if (_ent->tio.POLYLINE_3D->curve_type)
        _ent->opts_r11 |= OPTS_R11_POLYLINE_HAS_CURVETYPE;
      break;
    default:
      break;
    }
}

/* Set the option bits of a pre-R13 entity from its field values. Its
   optional fields are only stored in the DWG and written to the DXF with
   their bit, which a DXF and a r13+ DWG do not have. from_dxf: the drawing
   was imported from a DXF. complete: for a r13+ entity written to a pre-R13
   DXF, also the common fields and the bits not encoded yet. */
void
dwg_preR13_entity_opts (Dwg_Object *restrict obj,
                        const Dwg_Version_Type version, const bool from_dxf,
                        const bool complete)
{
  Dwg_Object_Entity *_ent = obj->tio.entity;
  if (complete)
    preR13_common_from_later (obj);
  if (from_dxf
      && (obj->fixedtype == DWG_TYPE_TEXT || obj->fixedtype == DWG_TYPE_INSERT
          || obj->fixedtype == DWG_TYPE_ARC
          || obj->fixedtype == DWG_TYPE_CIRCLE))
    {
      const double z
          = obj->fixedtype == DWG_TYPE_TEXT     ? _ent->tio.TEXT->elevation
            : obj->fixedtype == DWG_TYPE_INSERT ? _ent->tio.INSERT->ins_pt.z
            : obj->fixedtype == DWG_TYPE_ARC    ? _ent->tio.ARC->center.z
                                                : _ent->tio.CIRCLE->center.z;
      if (z != 0.0)
        {
          _ent->elevation_r11 = z;
          _ent->flag_r11 |= FLAG_R11_HAS_ELEVATION;
        }
    }
  if (!_ent->opts_r11)
    {
      switch (obj->fixedtype)
        {
        case DWG_TYPE_TEXT:
          {
            Dwg_Entity_TEXT *_t = _ent->tio.TEXT;
            if (_t->rotation != 0.0)
              _ent->opts_r11 |= 1;
            if (_t->width_factor != 0.0 && _t->width_factor != 1.0)
              _ent->opts_r11 |= 2;
            if (_t->oblique_angle != 0.0)
              _ent->opts_r11 |= 4;
            if (_t->generation)
              _ent->opts_r11 |= 16;
            if (_t->horiz_alignment)
              _ent->opts_r11 |= 32;
            if (_t->alignment_pt.x != 0.0 || _t->alignment_pt.y != 0.0)
              _ent->opts_r11 |= 64;
            if (_t->vert_alignment)
              _ent->opts_r11 |= 256;
            break;
          }
        case DWG_TYPE_INSERT:
          {
            Dwg_Entity_INSERT *_i = _ent->tio.INSERT;
            if (_i->scale.x != 0.0 && _i->scale.x != 1.0)
              _ent->opts_r11 |= 1;
            if (_i->scale.y != 0.0 && _i->scale.y != 1.0)
              _ent->opts_r11 |= 2;
            if (_i->rotation != 0.0)
              _ent->opts_r11 |= 4;
            if (_i->scale.z != 0.0 && _i->scale.z != 1.0)
              _ent->opts_r11 |= 8;
            if (_i->num_cols > 1)
              _ent->opts_r11 |= 16;
            if (_i->num_rows > 1)
              _ent->opts_r11 |= 32;
            if (_i->col_spacing != 0.0)
              _ent->opts_r11 |= 64;
            if (_i->row_spacing != 0.0)
              _ent->opts_r11 |= 128;
            // Sync has_attribs → flag_r11 HAS_ATTRIBS
            if (_i->has_attribs)
              _ent->flag_r11 |= FLAG_R11_HAS_ATTRIBS;
            break;
          }
        case DWG_TYPE_SHAPE:
          {
            Dwg_Entity_SHAPE *_s = _ent->tio.SHAPE;
            if (_s->rotation != 0.0)
              _ent->opts_r11 |= 1;
            if (_s->style)
              _ent->opts_r11 |= 2;
            if (_s->width_factor != 0.0 && _s->width_factor != 1.0)
              _ent->opts_r11 |= 4;
            if (_s->oblique_angle != 0.0)
              _ent->opts_r11 |= 8;
            break;
          }
        case DWG_TYPE_ATTDEF:
          {
            Dwg_Entity_ATTDEF *_a = _ent->tio.ATTDEF;
            if (_a->rotation != 0.0)
              _ent->opts_r11 |= 2;
            if (_a->width_factor != 0.0 && _a->width_factor != 1.0)
              _ent->opts_r11 |= 4;
            if (_a->oblique_angle != 0.0)
              _ent->opts_r11 |= 8;
            if (_a->generation)
              _ent->opts_r11 |= 32;
            if (_a->horiz_alignment)
              _ent->opts_r11 |= 64;
            if (_a->alignment_pt.x != 0.0 || _a->alignment_pt.y != 0.0)
              _ent->opts_r11 |= 128;
            if (_a->vert_alignment)
              _ent->opts_r11 |= 512;
            break;
          }
        case DWG_TYPE_ATTRIB:
          {
            Dwg_Entity_ATTRIB *_a = _ent->tio.ATTRIB;
            if (_a->rotation != 0.0)
              _ent->opts_r11 |= 2;
            if (_a->width_factor != 0.0 && _a->width_factor != 1.0)
              _ent->opts_r11 |= 4;
            if (_a->oblique_angle != 0.0)
              _ent->opts_r11 |= 8;
            if (_a->generation)
              _ent->opts_r11 |= 32;
            if (_a->horiz_alignment)
              _ent->opts_r11 |= 64;
            if (_a->alignment_pt.x != 0.0 || _a->alignment_pt.y != 0.0)
              _ent->opts_r11 |= 128;
            if (_a->vert_alignment)
              _ent->opts_r11 |= 512;
            break;
          }
        case DWG_TYPE_VERTEX_2D:
        case DWG_TYPE_VERTEX_3D:
        case DWG_TYPE_VERTEX_MESH:
        case DWG_TYPE_VERTEX_PFACE:
          {
            Dwg_Entity_VERTEX_2D *_v = _ent->tio.VERTEX_2D;
            if (_v->flag)
              _ent->opts_r11 |= 8; // HAS_FLAG
            if (!_ent->elevation_r11 && _v->point.z != 0.0)
              {
                _ent->elevation_r11 = _v->point.z;
                _ent->flag_r11 |= FLAG_R11_HAS_ELEVATION;
              }
            break;
          }
        case DWG_TYPE_VERTEX_PFACE_FACE:
          {
            Dwg_Entity_VERTEX_PFACE_FACE *_vf = _ent->tio.VERTEX_PFACE_FACE;
            // as dwg_add_VERTEX_PFACE_FACE(): a flag, the 4 indices
            // and no x, y
            if (!_vf->flag)
              _vf->flag = FLAG_VERTEX_PFACE_MESH;
            _ent->opts_r11
                |= OPTS_R11_VERTEX_HAS_FLAG | OPTS_R11_VERTEX_HAS_INDEX1
                   | OPTS_R11_VERTEX_HAS_INDEX2 | OPTS_R11_VERTEX_HAS_INDEX3
                   | OPTS_R11_VERTEX_HAS_INDEX4 | OPTS_R11_VERTEX_HAS_NOT_X_Y;
            break;
          }
        case DWG_TYPE_POLYLINE_2D:
        case DWG_TYPE_POLYLINE_3D:
        case DWG_TYPE_POLYLINE_PFACE:
        case DWG_TYPE_POLYLINE_MESH:
          {
            Dwg_Entity_POLYLINE_2D *_p = _ent->tio.POLYLINE_2D;
            // Always write the polyline flag so ODA can determine
            // the subtype (2D, 3D, MESH, PFACE).  Without the flag
            // field ODA reports "Illegal entity type".
            _ent->opts_r11 |= OPTS_R11_POLYLINE_HAS_FLAG;
            if (_p->has_vertex)
              _ent->flag_r11 |= FLAG_R11_HAS_ATTRIBS;
            // num_m_verts/num_n_verts live at different offsets
            // depending on the entity type (and PFACE calls them
            // numverts/numfaces).  3D has neither.
            if (obj->fixedtype == DWG_TYPE_POLYLINE_PFACE)
              {
                Dwg_Entity_POLYLINE_PFACE *_pf = _ent->tio.POLYLINE_PFACE;
                if (_pf->numverts)
                  _ent->opts_r11 |= OPTS_R11_POLYLINE_HAS_M_VERTS;
                if (_pf->numfaces)
                  _ent->opts_r11 |= OPTS_R11_POLYLINE_HAS_N_VERTS;
              }
            else if (obj->fixedtype == DWG_TYPE_POLYLINE_MESH)
              {
                Dwg_Entity_POLYLINE_MESH *_pm = _ent->tio.POLYLINE_MESH;
                if (_pm->num_m_verts)
                  _ent->opts_r11 |= OPTS_R11_POLYLINE_HAS_M_VERTS;
                if (_pm->num_n_verts)
                  _ent->opts_r11 |= OPTS_R11_POLYLINE_HAS_N_VERTS;
              }
            else if (obj->fixedtype == DWG_TYPE_POLYLINE_2D)
              {
                if (_p->num_m_verts)
                  _ent->opts_r11 |= OPTS_R11_POLYLINE_HAS_M_VERTS;
                if (_p->num_n_verts)
                  _ent->opts_r11 |= OPTS_R11_POLYLINE_HAS_N_VERTS;
              }
            // POLYLINE_3D: no m/n verts
            break;
          }
        case DWG_TYPE_BLOCK:
          {
            // R11 BLOCK entities use opts_r11=4 for HAS_BLOCK_NAME.
            // Pre-r11 files (r2.6, r2.10, r10) stored blocks without
            // name in opts_r11, so don't add it for those versions.
            if (version >= R_11)
              {
                Dwg_Entity_BLOCK *_b = _ent->tio.BLOCK;
                if (!bit_empty_T (_b->name))
                  _ent->opts_r11 |= 4;
                if (!bit_empty_T (_b->xref_pname))
                  _ent->opts_r11 |= 2;
              }
            break;
          }
        case DWG_TYPE_DIMENSION_LINEAR:
        case DWG_TYPE_DIMENSION_ALIGNED:
        case DWG_TYPE_DIMENSION_ANG2LN:
        case DWG_TYPE_DIMENSION_ANG3PT:
        case DWG_TYPE_DIMENSION_RADIUS:
        case DWG_TYPE_DIMENSION_DIAMETER:
        case DWG_TYPE_DIMENSION_ORDINATE:
          {
            // All DIMENSION_* entities share the DIMENSION_COMMON
            // prefix, so any of the tio pointers can read it.
            Dwg_Entity_DIMENSION_ANG2LN *_d = _ent->tio.DIMENSION_ANG2LN;
            // flag low bits encode the subtype, needed by the
            // decoder to pick the right DIMENSION_* layout back.
            // dwg_add_DIMENSION_* never sets DIMENSION_COMMON.flag.
            switch (obj->fixedtype)
              {
              case DWG_TYPE_DIMENSION_ALIGNED:
                _d->flag = (_d->flag & ~15) | 1;
                break;
              case DWG_TYPE_DIMENSION_ANG2LN:
                _d->flag = (_d->flag & ~15) | 2;
                break;
              case DWG_TYPE_DIMENSION_DIAMETER:
                _d->flag = (_d->flag & ~15) | 3;
                break;
              case DWG_TYPE_DIMENSION_RADIUS:
                _d->flag = (_d->flag & ~15) | 4;
                break;
              case DWG_TYPE_DIMENSION_ANG3PT:
                _d->flag = (_d->flag & ~15) | 5;
                break;
              case DWG_TYPE_DIMENSION_ORDINATE:
                _d->flag = (_d->flag & ~15) | 6;
                break;
              default: // DIMENSION_LINEAR: subtype 0
                _d->flag = _d->flag & ~15;
                break;
              }
            if (_d->clone_ins_pt.x != 0.0 || _d->clone_ins_pt.y != 0.0)
              _ent->opts_r11 |= 1;
            // flag is essential to recover the subtype on read-back
            _ent->opts_r11 |= 2;
            if (!bit_empty_T (_d->user_text))
              _ent->opts_r11 |= 4;
            if (_d->text_rotation != 0.0)
              _ent->opts_r11 |= 0x400;
            if (_d->dimstyle)
              _ent->opts_r11 |= 0x8000;
            switch (obj->fixedtype)
              {
              case DWG_TYPE_DIMENSION_LINEAR:
                {
                  Dwg_Entity_DIMENSION_LINEAR *_l = _ent->tio.DIMENSION_LINEAR;
                  if (_l->xline1_pt.x != 0.0 || _l->xline1_pt.y != 0.0
                      || _l->xline1_pt.z != 0.0)
                    _ent->opts_r11 |= 8;
                  if (_l->xline2_pt.x != 0.0 || _l->xline2_pt.y != 0.0
                      || _l->xline2_pt.z != 0.0)
                    _ent->opts_r11 |= 16;
                  if (_l->dim_rotation != 0.0)
                    _ent->opts_r11 |= 0x100;
                  if (_l->oblique_angle != 0.0)
                    _ent->opts_r11 |= 0x200;
                  break;
                }
              case DWG_TYPE_DIMENSION_ALIGNED:
                {
                  Dwg_Entity_DIMENSION_ALIGNED *_a
                      = _ent->tio.DIMENSION_ALIGNED;
                  if (_a->xline1_pt.x != 0.0 || _a->xline1_pt.y != 0.0
                      || _a->xline1_pt.z != 0.0)
                    _ent->opts_r11 |= 8;
                  if (_a->xline2_pt.x != 0.0 || _a->xline2_pt.y != 0.0
                      || _a->xline2_pt.z != 0.0)
                    _ent->opts_r11 |= 16;
                  if (_a->oblique_angle != 0.0)
                    _ent->opts_r11 |= 0x100;
                  break;
                }
              case DWG_TYPE_DIMENSION_ANG2LN:
                {
                  Dwg_Entity_DIMENSION_ANG2LN *_o = _d;
                  if (_o->xline1start_pt.x != 0.0
                      || _o->xline1start_pt.y != 0.0
                      || _o->xline1start_pt.z != 0.0)
                    _ent->opts_r11 |= 8;
                  if (_o->xline1end_pt.x != 0.0 || _o->xline1end_pt.y != 0.0
                      || _o->xline1end_pt.z != 0.0)
                    _ent->opts_r11 |= 16;
                  if (_o->xline2start_pt.x != 0.0
                      || _o->xline2start_pt.y != 0.0
                      || _o->xline2start_pt.z != 0.0)
                    _ent->opts_r11 |= 32;
                  if (_o->xline2end_pt.x != 0.0 || _o->xline2end_pt.y != 0.0
                      || _o->xline2end_pt.z != 0.0)
                    _ent->opts_r11 |= 64;
                  break;
                }
              case DWG_TYPE_DIMENSION_ANG3PT:
                {
                  Dwg_Entity_DIMENSION_ANG3PT *_p = _ent->tio.DIMENSION_ANG3PT;
                  if (_p->xline1_pt.x != 0.0 || _p->xline1_pt.y != 0.0
                      || _p->xline1_pt.z != 0.0)
                    _ent->opts_r11 |= 8;
                  if (_p->xline2_pt.x != 0.0 || _p->xline2_pt.y != 0.0
                      || _p->xline2_pt.z != 0.0)
                    _ent->opts_r11 |= 16;
                  if (_p->center_pt.x != 0.0 || _p->center_pt.y != 0.0
                      || _p->center_pt.z != 0.0)
                    _ent->opts_r11 |= 32;
                  if (_p->xline2end_pt.x != 0.0 || _p->xline2end_pt.y != 0.0)
                    _ent->opts_r11 |= 64;
                  break;
                }
              case DWG_TYPE_DIMENSION_RADIUS:
                {
                  Dwg_Entity_DIMENSION_RADIUS *_r = _ent->tio.DIMENSION_RADIUS;
                  if (_r->first_arc_pt.x != 0.0 || _r->first_arc_pt.y != 0.0
                      || _r->first_arc_pt.z != 0.0)
                    _ent->opts_r11 |= 32;
                  if (_r->leader_len != 0.0)
                    _ent->opts_r11 |= 128;
                  break;
                }
              case DWG_TYPE_DIMENSION_DIAMETER:
                {
                  Dwg_Entity_DIMENSION_DIAMETER *_dia
                      = _ent->tio.DIMENSION_DIAMETER;
                  if (_dia->first_arc_pt.x != 0.0
                      || _dia->first_arc_pt.y != 0.0
                      || _dia->first_arc_pt.z != 0.0)
                    _ent->opts_r11 |= 32;
                  if (_dia->leader_len != 0.0)
                    _ent->opts_r11 |= 128;
                  break;
                }
              case DWG_TYPE_DIMENSION_ORDINATE:
                {
                  Dwg_Entity_DIMENSION_ORDINATE *_ord
                      = _ent->tio.DIMENSION_ORDINATE;
                  if (_ord->feature_location_pt.x != 0.0
                      || _ord->feature_location_pt.y != 0.0
                      || _ord->feature_location_pt.z != 0.0)
                    _ent->opts_r11 |= 8;
                  if (_ord->leader_endpt.x != 0.0
                      || _ord->leader_endpt.y != 0.0
                      || _ord->leader_endpt.z != 0.0)
                    _ent->opts_r11 |= 16;
                  break;
                }
              default:
                break;
              }
            break;
          }
        default:
          break;
        }
    }
  // Sync TRACE/SOLID entity-specific elevation → common elevation_r11
  if (!_ent->elevation_r11
      && (obj->fixedtype == DWG_TYPE_TRACE
          || obj->fixedtype == DWG_TYPE_SOLID))
    {
      BITCODE_RD elev = _ent->tio.TRACE->elevation;
      if (elev != 0.0)
        {
          _ent->elevation_r11 = elev;
          _ent->flag_r11 |= FLAG_R11_HAS_ELEVATION;
        }
    }
  if (version >= R_10)
    preR13_extrusion_opts (obj);
  if (complete)
    preR13_opts_from_later (obj);
}

/* The paperspace block of a layout other than the current one. A pre-R13
   drawing has only one paperspace. */
bool
dwg_is_other_layout_block (const Dwg_Object *restrict hdr,
                           const Dwg_Object *restrict pspace)
{
  BITCODE_T name;
  char *s;
  bool result;
  if (hdr == pspace || hdr->fixedtype != DWG_TYPE_BLOCK_HEADER
      || !hdr->tio.object || !hdr->tio.object->tio.BLOCK_HEADER)
    return false;
  name = hdr->tio.object->tio.BLOCK_HEADER->name;
  s = bit_T_to_utf8 (name);
  result = s && !strncasecmp (s, "*Paper_Space", 12);
  bit_free_T_utf8 (s, name);
  return result;
}

/* For the pre-R13 DXF of a r13+ drawing: set the pre-R13 fields of the
   entity before it is written, and keep the previous ones in saved. */
EXPORT void
dwg_preR13_entity_from_later (Dwg_Object *restrict obj,
                              const Dwg_Version_Type version,
                              Dwg_PreR13_Fields *restrict saved)
{
  const Dwg_Object_Entity *_ent = obj->tio.entity;
  saved->ltype = _ent->ltype;
  saved->elevation_r11 = _ent->elevation_r11;
  saved->thickness_r11 = _ent->thickness_r11;
  saved->opts_r11 = _ent->opts_r11;
  saved->flag_r11 = _ent->flag_r11;
  dwg_preR13_entity_opts (obj, version, false, true);
}

/* And leave the entity as it was, for the later versions and dwg_free. */
EXPORT void
dwg_preR13_entity_restore (Dwg_Object *restrict obj,
                           const Dwg_PreR13_Fields *restrict saved)
{
  Dwg_Object_Entity *_ent = obj->tio.entity;
  _ent->ltype = saved->ltype;
  _ent->elevation_r11 = saved->elevation_r11;
  _ent->thickness_r11 = saved->thickness_r11;
  _ent->opts_r11 = saved->opts_r11;
  _ent->flag_r11 = saved->flag_r11;
}

#if 0
// from >2000 to 2000-r13, no relative refs,. FIXME: except prev,next links.
// only with older objects, not class objects.
static void
downconvert_relative_handle (BITCODE_H ref, Dwg_Object *restrict obj)
{
  if (!obj)
    return;
  /*
  if (obj->type >= 500
      && obj->fixedtype != DWG_TYPE_DICTIONARYWDFLT
      && obj->fixedtype != DWG_TYPE_PLACEHOLDER
      && obj->fixedtype != DWG_TYPE_LAYOUT
      && obj->fixedtype != DWG_TYPE_MATERIAL
      && obj->fixedtype != DWG_TYPE_TABLESTYLE
      && obj->fixedtype != DWG_TYPE_DICTIONARYVAR)
    return;
  */
  assert (ref->handleref.code > 5);
  if (ref->absolute_ref)
    {
      ref->handleref.value = ref->absolute_ref;
      ref->handleref.code = 4;
      dwg_set_handle_size (&ref->handleref);
      return;
    }
  else
    {
      assert (obj);
      switch (ref->handleref.code)
        {
        case 6:
          ref->handleref.value = obj->handle.value + 1;
          dwg_set_handle_size (&ref->handleref);
          break;
        case 8:
          ref->handleref.value = obj->handle.value - 1;
          break;
        case 10:
          ref->handleref.value = obj->handle.value + ref->handleref.value;
          break;
        case 12:
          ref->handleref.value = (obj->handle.value - ref->handleref.value);
          break;
        case 14: // eg 2007 REGION.history_id (some very high number)
          ref->handleref.value = obj->handle.value;
          break;
        default:
          return;
        }
      ref->handleref.code = 4;
      dwg_set_handle_size (&ref->handleref);
    }
}
#endif

// Add n empty EED items and the terminating one. Returns the first new item,
// or NULL on out of memory.
static Dwg_Eed *
eed_extend (Dwg_Eed *restrict *restrict eedp, BITCODE_BL *restrict num_eed,
            BITCODE_BL n)
{
  BITCODE_BL idx = *num_eed;
  Dwg_Eed *eed = (Dwg_Eed *)realloc (*eedp, (idx + n + 1) * sizeof (Dwg_Eed));
  if (!eed)
    return NULL;
  memset (&eed[idx], 0, (n + 1) * sizeof (Dwg_Eed));
  *eedp = eed;
  *num_eed = idx + n;
  return &eed[idx];
}

static bool
eed_item (Dwg_Eed *restrict eed, const BITCODE_RC code, const size_t size)
{
  // at least the whole union, the compiler knows the type of the pointer
  eed->data = (Dwg_Eed_Data *)calloc (
      1, size < sizeof (Dwg_Eed_Data) ? sizeof (Dwg_Eed_Data) : size);
  if (!eed->data)
    return false;
  eed->data->code = code;
  return true;
}

static bool
eed_item_70 (Dwg_Eed *restrict eed, const BITCODE_RS value)
{
  if (!eed_item (eed, 70, 3))
    return false;
  eed->data->u.eed_70.rs = value;
  return true;
}

static bool
eed_item_11 (Dwg_Eed *restrict eed, const double x, const double y,
             const double z)
{
  if (!eed_item (eed, 11, 1 + 3 * sizeof (double)))
    return false;
  eed->data->u.eed_10.point.x = x;
  eed->data->u.eed_10.point.y = y;
  eed->data->u.eed_10.point.z = z;
  return true;
}

// The handle of the APPID, added when missing. This may move the objects.
static BITCODE_RLL
eed_appid_handle (Dwg_Data *restrict dwg, const char *restrict name)
{
  BITCODE_H hdl = dwg_find_tablehandle_silent (dwg, name, "APPID");
  if (hdl)
    {
      LOG_TRACE ("Use APPID.%s (" FORMAT_RLLx ")\n", name,
                 (BITCODE_RLL)hdl->handleref.value);
      return hdl->handleref.value;
    }
  else
    {
      Dwg_Object_APPID *appid = dwg_add_APPID (dwg, name);
      BITCODE_RLL value = dwg_obj_generic_handlevalue (appid);
      LOG_TRACE ("Added APPID.%s (" FORMAT_RLLx ")\n", name, value);
      return value;
    }
}

static bool
is_default_material (const BITCODE_T name)
{
  return bit_eq_T (name, "ByLayer") || bit_eq_T (name, "ByBlock");
}

// from >2007 to 2000, no Texture_diffusemap, translucence, ...
// The ACAD EED of ODA's r2000 MATERIALs is: 70 -1, 70 3, 70 x, 0 "", 71 y, 70
// 0 ByLayer and ByBlock have none, "Global" has x=0, y=0. Other materials have
// x in {0, 1, 4} and y in {0, 8, 64, 72}, but what they mean is not known.
// We use the most common for user materials: x=1, y=0.
void
dwg_downgrade_MATERIAL (Dwg_Object *obj)
{
  Dwg_Data *dwg = obj->parent;
  Dwg_Object_Object *oo;
  Dwg_Eed *eed;
  BITCODE_RLL eedhdl;
  BITCODE_BL oindex;
  BITCODE_T name;

  if (!obj || obj->fixedtype != DWG_TYPE_MATERIAL || !obj->tio.object
      || !obj->tio.object->tio.MATERIAL)
    {
      LOG_ERROR ("Invalid type %s (%u) for dwg_downgrade_MATERIAL",
                 obj ? dwg_type_name (obj->fixedtype) : "",
                 obj ? obj->fixedtype : 0);
      return;
    }
  name = obj->tio.object->tio.MATERIAL->name;
  if (is_default_material (name))
    return;
  oindex = obj->index;
  eedhdl = eed_appid_handle (dwg, "ACAD");
  // obj may have moved, but dirty_refs is 0 (a dirty_objs is useless)
  obj = &dwg->object[oindex];
  if (obj->fixedtype != DWG_TYPE_MATERIAL || !obj->tio.object)
    {
      LOG_ERROR ("Invalid type %s (%u) for dwg_downgrade_MATERIAL",
                 dwg_type_name (obj->fixedtype), obj->fixedtype);
      return;
    }
  oo = obj->tio.object;
  if (dwg_has_eed_appid (oo, eedhdl))
    return;
  LOG_TRACE ("Downgrade MATERIAL " FORMAT_RLLx
             ". Add ACAD EED from %d to %d values\n",
             obj->handle.value, oo->num_eed, oo->num_eed + 6);
  eed = eed_extend (&oo->eed, &oo->num_eed, 6);
  if (!eed)
    return;
  dwg_add_handle (&eed[0].handle, 5, eedhdl, NULL);
  eed[0].size = 21;
  eed_item_70 (&eed[0], 65535); // -1
  eed_item_70 (&eed[1], 3);
  eed_item_70 (&eed[2], bit_eq_T (name, "Global") ? 0 : 1);
  // an empty string: length and codepage 0
  eed_item (&eed[3], 0, 6);
  if (eed_item (&eed[4], 71, 5))
    eed[4].data->u.eed_71.rl = 0;
  eed_item_70 (&eed[5], 0);
}

// from >2007 to 2000: an entity with a material (not ByLayer) gets the
// default mapper EEDs, as ODA does:
// ACAD_MATERIAL_MAPPER: 70 2, 70 0, 70 0, 4x 11 (an identity matrix 4x3)
// ACAD_MATERIAL_MAPPER_2: 70 0, 70 0
// There is no "RTMaterial" EED in any ODA sample, the link to the material
// is lost in r2000.
void
dwg_downgrade_entity_material (Dwg_Data *restrict dwg, const BITCODE_BL oindex)
{
  Dwg_Object *obj = &dwg->object[oindex];
  Dwg_Object_Entity *ent;
  Dwg_Object *mat;
  Dwg_Eed *eed;
  BITCODE_RLL hdl1, hdl2;

  if (obj->supertype != DWG_SUPERTYPE_ENTITY || !(ent = obj->tio.entity)
      || !ent->material || !ent->material->absolute_ref)
    return;
  mat = dwg_ref_object_silent (dwg, ent->material);
  if (!mat || mat->fixedtype != DWG_TYPE_MATERIAL || !mat->tio.object
      || !mat->tio.object->tio.MATERIAL
      || is_default_material (mat->tio.object->tio.MATERIAL->name))
    return;
  hdl1 = eed_appid_handle (dwg, "ACAD_MATERIAL_MAPPER");
  hdl2 = eed_appid_handle (dwg, "ACAD_MATERIAL_MAPPER_2");
  // the objects may have moved
  obj = &dwg->object[oindex];
  ent = obj->tio.entity;
  if (!ent)
    return;
  for (BITCODE_BL i = 0; i < ent->num_eed; i++)
    if (ent->eed[i].handle.value == hdl1)
      return;
  LOG_TRACE ("Add MATERIAL_MAPPER EED to %s " FORMAT_RLLx "\n", obj->name,
             obj->handle.value);
  eed = eed_extend (&ent->eed, &ent->num_eed, 7 + 2);
  if (!eed)
    return;
  dwg_add_handle (&eed[0].handle, 5, hdl1, NULL);
  eed[0].size = 3 * 3 + 4 * (1 + 3 * sizeof (double));
  eed_item_70 (&eed[0], 2);
  eed_item_70 (&eed[1], 0);
  eed_item_70 (&eed[2], 0);
  eed_item_11 (&eed[3], 0.0, 0.0, 0.0);
  eed_item_11 (&eed[4], 1.0, 0.0, 0.0);
  eed_item_11 (&eed[5], 0.0, 1.0, 0.0);
  eed_item_11 (&eed[6], 0.0, 0.0, 1.0);
  dwg_add_handle (&eed[7].handle, 5, hdl2, NULL);
  eed[7].size = 2 * 3;
  eed_item_70 (&eed[7], 0);
  eed_item_70 (&eed[8], 0);
}

/* GH #223: The DIMSTYLE variables with a field only since r2007 are kept by
   r2000-r2004 as EED, one APPID each, with the DXF group code of the
   variable in a 1070 and then its value. ODA writes them in this order, and
   only the set ones. r13/r14 have none. */
enum dimstyle_var
{
  DSTYLE_TEXT_FILL,     // DIMTFILL, and the DIMTFILLCLR with fill mode 2
  DSTYLE_EXT_ENABLED,   // DIMFXLON
  DSTYLE_EXT_LENGTH,    // DIMFXL, only with DIMFXLON
  DSTYLE_JOGANGLE,      // DIMJOGANG
  DSTYLE_ARC_SYMBOL,    // DIMARCSYM
  DSTYLE_LINETYPE,      // DIMLTYPE
  DSTYLE_EXT1_LINETYPE, // DIMLTEX1
  DSTYLE_EXT2_LINETYPE, // DIMLTEX2
  DSTYLE_NUM_VARS
};
static const struct
{
  const char *appid;
  BITCODE_RS code;
} dimstyle_var_eed[DSTYLE_NUM_VARS] = {
  { "ACAD_DSTYLE_DIMTEXT_FILL", 376 },
  { "ACAD_DSTYLE_DIMEXT_ENABLED", 383 },
  { "ACAD_DSTYLE_DIMEXT_LENGTH", 378 },
  { "ACAD_DSTYLE_DIMJOGGED_JOGANGLE_SYMBOL", 384 },
  { "ACAD_DSTYLE_DIMARC_LENGTH_SYMBOL", 379 },
  { "ACAD_DSTYLE_DIM_LINETYPE", 380 },
  { "ACAD_DSTYLE_DIM_EXT1_LINETYPE", 381 },
  { "ACAD_DSTYLE_DIM_EXT2_LINETYPE", 382 },
};
// with DIMTFILL 2: the DIMTFILLCLR as 1004 binary chunk
#define DSTYLE_TEXT_FILL_COLOR 377
// the AcCmColor in the 1004: RL size, RL 1, RL method and color, 12 zeros
#define DSTYLE_COLOR_SIZE 24
// the default DIMJOGANG 45°, which ODA does not write
#define DSTYLE_DEFAULT_JOGANG (M_PI / 4.0)

static bool
dimstyle_var_is_set (const Dwg_Object_DIMSTYLE *restrict _obj,
                     const enum dimstyle_var var)
{
  switch (var)
    {
    case DSTYLE_TEXT_FILL:
      return _obj->DIMTFILL != 0;
    case DSTYLE_EXT_ENABLED:
    case DSTYLE_EXT_LENGTH:
      return _obj->DIMFXLON != 0;
    case DSTYLE_JOGANGLE:
      return _obj->DIMJOGANG != 0.0
             && fabs (_obj->DIMJOGANG - DSTYLE_DEFAULT_JOGANG) > 1e-9;
    case DSTYLE_ARC_SYMBOL:
      return _obj->DIMARCSYM != 0;
    case DSTYLE_LINETYPE:
      return _obj->DIMLTYPE && _obj->DIMLTYPE->absolute_ref;
    case DSTYLE_EXT1_LINETYPE:
      return _obj->DIMLTEX1 && _obj->DIMLTEX1->absolute_ref;
    case DSTYLE_EXT2_LINETYPE:
      return _obj->DIMLTEX2 && _obj->DIMLTEX2->absolute_ref;
    case DSTYLE_NUM_VARS:
    default:
      return false;
    }
}

// The method byte and the color, as in the r2004+ CMC
static BITCODE_BL
dimstyle_color_rgbm (const Dwg_Color *restrict color)
{
  if (color->rgb & 0xFF000000)
    return color->rgb;
  if (color->method == 0xc2)
    return 0xC2000000 | (color->rgb & 0x00FFFFFF);
  if (color->index == 256)
    return 0xC0000000;
  if (color->index <= 0)
    return 0xC1000000;
  return 0xC3000000 | (color->index & 0xff);
}

// Add the ACAD_DSTYLE_* EED of the set r2007+ variables to the DIMSTYLE
// object at oindex, and the missing APPIDs. Not if the EED is already there,
// e.g. from a r2000 DWG.
static void
dimstyle_vars_to_eed (Dwg_Data *restrict dwg, const BITCODE_BL oindex)
{
  BITCODE_RLL hdl[DSTYLE_NUM_VARS];
  bool add[DSTYLE_NUM_VARS];
  Dwg_Object *obj = &dwg->object[oindex];
  Dwg_Object_Object *oo;
  Dwg_Object_DIMSTYLE *_obj = obj->tio.object->tio.DIMSTYLE;
  Dwg_Eed *eed;
  BITCODE_BL n = 0;
  unsigned i, k;

  for (i = 0; i < DSTYLE_NUM_VARS; i++)
    {
      add[i] = dimstyle_var_is_set (_obj, (enum dimstyle_var)i);
      // may move the objects
      hdl[i] = add[i] ? eed_appid_handle (dwg, dimstyle_var_eed[i].appid) : 0;
    }
  obj = &dwg->object[oindex];
  oo = obj->tio.object;
  _obj = oo->tio.DIMSTYLE;
  for (i = 0; i < DSTYLE_NUM_VARS; i++)
    {
      if (add[i] && dwg_has_eed_appid (oo, hdl[i]))
        add[i] = false;
      if (add[i])
        n += i == DSTYLE_TEXT_FILL && _obj->DIMTFILL == 2 ? 4 : 2;
    }
  if (!n)
    return;
  LOG_TRACE ("Add %u ACAD_DSTYLE EED to DIMSTYLE " FORMAT_RLLx "\n",
             (unsigned)n, obj->handle.value);
  eed = eed_extend (&oo->eed, &oo->num_eed, n);
  if (!eed)
    return;
  for (i = k = 0; i < DSTYLE_NUM_VARS; i++)
    {
      Dwg_Eed *e = &eed[k];
      if (!add[i])
        continue;
      dwg_add_handle (&e[0].handle, 5, hdl[i], NULL);
      eed_item_70 (&e[0], dimstyle_var_eed[i].code);
      e[0].size = 3;
      switch ((enum dimstyle_var)i)
        {
        case DSTYLE_TEXT_FILL:
          eed_item_70 (&e[1], _obj->DIMTFILL);
          e[0].size += 3;
          if (_obj->DIMTFILL == 2)
            {
              const BITCODE_BL rgbm = dimstyle_color_rgbm (&_obj->DIMTFILLCLR);
              eed_item_70 (&e[2], DSTYLE_TEXT_FILL_COLOR);
              if (eed_item (&e[3], 4, 2 + DSTYLE_COLOR_SIZE))
                {
                  unsigned char *d = e[3].data->u.eed_4.data;
                  e[3].data->u.eed_4.length = DSTYLE_COLOR_SIZE;
                  d[0] = DSTYLE_COLOR_SIZE;
                  d[4] = 1;
                  d[8] = rgbm & 0xff;
                  d[9] = (rgbm >> 8) & 0xff;
                  d[10] = (rgbm >> 16) & 0xff;
                  d[11] = (rgbm >> 24) & 0xff;
                }
              e[0].size += 3 + 2 + DSTYLE_COLOR_SIZE;
              k += 2;
            }
          break;
        case DSTYLE_EXT_ENABLED:
          eed_item_70 (&e[1], _obj->DIMFXLON);
          e[0].size += 3;
          break;
        case DSTYLE_ARC_SYMBOL:
          eed_item_70 (&e[1], _obj->DIMARCSYM);
          e[0].size += 3;
          break;
        case DSTYLE_EXT_LENGTH:
        case DSTYLE_JOGANGLE:
          if (eed_item (&e[1], 40, 1 + sizeof (double)))
            e[1].data->u.eed_40.real
                = i == DSTYLE_JOGANGLE ? _obj->DIMJOGANG : _obj->DIMFXL;
          e[0].size += 1 + sizeof (double);
          break;
        case DSTYLE_LINETYPE:
        case DSTYLE_EXT1_LINETYPE:
        case DSTYLE_EXT2_LINETYPE:
          if (eed_item (&e[1], 5, 1 + 8))
            e[1].data->u.eed_5.entity
                = i == DSTYLE_LINETYPE        ? _obj->DIMLTYPE->absolute_ref
                  : i == DSTYLE_EXT1_LINETYPE ? _obj->DIMLTEX1->absolute_ref
                                              : _obj->DIMLTEX2->absolute_ref;
          e[0].size += 1 + 8;
          break;
        case DSTYLE_NUM_VARS:
        default:
          break;
        }
      k += 2;
    }
}

// The variable of an ACAD_DSTYLE_* EED section, by its first 1070 group
// code. DSTYLE_NUM_VARS if it is none of them, e.g. ACAD_DSTYLE_DIMJAG,
// which has no field in any version.
static enum dimstyle_var
dimstyle_eed_var (Dwg_Data *restrict dwg, const Dwg_Eed *restrict eed)
{
  Dwg_Object *appid;
  char *name;
  bool is_dstyle;
  unsigned i;

  if (!eed->size || !eed->data || eed->data->code != 70)
    return DSTYLE_NUM_VARS;
  for (i = 0; i < DSTYLE_NUM_VARS; i++)
    if (eed->data->u.eed_70.rs == dimstyle_var_eed[i].code)
      break;
  if (i == DSTYLE_NUM_VARS)
    return DSTYLE_NUM_VARS;
  // R13/R14 have the APPID names cut, as ACAD_DSTYLE_DIMJOGGED_JOGA
  appid = dwg_resolve_handle (dwg, eed->handle.value);
  if (!appid || appid->fixedtype != DWG_TYPE_APPID || !appid->tio.object
      || !appid->tio.object->tio.APPID)
    return DSTYLE_NUM_VARS;
  name = bit_T_to_utf8 (appid->tio.object->tio.APPID->name);
  is_dstyle = name && !strncmp (name, "ACAD_DSTYLE_", 12);
  bit_free_T_utf8 (name, appid->tio.object->tio.APPID->name);
  return is_dstyle ? (enum dimstyle_var)i : DSTYLE_NUM_VARS;
}

// Set the DIMSTYLE fields from the ACAD_DSTYLE_* EED of a pre-r2007
// drawing, and remove that EED, as ODA does. The variables without EED get
// their default.
static void
dimstyle_eed_to_vars (Dwg_Data *restrict dwg, Dwg_Object *restrict obj)
{
  Dwg_Object_Object *oo = obj->tio.object;
  Dwg_Object_DIMSTYLE *_obj = oo->tio.DIMSTYLE;
  BITCODE_BL i = 0;

  if (_obj->DIMJOGANG == 0.0)
    _obj->DIMJOGANG = DSTYLE_DEFAULT_JOGANG;
  if (_obj->DIMFXL == 0.0)
    _obj->DIMFXL = 1.0;
  while (i < oo->num_eed)
    {
      BITCODE_BL end = i + 1, j;
      bool valid = true;
      while (end < oo->num_eed && !oo->eed[end].size)
        end++;
      if (dimstyle_eed_var (dwg, &oo->eed[i]) == DSTYLE_NUM_VARS)
        {
          i = end;
          continue;
        }
      // pairs of 1070 group code and value
      for (j = i; j < end; j++)
        if (!oo->eed[j].data
            || ((j - i) % 2 == 0 && oo->eed[j].data->code != 70))
          valid = false;
      if (!valid || (end - i) % 2)
        {
          i = end;
          continue;
        }
      for (j = i; j < end; j += 2)
        {
          const BITCODE_RS code = oo->eed[j].data->u.eed_70.rs;
          const Dwg_Eed_Data *v = oo->eed[j + 1].data;
          LOG_TRACE ("DIMSTYLE " FORMAT_RLLx " EED %u => ", obj->handle.value,
                     (unsigned)code);
          if (v->code == 70)
            {
              if (code == 376)
                _obj->DIMTFILL = v->u.eed_70.rs;
              else if (code == 379)
                _obj->DIMARCSYM = v->u.eed_70.rs;
              else if (code == 383)
                _obj->DIMFXLON = v->u.eed_70.rs ? 1 : 0;
              LOG_TRACE ("%u\n", (unsigned)v->u.eed_70.rs);
            }
          else if (v->code == 40)
            {
              if (code == 378)
                _obj->DIMFXL = v->u.eed_40.real;
              else if (code == 384)
                _obj->DIMJOGANG = v->u.eed_40.real;
              LOG_TRACE ("%f\n", v->u.eed_40.real);
            }
          else if (v->code == 5)
            {
              BITCODE_H ref
                  = dwg_add_handleref (dwg, 5, v->u.eed_5.entity, NULL);
              if (code == 380)
                _obj->DIMLTYPE = ref;
              else if (code == 381)
                _obj->DIMLTEX1 = ref;
              else if (code == 382)
                _obj->DIMLTEX2 = ref;
              // unresolved, the DXF writers need its obj
              dwg->dirty_refs = 1;
              LOG_TRACE (FORMAT_RLLx "\n", v->u.eed_5.entity);
            }
          else if (v->code == 4 && code == DSTYLE_TEXT_FILL_COLOR
                   && v->u.eed_4.length >= 12)
            {
              const unsigned char *d = v->u.eed_4.data;
              Dwg_Color *color = &_obj->DIMTFILLCLR;
              color->rgb = (BITCODE_BL)d[8] | ((BITCODE_BL)d[9] << 8)
                           | ((BITCODE_BL)d[10] << 16)
                           | ((BITCODE_BL)d[11] << 24);
              color->method = (Dwg_Color_Method)(color->rgb >> 24);
              color->index = color->method == 0xc0   ? 256
                             : color->method == 0xc1 ? 0
                             : color->method == 0xc2
                                 ? (BITCODE_BSd)bit_nearest_aci (color->rgb)
                                 : (BITCODE_BSd)(color->rgb & 0xff);
              LOG_TRACE ("color 0x%x\n", (unsigned)color->rgb);
            }
          else
            LOG_TRACE ("ignored\n");
        }
      for (j = i; j < end; j++)
        {
          free (oo->eed[j].data);
          free (oo->eed[j].raw);
        }
      memmove (&oo->eed[i], &oo->eed[end],
               (oo->num_eed - end) * sizeof (Dwg_Eed));
      oo->num_eed -= end - i;
    }
  if (!oo->num_eed && oo->eed)
    {
      free (oo->eed);
      oo->eed = NULL;
    }
}

/* GH #223: Convert the DIMSTYLE fields which r2000-r2004 have not to their
   ACAD_DSTYLE_* EED, or back. In place, as the other conversions for the
   DWG encoder and the DXF writers. A second writer finds the EED already
   added resp. removed. */
void
dwg_convert_DIMSTYLE_vars (Dwg_Data *restrict dwg,
                           const Dwg_Version_Type from_version,
                           const Dwg_Version_Type version)
{
  const bool down
      = version >= R_2000b && version < R_2007 && from_version >= R_2007;
  const bool up = version >= R_2007 && from_version < R_2007;
  if (!down && !up)
    return;
  for (BITCODE_BL i = 0; i < dwg->num_objects; i++)
    {
      Dwg_Object *obj = &dwg->object[i];
      if (obj->fixedtype != DWG_TYPE_DIMSTYLE || !obj->tio.object
          || !obj->tio.object->tio.DIMSTYLE)
        continue;
      if (down)
        dimstyle_vars_to_eed (dwg, i); // may add APPIDs
      else
        dimstyle_eed_to_vars (dwg, obj);
    }
}

// up or downconvert from/to 256/512 bytes
void
dwg_convert_LTYPE_strings_area (const Dwg_Data *restrict dwg,
                                Dwg_Object_LTYPE *restrict _obj)
{
  // add_LTYPE_dashes builds strings_area for DXF input sized by the source
  // (header.version during the read): exactly 256 for a <=r2004 source, 512
  // for a >=r2007 source. The <=r2004 -> r2007 upconvert reads old[0..255] and
  // writes new[i*2], safe on a 256-byte buffer, and is required so a <=r2004
  // source is not written past its 256-byte allocation for a r2007+ target
  // (GH #1486). The r2007 -> <=r2004 downconvert instead reads old[i*2] up to
  // index 510, which would overread a 256-byte DXF buffer, so it stays skipped
  // for DXF input.
  // The area is converted in place, and each writer of a drawing comes
  // here: once converted it has the size of the target, not of the source
  // anymore. A second writer must not convert it again, the downconvert
  // would read 512 bytes of the 256.
  const bool is_wide = dwg->header.version > R_2004;
  BITCODE_BS size = _obj->strings_area_size;
  if (!size)
    {
      if ((dwg->opts & DWG_OPTS_INDXF)
          && !(dwg->header.from_version <= R_2004 && is_wide))
        return;
      size = dwg->header.from_version <= R_2004 ? 256 : 512;
    }
  _obj->strings_area_size = is_wide ? 512 : 256;
  if (size == 256 && is_wide)
    {
      // upconvert to 512
      BITCODE_TF old = _obj->strings_area;
      bool has_text = false;
      // R2007+ has the area only when a dash has a text (shape_flag 2),
      // and AutoCAD reads it only then: written for every line type that
      // had the 256 bytes of R13-R2004, the object was 512 bytes too long
      // and AutoCAD refused the drawing (accoreconsole, ErrorStatus 53)
      for (BITCODE_BS i = 0; _obj->dashes && i < _obj->numdashes; i++)
        if (_obj->dashes[i].shape_flag & 2)
          has_text = true;
      if (!old || !has_text)
        {
          free (old);
          _obj->strings_area = NULL;
          _obj->has_strings_area = 0;
          return;
        }
      _obj->strings_area = (BITCODE_TF)calloc (1, 512);
      if (!_obj->strings_area)
        {
          _obj->has_strings_area = 0;
          free (old);
          return;
        }
      _obj->has_strings_area = 1;
      for (int i = 0; i < 256; i++)
        {
          _obj->strings_area[i * 2] = old[i];
        }
      free (old);
    }
  else if (size == 512 && !is_wide)
    {
      // downconvert to 256
      BITCODE_TF old = _obj->strings_area;
      if (!old)
        _obj->has_strings_area = 0;
      _obj->strings_area = (BITCODE_TF)calloc (1, 256);
      if (!_obj->strings_area || !old)
        { // all empty
          if (old)
            free (old);
          if (_obj->strings_area)
            free (_obj->strings_area);
          _obj->strings_area = NULL;
          return;
        }
      _obj->has_strings_area = 1;
      for (int i = 0; i < 256; i++)
        {
          _obj->strings_area[i] = old[i * 2];
        }
      free (old);
    }
}
