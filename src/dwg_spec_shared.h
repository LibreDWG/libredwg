/* -*- c -*- */
/*****************************************************************************/
/*  LibreDWG - free implementation of the DWG file format                    */
/*                                                                           */
/*  Copyright (C) 2009-2010,2018-2026 Free Software Foundation, Inc.         */
/*                                                                           */
/*  This library is free software, licensed under the terms of the GNU       */
/*  General Public License as published by the Free Software Foundation,     */
/*  either version 3 of the License, or (at your option) any later version.  */
/*  You should have received a copy of the GNU General Public License        */
/*  along with this program.  If not, see <http://www.gnu.org/licenses/>.    */
/*****************************************************************************/

/*
 * dwg_spec_shaed.h: Shared macros and helper functions used by both dwg.spec
   and dwg2.spec
 * written by Reini Urban
 * Extracted from dwg.spec during the spec split.
 */
#ifndef DWG_SPEC_SHARED_H
#define DWG_SPEC_SHARED_H

/* The x_dir of an ASSOCARRAYITEM with a transmatrix which is the identity
   but for its first column, as the DXF writes it. Sets the x_dir and
   is_default_transmatrix to 1 for such a matrix, else is_default_transmatrix
   to 0. A macro, as an unused static function warns, and an inline one
   fails to inline with -O2 -fsanitize=undefined. */
#define ASSOCARRAYITEM_X_DIR(item)                                            \
  do                                                                          \
    {                                                                         \
      const BITCODE_BD *m = (item)->transmatrix;                              \
      if (!m || m[1] != 0.0 || m[2] != 0.0 || m[3] != 0.0 || m[5] != 1.0     \
          || m[6] != 0.0 || m[7] != 0.0 || m[9] != 0.0 || m[10] != 1.0        \
          || m[11] != 0.0 || m[12] != 0.0 || m[13] != 0.0 || m[14] != 0.0     \
          || m[15] != 1.0)                                                    \
        (item)->is_default_transmatrix = 0;                                   \
      else                                                                    \
        {                                                                     \
          (item)->x_dir.x = m[0];                                             \
          (item)->x_dir.y = m[4];                                             \
          (item)->x_dir.z = m[8];                                             \
          (item)->is_default_transmatrix = 1;                                 \
        }                                                                     \
    }                                                                         \
  while (0)

/**
 * DIMENSION_common declaration
 */
// clang-format off
#define COMMON_ENTITY_DIMENSION                                               \
    SUBCLASS (AcDbDimension)                                                  \
    SINCE (R_2010b)                                                           \
    {                                                                         \
      FIELD_RC (class_version, 280); /* 0=r2010 */                            \
      VALUEOUTOFBOUNDS (class_version, 10)                                    \
    }                                                                         \
    PRE (R_13b1)                                                              \
    {                                                                         \
      FIELD_HANDLE (block, 2, 2);                                             \
      if (dat->version >= R_10) {                                             \
        FIELD_3RD (def_pt, 10);                                               \
      } else { /* ANG2LN */                                                   \
        FIELD_2RD (def_pt, 10);                                               \
      }                                                                       \
      FIELD_2RD (text_midpt, 11);                                             \
      if (R11OPTS (1))                                                        \
        FIELD_2RD (clone_ins_pt, 12);                                         \
      if (R11OPTS (2))                                                        \
        FIELD_RC (flag, 70);                                                  \
      if (R11OPTS (4))                                                        \
        FIELD_TV (user_text, 1);                                              \
      ON_FREE { /* set by the DXF importer without the R11OPTS flag */        \
        FIELD_TV (user_text, 1);                                              \
      }                                                                       \
    }                                                                         \
    LATER_VERSIONS                                                            \
    {                                                                         \
      DXF                                                                     \
      { /* converted to utf8 */                                               \
        char *blockname = dwg_dim_blockname (dwg, obj);                       \
        BITCODE_T _blockname = bit_utf8_to_T (blockname);                     \
        VALUE_TV0 (_blockname, 2);                                            \
        free (_blockname);                                                    \
        if (blockname)                                                        \
          FREE (blockname);                                                   \
        FIELD_3BD (def_pt, 10);                                               \
      }                                                                       \
      else { FIELD_3BD (extrusion, 210); }                                    \
      FIELD_2RD (text_midpt, 11);                                             \
      FIELD_BD (elevation, 31);                                               \
      DXF { FIELD_RC0 (flag, 70); }                                           \
      else { FIELD_RC (flag1, 0); }                                           \
    }                                                                         \
    DECODER                                                                   \
    {                                                                         \
      SINCE (R_13b1) { /* clear the upper flag bits, and fix them: */         \
        BITCODE_RC flag = FIELD_VALUE (flag1) & 0xe0;                         \
        /* bit 7 (non-default) is inverse of bit 0 */                         \
        flag = (FIELD_VALUE (flag1) & 1) ? flag & 0x7F : flag | 0x80;         \
        /* set bit 5 (use block) to bit 1. always set since r13 */            \
        flag = (FIELD_VALUE (flag1) & 2) ? flag | 0x20 : flag & 0xDF;         \
        if (obj->fixedtype == DWG_TYPE_DIMENSION_ALIGNED)                     \
          flag |= 1;                                                          \
        else if (obj->fixedtype == DWG_TYPE_DIMENSION_ANG2LN)                 \
          flag |= 2;                                                          \
        else if (obj->fixedtype == DWG_TYPE_DIMENSION_DIAMETER)               \
          flag |= 3;                                                          \
        else if (obj->fixedtype == DWG_TYPE_DIMENSION_RADIUS)                 \
          flag |= 4;                                                          \
        else if (obj->fixedtype == DWG_TYPE_DIMENSION_ANG3PT)                 \
          flag |= 5;                                                          \
        else if (obj->fixedtype == DWG_TYPE_ARC_DIMENSION)                    \
          flag |= 5;                                                          \
        else if (obj->fixedtype == DWG_TYPE_DIMENSION_ORDINATE)               \
          flag |= 6;                                                          \
        FIELD_VALUE (flag) = flag;                                            \
        LOG_TRACE ("flag => 0x%x [RC 70]\n", flag);                           \
      }                                                                       \
    }                                                                         \
    DXF                                                                       \
    {                                                                         \
      /* PRE (R_13b1) above already wrote user_text for pre-R13. avoid a    \
         duplicate code 1 here */                                            \
      if (dat->version >= R_13b1)                                            \
        {                                                                    \
          if (dat->from_version >= R_2007)                                   \
            {                                                                \
              FIELD_T (user_text, 1);                                        \
            }                                                                \
          else if (!bit_empty_T (_obj->user_text))                           \
            {                                                                \
              FIELD_TV (user_text, 1);                                       \
            }                                                                \
        }                                                                    \
    }                                                                         \
    else                                                                      \
    {                                                                         \
      SINCE (R_13b1)                                                          \
      {                                                                       \
        FIELD_T (user_text, 1);                                               \
        FIELD_BD0 (text_rotation, 53);                                        \
        FIELD_BD0 (horiz_dir, 51);                                            \
        FIELD_3BD_1 (ins_scale, 0);                                           \
        FIELD_BD0 (ins_rotation, 54);                                         \
      }                                                                       \
    }                                                                         \
    SINCE (R_2000b)                                                           \
    {                                                                         \
      FIELD_BS (attachment, 71);                                              \
      FIELD_BS1 (lspace_style, 72);                                           \
      FIELD_BD1 (lspace_factor, 41);                                          \
      FIELD_BD (act_measurement, 42);                                         \
    }                                                                         \
    SINCE (R_2007)                                                           \
    {                                                                         \
      FIELD_B (unknown, 73); /* always 0 */                                   \
      FIELD_B (flip_arrow1, 74);                                              \
      FIELD_B (flip_arrow2, 75);                                              \
    }                                                                         \
    SINCE (R_13b1) {                                                          \
      FIELD_2RD0 (clone_ins_pt, 12);                                          \
    }                                                                         \
    DXF                                                                       \
    {                                                                         \
      FIELD_BD0 (ins_rotation, 54);                                           \
      FIELD_BD0 (horiz_dir, 51);                                              \
      FIELD_BE (extrusion, 210);                                              \
      FIELD_BD0 (text_rotation, 53);                                          \
      FIELD_HANDLE0 (dimstyle, 5, 3);                                         \
    }                                                                         \
    JSON { FIELD_RC (flag, 0); }
// clang-format on

