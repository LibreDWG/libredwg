/*****************************************************************************/
/*  LibreDWG - free implementation of the DWG file format                    */
/*                                                                           */
/*  Copyright (C) 2009-2020 Free Software Foundation, Inc.                   */
/*                                                                           */
/*  This library is free software, licensed under the terms of the GNU       */
/*  General Public License as published by the Free Software Foundation,     */
/*  either version 3 of the License, or (at your option) any later version.  */
/*  You should have received a copy of the GNU General Public License        */
/*  along with this program.  If not, see <http://www.gnu.org/licenses/>.    */
/*****************************************************************************/

/*
 * encode.h: encoding function prototypes, write from dwg to dat buffer.
 * written by Felipe Castro
 * modified by Felipe Corrêa da Silva Sances
 * modified by Rodrigo Rodrigues da Silva
 * modified by Reini Urban
 */

#ifndef ENCODE_H
#define ENCODE_H

#include "bits.h"
#include "dwg.h"

/* only when the versions mismatch */
#define ENCODE_UNKNOWN_AS_DUMMY

#ifdef IN_DXF_H
#  error in_dxf.h must be included after __FILE__ because of FORMAT_BD
#endif

EXPORT int dwg_encode (Dwg_Data *restrict dwg, Bit_Chain *restrict dat);

/** Returns the class for the object.
    First searching class by name, not offset
    because indxf has a different class order. Fixes up the obj->type then.
    Also searches via dxfname aliases, like DICTIONARYWDFLT =>
   ACDBDICTIONARYWDFLT and fixes up obj->type also then. If obj->dxfname is
   NULL, the search is done by index, without any fixups.
 */
Dwg_Class *dwg_encode_get_class (Dwg_Data *restrict dwg,
                                 Dwg_Object *restrict obj);

Dwg_Object *find_prev_entity (Dwg_Object *obj);
void in_postprocess_handles (Dwg_Object *restrict obj);
void in_postprocess_SEQEND (Dwg_Object *restrict obj, BITCODE_BL num_owned,
                            BITCODE_H *owned);
void dwg_set_dataflags (Dwg_Object *obj);
EXPORT int dwg_encode_unknown_rest (Bit_Chain *restrict dat,
                                    Dwg_Object *restrict obj);
EXPORT int dwg_encode_entity (Dwg_Object *restrict obj, Bit_Chain *dat,
                              Bit_Chain *restrict hdl_dat, Bit_Chain *str_dat);
EXPORT int dwg_encode_object (Dwg_Object *restrict obj, Bit_Chain *dat,
                              Bit_Chain *restrict hdl_dat, Bit_Chain *str_dat);
EXPORT int dwg_encode_common_entity_handle_data (Bit_Chain *dat,
                                                 Bit_Chain *hdl_dat,
                                                 Dwg_Object *restrict obj);
int dwg_encode_xdata (Bit_Chain *restrict dat,
                      Dwg_Object_XRECORD *restrict _obj, unsigned xdata_size);
EXPORT bool dwg_encode_unknown_bits (Bit_Chain *restrict dat,
                                     Dwg_Object *restrict obj);
void downconvert_TABLE (Dwg_Object *restrict obj);
void downconvert_TABLESTYLE (Dwg_Object *restrict obj);
void upconvert_TABLESTYLE (Dwg_Object *restrict obj);
bool dwg_tablestyle_static_name (const void *restrict name);
void downconvert_MLEADERSTYLE (Dwg_Object *restrict obj);
void downconvert_DIMSTYLE (Bit_Chain *restrict dat, Dwg_Object *restrict obj);
void fix_mtext_hatch (Dwg_Data *restrict dwg);
void link_owned_entities (Dwg_Data *restrict dwg);
void upconvert_standard_names (Dwg_Data *restrict dwg);
int upgrade_REPEAT (Dwg_Data *restrict dwg, Bit_Chain *restrict dat,
                    bool *restrict converted);
int downconvert_LWPOLYLINE (Dwg_Data *restrict dwg);
int fill_owned_entities (Dwg_Data *restrict dwg);
int list_owned_entities (Dwg_Data *restrict dwg);
int downconvert_MTEXT (Dwg_Data *restrict dwg);
Dwg_Object_Type_r11 fixedtype_to_r11_type (enum DWG_OBJECT_TYPE fixedtype);
/* the pre-R13 fields of an entity, set temporarily for a pre-R13 DXF */
typedef struct dwg_preR13_fields
{
  BITCODE_H ltype;
  BITCODE_RD elevation_r11;
  BITCODE_RD thickness_r11;
  BITCODE_RS opts_r11;
  BITCODE_RC flag_r11;
} Dwg_PreR13_Fields;
void dwg_preR13_entity_opts (Dwg_Object *restrict obj,
                             const Dwg_Version_Type version,
                             const bool from_dxf, const bool complete);
bool dwg_is_other_layout_block (const Dwg_Object *restrict hdr,
                                const Dwg_Object *restrict pspace);
/* used by the plugins too */
EXPORT void dwg_preR13_entity_from_later (Dwg_Object *restrict obj,
                                          const Dwg_Version_Type version,
                                          Dwg_PreR13_Fields *restrict saved);
EXPORT void
dwg_preR13_entity_restore (Dwg_Object *restrict obj,
                           const Dwg_PreR13_Fields *restrict saved);
void dwg_downgrade_MLINESTYLE (Dwg_Object_MLINESTYLE *o);
void dwg_downgrade_MATERIAL (Dwg_Object *obj);
void dwg_downgrade_entity_material (Dwg_Data *restrict dwg,
                                    const BITCODE_BL oindex);
void dwg_upgrade_MLINESTYLE (Dwg_Data *restrict dwg,
                             Dwg_Object_MLINESTYLE *restrict o);
void dwg_convert_GEODATA (Dwg_Object_GEODATA *restrict o,
                          const Dwg_Version_Type version);
void dwg_convert_DIMSTYLE_vars (Dwg_Data *restrict dwg,
                                const Dwg_Version_Type from_version,
                                const Dwg_Version_Type version);
/* encode_acds.c: the r2013+ AcDs section, with the SAB data of the ACIS
   entities. No section if dat->byte stays 0. */
int encode_acds (Dwg_Data *restrict dwg, Bit_Chain *restrict dat);
/* encode_r2007.c: the container of a r2007 DWG, from the section buffers of
   dwg_encode. */
int encode_r2007 (Dwg_Data *restrict dwg, Bit_Chain *restrict dat,
                  Bit_Chain *restrict sec_dat);
/* encode_r2007.c: the LZ77 compression of r2007 sections, the inverse of
   decompress_r2007. out needs n + n/8 + 64 bytes. *outlen is 0 if it did not
   get smaller. */
int compress_r2007 (unsigned char *restrict out,
                    const unsigned char *restrict src, const size_t n,
                    size_t *restrict outlen);

#endif