// 37, 38 and 39 are ACIS entities
#define WIRESTRUCT_fields(name)                       \
  SUB_FIELD_RC (name, type, 0);                       \
  SUB_FIELD_BLd (name, selection_marker, 0);          \
  FIELD_CAST (name.color, BS, BL, 0);                 \
  SUB_FIELD_BLd (name, acis_index, 0); /* TODO: align num_points to 255 */                 \
  SUB_FIELD_BL (name, num_points, 0);                 \
  FIELD_3DPOINT_VECTOR (name.points, name.num_points, 0); \
  SUB_FIELD_B (name, transform_present, 0);           \
  if (FIELD_VALUE (name.transform_present))           \
    {                                                 \
      SUB_FIELD_3BD (name, axis_x, 0);                \
      SUB_FIELD_3BD (name, axis_y, 0);                \
      SUB_FIELD_3BD (name, axis_z, 0);                \
      SUB_FIELD_3BD (name, translation, 0);           \
      SUB_FIELD_BD (name, scale, 0);                  \
      SUB_FIELD_B (name, has_rotation, 0);            \
      SUB_FIELD_B (name, has_reflection, 0);          \
      SUB_FIELD_B (name, has_shear, 0);               \
    }

/* The ACSH ACIS helpers are only used by some of the files which include the
   specs, and are too big to be inlined (-Werror=inline). */
#ifdef __GNUC__
#  define ACSH_ACIS_STATIC static __attribute__ ((unused))
#else
#  define ACSH_ACIS_STATIC static
#endif

#if defined(IS_DECODER)

/* The r2013+ surface, or solid with wireframe data, with the acis_empty_bit 0
   has an inline SAB */
#  define DECODE_3DSOLID_INLINE_R2013                                         \
    if ((SOLID_SURFACE_R2013 || SOLID_WIREFRAME_R2013)                        \
        && !FIELD_VALUE (acis_empty_bit))                                     \
      {                                                                       \
        FIELD_VALUE (acis_empty) = 0;                                         \
        error |= decode_3dsolid_ex (dat, hdl_dat, obj,                        \
                                    (Dwg_Entity_3DSOLID *)_obj, 1);           \
      }
#  define DECODE_3DSOLID                                                      \
    decode_3dsolid (dat, hdl_dat, obj, (Dwg_Entity_3DSOLID *)_obj);           \
    if (FIELD_VALUE (encr_sat_data) && !FIELD_VALUE (encr_sat_data[0]))       \
      FIELD_VALUE (block_size[0]) = 0;

static int decode_3dsolid_ex (Bit_Chain *dat, Bit_Chain *hdl_dat,
                              Dwg_Object *restrict obj,
                              Dwg_Entity_3DSOLID *restrict _obj,
                              const int inline_r2013);

static int
decode_3dsolid (Bit_Chain *dat, Bit_Chain *hdl_dat, Dwg_Object *restrict obj,
                Dwg_Entity_3DSOLID *restrict _obj)
{
  return decode_3dsolid_ex (dat, hdl_dat, obj, _obj, 0);
}

/* inline_r2013: the r2013+ surface with the acis_empty_bit 0 after its
   wireframe data (written by ODA). It has the unknown bit, the version and the
   inline SAB, which is also in the AcDs. */
static int
decode_3dsolid_ex (Bit_Chain *dat, Bit_Chain *hdl_dat,
                   Dwg_Object *restrict obj, Dwg_Entity_3DSOLID *restrict _obj,
                   const int inline_r2013)
{
  Dwg_Data *dwg = obj->parent;
  BITCODE_BL j;
  BITCODE_BL vcount = 0;
  BITCODE_BL i = 0;
  BITCODE_BL total_size = 0;
  BITCODE_BL num_blocks = 0;
  int acis_data_idx;
  int error = 0;

  // inline_r2013: acis_empty was read as acis_empty_bit
  if (!inline_r2013)
    {
      PRE (R_2013b)
      {
        FIELD_B (acis_empty, 290);
        if (dat->byte >= dat->size)
          return DWG_ERR_VALUEOUTOFBOUNDS;
      }
      else
      // no leading ACIS empty bit since R2013; the SAB data is in the
      // has_ds_data AcDs blob (see common_entity_data.spec), not inline
      {
        FIELD_VALUE (acis_empty) = 1;
        FIELD_VALUE (version) = 2;
      }
    }
  if (!FIELD_VALUE (acis_empty))
    {
      FIELD_B (unknown, 0);
      IF_ENCODE_FROM_EARLIER { FIELD_VALUE (version) = 1; }
      FIELD_BS (version, 70);
      // which is SAT format ACIS 4.0 (since r2000+)
      if (FIELD_VALUE (version) == 1)
        {
          do
            {
              FIELD_VALUE (encr_sat_data) = (char **)REALLOC (
                  FIELD_VALUE (encr_sat_data), (i + 1) * sizeof (char *));
              FIELD_VALUE (block_size) = (BITCODE_BL *)REALLOC (
                  FIELD_VALUE (block_size), (i + 1) * sizeof (BITCODE_BL));
              if (!FIELD_VALUE (encr_sat_data) || !FIELD_VALUE (block_size))
                return DWG_ERR_OUTOFMEM;
              FIELD_BL (block_size[i], 0);
              if (FIELD_VALUE (block_size[i]) > 0
                  && FIELD_VALUE (block_size[i]) < MAX_SIZE_TF
                  && AVAIL_BITS (dat)
                         > (int64_t)FIELD_VALUE (block_size[i]) * 8)
                {
                  BITCODE_BL len = FIELD_VALUE (block_size[i]);
                  // a raw buffer, not a string
                  FIELD_VALUE (encr_sat_data[i])
                      = (char *)bit_read_TF (dat, (size_t)len);
                  LOG_TRACE ("encr_sat_data[%u]: \"%s\" [TFv %u 1]", i,
                             FIELD_VALUE (encr_sat_data[i]), (unsigned)len);
                  if (!FIELD_VALUE (encr_sat_data[i]))
                    return DWG_ERR_VALUEOUTOFBOUNDS;
                  LOG_RPOS
                  if (!FIELD_VALUE (encr_sat_data)
                      || !FIELD_VALUE (encr_sat_data[i]))
                    FIELD_VALUE (block_size[i]) = 0;
                  FIELD_VALUE (encr_sat_data[i][len]) = 0;
                  total_size += FIELD_VALUE (block_size[i]);
                }
              else
                {
                  FIELD_VALUE (encr_sat_data[i]) = NULL;
                  FIELD_VALUE (block_size[i]) = 0;
                }
            }
          while (FIELD_VALUE (block_size[i++]) > 0
                 && AVAIL_BITS (dat) >= 16); // crc RS
          if (!FIELD_VALUE (encr_sat_data) || !FIELD_VALUE (block_size))
            {
              FREE (FIELD_VALUE (block_size));
              FREE (FIELD_VALUE (encr_sat_data));
              return DWG_ERR_VALUEOUTOFBOUNDS;
            }

          // de-obfuscate SAT data
          FIELD_VALUE (acis_data) = (BITCODE_RC *)MALLOC (total_size + 1);
          num_blocks = i - 1;
          FIELD_VALUE (num_blocks) = num_blocks;
          // The terminating slot holds no data, the consumers walk
          // num_blocks entries. A block cut off by the end is dropped.
          free (FIELD_VALUE (encr_sat_data[num_blocks]));
          FIELD_VALUE (encr_sat_data[num_blocks]) = NULL;
          FIELD_VALUE (block_size[num_blocks]) = 0;
          LOG_TRACE ("num_blocks: " FORMAT_BL "\n", FIELD_VALUE (num_blocks));
          acis_data_idx = 0;
          for (i = 0; i < num_blocks; i++)
            {
              for (j = 0; j < FIELD_VALUE (block_size[i]); j++)
                {
                  if ((BITCODE_RC)FIELD_VALUE (encr_sat_data[i][j]) <= 32)
                    {
                      FIELD_VALUE (acis_data)
                      [acis_data_idx++]
                          = (BITCODE_RC)FIELD_VALUE (encr_sat_data[i][j]);
                    }
                  else
                    {
                      FIELD_VALUE (acis_data)
                      [acis_data_idx++]
                          = 159
                            - (BITCODE_RC)FIELD_VALUE (encr_sat_data[i][j]);
                    }
                }
            }
          FIELD_VALUE (acis_data)[acis_data_idx] = '\0';
          // DXF 1 + 3 if >255
          LOG_TRACE ("acis_data:\n%s\n", FIELD_VALUE (acis_data));
        }
      else if (FIELD_VALUE (version) == 2)
        /* version 2, SAB: binary, unencrypted SAT format for
           ACIS 7.0/ShapeManager. ACIS versions: R14 release            106
           (ACIS 1.6) R15 (2000) release     400   (ACIS 4.0) R18 (2004)
           release     20800 (ASM ShapeManager, forked from ACIS 7.0) R21
           (2007) release     21200 R24 (2010) release     21500 R27 (2013)
           release     21800 R?? (2018) release            223.0.1.1930
        */
        {
          FIELD_VALUE (block_size)
              = (BITCODE_BL *)calloc (2, sizeof (BITCODE_BL));
          FIELD_VALUE (encr_sat_data) = NULL;
          // TODO string in strhdl, even <r2007
          //  either has_ds_data (r2013+) or the blob is here
          if ((inline_r2013 || !obj->tio.entity->has_ds_data)
              && dat->size > dat->byte + 1)
            {
              char *p;
              // Note that r2013+ has End-of-ASM-data (not ACIS anymore, but
              // their fork)
              const char end[] = "\016\003End\016\002of\016\004ACIS\r\004data";
              const char end1[] = "\016\003End\016\002of\016\003ASM\r\004data";
              const char end_oda[] = "\r\020End-of-ACIS-data";
              size_t pos = dat->byte;
              size_t size = dat->size - pos - 1;
              FIELD_VALUE (acis_data) = (unsigned char *)calloc (size, 1);
              // Binary SAB. unencrypted, documented format until
              // "End-of-ACIS-data"
              // TODO There exist also SAB streams with a given number of
              // records, but I haven't seen them here. See
              // dwg_convert_SAB_to_SAT1 Better read the first header line
              // here, to check for num_records 0. Or even parse the whole SAB
              // format here, and store the SAB different to the ASCII
              // acis_data.
              FIELD_TFF (acis_data, size, 1); // SAB "ACIS BinaryFile"
              LOG_TRACE ("Unknown ACIS 2 SAB sab_size %" PRIuSIZE
                         " starting at %" PRIuSIZE "\n",
                         size, pos);
              if ((p = (char *)memmem (_obj->acis_data, size, end,
                                       strlen (end))))
                {
                  size = p - (char *)_obj->acis_data;
                  size += strlen (end);
                  dat->byte = pos + size;
                  _obj->sab_size = size & 0xFFFFFFFF;
                  LOG_TRACE ("Found End-of-ACIS-data. sab_size: %" PRIuSIZE
                             ", new pos: %" PRIuSIZE "\n",
                             size, dat->byte);
                }
              else if ((p = (char *)memmem (_obj->acis_data, size, end1,
                                            strlen (end1))))
                {
                  size = p - (char *)_obj->acis_data;
                  size += strlen (end1);
                  dat->byte = pos + size;
                  _obj->sab_size = size & 0xFFFFFFFF;
                  LOG_TRACE ("Found End-of-ASM-data. sab_size: %" PRIuSIZE
                             ", new pos: %" PRIuSIZE "\n",
                             size, dat->byte);
                }
              else if ((p = (char *)memmem (_obj->acis_data, size, end_oda,
                                            sizeof (end_oda) - 1)))
                {
                  size = p - (char *)_obj->acis_data + sizeof (end_oda) - 1;
                  dat->byte = pos + size;
                }
              else
                LOG_TRACE ("No End-of-ACIS or ASM data marker found\n");
              _obj->block_size[0] = _obj->sab_size = size & 0xFFFFFFFF;
            }
          // total_size = FIELD_VALUE (_obj->block_size[0]);
        }
    }
  return error;
}

/* Early surfaces can have a second SAB after the wireframe. Keep the
   primary modeler data and consume the optional trailing data. */
ACSH_ACIS_STATIC int
decode_surface_extra_acis (Bit_Chain *dat, Bit_Chain *hdl_dat, Dwg_Object *obj)
{
  Dwg_Entity_3DSOLID extra = { 0 };
  BITCODE_BL i;
  const int error = decode_3dsolid_ex (dat, hdl_dat, obj, &extra, 1);
  if (extra.encr_sat_data)
    for (i = 0; i <= extra.num_blocks; i++)
      FREE (extra.encr_sat_data[i]);
  FREE (extra.encr_sat_data);
  FREE (extra.block_size);
  FREE (extra.acis_data);
  return error;
}

#  define DECODE_SURFACE_EXTRA_ACIS                                           \
    if (SOLID_SURFACE && dat->version < R_2007                               \
        && !FIELD_VALUE (acis_empty_bit))                                    \
      error |= decode_surface_extra_acis (dat, hdl_dat, obj);

/* The ACIS of the sweep entity (path 0) or of the path entity (path 1) of an
   ACSH_SWEEP_CLASS or ACSH_EXTRUSION_CLASS, when that entity is no curve:
   the 3DSOLID header, the SAB and the end marker. Reuse decode_3dsolid with a
   temporary 3DSOLID. Not for r2013+. */
ACSH_ACIS_STATIC int
acsh_decode_acis (Bit_Chain *dat, Bit_Chain *hdl_dat, Dwg_Object *restrict obj,
                  Dwg_Object_ACSH_SWEEP_CLASS *restrict _o, const int path)
{
  Dwg_Object fake = *obj;
  Dwg_Object_Entity ent;
  Dwg_Entity_3DSOLID tmp;
  int error;

  memset (&ent, 0, sizeof (ent));
  memset (&tmp, 0, sizeof (tmp));
  ent.tio._3DSOLID = (Dwg_Entity__3DSOLID *)&tmp;
  fake.supertype = DWG_SUPERTYPE_ENTITY;
  fake.tio.entity = &ent;
  error = decode_3dsolid (dat, hdl_dat, &fake, &tmp);
  ACSH_ACIS (_o, path, acis_empty) = tmp.acis_empty;
  ACSH_ACIS (_o, path, acis_unknown) = tmp.unknown;
  ACSH_ACIS (_o, path, acis_version) = tmp.version;
  ACSH_ACIS (_o, path, num_blocks) = tmp.num_blocks;
  ACSH_ACIS (_o, path, block_size) = tmp.block_size;
  ACSH_ACIS (_o, path, encr_sat_data) = tmp.encr_sat_data;
  ACSH_ACIS (_o, path, sab_size) = tmp.sab_size;
  ACSH_ACIS (_o, path, acis_data) = tmp.acis_data;
  return error;
}
#else
#  define DECODE_3DSOLID_INLINE_R2013
#  define DECODE_SURFACE_EXTRA_ACIS
#  define DECODE_3DSOLID {}
#  define FREE_3DSOLID {}
#endif // #if IS_DECODER

#if defined(IS_ENCODER) || defined(IS_DXF)
/* A deep copy of the ACIS of the sweep entity (path 0) or the path entity
   (path 1) of an ACSH_SWEEP_CLASS or ACSH_EXTRUSION_CLASS into a temporary
   3DSOLID, which the 3DSOLID encoder and DXF exporter may convert and
   free. */
ACSH_ACIS_STATIC void
acsh_acis_copy (Dwg_Entity_3DSOLID *restrict tmp,
                const Dwg_Object_ACSH_SWEEP_CLASS *restrict _o, const int path)
{
  BITCODE_BL i;
  const BITCODE_BL num_blocks = ACSH_ACIS (_o, path, num_blocks);
  const BITCODE_BL *block_size = ACSH_ACIS (_o, path, block_size);
  char **encr_sat_data = ACSH_ACIS (_o, path, encr_sat_data);
  const BITCODE_RC *acis_data = ACSH_ACIS (_o, path, acis_data);

  memset (tmp, 0, sizeof (*tmp));
  tmp->acis_empty = ACSH_ACIS (_o, path, acis_empty);
  tmp->unknown = ACSH_ACIS (_o, path, acis_unknown);
  tmp->version = ACSH_ACIS (_o, path, acis_version);
  tmp->num_blocks = num_blocks;
  tmp->sab_size = ACSH_ACIS (_o, path, sab_size);
  if (block_size)
    {
      tmp->block_size
          = (BITCODE_BL *)calloc (num_blocks + 2, sizeof (BITCODE_BL));
      if (tmp->block_size)
        for (i = 0; i <= num_blocks; i++)
          tmp->block_size[i] = block_size[i];
    }
  if (encr_sat_data && tmp->block_size)
    {
      tmp->encr_sat_data = (char **)calloc (num_blocks + 2, sizeof (char *));
      if (tmp->encr_sat_data)
        for (i = 0; i < num_blocks; i++)
          if (encr_sat_data[i])
            {
              tmp->encr_sat_data[i] = (char *)calloc (block_size[i] + 1, 1);
              if (tmp->encr_sat_data[i])
                memcpy (tmp->encr_sat_data[i], encr_sat_data[i],
                        block_size[i]);
            }
    }
  if (acis_data)
    {
      size_t len = tmp->version == 2 ? tmp->sab_size
                                     : strlen ((const char *)acis_data);
      tmp->acis_data = (BITCODE_RC *)calloc (len + 1, 1);
      if (tmp->acis_data)
        memcpy (tmp->acis_data, acis_data, len);
    }
}

ACSH_ACIS_STATIC void
acsh_acis_free_tmp (Dwg_Entity_3DSOLID *restrict tmp)
{
  BITCODE_BL i;
  if (tmp->encr_sat_data)
    {
      for (i = 0; i <= tmp->num_blocks; i++)
        FREE (tmp->encr_sat_data[i]);
      FREE (tmp->encr_sat_data);
    }
  FREE (tmp->block_size);
  FREE (tmp->acis_data);
}

#endif

#ifdef IS_ENCODER
#  define ENCODE_3DSOLID                                                      \
    encode_3dsolid (dat, hdl_dat, obj, (Dwg_Entity_3DSOLID *)_obj);
static int
encode_3dsolid (Bit_Chain *dat, Bit_Chain *hdl_dat, Dwg_Object *restrict obj,
                Dwg_Entity_3DSOLID *restrict _obj)
{
  Dwg_Data *dwg = obj->parent;
  BITCODE_BL i = 0;
  BITCODE_BL num_blocks = FIELD_VALUE (num_blocks);
  int acis_data_idx = 0;
  int error = 0;
  int is_asm = 0;
  size_t sab_magic;

  // no leading ACIS empty bit since R2013 (see decode_3dsolid): the SAB body
  // is in the AcDs section (has_ds_data), written by encode_acds from the
  // entity. A SAT v1 (e.g. from the add API) is converted to the SAB there,
  // only for this write.
  if (dat->version >= R_2013b)
    {
      const unsigned char *sab;
      BITCODE_BL sab_size;
      unsigned char *owned;
      const int has_sab = dwg_obj_acds_sab (obj, &sab, &sab_size, &owned);
      free (owned);
      if (has_sab)
        FIELD_VALUE (acis_empty_bit) = 1; // no inline data, as AutoCAD
      else if (FIELD_VALUE (acis_data))
        LOG_WARN ("%s.acis_data not written, this SAT v1 cannot be "
                  "converted to SAB",
                  obj->name);
      return error;
    }
  // The SAB is not readable before r2004. Convert the ACIS SAB to the SAT v1,
  // as the DXF export does. The ASM SAB of r2013+ cannot be converted, and is
  // not readable by the older versions.
  sab_magic = (!FIELD_VALUE (acis_empty) && FIELD_VALUE (version) > 1)
                  ? dwg_sab_magic_len (FIELD_VALUE (acis_data),
                                       FIELD_VALUE (sab_size), &is_asm)
                  : 0;
  if (sab_magic && (dat->version < R_2004 || is_asm))
    {
#  ifndef DISABLE_DXF
      if (dat->version < R_2004 && !is_asm
          && !dwg_convert_SAB_to_SAT1 ((Dwg_Entity_3DSOLID *)_obj)
          && FIELD_VALUE (num_blocks) && FIELD_VALUE (encr_sat_data)
          && FIELD_VALUE (block_size))
        {
          // the SAT text, in new blocks of 4096 bytes, encrypted
          BITCODE_BL total = 0, nb;
          char **blocks;
          BITCODE_BL *sizes;
          unsigned char *sat;
          int idx = 0;
          BITCODE_BL off = 0;
          for (i = 0; i < FIELD_VALUE (num_blocks); i++)
            total += FIELD_VALUE (block_size[i]);
          nb = (total + 4095) / 4096;
          sat = (unsigned char *)calloc (total + 1, 1);
          blocks = (char **)calloc (nb + 1, sizeof (char *));
          sizes = (BITCODE_BL *)calloc (nb + 1, sizeof (BITCODE_BL));
          if (!sat || !blocks || !sizes)
            {
              FREE (sat);
              FREE (blocks);
              FREE (sizes);
              return DWG_ERR_OUTOFMEM;
            }
          total = 0;
          for (i = 0; i < FIELD_VALUE (num_blocks); i++)
            {
              memcpy (&sat[total], FIELD_VALUE (encr_sat_data[i]),
                      FIELD_VALUE (block_size[i]));
              total += FIELD_VALUE (block_size[i]);
              FREE (FIELD_VALUE (encr_sat_data[i]));
            }
          FREE (FIELD_VALUE (encr_sat_data));
          FREE (FIELD_VALUE (block_size));
          FREE (FIELD_VALUE (acis_data));
          for (i = 0; i < nb; i++)
            {
              sizes[i] = total - off > 4096 ? 4096 : total - off;
              blocks[i] = dwg_encrypt_SAT1 (sizes[i], &sat[off], &idx);
              off += sizes[i];
            }
          FIELD_VALUE (encr_sat_data) = blocks;
          FIELD_VALUE (block_size) = sizes;
          FIELD_VALUE (num_blocks) = num_blocks = nb;
          FIELD_VALUE (acis_data) = sat;
          FIELD_VALUE (version) = 1;
        }
      else
#  endif
        {
          LOG_WARN ("%s.acis_data not written, this SAB cannot be converted "
                    "to SAT",
                    obj->name);
          FIELD_VALUE (acis_empty) = 1;
        }
    }
  FIELD_B (acis_empty, 290);
  if (!FIELD_VALUE (acis_empty))
    {
      FIELD_B (unknown, 0);
      FIELD_BS (version, 70);
      // which is SAT format ACIS 4.0 (since r2000+)
      if (FIELD_VALUE (version) == 1)
        {
          // from decode and indxf we already have all fields.
          // from other importers we have acis_data, but maybe not
          // encr_sat_data.
          if (!FIELD_VALUE (block_size))
            {
              if (!FIELD_VALUE (acis_data))
                {
                  VALUE_RL (0, 0);
                  return error;
                }
              // Later split into 4096 byte sized blocks
              FIELD_VALUE (block_size)
                  = (BITCODE_BL *)calloc (2, sizeof (BITCODE_BL));
              FIELD_VALUE (block_size[0])
                  = strlen ((char *)FIELD_VALUE (acis_data)) & 0xFFFFFFFF;
              FIELD_VALUE (block_size[1]) = 0;
              LOG_TRACE ("default block_size[0] = %d\n",
                         (int)FIELD_VALUE (block_size[0]));
              num_blocks = 1;
            }
          /* insecure. e.g. oss-fuzz issue 32165
             all inputs: dwg, injson and indxf have correct num_blocks values
          else if (!num_blocks)
            {
              num_blocks = 0;
              for (i = 0; FIELD_VALUE (block_size[i]); i++)
                num_blocks++;
            }
          */
          LOG_TRACE ("acis_data:\n%s\n", FIELD_VALUE (acis_data));
          for (i = 0; i < num_blocks && FIELD_VALUE (block_size[i]); i++)
            {
              if (!FIELD_VALUE (encr_sat_data[i]))
                {
                  int _consumed = 0;
                  if (!FIELD_VALUE (acis_data))
                    {
                      VALUE_RL (0, 0);
                      return error;
                    }
                  // continue the global acis_data after the previous block
                  FIELD_VALUE (encr_sat_data[i]) = dwg_encrypt_SAT1 (
                      FIELD_VALUE (block_size[i]),
                      &FIELD_VALUE (acis_data)[acis_data_idx], &_consumed);
                  acis_data_idx += _consumed;
                  LOG_TRACE ("dwg_encrypt_SAT1 %d\n", i);
                }
              // the imported size may be larger than the block, which
              // never contains a NUL
              else
                FIELD_VALUE (block_size[i])
                    = (BITCODE_BL)strnlen (FIELD_VALUE (encr_sat_data[i]),
                                           FIELD_VALUE (block_size[i]));
              FIELD_BL (block_size[i], 0);
              FIELD_TF (encr_sat_data[i], FIELD_VALUE (block_size[i]), 1);
            }
          /*
          if (num_blocks > FIELD_VALUE (num_blocks))
            {
              FIELD_VALUE (block_size) = (BITCODE_BL*)REALLOC (FIELD_VALUE
          (block_size), (num_blocks + 1) * sizeof (BITCODE_BL)); FIELD_VALUE
          (num_blocks) = num_blocks;
            }
          */
          VALUE_BL (0, 0); // block_size[num_blocks]
        }
      else // if (FIELD_VALUE (version)==2)
        {
          if (_obj->acis_data && _obj->sab_size)
            {
              const int magic = (int)dwg_sab_magic_len (_obj->acis_data,
                                                        _obj->sab_size, NULL);
              LOG_TRACE ("acis_data [TF %u 1]:\n%.*s\n",
                         (unsigned)FIELD_VALUE (sab_size), magic,
                         FIELD_VALUE (acis_data));
              // Binary SAB, unencrypted
              bit_write_TF (dat, _obj->acis_data, _obj->sab_size);
              LOG_TRACE_TF (&_obj->acis_data[magic],
                            (int)(_obj->sab_size - (BITCODE_BL)magic));
            }
        }
    }
  return error;
}

ACSH_ACIS_STATIC int
acsh_encode_acis (Bit_Chain *dat, Bit_Chain *hdl_dat, Dwg_Object *restrict obj,
                  const Dwg_Object_ACSH_SWEEP_CLASS *restrict _o,
                  const int path)
{
  Dwg_Object fake = *obj;
  Dwg_Object_Entity ent;
  Dwg_Entity_3DSOLID tmp;
  int error;

  acsh_acis_copy (&tmp, _o, path);
  memset (&ent, 0, sizeof (ent));
  ent.tio._3DSOLID = (Dwg_Entity__3DSOLID *)&tmp;
  fake.supertype = DWG_SUPERTYPE_ENTITY;
  fake.tio.entity = &ent;
  error = encode_3dsolid (dat, hdl_dat, &fake, &tmp);
  acsh_acis_free_tmp (&tmp);
  return error;
}
#else
#  define ENCODE_3DSOLID {}
#  define FREE_3DSOLID {}
#endif // #if IS_ENCODER

#ifdef IS_FREE
#  undef FREE_3DSOLID
#  define FREE_3DSOLID {} free_3dsolid (obj, (Dwg_Entity_3DSOLID *)_obj);
static int
free_3dsolid (Dwg_Object *restrict obj, Dwg_Entity_3DSOLID *restrict _obj)
{
  int error = 0;
  Bit_Chain *dat = &pdat;

  // also if acis_empty, which the encoder sets for data it cannot write, or
  // the importers allocate block_size
  if (FIELD_VALUE (encr_sat_data))
    {
      LOG_HANDLE ("Free %s.num_blocks %u\n", obj->name, _obj->num_blocks);
      // the slot at num_blocks holds no data
      for (BITCODE_BL i = 0; i < FIELD_VALUE (num_blocks); i++)
        {
          if (FIELD_VALUE (encr_sat_data[i]) != NULL)
            FIELD_TF (encr_sat_data[i], block_size[i], 0);
        }
    }
  FREE_IF (FIELD_VALUE (encr_sat_data));
  FREE_IF (FIELD_VALUE (block_size));
  FREE_IF (FIELD_VALUE (acis_data));
  return error;
}
#else
#  define FREE_3DSOLID {}
#endif

/* The decoder sets version 2 (SAB) for every r2013+ solid, as its body is in
   AcDs. The encoder writes no body then, but must write the matching
   trailer fields. */
#undef SOLID_VERSION2
#ifdef IS_ENCODER
#  define SOLID_VERSION2                                                      \
    (FIELD_VALUE (version) > 1 || dat->version >= R_2013b)
#else
#  define SOLID_VERSION2 (FIELD_VALUE (version) > 1)
#endif
/* ODA spec 20.4.41: the R2007+ BL and the history handle are also there for
   SAT v1. The other ACIS-like objects (ACSH_*, surfaces) do not have them. */
#define SOLID_SAT1_R2007                                                      \
  (dat->version >= R_2007                                                     \
   && (obj->fixedtype == DWG_TYPE_REGION                                      \
       || obj->fixedtype == DWG_TYPE__3DSOLID                                 \
       || obj->fixedtype == DWG_TYPE_BODY))
/* The surfaces have the num_materials BL since r2007 also for SAT v1, but no
   history handle (checked with a r2010 PLANESURFACE),
   neither in the handle stream nor in the DXF. The r2013+ surfaces keep
   their ACIS in AcDs. Without wireframe data
   (verified with files written by ODA) they have a bit (acis_empty2) after
   acis_empty_bit instead of the num_materials BL, then the revision GUID.
   With wireframe data (verified with an AutoCAD r2018 REVOLVEDSURFACE and
   SWEPTSURFACE) they have the num_materials BL, like the other solids.
   ODA writes the acis_empty_bit 0 after the wireframe data, then the unknown
   bit, the version 2 and the inline ASM SAB until End-of-ASM-data (also in the
   AcDs), then the num_materials BL.
   The r2013+ REGION, 3DSOLID and BODY without wireframe data have the
   acis_empty2 bit too (verified with ODA-written REGIONs and a 3DSOLID). */
#define SOLID_SURFACE                                                         \
  (obj->fixedtype == DWG_TYPE_EXTRUDEDSURFACE                                 \
   || obj->fixedtype == DWG_TYPE_LOFTEDSURFACE                                \
   || obj->fixedtype == DWG_TYPE_REVOLVEDSURFACE                              \
   || obj->fixedtype == DWG_TYPE_SWEPTSURFACE                                 \
   || obj->fixedtype == DWG_TYPE_NURBSURFACE                                  \
   || obj->fixedtype == DWG_TYPE_PLANESURFACE                                 \
   || obj->fixedtype == DWG_TYPE_SURFACE)
#define SOLID_SURFACE_R2013 (dat->version >= R_2013b && SOLID_SURFACE)
#define SOLID_WIREFRAME_R2013                                                 \
  (dat->version >= R_2013b && FIELD_VALUE (wireframe_data_present))

/* COMMON_3DSOLID: JSON has [0,0] for no history handle. The encoder makes it
   a NULL, as a code 0 ref is invalid in the handle stream. */
#define COMMON_3DSOLID                                                        \
  FIELD_B (wireframe_data_present, 0);                                        \
  if (FIELD_VALUE (wireframe_data_present))                                   \
    {                                                                         \
      FIELD_B (point_present, 0);                                             \
      if (FIELD_VALUE (point_present))                                        \
        {                                                                     \
          FIELD_3BD (point, 0);                                               \
        }                                                                     \
      else                                                                    \
        {                                                                     \
          FIELD_VALUE (point.x) = 0;                                          \
          FIELD_VALUE (point.y) = 0;                                          \
          FIELD_VALUE (point.z) = 0;                                          \
        }                                                                     \
      FIELD_BL (isolines, 0);                                                 \
      FIELD_B (isoline_present, 0);                                           \
      if (FIELD_VALUE (isoline_present))                                      \
        {                                                                     \
          FIELD_BL (num_wires, 0);                                            \
          REPEAT (num_wires, wires, Dwg_3DSOLID_wire)                         \
          REPEAT_BLOCK                                                        \
            WIRESTRUCT_fields (wires[rcount1])                                \
            SET_PARENT (wires[rcount1], (Dwg_Entity__3DSOLID *)_obj);         \
          END_REPEAT_BLOCK                                                    \
          END_REPEAT (wires);                                                 \
        }                                                                     \
      /* the silhouettes are also there without isolines: a r2013 surface   \
         and r2018 3DSOLIDs with wireframe data, but isoline_present 0,     \
         have the count 0 before the acis_empty_bit */                       \
      FIELD_BL (num_silhouettes, 0);                                          \
      REPEAT (num_silhouettes, silhouettes, Dwg_3DSOLID_silhouette)           \
      REPEAT_BLOCK                                                            \
        SINCE (R_2013b)                                                       \
        {                                                                     \
          SUB_FIELD_BLL (silhouettes[rcount1], vp_id, 0);                     \
        }                                                                     \
        else                                                                  \
        {                                                                     \
          FIELD_CAST (silhouettes[rcount1].vp_id, BL, BLL, 0);                \
        }                                                                     \
        SUB_FIELD_3BD (silhouettes[rcount1], vp_target, 0); /* ?? */          \
        SUB_FIELD_3BD (silhouettes[rcount1], vp_dir_from_target, 0);          \
        SUB_FIELD_3BD (silhouettes[rcount1], vp_up_dir, 0);                   \
        SUB_FIELD_B (silhouettes[rcount1], vp_perspective, 0);                \
        SUB_FIELD_B (silhouettes[rcount1], has_wires, 0);                     \
        if (_obj->silhouettes[rcount1].has_wires)                             \
          {                                                                   \
            SUB_FIELD_BL (silhouettes[rcount1], num_wires, 0);                \
            REPEAT2 (silhouettes[rcount1].num_wires,                          \
                     silhouettes[rcount1].wires, Dwg_3DSOLID_wire)            \
            REPEAT_BLOCK                                                      \
              WIRESTRUCT_fields (silhouettes[rcount1].wires[rcount2])         \
              SET_PARENT (silhouettes[rcount1].wires[rcount2],                \
                          (Dwg_Entity__3DSOLID *)_obj);                       \
            END_REPEAT_BLOCK                                                  \
            END_REPEAT (silhouettes[rcount1].wires);                          \
          }                                                                   \
        SET_PARENT (silhouettes[rcount1], (Dwg_Entity__3DSOLID *)_obj);       \
      END_REPEAT_BLOCK                                                        \
      END_REPEAT (silhouettes);                                               \
    }                                                                         \
  ENCODER { /* AutoCAD has it set also for the surfaces with an inline SAB */ \
    if (SOLID_SURFACE || SOLID_WIREFRAME_R2013)                               \
      FIELD_VALUE (acis_empty_bit) = 1;                                       \
  }                                                                           \
  /* r2004 surfaces without wireframe omit the secondary ACIS flag. */        \
  if (!SOLID_SURFACE || dat->version != R_2004                                \
      || FIELD_VALUE (wireframe_data_present))                                \
    {                                                                         \
      FIELD_B (acis_empty_bit, 0);                                            \
    }                                                                         \
  else                                                                        \
    FIELD_VALUE (acis_empty_bit) = 1;                                         \
  DECODE_SURFACE_EXTRA_ACIS                                                   \
  DECODE_3DSOLID_INLINE_R2013                                                 \
  if ((SOLID_SURFACE_R2013 || (SOLID_SAT1_R2007 && dat->version >= R_2013b))  \
      && !FIELD_VALUE (wireframe_data_present))                               \
    {                                                                         \
      FIELD_B (acis_empty2, 0);                                               \
    }                                                                         \
  else if (SOLID_VERSION2 || SOLID_SAT1_R2007                                 \
           || (SOLID_SURFACE && dat->version >= R_2007))                      \
    {                                                                         \
      SINCE (R_2007)                                                          \
      {                                                                       \
        FIELD_BL (num_materials, 0);                                          \
        DECODER                                                               \
        {                                                                     \
          /* each needs 2 BL, at least 4 bits. the handle is elsewhere */     \
          if ((int64_t)FIELD_VALUE (num_materials) * 4 > AVAIL_BITS (dat))    \
            {                                                                 \
              LOG_ERROR ("Invalid %s.materials x " FORMAT_BL, obj->name,      \
                         FIELD_VALUE (num_materials));                        \
              FIELD_VALUE (num_materials) = 0;                                \
              return DWG_ERR_VALUEOUTOFBOUNDS;                                \
            }                                                                 \
        }                                                                     \
        REPEAT_C (num_materials, materials, Dwg_3DSOLID_material)             \
        REPEAT_BLOCK                                                          \
          SUB_FIELD_BL (materials[rcount1], array_index, 0);                  \
          SUB_FIELD_BL (materials[rcount1], mat_absref, 0); /* ?? */          \
          SUB_FIELD_HANDLE (materials[rcount1], material_handle, 5, 0);       \
          SET_PARENT (materials[rcount1], (Dwg_Entity__3DSOLID *)_obj);       \
        END_REPEAT_BLOCK                                                      \
        END_REPEAT (materials);                                               \
      }                                                                       \
    }                                                                         \
  SINCE (R_2013b)                                                             \
  {                                                                           \
    DXF {                                                                     \
      /* not acis_empty: the SAB is in the ACDSDATA section */                \
      FIELD_B (has_revision_guid, 290);                                       \
      if (!_obj->revision_guid[0])                                            \
        {                                                                     \
          VALUE_TFF ("{00000000-0000-0000-0000-000000000000}", 2)             \
          LOG_WARN ("empty revision_guid");                                   \
        }                                                                     \
      else                                                                    \
        {                                                                     \
          FIELD_TFF (revision_guid, 38, 2);                                   \
        }                                                                     \
    }                                                                         \
    else                                                                      \
    {                                                                         \
      FIELD_B (has_revision_guid, 0);                                         \
      FIELD_BL (revision_major, 0);                                           \
      FIELD_BS (revision_minor1, 0);                                          \
      FIELD_BS (revision_minor2, 0);                                          \
      FIELD_TFFx (revision_bytes, 8, 0);                                      \
      DECODER { dxf_3dsolid_revisionguid ((Dwg_Entity_3DSOLID *)_obj); }      \
    }                                                                         \
    /* the visual styles of subentities, as the materials */                 \
    FIELD_BL (num_visualstyles, 0);                                           \
    DECODER                                                                   \
    {                                                                         \
      /* not a count with broken data before. each needs 2 BL, 4 bits */      \
      if ((int64_t)FIELD_VALUE (num_visualstyles) * 4 > AVAIL_BITS (dat))     \
        {                                                                     \
          LOG_WARN ("Invalid %s.num_visualstyles " FORMAT_BL, obj->name,      \
                    FIELD_VALUE (num_visualstyles));                          \
          FIELD_VALUE (num_visualstyles) = 0;                                 \
        }                                                                     \
    }                                                                         \
    REPEAT_C (num_visualstyles, visualstyles, Dwg_3DSOLID_visualstyle)        \
    REPEAT_BLOCK                                                              \
      SUB_FIELD_BL (visualstyles[rcount1], handle_lo, 0);                     \
      SUB_FIELD_BL (visualstyles[rcount1], handle_hi, 0);                     \
      SUB_FIELD_HANDLE (visualstyles[rcount1], visualstyle, 5, 0);            \
      SET_PARENT (visualstyles[rcount1], (Dwg_Entity__3DSOLID *)_obj);        \
    END_REPEAT_BLOCK                                                          \
    END_REPEAT (visualstyles);                                                \
  }                                                                           \
  ENCODER {                                                                   \
    /* A NULL handle is not written, the 3.0.0 of a DXF 350 0 also not since \
       r2013 (as AutoCAD r2013+ REGIONs). AutoCAD r2007 writes the 3.0.0.    \
       A r2007+ 3DSOLID always has it, ODA fails without, also from a        \
       pre-r2007 source. */                                                  \
    if (obj->fixedtype == DWG_TYPE__3DSOLID)                                  \
      {                                                                       \
        if (!FIELD_VALUE (history_id) && dat->version >= R_2007)              \
          FIELD_VALUE (history_id) = dwg_add_handleref (dwg, 3, 0, NULL);     \
      }                                                                       \
    else if (FIELD_VALUE (history_id)                                         \
             && !FIELD_VALUE (history_id)->absolute_ref                       \
             && (!FIELD_VALUE (history_id)->handleref.code                    \
                 || dat->version >= R_2013b))                                 \
      {                                                                       \
        /* a decoded NULL handle belongs to the entity */                     \
        if (!FIELD_VALUE (history_id)->handleref.is_global)                   \
          FREE (FIELD_VALUE (history_id));                                    \
        FIELD_VALUE (history_id) = NULL;                                      \
      }                                                                       \
  }                                                                           \
  DXF {                                                                       \
    SINCE (R_2007) {                                                          \
      if (!SOLID_SURFACE                                                      \
          && obj->fixedtype != DWG_TYPE_ASSOCASMBODYACTIONPARAM) {            \
        SUBCLASS (AcDb3dSolid);                                               \
        FIELD_HANDLE (history_id, 3, 350);                                    \
      }                                                                       \
    }                                                                         \
  } else if (!SOLID_SURFACE                                                   \
             && ((IF_IS_ENCODER ? dat->version >= R_2007 : SOLID_VERSION2)    \
                 || SOLID_SAT1_R2007)                                         \
             && (!IF_IS_DECODER || AVAIL_BITS (hdl_dat) >= 8)                 \
             && (!IF_IS_ENCODER || FIELD_VALUE (history_id))) {               \
      FIELD_HANDLE (history_id, 3, 350);                                      \
  }                                                                           \
  ON_FREE { FIELD_HANDLE (history_id, 3, 350); }

/* The ACIS of the sweep entity (path 0) or the path entity (path 1) of the
   ACSH_SWEEP_CLASS and ACSH_EXTRUSION_CLASS only exists in the decoder,
   encoder and DXF exporters. */
#ifdef IS_DECODER
#  define ACSH_DECODE_ACIS(path)                                              \
    error |= acsh_decode_acis (dat, hdl_dat, obj,                             \
                               (Dwg_Object_ACSH_SWEEP_CLASS *)_obj, path)
#else
#  define ACSH_DECODE_ACIS(path)
#endif
#ifdef IS_ENCODER
#  define ACSH_ENCODE_ACIS(path)                                              \
    error |= acsh_encode_acis (dat, hdl_dat, obj,                             \
                               (Dwg_Object_ACSH_SWEEP_CLASS *)_obj, path)
#else
#  define ACSH_ENCODE_ACIS(path)
#endif
#ifdef IS_DXF
#  define ACSH_DXF_ACIS(path)                                                 \
    error |= acsh_dxf_acis (dat, obj, (Dwg_Object_ACSH_SWEEP_CLASS *)_obj,    \
                            path)
#else
#  define ACSH_DXF_ACIS(path)
#endif

#define ACTION_3DSOLID \
  SUBCLASS (AcDbModelerGeometry); \
  DXF_OR_PRINT { \
    DXF_3DSOLID \
  } \
  DECODER { \
    DECODE_3DSOLID \
  } \
  ENCODER { \
    ENCODE_3DSOLID \
  } \
  JSON { \
    JSON_3DSOLID \
  } \
  FREE_3DSOLID \
  COMMON_3DSOLID

// The DXF writes R2007+ string values as UTF-8 and has no data size.
#ifndef TABLE_VALUE_SIZE_DXF
#  define TABLE_VALUE_SIZE_DXF 92
#endif
#ifndef FIELD_TABLE_STRING
#  define FIELD_TABLE_STRING(name, size, dxf) FIELD_BINARY (name, size, dxf)
#endif

// clang-format off
#define TABLE_value_fields(value)                                             \
  {                                                                           \
    /* kGeneral (512) also occurs before R2007, e.g. in example_2000.dwg      \
       TABLECONTENT, as written by AutoCAD. Keep it. */                       \
    SINCE (R_2007) { FIELD_BL (value.format_flags, 93); }                     \
    FIELD_BL (value.data_type, 90);                                           \
  if (!(dat->version >= R_2007 && (FIELD_VALUE (value.format_flags) & 1)))    \
    {                                                                         \
      switch (FIELD_VALUE (value.data_type))                                  \
        {                                                                     \
        case 0: /* kUnknown */                                                \
          FIELD_BL (value.data_long, 91);                                     \
          break;                                                              \
        case 1: /* kLong */                                                   \
          FIELD_BLd (value.data_long, 91);                                    \
          break;                                                              \
        case 2: /* kDouble */                                                 \
          FIELD_BD (value.data_double, 140);                                  \
          break;                                                              \
        case 4: /* kString */                                                 \
          SINCE (R_2007)                                                      \
            {                                                                 \
              FIELD_BL (value.data_size, TABLE_VALUE_SIZE_DXF);               \
              FIELD_TABLE_STRING (value.data_date,                            \
                                  FIELD_VALUE (value.data_size), 310);        \
            }                                                                 \
          else                                                                \
            FIELD_T (value.data_string, 1);                                   \
          /* the DXF importer stores it by the target version */              \
          ON_FREE {                                                              \
            FIELD_T (value.data_string, 1);                                   \
            FIELD_BINARY (value.data_date, FIELD_VALUE (value.data_size), 310); \
          }                                                                   \
          break;                                                              \
        case 8: /* kDate */                                                   \
          FIELD_BL (value.data_size, 92);                                     \
          FIELD_BINARY (value.data_date, FIELD_VALUE (value.data_size), 310); \
          break;                                                              \
        case 16: /* kPoint */                                                 \
          FIELD_BL (value.data_size, 92);                                     \
          FIELD_2RD (value.data_point, 11);                                   \
          break;                                                              \
        case 32: /* k3dPoint */                                               \
          FIELD_BL (value.data_size, 92);                                     \
          FIELD_3RD (value.data_3dpoint, 11);                                 \
          break;                                                              \
        case 64: /* kObjectId */                                              \
          FIELD_HANDLE (value.data_handle, -1, 330);                          \
          break;                                                              \
        case 128: /* kBuffer */                                               \
          LOG_ERROR ("Unknown data type in TABLE_value_fields: kBuffer");     \
          break;                                                              \
        case 256: /* kResBuf */                                               \
          LOG_ERROR ("Unknown data type in TABLE_value_fields: kResBuf");     \
          break;                                                              \
        case 512: /* kGeneral: BL byte count + UTF-16LE byte array. */        \
          /* Occurs since R2007, but also before R2007 in AutoCAD 2008        \
             round-trip data. */                                              \
          DXF {                                                               \
            /* AutoCAD writes it as string, empty before R2007 */             \
            SINCE (R_2007) {                                                  \
              FIELD_TABLE_STRING (value.data_date,                            \
                                  FIELD_VALUE (value.data_size), 1);          \
            }                                                                 \
            else { VALUE_TFF ("", 1); }                                       \
            break;                                                            \
          }                                                                   \
          FIELD_BL (value.data_size, 92);                                     \
          FIELD_BINARY (value.data_date, FIELD_VALUE (value.data_size), 310); \
          break;                                                              \
        default:                                                              \
          LOG_ERROR ("Invalid data type in TABLE_value_fields");              \
          DEBUG_HERE_OBJ                                                      \
          FIELD_VALUE (value.format_flags) = 0;                               \
          FIELD_VALUE (value.data_type) = 0;                                  \
          error |= DWG_ERR_INVALIDTYPE;                                       \
          break; /*return DWG_ERR_INVALIDTYPE; */                             \
        }                                                                     \
    }                                                                         \
  SINCE (R_2007)                                                              \
  {                                                                           \
    FIELD_BL (value.unit_type, 94);                                           \
    FIELD_T (value.format_string, 300);                                       \
    if (FIELD_VALUE (value.unit_type) != 12)                                  \
      FIELD_T (value.value_string, 302);                                      \
  }                                                                           \
  }
// clang-format on

#ifdef IS_JSON
#  define JSON_END_REPEAT(f)  ENDHASH; ENDARRAY;
#else
#  define JSON_END_REPEAT(f)  END_REPEAT (f)
#endif

/* The common entity handles of the embedded MTEXT are not kept: the decoder
   skips them and the encoder writes NULL handles. The other includers have
   no handle stream. An invalid number of reactors may not read that many
   handles past the handle stream, GH #1642.  */
#if defined(IS_DECODER)
#  define MTEXT_EMBEDDED_HANDLE                                               \
    {                                                                         \
      Dwg_Handle htmp;                                                        \
      bit_read_H (hdl_dat, &htmp);                                            \
    }
#  define MTEXT_EMBEDDED_REACTORS                                             \
    if (_obj->mtext.num_reactors > 0)                                         \
      {                                                                       \
        HANDLE_VECTOR_CHKCOUNT (mtext.reactors, _obj->mtext.num_reactors)     \
        for (vcount = 0; vcount < _obj->mtext.num_reactors; vcount++)         \
          MTEXT_EMBEDDED_HANDLE                                               \
      }
#elif defined(IS_ENCODER)
#  define MTEXT_EMBEDDED_HANDLE                                               \
    {                                                                         \
      Dwg_Handle htmp;                                                        \
      memset (&htmp, 0, sizeof (htmp));                                       \
      bit_write_H (hdl_dat, &htmp);                                           \
    }
#  define MTEXT_EMBEDDED_REACTORS                                             \
    if (_obj->mtext.num_reactors > 0)                                         \
      {                                                                       \
        OVERFLOW_CHECK_LV (mtext.num_reactors, _obj->mtext.num_reactors)      \
        for (vcount = 0; vcount < _obj->mtext.num_reactors; vcount++)         \
          MTEXT_EMBEDDED_HANDLE                                               \
      }
#else
#  define MTEXT_EMBEDDED_HANDLE                                               \
    {                                                                         \
    }
#  define MTEXT_EMBEDDED_REACTORS
#endif
// DXF of the embedded MTEXT of GEOPOSITIONMARKER, as written by ODA: with
// the non-default AcDbEntity fields, without the AnnotScaleObject part. Its
// repeated codes 10, 40 would override the MTEXT values on import.
#ifdef IS_DXF
#  define MTEXT_EMBEDDED_DXF_ENTITY                                           \
    {                                                                         \
      SUB_FIELD_HANDLE_NAME (mtext, layer, 8, LAYER);                         \
      if (_obj->mtext.ltype_flags == 1)                                       \
        {                                                                     \
          VALUE_TFF ("ByBlock", 6);                                           \
        }                                                                     \
      else if (_obj->mtext.ltype_flags == 2)                                  \
        {                                                                     \
          VALUE_TFF ("Continuous", 6);                                        \
        }                                                                     \
      if ((_obj->mtext.color.raw & 0x1ff) != 256)                             \
        {                                                                     \
          VALUE_BS (_obj->mtext.color.raw & 0x1ff, 62);                       \
        }                                                                     \
      if (_obj->mtext.linewt != 29)                                           \
        {                                                                     \
          VALUE_BSd (dxf_cvt_lweight (_obj->mtext.linewt), 370);              \
        }                                                                     \
      if (_obj->mtext.ltype_scale != 1.0)                                     \
        {                                                                     \
          VALUE_BD (_obj->mtext.ltype_scale, 48);                             \
        }                                                                     \
      if (_obj->mtext.invisible)                                              \
        {                                                                     \
          VALUE_BS (_obj->mtext.invisible, 60);                               \
        }                                                                     \
    }
#  define MTEXT_EMBEDDED_DXF_NO_ANNOTSCALE                                    \
    (obj->fixedtype == DWG_TYPE_GEOPOSITIONMARKER)
#else
#  define MTEXT_EMBEDDED_DXF_ENTITY
#  define MTEXT_EMBEDDED_DXF_NO_ANNOTSCALE 0
#endif

// R2010+ Subclass of ATTRIB, ATTDEF, GEOPOSITIONMARKER.
// Similar to MTEXTOBJECTCONTEXTDATA?
// TODO: this really should use dwg_##action##_entity +
// dwg_##action##_MTEXT_private
// clang-format off
#define AcDbMTextObjectEmbedded_fields                       \
  /* JSON: the fields have the same names as the parent's */ \
  JSON {                                                     \
    KEY (mtext);                                             \
    HASH;                                                    \
  }                                                          \
  /* the common entity part (data stream), as in             \
     common_entity_data.spec. GEOPOSITIONMARKER also r2000+ */ \
  SUB_FIELD_BB (mtext, entmode, 0);                          \
  SUB_FIELD_BL (mtext, num_reactors, 0);                     \
  SINCE (R_2004)                                             \
    {                                                        \
      SUB_FIELD_B (mtext, is_xdic_missing, 0);               \
    }                                                        \
  PRE (R_2004)                                               \
    {                                                        \
      SUB_FIELD_B (mtext, nolinks, 0);                       \
      /* as written by ODA, not in the common entity data */ \
      SUB_FIELD_B (mtext, unknown_b1, 0);                    \
      SUB_FIELD_BS (mtext, unknown_bs, 0);                   \
    }                                                        \
  SINCE (R_2013)                                             \
    {                                                        \
      SUB_FIELD_B (mtext, has_ds_data, 0);                   \
    }                                                        \
  SUB_FIELD_BSx (mtext, color.raw, 0);                       \
  SUB_FIELD_BD (mtext, ltype_scale, 0);                      \
  SUB_FIELD_BB (mtext, ltype_flags, 0);                      \
  PRE (R_2007)                                               \
    {                                                        \
      SUB_FIELD_BB (mtext, plotstyle_flags, 0);              \
    }                                                        \
  LATER_VERSIONS                                             \
    {                                                        \
      SUB_FIELD_BB (mtext, material_flags, 0);               \
      SUB_FIELD_BB (mtext, plotstyle_flags, 0);              \
      SUB_FIELD_RC (mtext, shadow_flags, 0);                 \
    }                                                        \
  SINCE (R_2010b)                                            \
    {                                                        \
      SUB_FIELD_B (mtext, has_full_visualstyle, 0);          \
      SUB_FIELD_B (mtext, has_face_visualstyle, 0);          \
      SUB_FIELD_B (mtext, has_edge_visualstyle, 0);          \
    }                                                        \
  SUB_FIELD_BS (mtext, invisible, 0);                        \
  SUB_FIELD_RC (mtext, linewt, 0);                           \
  /* the common entity handles (handle stream), as in        \
     common_entity_handle_data.spec */                       \
  if (SUB_FIELD_VALUE (mtext, entmode) == 0)                 \
    MTEXT_EMBEDDED_HANDLE /* ownerhandle */                  \
  MTEXT_EMBEDDED_REACTORS                                    \
  if (dat->version < R_2004                                  \
      || !SUB_FIELD_VALUE (mtext, is_xdic_missing))          \
    MTEXT_EMBEDDED_HANDLE /* xdic */                         \
  PRE (R_2004)                                               \
    {                                                        \
      if (!SUB_FIELD_VALUE (mtext, nolinks))                 \
        {                                                    \
          MTEXT_EMBEDDED_HANDLE /* prev_entity */            \
          MTEXT_EMBEDDED_HANDLE /* next_entity */            \
        }                                                    \
    }                                                        \
  SUB_FIELD_HANDLE (mtext, layer, 5, 0);                     \
  if (SUB_FIELD_VALUE (mtext, ltype_flags) == 3)             \
    MTEXT_EMBEDDED_HANDLE /* ltype */                        \
  SINCE (R_2007)                                             \
    {                                                        \
      if (SUB_FIELD_VALUE (mtext, material_flags) == 3)      \
        MTEXT_EMBEDDED_HANDLE /* material */                 \
      if (SUB_FIELD_VALUE (mtext, shadow_flags) == 3)        \
        MTEXT_EMBEDDED_HANDLE /* shadow */                   \
    }                                                        \
  if (SUB_FIELD_VALUE (mtext, plotstyle_flags) == 3)         \
    MTEXT_EMBEDDED_HANDLE /* plotstyle */                    \
  SINCE (R_2010b)                                            \
    {                                                        \
      if (SUB_FIELD_VALUE (mtext, has_full_visualstyle))     \
        MTEXT_EMBEDDED_HANDLE                                \
      if (SUB_FIELD_VALUE (mtext, has_face_visualstyle))     \
        MTEXT_EMBEDDED_HANDLE                                \
      if (SUB_FIELD_VALUE (mtext, has_edge_visualstyle))     \
        MTEXT_EMBEDDED_HANDLE                                \
    }                                                        \
  /* the MTEXT fields (data stream), as in DWG_ENTITY (MTEXT) */ \
  DXF {                                                      \
    VALUE_TFF ("Embedded Object", 101);                      \
    /* not with ATTRIB */                                    \
    if (obj->fixedtype == DWG_TYPE_GEOPOSITIONMARKER)        \
      {                                                      \
        SUBCLASS (AcDbEntity);                               \
        MTEXT_EMBEDDED_DXF_ENTITY;                           \
        SUBCLASS (AcDbMText);                                \
      }                                                      \
  }                                                          \
  SUB_FIELD_3BD (mtext, ins_pt, 10);                         \
  SUB_FIELD_3BD (mtext, extrusion, 210);                     \
  SUB_FIELD_3BD (mtext, x_axis_dir, 11);                     \
  SUB_FIELD_BD (mtext, rect_width, 41);                      \
  SINCE (R_2007)                                             \
    {                                                        \
      SUB_FIELD_BD (mtext, rect_height, 46);                 \
    }                                                        \
  SUB_FIELD_BD (mtext, text_height, 40);                     \
  SUB_FIELD_BS (mtext, attachment, 71);                      \
  SUB_FIELD_BS (mtext, flow_dir, 72);                        \
  SUB_FIELD_BD (mtext, extents_height, 43);                  \
  SUB_FIELD_BD (mtext, extents_width, 42);                   \
  SUB_FIELD_T (mtext, text, 1);                              \
  SUB_FIELD_HANDLE (mtext, style, 5, 7);                     \
  SUB_FIELD_BS (mtext, linespace_style, 73);                 \
  SUB_FIELD_BD (mtext, linespace_factor, 44);                \
  SUB_FIELD_B (mtext, unknown_b0, 0);                        \
  SINCE (R_2004)                                             \
    {                                                        \
      SUB_FIELD_BL (mtext, bg_fill_flag, 90);                \
      if (SUB_FIELD_VALUE (mtext, bg_fill_flag) &            \
          (dat->version >= R_2018 ? 17 : 1))                 \
        {                                                    \
          SUB_FIELD_BD (mtext, bg_fill_scale, 45);           \
          SUB_FIELD_CMC (mtext, bg_fill_color, 63);          \
          SUB_FIELD_BL (mtext, bg_fill_trans, 441);          \
        }                                                    \
    }                                                        \
  SINCE (R_2018)                                             \
    {                                                        \
      SUB_FIELD_B (mtext, is_not_annotative, 0);             \
    }                                                        \
  if (dat->version >= R_2018                                 \
      && SUB_FIELD_VALUE (mtext, is_not_annotative)          \
      && !MTEXT_EMBEDDED_DXF_NO_ANNOTSCALE)                  \
    {                                                        \
      /* AnnotScaleObject */                                 \
      SUB_FIELD_BS (mtext, class_version, 0);                \
      SUB_VALUEOUTOFBOUNDS (mtext, class_version, 10)        \
      SUB_FIELD_B (mtext, default_flag, 70);                 \
      SUB_FIELD_HANDLE (mtext, appid, 5, 0);                 \
      SUB_FIELD_BL (mtext, ignore_attachment, 0);            \
      SUB_FIELD_3BD (mtext, x_axis_dir, 11);                 \
      SUB_FIELD_3BD (mtext, ins_pt, 10);                     \
      SUB_FIELD_BD (mtext, rect_width, 40);                  \
      SUB_FIELD_BD (mtext, rect_height, 41);                 \
      SUB_FIELD_BD (mtext, extents_width, 42);               \
      SUB_FIELD_BD (mtext, extents_height, 43);              \
      SUB_FIELD_BS (mtext, column_type, 71);                 \
      if (SUB_FIELD_VALUE (mtext, column_type) > 2)          \
        SUB_FIELD_VALUE (mtext, column_type) = 0;            \
      if (SUB_FIELD_VALUE (mtext, column_type))              \
        {                                                    \
          if (SUB_FIELD_VALUE (mtext, column_type) == 1)     \
            {                                                \
              SUB_FIELD_VALUE (mtext, num_column_heights) = 0; \
              SUB_FIELD_BL (mtext, numfragments, 72);        \
            }                                                \
          else                                               \
            SUB_FIELD_BL (mtext, num_column_heights, 72);    \
          SUB_FIELD_BD (mtext, column_width, 44);            \
          SUB_FIELD_BD (mtext, gutter, 45);                  \
          SUB_FIELD_B (mtext, auto_height, 73);              \
          SUB_FIELD_B (mtext, flow_reversed, 74);            \
          if (!SUB_FIELD_VALUE (mtext, auto_height)          \
              && SUB_FIELD_VALUE (mtext, column_type) == 2)  \
            SUB_FIELD_VECTOR (mtext, column_heights, BD,     \
                              num_column_heights, 46);       \
        }                                                    \
    }                                                        \
  JSON { ENDHASH; }

// After the embedded MTEXT of ATTRIB and ATTDEF, not GEOPOSITIONMARKER
#define AcDbAttribute_annotative_fields                      \
  FIELD_BS (annotative_data_size, 70);                       \
  if (FIELD_VALUE (annotative_data_size) > 0)                \
    {                                                        \
      FIELD_BINARY (annotative_data,                         \
                    FIELD_VALUE (annotative_data_size), 310); \
      FIELD_HANDLE (annotative_style, 5, 0);                 \
      FIELD_BS (annotative_flag, 0);                         \
    }

// clang-format on
#endif /* DWG_SPEC_SHARED_H */
