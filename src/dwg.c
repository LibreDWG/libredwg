/*****************************************************************************/
/*  LibreDWG - free implementation of the DWG file format                    */
/*                                                                           */
/*  Copyright (C) 2009-2010,2018-2025 Free Software Foundation, Inc.         */
/*                                                                           */
/*  This library is free software, licensed under the terms of the GNU       */
/*  General Public License as published by the Free Software Foundation,     */
/*  either version 3 of the License, or (at your option) any later version.  */
/*  You should have received a copy of the GNU General Public License        */
/*  along with this program.  If not, see <http://www.gnu.org/licenses/>.    */
/*****************************************************************************/

/*
 * dwg.c: main functions and API
 * written by Felipe Castro
 * modified by Felipe Corrêa da Silva Sances
 * modified by Rodrigo Rodrigues da Silva
 * modified by Anderson Pierre Cardoso
 * modified by Reini Urban
 */

#include "config.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <assert.h>
#include <math.h>
#include "../programs/my_stat.h"
// strings.h or string.h
#ifdef AX_STRCASECMP_HEADER
#  include AX_STRCASECMP_HEADER
#endif
#ifdef HAVE_LIBGEN_H
#  include <libgen.h> // basename
#else
char *basename (char *);
#endif
#include "mman.h"
#ifdef DWG_HAVE_MMAP
#  ifndef _WIN32
#    include <unistd.h> // ftruncate, fileno
#  endif
#endif
#include <errno.h>

#include "bits.h"
#include "common.h"
#include "decode.h"
#include "dwg.h"
#include "hash.h"
#include "dynapi.h"
#include "classes.h"
#ifdef USE_WRITE
#  include "encode.h"
#endif
#ifndef DISABLE_DXF
#  include "out_dxf.h"
#  ifndef DISABLE_JSON
#    include "out_json.h"
#  endif
#endif
#include "free.h"

#ifdef USE_TRACING
/* This flag means we have checked the environment variable
   LIBREDWG_TRACE and set `loglevel' appropriately.  */
static bool env_var_checked_p;
#endif /* USE_TRACING */
#define DWG_LOGLEVEL loglevel
#include "logging.h"

/*------------------------------------------------------------------------------
 * Imports bypassing its headers.
 * We dont want to import in_dxf.h as it is redefining FORMAT_BD.
 */
#ifndef DISABLE_DXF
EXPORT int dwg_read_dxf (Bit_Chain *restrict dat, Dwg_Data *restrict dwg);
EXPORT int dwg_read_dxfb (Bit_Chain *restrict dat, Dwg_Data *restrict dwg);
#endif

/*------------------------------------------------------------------------------
 * Internal functions
 */
// used in in_dxf.c, encode.c
BITCODE_H
dwg_find_tablehandle_silent (Dwg_Data *restrict dwg, const char *restrict name,
                             const char *restrict table);
BITCODE_RLL dwg_new_handseed (Dwg_Data *restrict dwg);
// used in encode.c
void dwg_set_handle_size (Dwg_Handle *restrict hdl);

void ordered_ref_add (Dwg_Data *dwg, Dwg_Object_Ref *ref);
void ordered_ref_sort (Dwg_Data *dwg);
const Dwg_Object_Ref *ordered_ref_find (Dwg_Data *dwg, const BITCODE_RC code,
                                        const BITCODE_RLL absref);
static void dwg_init_handseed (Dwg_Data *dwg);

/*------------------------------------------------------------------------------
 * Public functions
 */

// use with PROT_READ or PROT_WRITE
EXPORT int
dat_mmap_file (Bit_Chain *restrict dat, int prot)
{
#ifdef DWG_HAVE_MMAP
  int flags;
  int fd;
  void *chain;
#else
  int fd;
  (void)prot;
#endif
  if (!dat->fh)
    {
      LOG_ERROR ("%s empty filehandle", __FUNCTION__);
      return DWG_ERR_IOERROR;
    }
  fd = fileno (dat->fh);
  if (fd < 0)
    {
      LOG_ERROR ("fileno failed with %s", strerror (errno));
      fclose (dat->fh);
      dat->fh = NULL;
      return DWG_ERR_IOERROR;
    }
  if (!dat->size)
    {
      long long fsize = dwg_fstat_size (fd);
      if (fsize >= 0)
        dat->size = (size_t)fsize;
    }
#ifdef DWG_HAVE_MMAP
  flags = (prot & PROT_WRITE) ? MAP_SHARED : MAP_PRIVATE;
  if ((prot & PROT_WRITE) && !dat->size)
    dat->size = 4096;
  if ((prot & PROT_WRITE) && ftruncate (fd, dat->size))
    {
      LOG_ERROR ("ftruncate failed with %s", strerror (errno));
      fclose (dat->fh);
      dat->fh = NULL;
      dat->size = 0;
      return DWG_ERR_IOERROR;
    }
  chain = mmap (NULL, dat->size, prot, flags, fd, 0L);
  if (!dat->size || !chain || chain == MAP_FAILED)
#else
  (void)prot;
#endif
    {
      LOG_ERROR ("mmap failed");
      fclose (dat->fh);
      dat->fh = NULL;
      dat->chain = NULL;
      return DWG_ERR_IOERROR;
    }
#ifdef DWG_HAVE_MMAP
  dat->chain = (unsigned char *)chain;
  dat->mapped = dat->size;
  dat->opts |= DWG_OPTS_MMAP;
#endif
  return 0;
}

/* Map an input file privately.  An overshoot is useful only when the
   caller has checked that the extra bytes are backed by the file's last
   page.  The mapped length is kept in dat->mapped. */
static int
dat_mmap_read (Bit_Chain *restrict dat, int overshoot)
{
#ifdef DWG_HAVE_MMAP
  int fd;
  void *chain;
  size_t map_size;
  if (!dat->fh)
    {
      LOG_ERROR ("%s empty filehandle", __FUNCTION__);
      return DWG_ERR_IOERROR;
    }
  fd = fileno (dat->fh);
  if (fd < 0)
    {
      LOG_ERROR ("fileno failed with %s", strerror (errno));
      return DWG_ERR_IOERROR;
    }
  if (!dat->size)
    {
      long long fsize = dwg_fstat_size (fd);
      if (fsize >= 0)
        dat->size = (size_t)fsize;
    }
  /* Overshoot is only needed when the caller may append at chain[size]
     (DXF read of a file not ending in \n\0, or the write path).  DWG reads
     pass 0 so len == fsize and Windows can use a real file view. */
  map_size = dat->size + (overshoot ? 2 : 0);
  chain = mmap (NULL, map_size, PROT_READ | PROT_WRITE, MAP_PRIVATE, fd, 0L);
  if (!chain || chain == MAP_FAILED)
    {
      LOG_ERROR ("mmap failed with %s", strerror (errno));
      return DWG_ERR_IOERROR;
    }
  dat->chain = (unsigned char *)chain;
  dat->mapped = map_size;
  dat->opts |= DWG_OPTS_MMAP;
  return 0;
#else
  (void)dat;
  return DWG_ERR_IOERROR;
#endif
}

EXPORT int
dat_read_file (Bit_Chain *restrict dat, FILE *restrict fp,
               const char *restrict filename)
{
  size_t size;
  if (!dat->size && fp)
    {
      int fd = fileno (fp);
      if (fd >= 0)
        {
          long long fsize = dwg_fstat_size (fd);
          if (fsize >= 0)
            dat->size = (size_t)fsize;
        }
    }
  if (!dat->fh)
    dat->fh = fp;
#ifdef DWG_HAVE_MMAP
  if (dat->opts & DWG_OPTS_MMAP)
    return dat_mmap_read (dat, 0);
#endif
  dat->chain = (unsigned char *)calloc (1, dat->size + 1);
  if (!dat->chain)
    {
      loglevel = dat->opts & DWG_OPTS_LOGLEVEL;
      LOG_ERROR ("Not enough memory");
      fclose (fp);
      dat->fh = NULL;
      return DWG_ERR_OUTOFMEM;
    }

  size = fread (dat->chain, sizeof (char), dat->size, fp);
  if (size != dat->size)
    {
      loglevel = dat->opts & DWG_OPTS_LOGLEVEL;
      LOG_ERROR ("Could not read file (%" PRIuSIZE " out of %" PRIuSIZE
                 "): %s",
                 size, dat->size, filename);
      fclose (fp);
      free (dat->chain);
      dat->chain = NULL;
      dat->fh = NULL;
      dat->size = 0;
      return DWG_ERR_IOERROR;
    }
  // ensure zero-termination for strstr, strtol, ...
  dat->chain[dat->size] = '\0';
  return 0;
}

// Prefered fast bulk-read when we known the size
EXPORT int
dat_read_size (Bit_Chain *restrict dat)
{
#ifdef DWG_HAVE_MMAP
  if ((dat->opts & DWG_OPTS_MMAP) && dat_mmap_read (dat, 1) == 0)
    return 0;
#endif
  if (!dat->chain)
    dat->chain = (unsigned char *)calloc (1, dat->size + 2);
  else
    dat->chain = (unsigned char *)realloc (dat->chain, dat->size + 2);
  if (!dat->chain)
    {
      loglevel = dat->opts & DWG_OPTS_LOGLEVEL;
      LOG_ERROR ("Not enough memory");
      fclose (dat->fh);
      dat->fh = NULL;
      return DWG_ERR_OUTOFMEM;
    }
  if (fread (dat->chain, 1, dat->size, dat->fh) != dat->size)
    {
      fclose (dat->fh);
      dat->fh = NULL;
      free (dat->chain);
      dat->chain = NULL;
      return DWG_ERR_IOERROR;
    }
  dat->chain[dat->size] = '\0'; // ensure zero-termination
  return 0;
}

EXPORT int
dat_close_file (Bit_Chain *restrict dat)
{
  int error = 0;
  if (!dat->fh) // already closed
    return 0;
#ifdef DWG_HAVE_MMAP
  // msync only needed for mmaped buffers. (private/COW maps: a no-op)
  if (dat->mapped && dat->chain && msync (dat->chain, dat->size, MS_SYNC))
    {
      LOG_ERROR ("msync failed with %s", strerror (errno));
      error = DWG_ERR_IOERROR;
    }
#endif
  if (fclose (dat->fh))
    error |= DWG_ERR_IOERROR;
  dat->fh = NULL;
  return error;
}

EXPORT int
dat_unmap_file (Bit_Chain *restrict dat)
{
  int error = dat_close_file (dat);
  if (dat->chain)
    {
#ifdef DWG_HAVE_MMAP
      if (dat->mapped)
        {
          if (munmap (dat->chain, dat->mapped))
            {
              LOG_ERROR ("unmap failed with %s", strerror (errno));
              error |= DWG_ERR_IOERROR;
            }
          dat->mapped = 0;
        }
      else
#endif
        bit_chain_free (dat);
      dat->chain = NULL;
      dat->size = 0;
      dat->opts &= ~DWG_OPTS_MMAP;
    }
  return error;
}

EXPORT int
dat_read_stream (Bit_Chain *restrict dat, FILE *restrict fp)
{
  size_t size = 0;
  loglevel = dat->opts & DWG_OPTS_LOGLEVEL;

  do
    {
      if (dat->chain)
        dat->chain = (unsigned char *)realloc (dat->chain, dat->size + 4096);
      else
        {
          dat->chain = (unsigned char *)calloc (1, 4096);
          dat->size = 0;
        }
      if (!dat->chain)
        {
          LOG_ERROR ("Not enough memory.\n");
          dat->fh = fp;
          dat_unmap_file (dat);
          return DWG_ERR_OUTOFMEM;
        }
      size = fread (&dat->chain[dat->size], sizeof (char), 4096, fp);
      dat->size += size;
    }
  while (size == 4096);

  if (dat->size == 0)
    {
      LOG_ERROR ("Could not read from stream (%" PRIuSIZE " out of %" PRIuSIZE
                 ")\n",
                 size, dat->size);
      free (dat->chain);
      dat->chain = NULL;
      dat->fh = fp;
      dat_unmap_file (dat);
      return DWG_ERR_IOERROR;
    }

  // clear the slack and realloc
  size = dat->size & 0xfff;
  if (size)
    memset (&dat->chain[dat->size], 0, 0xfff - size);
  dat->chain = (unsigned char *)realloc (dat->chain, dat->size + 1);
  // ensure NULL termination, for sscanf, strtol and friends.
  dat->chain[dat->size] = '\0';
  return 0;
}

static void
dwg_fixup_viewport_ids (Dwg_Data *restrict dwg)
{
  BITCODE_BL i;
  BITCODE_RS last_id = 0;
  for (i = 0; i < dwg->num_objects; i++)
    {
      Dwg_Object *obj = &dwg->object[i];
      if (obj->supertype == DWG_SUPERTYPE_ENTITY
          && obj->fixedtype == DWG_TYPE_VIEWPORT && obj->tio.entity
          && obj->tio.entity->tio.VIEWPORT)
        {
          Dwg_Entity_VIEWPORT *_obj = obj->tio.entity->tio.VIEWPORT;
          if (obj->tio.entity->entmode == 0)
            {
              _obj->on_off = 0;
              _obj->id = 0;
              last_id = 0;
            }
          else
            {
              _obj->on_off = 1;
              last_id++;
              _obj->id = last_id;
            }
        }
    }
}

/** dwg_read_file
 * returns 0 on success.
 *
 * everything in dwg is cleared
 * and then either read from dat, or set to a default.
 */
EXPORT int
dwg_read_file (const char *restrict filename, Dwg_Data *restrict dwg)
{
  FILE *fp;
  struct_stat_t attrib;
  Bit_Chain bit_chain = { 0 };
  int error;

  loglevel = dwg->opts & DWG_OPTS_LOGLEVEL;
  memset (dwg, 0, sizeof (Dwg_Data));
  dwg->opts = loglevel;

  if (strEQc (filename, "-"))
    {
      fp = stdin;
    }
  else
    {
      /* open first, then check what was opened: the path may change */
      fp = fopen (filename, "rb");
      if (!fp)
        {
          LOG_ERROR ("Could not open file: %s\n", filename);
          return DWG_ERR_IOERROR;
        }
      if (fstat (fileno (fp), &attrib) || !S_ISREG (attrib.st_mode))
        {
          LOG_ERROR ("Illegal input file %s\n", filename);
          fclose (fp);
          return DWG_ERR_IOERROR;
        }
    }

  /* Load whole file into memory, even if streamed (for now)
   */
  memset (&bit_chain, 0, sizeof (Bit_Chain));
  if (fp == stdin)
    {
      // TODO mmap
      error = dat_read_stream (&bit_chain, fp);
      if (error >= DWG_ERR_CRITICAL)
        return error;
    }
  else
    {
#ifdef HAVE_SYS_STAT_H
      bit_chain.size = attrib.st_size;
#endif
      // map the file into memory instead of copying it into a heap buffer
      bit_chain.opts |= DWG_OPTS_MMAP;
      error = dat_read_file (&bit_chain, fp, filename);
      if (error >= DWG_ERR_CRITICAL)
        return error;
    }
  // fclose (fp); // mmap can read from closed files if readonly

  if (bit_chain.size < 6)
    {
      LOG_ERROR ("File %s too small, %zu byte", filename, bit_chain.size);
      dat_unmap_file (&bit_chain);
      return DWG_ERR_INVALIDDWG;
    }

  /* Decode the dwg structure */
  error = dwg_decode (&bit_chain, dwg);
  if (error >= DWG_ERR_CRITICAL)
    {
      LOG_ERROR ("Failed to decode file: %s 0x%x\n", filename, error);
      bit_chain.fh = fp;
      dat_unmap_file (&bit_chain);
      return error;
    }

  // TODO: does dwg hold any char* pointers to the bit_chain or are they all
  // copied?
  bit_chain.fh = fp;

  dwg_fixup_viewport_ids (dwg);
  error |= dat_unmap_file (&bit_chain);
  return error;
}

#if !defined(DISABLE_DXF) && defined(USE_WRITE)
/** dxf_read_file
 * returns 0 on success.
 *
 * detects binary or ascii file.
 * everything in dwg is cleared
 * and then either read from dat, or set to a default.
 */
EXPORT int
dxf_read_file (const char *restrict filename, Dwg_Data *restrict dwg)
{
  int error;
  FILE *fp;
  struct_stat_t attrib;
  size_t size;
  Bit_Chain dat = { 0 };
  Dwg_Version_Type version;
  unsigned char signature[sizeof ("AutoCAD Binary DXF") - 1];
  int last, previous;
  bool is_binary, needs_newline;

  loglevel = dwg->opts & DWG_OPTS_LOGLEVEL;
  /* clear it first, so that callers may dwg_free it after any error */
  version = dwg->header.version;
  memset (dwg, 0, sizeof (Dwg_Data));
  dwg->opts = loglevel | DWG_OPTS_INDXF;
  dwg->header.version = version;

  if (!filename || !(fp = fopen (filename, "rb")))
    {
      LOG_ERROR ("Could not open file: %s", filename ? filename : "(null)");
      return DWG_ERR_IOERROR;
    }
  /* check what was opened, the path may change */
  if (fstat (fileno (fp), &attrib) || !S_ISREG (attrib.st_mode))
    {
      LOG_ERROR ("%s", filename);
      fclose (fp);
      return DWG_ERR_IOERROR;
    }

  /* Load whole file into memory
   */
  memset (&dat, 0, sizeof (Bit_Chain));
  dat.fh = fp;
  dat.opts = dwg->opts;
#  ifdef HAVE_SYS_STAT_H
  dat.size = attrib.st_size;
#  endif
  /* Inspect the file before mapping: Windows file views cannot be extended
     past EOF, and POSIX mappings cannot write into a page wholly past EOF. */
  if (fread (signature, 1, sizeof (signature), fp) != sizeof (signature)
      || fseek (fp, -2, SEEK_END) || (previous = fgetc (fp)) == EOF
      || (last = fgetc (fp)) == EOF || fseek (fp, 0, SEEK_SET))
    {
      LOG_ERROR ("Cannot inspect DXF file: %s", filename);
      fclose (fp);
      return DWG_ERR_IOERROR;
    }
  is_binary = !memcmp (signature, "AutoCAD Binary DXF", sizeof (signature));
  needs_newline
      = !is_binary && last != '\n' && !(last == '\0' && previous == '\n');
  error = DWG_ERR_IOERROR;
#  ifdef DWG_HAVE_MMAP
  if (!needs_newline)
    {
      /* The readers (strlen, sscanf, strtol) still need a NUL after the
         input.  Without overshoot that is only the zero-filled tail of a
         partial last page.  Page sizes are multiples of 4K. */
      if (last == '\0' || dat.size % 4096)
        error = dat_mmap_read (&dat, 0);
    }
#    ifndef _WIN32
  else
    {
      long pagesize = sysconf (_SC_PAGESIZE);
      size_t remainder = pagesize > 0 ? dat.size % (size_t)pagesize : 0;
      if (remainder && remainder + (last == '\0' ? 1 : 2) <= (size_t)pagesize)
        error = dat_mmap_read (&dat, 1);
    }
#    endif
#  endif
  if (error)
    error = dat_read_size (&dat);
  if (error > DWG_ERR_CRITICAL)
    {
      LOG_ERROR ("dat_read_size failed\n");
      dat_unmap_file (&dat);
      return error;
    }
  dat.byte = 0;
  dat.bit = 0;
  dat.from_version = dwg->header.from_version;
  dat.version = dwg->header.version;
  dat.opts = dwg->opts;

  size = dat.size;
  /*
0
SECTION
2
ENTITIES
0
ENDSEC
   */
  if (size < 31)
    {
      LOG_ERROR ("File %s too small, %" PRIuSIZE " byte.", filename, size);
      dat_unmap_file (&dat);
      return DWG_ERR_IOERROR;
    }
  /* ASCII readers require a newline after the last value.  Existing
     newlines and binary DXF files need no writes beyond the input. */
  if (needs_newline)
    {
      if (last == '\0')
        {
          size--;
          dat.size--;
        }
      dat.chain[size++] = '\n';
      dat.chain[size] = '\0';
      dat.size++;
    }

  /* Fail on DWG */
  if (!memcmp (dat.chain, "AC10", 4) || !memcmp (dat.chain, "AC1.", 4)
      || !memcmp (dat.chain, "AC2.10", 4) || !memcmp (dat.chain, "MC0.0", 4))
    {
      LOG_ERROR ("This is a DWG, not a DXF file: %s", filename);
      dat_unmap_file (&dat);
      return DWG_ERR_INVALIDDWG;
    }
  /* See if binary or ascii */
  if (is_binary)
    {
      dat.byte = 22;
      error = dwg_read_dxfb (&dat, dwg);
    }
  else
    error = dwg_read_dxf (&dat, dwg);

  dwg->opts |= (DWG_OPTS_INDXF | loglevel);
  if (error >= DWG_ERR_CRITICAL)
    {
      LOG_ERROR ("Failed to decode DXF file: %s", filename);
      dat_unmap_file (&dat);
      return error;
    }

  // TODO: does dwg hold any char* pointers to the dat or are they all copied?
  dat_unmap_file (&dat);
  return 0;
}
#endif /* DISABLE_DXF */

#ifdef USE_WRITE
/** Encode the DWG struct into dat (in memory).
 * Needs 2x DWG heap, dwg + dat.
 */
EXPORT int
dwg_write_file (const char *restrict filename, const Dwg_Data *restrict dwg)
{
  FILE *fh;
  Bit_Chain dat = { 0 };
  int error = 0;

  loglevel = dwg->opts & DWG_OPTS_LOGLEVEL;
  assert (filename);
  assert (dwg);
  dat.opts = dwg->opts;
  dat.version = (Dwg_Version_Type)dwg->header.version;
  dat.from_version = (Dwg_Version_Type)dwg->header.from_version;
  dat.codepage = dwg->header.codepage;

  // json HACK. no wide chars from JSON, because we just encode to R_2000
  if (dwg->opts & (DWG_OPTS_INJSON | DWG_OPTS_INDXF))
    dat.from_version = dat.version;

  if (dwg->header.version <= R_2000 && dwg->header.from_version > R_2000)
    dwg_fixup_BLOCKS_entities ((Dwg_Data *)dwg);

  dat.size = 0;

  // create the output file, never overwrite it (nor follow a symlink)
  fh = fopen_new (filename, "w+b");
  if (!fh)
    {
      if (errno == EEXIST)
        LOG_ERROR ("The file already exists. We won't overwrite it.");
      else
        LOG_ERROR ("Failed to create the file: %s", filename);
      return error | DWG_ERR_IOERROR;
    }
#  ifdef DWG_HAVE_MMAP
  dat.fh = fh;
  error = dat_mmap_file (&dat, PROT_READ | PROT_WRITE);
  if (error)
    return error;
#  endif

  error = dwg_encode ((Dwg_Data *)dwg, &dat);
  if (error >= DWG_ERR_CRITICAL)
    {
      LOG_ERROR ("Failed to encode Dwg_Data");
      /* In development we want to look at the corpses */
#  ifdef IS_RELEASE
      if (dat.size > 0)
        error |= dat_unmap_file (&dat);
#    ifndef DWG_HAVE_MMAP
      fclose (fh);
#    endif
      return error;
#  endif
    }

#  ifdef DWG_HAVE_MMAP
  // shrink the file to the final size, like the heap fwrite() did: the
  // mapping (and the file) may have grown beyond the content.
  // Unmap first: Windows cannot change the size of a file with a mapped view
  // (_chsize_s fails with EACCES), which left the DWG padded with zeros to
  // the mapping size.
  if (dat.fh && dat.mapped && dat.size < dat.mapped)
    {
      const size_t final_size = dat.size;
      if (munmap (dat.chain, dat.mapped))
        LOG_ERROR ("unmap failed with %s", strerror (errno));
      dat.chain = NULL;
      dat.mapped = 0;
      fflush (dat.fh);
      if (ftruncate (fileno (dat.fh), final_size))
        LOG_ERROR ("ftruncate failed with %s", strerror (errno));
    }
  dat_unmap_file (&dat);
#  else
  if (!dat.chain)
    {
      LOG_ERROR ("Failed to create the file: %s", filename);
      fclose (fh);
      return error | DWG_ERR_IOERROR;
    }
  // Write the data into the file
  if (fwrite (dat.chain, sizeof (char), dat.size, fh) != dat.size)
    {
      LOG_ERROR ("Failed to write data into the file: %s", filename);
      fclose (fh);
      free (dat.chain);
      dat.chain = NULL;
      dat.size = 0;
      return error | DWG_ERR_IOERROR;
    }
  fclose (fh);

  if (dat.size > 0)
    {
      free (dat.chain);
      dat.chain = NULL;
      dat.size = 0;
    }
#  endif

  return error;
}

/* The DXF, JSON and GeoJSON exporters stream directly into dat.fh, so the
   public *_write_file API wraps them without exposing the internal
   Bit_Chain.  Does not overwrite an existing file. */
static int
dwg_write_stream_file (const char *restrict filename,
                       const Dwg_Data *restrict dwg, const int fmt)
{
  Bit_Chain dat = { 0 };
  int error;

  assert (filename);
  assert (dwg);
  loglevel = dwg->opts & DWG_OPTS_LOGLEVEL;
  dat.opts = dwg->opts;
  dat.version = (Dwg_Version_Type)dwg->header.version;
  dat.from_version = (Dwg_Version_Type)dwg->header.from_version;
  dat.codepage = dwg->header.codepage;

  dat.fh = fopen_new (filename, "wb");
  if (!dat.fh)
    {
      if (errno == EEXIST)
        LOG_ERROR ("The file already exists. We won't overwrite it.");
      else
        LOG_ERROR ("Failed to create the file: %s", filename);
      return DWG_ERR_IOERROR;
    }

  switch (fmt)
    {
    case 0:
      error = dwg_write_dxf (&dat, (Dwg_Data *)dwg);
      break;
    case 1:
      error = dwg_write_dxfb (&dat, (Dwg_Data *)dwg);
      break;
#  ifndef DISABLE_JSON
    case 2:
      error = dwg_write_json_dat (&dat, (Dwg_Data *)dwg);
      break;
    case 3:
      error = dwg_write_geojson_dat (&dat, (Dwg_Data *)dwg);
      break;
#  endif
    default:
      error = DWG_ERR_INVALIDTYPE;
    }
  if (fclose (dat.fh))
    {
      LOG_ERROR ("Failed to write data into the file: %s", filename);
      error |= DWG_ERR_IOERROR;
    }
  return error;
}

#  ifndef DISABLE_DXF
/** Encode the DWG struct into a DXF file, ASCII or binary.
 *
 * \param filename  the output file, which must not exist
 * \param dwg       the document
 * \param binary    0 for ASCII DXF, otherwise binary DXF
 * \return 0 or the DWG_ERR_* bitmask. Critical errors are >= DWG_ERR_CRITICAL.
 */
EXPORT int
dxf_write_file (const char *restrict filename, const Dwg_Data *restrict dwg,
                const int binary)
{
  return dwg_write_stream_file (filename, dwg, binary ? 1 : 0);
}
#  endif /* !DISABLE_DXF */

#  ifndef DISABLE_JSON
/** Write the DWG struct as (minimal with DWG_OPTS_MINIMAL) JSON file.
 */
EXPORT int
dwg_write_json (const char *restrict filename, const Dwg_Data *restrict dwg)
{
  return dwg_write_stream_file (filename, dwg, 2);
}

/** Write the DWG struct as GeoJSON file.
 */
EXPORT int
dwg_write_geojson (const char *restrict filename, const Dwg_Data *restrict dwg)
{
  return dwg_write_stream_file (filename, dwg, 3);
}
#  endif /* !DISABLE_JSON */
#endif   /* USE_WRITE */

/* THUMBNAIL IMAGE DATA (R13C3+).
   Supports multiple preview pictures.
   Currently 3 types: BMP, WMF and PNG. returns the size of the image.
 */
EXPORT unsigned char *
dwg_bmp (const Dwg_Data *restrict dwg, BITCODE_RL *restrict size,
         BITCODE_RC *restrict typep)
{
  BITCODE_RC i, num_headers, type = 0;
  int found;
  BITCODE_RL address = 0, osize;
  uint64_t header_size; // a sum of RLs, must not wrap
  Bit_Chain dat = { 0 };

  loglevel = dwg->opts & DWG_OPTS_LOGLEVEL;
  *size = 0;
  assert (dwg);
  // Dwg_Chain is not layout-compatible with Bit_Chain. bit_* needs a full
  // chain with opts and version
  if (!dwg->thumbnail.size || !dwg->thumbnail.chain)
    {
      LOG_INFO ("no THUMBNAIL Image Data");
      return NULL;
    }
  dat.size = dwg_thumbnail_payload_size (&dwg->thumbnail);
  if (dat.size <= 5) // empty, only the overall size and num_headers
    return NULL;
  dat.chain = dwg->thumbnail.chain + dwg->thumbnail.byte;
  dat.bit = 0;
  dat.opts = dwg->opts;
  dat.from_version = dwg->header.from_version;
  dat.version = dwg->header.version;
  dat.fh = NULL;

#ifdef USE_TRACING
  /* Before starting, set the logging level, but only do so once.  */
  if (!env_var_checked_p)
    {
      char *probe = getenv ("LIBREDWG_TRACE");
      if (probe)
        loglevel = atoi (probe);
      env_var_checked_p = true;
    }
#endif /* USE_TRACING */

  LOG_TRACE ("Thumbnail: " FORMAT_RL "\n", dwg->header.thumbnail_address);
  osize = bit_read_RL (&dat); /* overall size of all images */
  LOG_TRACE ("overall size: " FORMAT_RL " [RL]\n", osize);
  if (osize > dat.size - 4)
    {
      LOG_ERROR ("Preview overflow > %" PRIuSIZE, dat.size - 4);
      return NULL;
    }
  num_headers = bit_read_RC (&dat);
  LOG_INFO ("num_headers: %d [RC]\n", (int)num_headers);

  found = 0;
  header_size = 0;
  for (i = 0; i < num_headers; i++)
    {
      if (dat.byte >= dat.size)
        {
          LOG_ERROR ("Preview overflow");
          break;
        }
      type = bit_read_RC (&dat);
      *typep = type;
      LOG_TRACE ("\t[%i] Code: %i [RC]\n", i, type);
      address = bit_read_RL (&dat);
      if (type == 1)
        {
          BITCODE_RL h_size = bit_read_RL (&dat);
          LOG_TRACE ("\t\tHeader data start: " FORMAT_RL " [RL]\n", address);
          header_size += h_size;
          LOG_TRACE ("\t\tHeader data size: " FORMAT_RL " [RL] (%" PRIu64
                     ")\n",
                     h_size, header_size);
        }
      else if (type == 2 && found == 0)
        {
          *size = bit_read_RL (&dat);
          found = 1;
          LOG_TRACE ("\t\tBMP data start: " FORMAT_RL " [RL]\n", address);
          LOG_INFO ("\t\tBMP size: %i [RL]\n", *size);
          if (*size > dat.size - dat.byte)
            {
              LOG_ERROR ("BMP thumbnail overflow > %" PRIuSIZE,
                         dat.size - dat.byte);
              return NULL;
            }
        }
      else if (type == 3)
        {
          osize = bit_read_RL (&dat);
          *size = osize;
          LOG_TRACE ("\t\tWMF data start: " FORMAT_RL " [RL]\n", address);
          LOG_INFO ("\t\tWMF size: %i [RL]\n", osize);
        }
      else if (type == 6) // PNG default since r2013
        {
          osize = bit_read_RL (&dat);
          *size = osize;
          LOG_TRACE ("\t\tPNG data start: " FORMAT_RL " [RL]\n", address);
          LOG_INFO ("\t\tPNG size: %i [RL]\n", osize);
        }
      else
        {
          osize = bit_read_RL (&dat);
          LOG_TRACE ("\t\tData start: " FORMAT_RL " [RL]\n", address);
          LOG_TRACE ("\t\tSize of unknown type %i: %i [RL]\n", type, osize);
        }
    }
  // no wrap with a 32-bit size_t: compare against the remaining bytes
  if (dat.byte > dat.size || header_size > dat.size - dat.byte
      || *size > dat.size - dat.byte - header_size)
    {
      LOG_ERROR ("Preview overflow " FORMAT_RL " + %" PRIu64 " + %" PRIuSIZE
                 " > %" PRIuSIZE,
                 *size, header_size, dat.byte, dat.size);
      *size = 0;
      return NULL;
    }
  dat.byte += (size_t)header_size;
  if (*size)
    LOG_TRACE ("Image offset: %" PRIuSIZE "\n", dat.byte);

  if (*size > 0)
    return (dat.chain + dat.byte);
  else
    return NULL;
}

EXPORT double
dwg_model_x_min (const Dwg_Data *dwg)
{
  assert (dwg);
  return dwg->header_vars.EXTMIN.x;
}

EXPORT double
dwg_model_x_max (const Dwg_Data *dwg)
{
  assert (dwg);
  return dwg->header_vars.EXTMAX.x;
}

EXPORT double
dwg_model_y_min (const Dwg_Data *dwg)
{
  assert (dwg);
  return dwg->header_vars.EXTMIN.y;
}

EXPORT double
dwg_model_y_max (const Dwg_Data *dwg)
{
  assert (dwg);
  return dwg->header_vars.EXTMAX.y;
}

EXPORT double
dwg_model_z_min (const Dwg_Data *dwg)
{
  assert (dwg);
  return dwg->header_vars.EXTMIN.z;
}

EXPORT double
dwg_model_z_max (const Dwg_Data *dwg)
{
  assert (dwg);
  return dwg->header_vars.EXTMAX.z;
}

EXPORT double
dwg_page_x_min (const Dwg_Data *dwg)
{
  assert (dwg);
  return dwg->header_vars.PEXTMIN.x;
}

EXPORT double
dwg_page_x_max (const Dwg_Data *dwg)
{
  assert (dwg);
  return dwg->header_vars.PEXTMAX.x;
}

EXPORT double
dwg_page_y_min (const Dwg_Data *dwg)
{
  assert (dwg);
  return dwg->header_vars.PEXTMIN.y;
}

EXPORT double
dwg_page_y_max (const Dwg_Data *dwg)
{
  assert (dwg);
  return dwg->header_vars.PEXTMAX.y;
}

EXPORT unsigned int
dwg_get_layer_count (const Dwg_Data *dwg)
{
  Dwg_Object *ctrl;
  assert (dwg);
  ctrl = dwg_get_first_object (dwg, DWG_TYPE_LAYER_CONTROL);
  if (ctrl && ctrl->tio.object && ctrl->tio.object->tio.LAYER_CONTROL)
    return ctrl->tio.object->tio.LAYER_CONTROL->num_entries;
  else
    return 0;
}

EXPORT Dwg_Object_LAYER **
dwg_get_layers (const Dwg_Data *dwg)
{
  unsigned int i;
  unsigned int num_layers = dwg_get_layer_count (dwg);
  Dwg_Object_LAYER_CONTROL *_ctrl;
  Dwg_Object_LAYER **layers;
  Dwg_Object *ctrl;

  assert (dwg);
  ctrl = dwg_get_first_object (dwg, DWG_TYPE_LAYER_CONTROL);
  if (!ctrl || !ctrl->tio.object || !ctrl->tio.object->tio.LAYER_CONTROL)
    return NULL;
  _ctrl = ctrl->tio.object->tio.LAYER_CONTROL;
  assert (_ctrl);
  // a failed decode can leave num_entries set without entries
  if (!_ctrl->entries)
    return NULL;
  layers
      = (Dwg_Object_LAYER **)calloc (num_layers, sizeof (Dwg_Object_LAYER *));
  if (!layers)
    return NULL;
  for (i = 0; i < num_layers; i++)
    {
      Dwg_Object *obj = dwg_ref_object ((Dwg_Data *)dwg, _ctrl->entries[i]);
      if (obj && obj->fixedtype == DWG_TYPE_LAYER)
        layers[i] = obj->tio.object->tio.LAYER;
    }
  return layers;
}

BITCODE_BL
dwg_get_object_num_objects (const Dwg_Data *dwg)
{
  assert (dwg);
  return dwg->num_objects - dwg->num_entities;
}

BITCODE_BL
dwg_get_num_objects (const Dwg_Data *dwg)
{
  assert (dwg);
  return dwg->num_objects;
}

BITCODE_BL
dwg_get_num_entities (const Dwg_Data *dwg)
{
  assert (dwg);
  return dwg->num_entities;
}

/** Returns a copy of all entities */
EXPORT Dwg_Object_Entity **
dwg_get_entities (const Dwg_Data *dwg)
{
  BITCODE_BL i, ent_count = 0, num = 0;
  Dwg_Object_Entity **entities;

  assert (dwg);
  // dwg->num_entities is only maintained by the binary decoders, not by the
  // DXF/JSON importers or the API. Count the supertypes.
  for (i = 0; i < dwg->num_objects; i++)
    if (dwg->object[i].supertype == DWG_SUPERTYPE_ENTITY)
      num++;
  entities = (Dwg_Object_Entity **)calloc (num ? num : 1,
                                           sizeof (Dwg_Object_Entity *));
  if (!entities)
    return NULL;
  for (i = 0; i < dwg->num_objects; i++)
    {
      if (dwg->object[i].supertype == DWG_SUPERTYPE_ENTITY)
        entities[ent_count++] = dwg->object[i].tio.entity;
    }
  return entities;
}

EXPORT Dwg_Object_LAYER *
dwg_get_entity_layer (const Dwg_Object_Entity *ent)
{
  Dwg_Object *obj;
  // we'd really need the dwg_api or dwg to check dirty_refs
  if (ent && ent->layer && (obj = ent->layer->obj)
      && obj->fixedtype == DWG_TYPE_LAYER)
    return obj->tio.object->tio.LAYER;
  else
    // TODO: empty means default layer 0
    return NULL;
}

/* GHSA-vj62-wp5x-vw7v: objects reconstructed from JSON or DXF may lack their
   parent or the object array. */
EXPORT Dwg_Object *
dwg_next_object (const Dwg_Object *obj)
{
  Dwg_Data *dwg;
  if (!obj || !obj->parent)
    return NULL;
  dwg = obj->parent;
  // not (num_objects - 1): that underflows for 0
  if (!dwg->object || (BITCODE_BL)(obj->index + 1) >= dwg->num_objects)
    return NULL;
  return &dwg->object[obj->index + 1];
}

/* A cached ref->obj may point into a dwg->object array that was since
   realloced (GHSA-8gv8-3gxc-4vhv). Only trust it if it points into the
   current array; this does not dereference the pointer. */
static int
ref_obj_valid (const Dwg_Data *restrict dwg, const Dwg_Object *obj)
{
  const uintptr_t p = (uintptr_t)obj;
  const uintptr_t lo = (uintptr_t)dwg->object;
  return obj && dwg->object && p >= lo
         && p < lo + (size_t)dwg->num_objects * sizeof (Dwg_Object)
         && (p - lo) % sizeof (Dwg_Object) == 0;
}

/**
 * Find an object given its handle
 */
EXPORT Dwg_Object *
dwg_ref_object (Dwg_Data *restrict dwg, Dwg_Object_Ref *restrict ref)
{
  if (!ref)
    return NULL;
  // 2: only new refs have no obj yet, the cached ones are valid
  if (dwg->dirty_refs == 1)
    dwg_resolve_objectrefs_silent (dwg);
  if (ref_obj_valid (dwg, ref->obj) && dwg->dirty_refs != 1)
    {
      if (ref->obj->handle.value
          == ref->absolute_ref) // not a wrong sort_ents import
        return ref->obj;
      else
        {
          LOG_WARN ("Wrong ref_object: " FORMAT_HV " != " FORMAT_RLLx,
                    ref->obj->handle.value, ref->absolute_ref);
          ref->obj = NULL;
          // dwg_resolve_objectrefs_silent (dwg);
        }
    }
  // if (dwg->header.from_version < R_12 && !ref->absolute_ref)
  //   { // resolve r11_idx to absolute_ref, looking up in the table entries
  //     LOG_WARN ("Cannot resolve r11_idx %u", ref->r11_idx);
  //   }
  //  Without obj we don't get an absolute_ref from relative OFFSETOBJHANDLE
  //  handle types.
  if ((ref->handleref.code < 6 && dwg_resolve_handleref (ref, NULL))
      || ref->absolute_ref)
    {
      Dwg_Object *obj = dwg_resolve_handle (dwg, ref->absolute_ref);
      if (dwg->dirty_refs != 1 && obj)
        ref->obj = obj;
      return obj;
    }
  else
    return NULL;
}

/**
 * Find an object given its handle and relative base object.
 * OFFSETOBJHANDLE, handleref.code > 6.
 */
EXPORT Dwg_Object *
dwg_ref_object_relative (Dwg_Data *restrict dwg, Dwg_Object_Ref *restrict ref,
                         const Dwg_Object *restrict obj)
{
  if (ref_obj_valid (dwg, ref->obj) && dwg->dirty_refs != 1)
    return ref->obj;
  if (dwg_resolve_handleref (ref, obj))
    {
      Dwg_Object *o = dwg_resolve_handle (dwg, ref->absolute_ref);
      if (dwg->dirty_refs != 1 && o)
        ref->obj = o;
      return o;
    }
  else
    return NULL;
}

/**
 * Find a pointer to an object given its absolute id (handle).
 * TODO: Check and update each handleref obj cache.
 * Note that absref 0 is illegal here, I think.
 */
EXPORT Dwg_Object *
dwg_resolve_handle (const Dwg_Data *dwg, const BITCODE_RLL absref)
{
  uint64_t i;
  if (!absref) // illegal usage
    return NULL;
  loglevel = dwg->opts & DWG_OPTS_LOGLEVEL;
  i = hash_get (dwg->object_map, absref);
  if (i != HASH_NOT_FOUND)
    LOG_HANDLE ("[object_map{" FORMAT_HV "} => " FORMAT_BLL "] ", absref, i);
  if (i == HASH_NOT_FOUND
      || (BITCODE_BL)i >= dwg->num_objects) // the latter being an invalid
                                            // handle (read from DWG)
    {
      // ignore warning on invalid handles. These are warned earlier already
      if (absref && dwg->header_vars.HANDSEED
          && absref < dwg->header_vars.HANDSEED->absolute_ref)
        {
          LOG_WARN ("Object handle not found " FORMAT_BLL "/" FORMAT_RLL
                    " in " FORMAT_BL " objects of max " FORMAT_RLL " handles",
                    absref, absref, dwg->num_objects,
                    dwg->header_vars.HANDSEED->absolute_ref);
        }
      else
        {
          LOG_WARN ("Object handle not found " FORMAT_BLL "/" FORMAT_RLL,
                    absref, absref);
        }
      return NULL;
    }
  LOG_INSANE ("[resolve " FORMAT_HV " => " FORMAT_BLL "] ", absref, i);
  return &dwg->object[i]; // allow value 0
}

/**
 * Silent variant of dwg_resolve_handle
 */
EXPORT Dwg_Object *
dwg_resolve_handle_silent (const Dwg_Data *dwg, const BITCODE_RLL absref)
{
  uint64_t i;
  if (!absref) // illegal usage
    return NULL;
  i = hash_get (dwg->object_map, absref);
  if (i == HASH_NOT_FOUND
      || (BITCODE_BL)i >= dwg->num_objects) // the latter being an invalid
                                            // handle (read from DWG)
    return NULL;
  return &dwg->object[i]; // allow value 0
}

EXPORT Dwg_Object *
dwg_ref_object_silent (Dwg_Data *restrict dwg, Dwg_Object_Ref *restrict ref)
{
  if (!ref)
    return NULL;
  if (dwg->dirty_refs == 1)
    dwg_resolve_objectrefs_silent (dwg);
  if (dwg->dirty_refs != 1 && ref_obj_valid (dwg, ref->obj))
    return ref->obj;
  if ((ref->handleref.code < 6
       && dwg_resolve_handleref ((Dwg_Object_Ref *)ref, NULL))
      || ref->absolute_ref)
    {
      Dwg_Object *obj = dwg_resolve_handle_silent (dwg, ref->absolute_ref);
      if (obj)
        ref->obj = obj;
      return obj;
    }
  else
    return NULL;
}

/* set ref->absolute_ref from obj, for a subsequent dwg_resolve_handle() */
EXPORT int
dwg_resolve_handleref (Dwg_Object_Ref *restrict ref,
                       const Dwg_Object *restrict obj)
{
  /*
   * With TYPEDOBJHANDLE 2-5 the code indicates the type of ownership:
   *   2 Soft owner
   *   3 Hard owner
   *   4 Soft pointer
   *   5 Hard pointer
   * With OFFSETOBJHANDLE >5 the code 4 handle is stored as an offset from some
   * other handle.
   */
  switch (ref->handleref.code)
    {
    // implicit code: 4
    case 6:
      ref->absolute_ref = (obj->handle.value + 1);
      break;
    case 8:
      ref->absolute_ref = (obj->handle.value - 1);
      break;
    case 10:
      ref->absolute_ref = (obj->handle.value + ref->handleref.value);
      break;
    case 12:
      ref->absolute_ref = (obj->handle.value - ref->handleref.value);
      break;
    case 2:
    case 3:
    case 4:
    case 5:
      ref->absolute_ref = ref->handleref.value;
      break;
    case 0: // ignore?
      ref->absolute_ref = ref->handleref.value;
      break;
    default:
      ref->absolute_ref = ref->handleref.value;
      if (!loglevel && obj && obj->parent)
        loglevel = obj->parent->opts & DWG_OPTS_LOGLEVEL;
      LOG_WARN ("Invalid handle pointer code %d", ref->handleref.code);
      return 0;
    }
  return 1;
}

/** Returns the block_control for the DWG,
    containing the list of all blocks headers.
*/
EXPORT Dwg_Object_BLOCK_CONTROL *
dwg_block_control (Dwg_Data *dwg)
{
  if (!dwg->block_control.parent)
    {
      Dwg_Object *obj;
      Dwg_Object_Ref *ctrl = dwg->header_vars.BLOCK_CONTROL_OBJECT;
      if (!ctrl)
        dwg->header_vars.BLOCK_CONTROL_OBJECT = ctrl
            = dwg_find_table_control (dwg, "BLOCK_CONTROL");
      if (!ctrl || !(obj = dwg_ref_object (dwg, ctrl))
          || obj->fixedtype != DWG_TYPE_BLOCK_CONTROL)
        {
          LOG_ERROR (
              "dwg.block_control and HEADER.BLOCK_CONTROL_OBJECT missing");
          return NULL;
        }
      else
        {
          dwg->block_control = *obj->tio.object->tio.BLOCK_CONTROL;
        }
    }
  return &(dwg->block_control);
}

/* Replace the model space in the header. An unresolved decoded one, like the
   NULL handle, is not shared: it belongs to the header, which frees it. */
static void
header_set_model_space (Dwg_Data *restrict dwg, Dwg_Object_Ref *restrict ref)
{
  Dwg_Object_Ref *old = dwg->header_vars.BLOCK_RECORD_MSPACE;
  if (old && old != ref && !old->handleref.is_global)
    free (old);
  dwg->header_vars.BLOCK_RECORD_MSPACE = ref;
}

/* With dirty_refs 2 the cached ref->obj are valid, only new refs lack it:
   resolve just this ref, not all. */
static void
ref_resolve_new (Dwg_Data *restrict dwg, Dwg_Object_Ref *restrict ref)
{
  if (dwg->dirty_refs == 2 && ref && !ref->obj && ref->absolute_ref)
    ref->obj = dwg_resolve_handle_silent (dwg, ref->absolute_ref);
}

/** Returns the model space block object for the DWG.
    On r2010 and r2013 it could be different to the canonical
    dwg->block_control.model_space.
*/
EXPORT Dwg_Object_Ref *
dwg_model_space_ref (Dwg_Data *dwg)
{
  Dwg_Object *obj;
  Dwg_Object_BLOCK_CONTROL *block_control;
  if (dwg->dirty_refs == 1)
    dwg_resolve_objectrefs_silent (dwg);
  ref_resolve_new (dwg, dwg->header_vars.BLOCK_RECORD_MSPACE);
  ref_resolve_new (dwg, dwg->block_control.model_space);
  if (dwg->header_vars.BLOCK_RECORD_MSPACE && dwg->dirty_refs != 1
      && dwg->header_vars.BLOCK_RECORD_MSPACE->obj)
    return dwg->header_vars.BLOCK_RECORD_MSPACE;
  if (dwg->block_control.model_space && dwg->dirty_refs != 1
      && dwg->block_control.model_space->obj)
    {
      header_set_model_space (dwg, dwg->block_control.model_space);
      return dwg->block_control.model_space;
    }
  block_control = dwg_block_control (dwg);
  if (block_control)
    ref_resolve_new (dwg, block_control->model_space);
  if (block_control && block_control->model_space && dwg->dirty_refs != 1
      && block_control->model_space->obj)
    {
      dwg->block_control.model_space = block_control->model_space;
      header_set_model_space (dwg, block_control->model_space);
      return block_control->model_space;
    }
  // An import may have no *Model_Space name, e.g. the r14 example has it
  // renamed to *U. Look for the standard handle then.
  if ((dwg->header.version >= R_13b1 || dwg->header.from_version >= R_13b1)
      && dwg->object_map)
    {
      Dwg_Object *o = dwg_resolve_handle (dwg, 0x1F);
      if (o && o->fixedtype == DWG_TYPE_BLOCK_HEADER)
        {
          header_set_model_space (
              dwg, dwg_add_handleref (dwg, 5, o->handle.value, o));
          dwg->header_vars.BLOCK_RECORD_MSPACE->obj = o;
          return dwg->header_vars.BLOCK_RECORD_MSPACE;
        }
    }
  obj = dwg_get_first_object (dwg, DWG_TYPE_BLOCK_CONTROL);
  if (!obj)
    return NULL;
  block_control = obj->tio.object->tio.BLOCK_CONTROL;
  if (block_control)
    ref_resolve_new (dwg, block_control->model_space);
  if (block_control && block_control->model_space && dwg->dirty_refs != 1
      && block_control->model_space->obj)
    {
      dwg->block_control.model_space = block_control->model_space;
      header_set_model_space (dwg, block_control->model_space);
      return block_control->model_space;
    }
  return NULL;
}

/** Returns the paper space block object for the DWG.
 */
EXPORT Dwg_Object_Ref *
dwg_paper_space_ref (Dwg_Data *dwg)
{
  Dwg_Object_Ref *ps;
  const Dwg_Object_Ref *ctrl;
  if (dwg->dirty_refs == 1)
    dwg_resolve_objectrefs_silent (dwg);
  if (dwg->dirty_refs == 1)
    return NULL;
  // The *Paper_Space record is the one of the BLOCK_CONTROL. $PSPACE may
  // name another layout block record (GH #1681).
  ps = dwg->block_control.paper_space;
  ref_resolve_new (dwg, dwg->header_vars.BLOCK_CONTROL_OBJECT);
  ctrl = dwg->header_vars.BLOCK_CONTROL_OBJECT;
  if (ctrl && ctrl->obj && ctrl->obj->fixedtype == DWG_TYPE_BLOCK_CONTROL
      && ctrl->obj->tio.object && ctrl->obj->tio.object->tio.BLOCK_CONTROL)
    ps = ctrl->obj->tio.object->tio.BLOCK_CONTROL->paper_space;
  ref_resolve_new (dwg, ps);
  ref_resolve_new (dwg, dwg->header_vars.BLOCK_RECORD_PSPACE);
  if (ps && ps->obj && ps->obj->fixedtype == DWG_TYPE_BLOCK_HEADER)
    return ps;
  return dwg->header_vars.BLOCK_RECORD_PSPACE
                 && dwg->header_vars.BLOCK_RECORD_PSPACE->obj
             ? dwg->header_vars.BLOCK_RECORD_PSPACE
             : NULL;
}

/** Returns the model space block object for the DWG.
 */
EXPORT Dwg_Object *
dwg_model_space_object (Dwg_Data *dwg)
{
  Dwg_Object *obj;
  Dwg_Object_Ref *msref = dwg_model_space_ref (dwg);
  Dwg_Object_BLOCK_CONTROL *ctrl;

  if (msref && (obj = dwg_ref_object (dwg, msref))
      && obj->fixedtype == DWG_TYPE_BLOCK_HEADER)
    return obj;
  ctrl = dwg_block_control (dwg);
  msref = ctrl ? ctrl->model_space : NULL;
  if (msref && (obj = dwg_ref_object (dwg, msref))
      && obj->fixedtype == DWG_TYPE_BLOCK_HEADER)
    {
      if (!dwg->header_vars.BLOCK_RECORD_MSPACE)
        dwg->header_vars.BLOCK_RECORD_MSPACE = msref;
      return obj;
    }
  msref = dwg->header_vars.BLOCK_RECORD_MSPACE;
  if (msref && (obj = dwg_ref_object (dwg, msref))
      && obj->fixedtype == DWG_TYPE_BLOCK_HEADER)
    {
      if (ctrl)
        ctrl->model_space = msref;
      return obj;
    }
  if (!dwg->object_map) // for dwg_add_Document()
    dwg->object_map = hash_new (100);
  // TODO <= r11
  obj = dwg_resolve_handle (dwg, dwg->header.version >= R_2000 ? 0x1F : 0x17);
  if (obj && obj->fixedtype == DWG_TYPE_BLOCK_HEADER)
    return obj;
  obj = dwg_find_first_type (dwg, DWG_TYPE_BLOCK_HEADER);
  if (obj && obj->fixedtype == DWG_TYPE_BLOCK_HEADER)
    return obj;
  else
    return NULL;
}

/** Returns the paper space block object for the DWG.
 */
EXPORT Dwg_Object *
dwg_paper_space_object (Dwg_Data *dwg)
{
  Dwg_Object *obj;
  Dwg_Object_Ref *psref = dwg_paper_space_ref (dwg);
  Dwg_Object_BLOCK_CONTROL *ctrl;

  if (psref && (obj = dwg_ref_object (dwg, psref))
      && obj->fixedtype == DWG_TYPE_BLOCK_HEADER)
    return obj;
  ctrl = dwg_block_control (dwg);
  psref = ctrl ? ctrl->paper_space : NULL;
  if (psref && (obj = dwg_ref_object (dwg, psref))
      && obj->fixedtype == DWG_TYPE_BLOCK_HEADER)
    {
      if (!dwg->header_vars.BLOCK_RECORD_PSPACE)
        dwg->header_vars.BLOCK_RECORD_PSPACE = psref;
      return obj;
    }
  psref = dwg->header_vars.BLOCK_RECORD_PSPACE;
  if (psref && (obj = dwg_ref_object (dwg, psref))
      && obj->fixedtype == DWG_TYPE_BLOCK_HEADER)
    {
      if (ctrl)
        ctrl->paper_space = psref;
      return obj;
    }
  else
    return NULL;
}

/* The BLOCK_HEADER struct of hdr, or NULL if hdr is not a complete one. A
   BLOCK_HEADER reconstructed from JSON or DXF may lack its parent or its
   object data, or may not be a BLOCK_HEADER at all. All walkers below
   dereference these (GHSA-vj62-wp5x-vw7v). */
static Dwg_Object_BLOCK_HEADER *
owned_block_header (const Dwg_Object *hdr)
{
  if (!hdr || !hdr->parent || !hdr->tio.object
      || hdr->fixedtype != DWG_TYPE_BLOCK_HEADER)
    return NULL;
  return hdr->tio.object->tio.BLOCK_HEADER;
}

/** Returns the first entity owned by the block hdr, or NULL.
 */
EXPORT Dwg_Object *
get_first_owned_entity (const Dwg_Object *hdr)
{
  Dwg_Version_Type version;
  Dwg_Object_BLOCK_HEADER *_hdr = owned_block_header (hdr);
  if (!_hdr)
    {
      LOG_ERROR ("Invalid BLOCK_HEADER");
      return NULL;
    }
  version = hdr->parent->header.version;

  if (R_13b1 <= version && version <= R_2000)
    {
      Dwg_Data *dwg = hdr->parent;
      if (dwg->dirty_refs)
        dwg_resolve_objectrefs_silent (dwg);
      _hdr->__iterator = 0; /* reset step counter for cycle detection */
      /* With r2000 we rather follow the next_entity chain. An r2004+ source
         has no first_entity: fall through to the entities[] list. */
      if (_hdr->first_entity && _hdr->first_entity->obj)
        return _hdr->first_entity->obj;
    }
  if (version >= R_2004 || version < R_13b1
      || (R_13b1 <= version && version <= R_2000))
    {
      Dwg_Data *dwg = hdr->parent;
      Dwg_Object_Ref *ref;
      Dwg_Object *obj;
      _hdr->__iterator = 0;
      // skip entries that do not resolve: one dangling reference must not
      // make the layout look empty from the start.
      while (_hdr->entities && _hdr->__iterator < _hdr->num_owned)
        {
          ref = _hdr->entities[_hdr->__iterator];
          obj = ref ? dwg_ref_object (dwg, ref) : NULL;
          if (obj)
            {
              if (version < R_13b1 && obj->fixedtype == DWG_TYPE_JUMP)
                return dwg_resolve_jump (obj);
              else
                return obj;
            }
          LOG_WARN ("BLOCK_HEADER " FORMAT_HV " entities[%lu] does not"
                    " resolve, skipping\n",
                    hdr->handle.value, (unsigned long)_hdr->__iterator);
          _hdr->__iterator++;
        }
      return NULL;
    }

  // TODO: preR13 block table
  LOG_ERROR ("Unsupported version %s\n", dwg_version_type (version));
  return NULL;
}

/** Returns the next entity owned by mspace or pspace or NULL.
 */
EXPORT Dwg_Object *
dwg_next_entity (const Dwg_Object *restrict obj)
{
  Dwg_Object_Ref *restrict next;

  if (obj == NULL || obj->parent == NULL
      || obj->supertype != DWG_SUPERTYPE_ENTITY)
    return NULL;
  if (obj->parent->header.version < R_2004
      && obj->parent->header.version > R_12)
    {
      if (!obj->tio.entity) // decoding error
        goto next_obj;
      next = obj->tio.entity->next_entity;
      if (next && next->absolute_ref)
        {
          Dwg_Object *next_obj = dwg_ref_object_silent (obj->parent, next);
          return (next_obj == NULL || obj == next_obj
                  || next_obj->supertype != DWG_SUPERTYPE_ENTITY)
                     ? NULL
                     : next_obj;
        }
      else
        goto next_obj;
    }
  else
    {
    next_obj:
      obj = dwg_next_object (obj);
      while (obj && obj->supertype != DWG_SUPERTYPE_ENTITY)
        {
          obj = dwg_next_object (obj);
        }
      return (Dwg_Object *)obj;
    }
}

/** Strip MTEXT format codes to plain text.
 *  Used when downconverting an R2018+ multi-line ATTRIB/ATTDEF (whose text
 *  is in mtext.text) to an older version that only carries a single-line
 *  text_value/default_value, and for the TEXT lines of a MTEXT in pre-R13.
 *  \P (paragraph), \N (column) and \~ become a space; { } nesting and the
 *  format codes are dropped, with their arguments until the ; the stacked
 *  text of \S is kept; \\U+/\\c/\\u unicode specs are dropped;
 *  ~ (non-breaking space) becomes a space.
 *  Returns a newly allocated NUL-terminated string (caller frees), or NULL
 *  on OOM. An empty/NULL input yields a (possibly empty) string.
 */
EXPORT char *
dwg_strip_mtext (const char *restrict mtext)
{
  char *out;
  size_t len, o, i;

  if (!mtext)
    return NULL;
  len = strlen (mtext);
  out = (char *)malloc (len + 1);
  if (!out)
    return NULL;
  o = 0;
  i = 0;
  while (i < len)
    {
      char c = mtext[i];
      if (c == '{' || c == '}')
        {
          i++;
        }
      else if (c == '~') // non-breaking space
        {
          out[o++] = ' ';
          i++;
        }
      else if (c == '\\')
        {
          i++;
          if (i >= len)
            break;
          if (mtext[i] == '\\') // \\ literal, \\U+xxxx, \\c/\\u NNNN
            {
              i++;
              if (i < len
                  && (mtext[i] == 'U' || mtext[i] == 'u' || mtext[i] == 'c'))
                {
                  if (mtext[i] == 'U' && i + 1 < len && mtext[i + 1] == '+')
                    i += 2;
                  else
                    i++;
                  while (i < len && isxdigit ((unsigned char)mtext[i]))
                    i++;
                }
            }
          else if (mtext[i] == 'P' || mtext[i] == 'N' || mtext[i] == '~')
            {
              out[o++] = ' ';
              i++;
            }
          else if (mtext[i] == 'c' && i + 1 < len && mtext[i + 1] == 'h')
            { // \char NN; / \char 0xNN;
              i += 2;
              while (i < len && mtext[i] == ' ')
                i++;
              if (i + 1 < len && mtext[i] == '0' && mtext[i + 1] == 'x')
                i += 2;
              while (i < len && isxdigit ((unsigned char)mtext[i]))
                i++;
              if (i < len && mtext[i] == ';')
                i++;
            }
          else if (mtext[i] == 'S') // stacked text
            {
              i++;
              while (i < len && mtext[i] != ';')
                out[o++] = mtext[i++];
              if (i < len)
                i++;
            }
          else if (strchr ("ACcFfHpQTW", mtext[i]))
            { // format code with arguments until the ;
              i++;
              while (i < len && mtext[i] != ';')
                i++;
              if (i < len)
                i++;
            }
          else if (mtext[i] == '{' || mtext[i] == '}') // literal brace
            out[o++] = mtext[i++];
          else // \L, \O, \K, \X, ... format code without arguments
            i++;
        }
      else
        {
          out[o++] = c;
          i++;
        }
    }
  out[o] = '\0';
  return out;
}

/** Returns the next entity owned by the block hdr, or NULL.
 *  Not subentities: ATTRIB, VERTEX.
 */
EXPORT Dwg_Object *
get_next_owned_entity (const Dwg_Object *restrict hdr,
                       const Dwg_Object *restrict current)
{
  Dwg_Data *dwg;
  Dwg_Version_Type version;
  Dwg_Object_BLOCK_HEADER *_hdr = owned_block_header (hdr);
  if (!_hdr)
    {
      LOG_ERROR ("Invalid BLOCK_HEADER");
      return NULL;
    }
  dwg = hdr->parent;
  version = dwg->header.version;

  if (R_13b1 <= version && version <= R_2000)
    {
      Dwg_Object *obj;
      BITCODE_BL max_steps, steps = 0;
      if (_hdr->last_entity == NULL || current == _hdr->last_entity->obj)
        return NULL;
      /* Cycle detection: __iterator was reset in get_first_owned_entity */
      _hdr->__iterator++;
      max_steps = _hdr->num_owned ? _hdr->num_owned : hdr->parent->num_objects;
      if (_hdr->__iterator > max_steps)
        {
          LOG_WARN ("Cycle in entity link chain for BLOCK_HEADER " FORMAT_HV
                    "\n",
                    hdr->handle.value);
          return NULL;
        }
      obj = dwg_next_entity (current);
      while (obj
             && (obj->fixedtype == DWG_TYPE_ATTDEF
                 || obj->fixedtype == DWG_TYPE_ATTRIB
                 || obj->fixedtype == DWG_TYPE_VERTEX_2D
                 || obj->fixedtype == DWG_TYPE_VERTEX_3D
                 || obj->fixedtype == DWG_TYPE_VERTEX_MESH
                 || obj->fixedtype == DWG_TYPE_VERTEX_PFACE
                 || obj->fixedtype == DWG_TYPE_VERTEX_PFACE_FACE))
        {
          /* A VERTEX/ATTRIB cycle via the array fallback is not counted by
             __iterator: bound the skip loop by the number of objects. */
          if (++steps > dwg->num_objects)
            {
              LOG_WARN (
                  "Cycle in entity link chain for BLOCK_HEADER " FORMAT_HV
                  "\n",
                  hdr->handle.value);
              return NULL;
            }
          if (obj
              == _hdr->last_entity->obj) // stop before skipping last_entity
            return obj;
          obj = dwg_next_entity (obj);
          // this may happen with r2000 attribs. But the vertices are owned by
          // their POLYLINE, not by the block, and are skipped anyway.
          if (obj && obj->tio.entity != NULL
              && (obj->fixedtype == DWG_TYPE_ATTRIB
                  || !is_attrib_vertex (obj->fixedtype))
              && obj->tio.entity->ownerhandle != NULL
              && obj->tio.entity->ownerhandle->absolute_ref
                     != hdr->handle.value)
            obj = NULL;
          if (obj == _hdr->last_entity->obj) // early exit
            return obj;
        }
      return obj;
    }
  else if (version >= R_2004 || version < R_13b1)
    {
      Dwg_Object *obj;
      Dwg_Object_Ref *ref;
      _hdr->__iterator++;
      // skip entries that do not resolve: one dangling reference must not
      // end the whole layout. < (not ==) so an iterator bumped past the
      // count cannot walk off the end of entities[].
      while (_hdr->entities && _hdr->__iterator < _hdr->num_owned)
        {
          ref = _hdr->entities[_hdr->__iterator];
          obj = ref ? dwg_ref_object (dwg, ref) : NULL;
          if (obj)
            {
              if (version < R_13b1 && obj->fixedtype == DWG_TYPE_JUMP)
                return dwg_resolve_jump (obj);
              else
                return obj;
            }
          LOG_WARN ("BLOCK_HEADER " FORMAT_HV " entities[%lu] does not"
                    " resolve, skipping\n",
                    hdr->handle.value, (unsigned long)_hdr->__iterator);
          _hdr->__iterator++;
        }
      return NULL;
    }

  LOG_ERROR ("Unsupported version %s\n", dwg_version_type (version));
  return NULL;
}

/** Returns the first subentity owned by the insert or polyline.
 */
EXPORT Dwg_Object *
get_first_owned_subentity (const Dwg_Object *owner)
{
  Dwg_Data *dwg;
  Dwg_Version_Type version;
  unsigned int type;

  // Only an entity has subentities and the __iterator field. An owned
  // entity list may resolve to a non-entity, e.g. through a duplicate
  // handle in a DXF: its tio.object is much smaller than an entity.
  if (!owner || !owner->parent || !owner->tio.entity
      || owner->supertype != DWG_SUPERTYPE_ENTITY)
    return NULL;
  dwg = owner->parent;
  version = dwg->header.version;
  type = owner->fixedtype;
  // restart the r2004+ index walk of get_next_owned_subentity
  owner->tio.entity->__iterator = 0;
  if (type == DWG_TYPE_INSERT || type == DWG_TYPE_ACIDBLOCKREFERENCE)
    {
      Dwg_Entity_INSERT *_obj = owner->tio.entity->tio.INSERT;
      if (version >= R_13b1 && version <= R_2000)
        return _obj->first_attrib ? _obj->first_attrib->obj : NULL;
      else
        return _obj->attribs && _obj->num_owned && _obj->attribs[0]
                   ? dwg_ref_object (dwg, _obj->attribs[0])
                   : NULL;
    }
  else if (type == DWG_TYPE_MINSERT)
    {
      Dwg_Entity_MINSERT *_obj = owner->tio.entity->tio.MINSERT;
      if (version >= R_13b1 && version <= R_2000)
        return _obj->first_attrib ? dwg_ref_object (dwg, _obj->first_attrib)
                                  : NULL;
      else
        return _obj->attribs && _obj->num_owned && _obj->attribs[0]
                   ? dwg_ref_object (dwg, _obj->attribs[0])
                   : NULL;
    }
  else if (type == DWG_TYPE_POLYLINE_2D || type == DWG_TYPE_POLYLINE_3D
           || type == DWG_TYPE_POLYLINE_PFACE
           || type == DWG_TYPE_POLYLINE_MESH)
    {
      // guaranteed structure
      Dwg_Entity_POLYLINE_2D *_obj = owner->tio.entity->tio.POLYLINE_2D;
      if (version >= R_13b1 && version <= R_2000)
        return _obj->first_vertex ? dwg_ref_object (dwg, _obj->first_vertex)
                                  : NULL;
      else
        return _obj->vertex && _obj->num_owned && _obj->vertex[0]
                   ? dwg_ref_object (dwg, _obj->vertex[0])
                   : NULL;
    }
  else
    {
      LOG_ERROR ("Wrong type %d, has no subentity", type);
    }
  return NULL;
}

/** Returns the next subentity owned by the object.
 */
EXPORT Dwg_Object *
get_next_owned_subentity (const Dwg_Object *restrict owner,
                          const Dwg_Object *restrict current)
{
  Dwg_Data *dwg;
  Dwg_Version_Type version;
  Dwg_Object_Type type;
  Dwg_Object_Entity *ent;
  Dwg_Object *obj;

  if (!owner || !current || !owner->parent || !owner->tio.entity
      || owner->supertype != DWG_SUPERTYPE_ENTITY)
    return NULL;
  dwg = owner->parent;
  version = dwg->header.version;
  type = (Dwg_Object_Type)owner->fixedtype;
  ent = owner->tio.entity;
  obj = dwg_next_object (current);

  if (type == DWG_TYPE_INSERT || type == DWG_TYPE_ACIDBLOCKREFERENCE)
    {
      Dwg_Entity_INSERT *_obj = owner->tio.entity->tio.INSERT;
      if (version >= R_13b1 && version <= R_2000)
        return (_obj->last_attrib && current != _obj->last_attrib->obj && obj
                && obj->fixedtype == DWG_TYPE_ATTRIB)
                   ? obj
                   : NULL;
      else
        {
          ent->__iterator++;
          if (ent->__iterator >= _obj->num_owned)
            {
              ent->__iterator = 0;
              return NULL;
            }
          else
            return _obj->attribs
                       ? dwg_ref_object (dwg, _obj->attribs[ent->__iterator])
                       : NULL;
        }
    }
  else if (type == DWG_TYPE_MINSERT)
    {
      Dwg_Entity_MINSERT *_obj = owner->tio.entity->tio.MINSERT;
      if (version >= R_13b1 && version <= R_2000)
        return (_obj->last_attrib && current != _obj->last_attrib->obj && obj
                && obj->fixedtype == DWG_TYPE_ATTRIB)
                   ? obj
                   : NULL;
      else
        {
          ent->__iterator++;
          if (ent->__iterator >= _obj->num_owned)
            {
              ent->__iterator = 0;
              return NULL;
            }
          else
            return _obj->attribs
                       ? dwg_ref_object (dwg, _obj->attribs[ent->__iterator])
                       : NULL;
        }
    }
  else if (type == DWG_TYPE_POLYLINE_2D || type == DWG_TYPE_POLYLINE_3D
           || type == DWG_TYPE_POLYLINE_PFACE
           || type == DWG_TYPE_POLYLINE_MESH)
    {
      // guaranteed structure
      Dwg_Entity_POLYLINE_2D *_obj = owner->tio.entity->tio.POLYLINE_2D;
      if (version >= R_13b1 && version <= R_2000)
        return (_obj->last_vertex && current != _obj->last_vertex->obj) ? obj
                                                                        : NULL;
      else
        {
          ent->__iterator++;
          if (ent->__iterator >= _obj->num_owned)
            {
              ent->__iterator = 0;
              return NULL;
            }
          else
            return _obj->vertex
                       ? dwg_ref_object (dwg, _obj->vertex[ent->__iterator])
                       : NULL;
        }
    }
  else
    {
      LOG_ERROR ("Wrong type %d, has no subentity", type);
    }
  return NULL;
}

/** Returns the BLOCK entity owned by the block hdr.
 *  Only NULL on illegal hdr argument or dwg version.
 */
EXPORT Dwg_Object *
get_first_owned_block (const Dwg_Object *hdr)
{
  Dwg_Data *dwg;
  Dwg_Version_Type version;
  const Dwg_Object_BLOCK_HEADER *restrict _hdr = owned_block_header (hdr);
  if (!_hdr)
    {
      LOG_ERROR ("Invalid BLOCK_HEADER");
      return NULL;
    }
  dwg = hdr->parent;
  version = dwg->header.version;

  if (_hdr->block_entity)
    return dwg_ref_object (dwg, _hdr->block_entity);
  else
    {
      Dwg_Object *obj = (Dwg_Object *)hdr;
      while (obj && obj->fixedtype != DWG_TYPE_BLOCK)
        obj = dwg_next_object (obj);
      return obj;
    }
  LOG_ERROR ("Unsupported version %s\n", dwg_version_type (version));
  return NULL;
}

/** Returns the next block object after current owned by the block hdr, or
 *  NULL.
 */
EXPORT Dwg_Object *
get_next_owned_block (const Dwg_Object *restrict hdr,
                      const Dwg_Object *restrict current)
{
  Dwg_Data *dwg;
  Dwg_Version_Type version;
  const Dwg_Object_BLOCK_HEADER *restrict _hdr = owned_block_header (hdr);
  if (!_hdr || !current)
    {
      LOG_ERROR ("Invalid BLOCK_HEADER");
      return NULL;
    }
  dwg = hdr->parent;
  version = dwg->header.version;

  if (1 || version >= R_13b1)
    {
      if (!_hdr->endblk_entity
          || current->handle.value >= _hdr->endblk_entity->absolute_ref)
        return NULL;
      return dwg_next_object (current);
    }

  LOG_ERROR ("Unsupported version %s\n", dwg_version_type (version));
  return NULL;
}

/** Returns the next block object until last_entity
 *  after current owned by the block hdr, or NULL.
 */
EXPORT Dwg_Object *
get_next_owned_block_entity (const Dwg_Object *restrict hdr,
                             const Dwg_Object *restrict current)
{
  Dwg_Data *dwg;
  Dwg_Version_Type version;
  Dwg_Object_BLOCK_HEADER *restrict _hdr;

  _hdr = owned_block_header (hdr);
  if (!_hdr || !current)
    {
      LOG_ERROR ("Invalid BLOCK_HEADER");
      return NULL;
    }
  dwg = hdr->parent;
  version = dwg->header.version;

  if (R_13b1 <= version && version <= R_2000 && _hdr->first_entity
      && _hdr->first_entity->obj)
    {
      Dwg_Object *obj;
      BITCODE_BL max_steps;
      /* With r2000 we rather follow the next_entity chain. It may jump around
       * the linked list. */
      if (!_hdr->last_entity || current == _hdr->last_entity->obj)
        return NULL;
      /* Cycle detection: __iterator was reset in get_first_owned_entity */
      _hdr->__iterator++;
      max_steps = _hdr->num_owned ? _hdr->num_owned : dwg->num_objects;
      if (_hdr->__iterator > max_steps)
        {
          LOG_WARN ("Cycle in entity link chain for BLOCK_HEADER " FORMAT_HV
                    "\n",
                    hdr->handle.value);
          return NULL;
        }
      obj = dwg_next_entity (current);
      /* The chain continues through the sub-entities of a POLYLINE or
         INSERT, which are owned by it and written by it. Skip them, and only
         then check the owner. */
      for (BITCODE_BL steps = 0; obj && obj->supertype == DWG_SUPERTYPE_ENTITY
                                 && (is_attrib_vertex (obj->fixedtype)
                                     || obj->fixedtype == DWG_TYPE_SEQEND);
           steps++)
        {
          if (_hdr->last_entity->obj == obj || steps > dwg->num_objects)
            return NULL;
          obj = dwg_next_entity (obj);
        }
      /* Detect cycle: if the next entity's ownerhandle points to a different
         block, the next_entity chain has crossed a block boundary. */
      if (obj && obj->tio.entity && obj->tio.entity->ownerhandle
          && obj->tio.entity->ownerhandle->absolute_ref != hdr->handle.value)
        return NULL;
      return obj;
    }
  if (version > R_2000 || version < R_13b1
      || (R_13b1 <= version && version <= R_2000))
    {
      Dwg_Object *obj;
      Dwg_Object_Ref *ref;
      _hdr->__iterator++;
      // skip entries that do not resolve: one dangling reference must not
      // end the whole layout. < (not ==) so an iterator bumped past the
      // count cannot walk off the end of entities[].
      while (_hdr->entities && _hdr->__iterator < _hdr->num_owned)
        {
          ref = _hdr->entities[_hdr->__iterator];
          obj = ref ? dwg_ref_object (dwg, ref) : NULL;
          if (obj)
            {
              if (version < R_13b1 && obj->fixedtype == DWG_TYPE_JUMP)
                return dwg_resolve_jump (obj);
              else
                return obj;
            }
          LOG_WARN ("BLOCK_HEADER " FORMAT_HV " entities[%lu] does not"
                    " resolve, skipping\n",
                    hdr->handle.value, (unsigned long)_hdr->__iterator);
          _hdr->__iterator++;
        }
      return NULL;
    }

  LOG_ERROR ("Unsupported version %s\n", dwg_version_type (version));
  return NULL;
}

/** Returns the last ENDBLK entity owned by the block hdr.
 *  Only NULL on illegal hdr argument or dwg version.
 */
EXPORT Dwg_Object *
get_last_owned_block (const Dwg_Object *restrict hdr)
{
  Dwg_Data *dwg;
  Dwg_Object_BLOCK_HEADER *restrict _hdr = owned_block_header (hdr);
  Dwg_Version_Type version;
  if (!_hdr)
    {
      LOG_ERROR ("Invalid BLOCK_HEADER");
      return NULL;
    }
  dwg = hdr->parent;
  version = dwg->header.version;

  if (1 || version >= R_13b1)
    {
      // not the cached obj: dwg->object might have been moved since
      Dwg_Object *endblk = _hdr->endblk_entity && _hdr->endblk_entity->obj
                               ? dwg_ref_object (dwg, _hdr->endblk_entity)
                               : NULL;
      if (endblk)
        return endblk;
      else
        {
          Dwg_Object *obj = (Dwg_Object *)hdr;
          while (obj && obj->fixedtype != DWG_TYPE_ENDBLK)
            obj = dwg_next_object (obj);
          if (obj && obj->fixedtype == DWG_TYPE_ENDBLK)
            {
              if (!_hdr->endblk_entity)
                {
                  // registered, so that it is resolved again when the
                  // objects are moved
                  _hdr->endblk_entity
                      = dwg_add_handleref (dwg, 3, obj->handle.value, NULL);
                  if (_hdr->endblk_entity)
                    _hdr->endblk_entity->obj = obj;
                }
              else if (!_hdr->endblk_entity->obj)
                _hdr->endblk_entity->obj = obj;
            }
          return obj;
        }
    }

  LOG_ERROR ("Unsupported version %s\n", dwg_version_type (version));
  return NULL;
}

EXPORT Dwg_Object *
dwg_get_first_object (const Dwg_Data *dwg, const Dwg_Object_Type type)
{
  for (unsigned i = 0; i < dwg->num_objects; i++)
    {
      Dwg_Object *const obj = &dwg->object[i];
      if (obj->fixedtype == type && obj->tio.object
          && obj->tio.object->tio.APPID)
        return obj;
    }
  return NULL;
}

EXPORT Dwg_Object *
dwg_get_next_object (const Dwg_Data *dwg, const Dwg_Object_Type type,
                     const BITCODE_RL index)
{
  for (unsigned i = index; i < dwg->num_objects; i++)
    {
      Dwg_Object *const obj = &dwg->object[i];
      if (obj->fixedtype == type && obj->tio.object
          && obj->tio.object->tio.APPID)
        return obj;
    }
  return NULL;
}

EXPORT int
dwg_class_is_entity (const Dwg_Class *restrict klass)
{
  if (!klass)
    return 0;
  /* Some Express Tools drawings use 0x100 for the RTEXT entity class. */
  return klass->item_class_id == DWG_TYPE_PROXY_ENTITY
         || (klass->item_class_id == 0x100 && klass->dxfname
             && strEQc (klass->dxfname, "RTEXT"));
}

/* The font of a STYLE as a new UTF-8 string, to be freed by the caller.
   This is the font_file, e.g. "arial.ttf", or if that is empty, as with
   TrueType fonts with a non-ASCII name, the typeface from the ACAD EED, e.g.
   "SimHei". If ttf_flags is given it is set to the EED flags (pitch,
   charset, italic, bold; 0x8631 for SimHei), or 0 without EED.
   Returns NULL if there is no font at all. GH #312 */
EXPORT char *
dwg_style_font_file (const Dwg_Object_STYLE *restrict style,
                     BITCODE_RL *restrict ttf_flags)
{
  const Dwg_Object_Object *restrict parent;
  const Dwg_Data *restrict dwg;
  char *typeface = NULL;
  int in_acad = 0;

  if (ttf_flags)
    *ttf_flags = 0;
  if (!style || !(parent = style->parent) || !(dwg = parent->dwg))
    return NULL;
  for (BITCODE_BL i = 0; i < parent->num_eed; i++)
    {
      const Dwg_Eed *eed = &parent->eed[i];
      const Dwg_Eed_Data *data = eed->data;
      if (eed->size) // starts the data of an APPID
        {
          const Dwg_Object *appid
              = dwg_resolve_handle (dwg, eed->handle.value);
          in_acad = appid && appid->fixedtype == DWG_TYPE_APPID
                    && appid->tio.object && appid->tio.object->tio.APPID
                    && bit_eq_T (appid->tio.object->tio.APPID->name, "ACAD");
          if (!in_acad && typeface)
            break;
        }
      if (!in_acad || !data)
        continue;
      if (data->code == 0 && !typeface)
        {
          if (data->u.eed_0.is_tu)
            typeface = bit_TU_to_utf8 ((BITCODE_TU)data->u.eed_0_r2007.string);
          else
            {
              // bit_TV_to_utf8 may return the same string, not a copy
              typeface = bit_TV_to_utf8 (data->u.eed_0.string,
                                         data->u.eed_0.codepage);
              if (typeface == data->u.eed_0.string)
                typeface = strdup (data->u.eed_0.string);
            }
        }
      else if (data->code == 71 && ttf_flags)
        *ttf_flags = data->u.eed_71.rl;
    }

  if (!bit_empty_T (style->font_file))
    {
      char *font_file = bit_T_to_utf8 (style->font_file);
      if (font_file == style->font_file->str) // not a copy
        font_file = strdup (font_file);
      if (font_file && *font_file)
        {
          free (typeface);
          return font_file;
        }
      free (font_file);
    }
  return typeface;
}

EXPORT int
dwg_obj_is_control (const Dwg_Object *obj)
{
  const unsigned int type = obj->fixedtype;
  return (obj->supertype == DWG_SUPERTYPE_OBJECT)
         && (type == DWG_TYPE_BLOCK_CONTROL || type == DWG_TYPE_LAYER_CONTROL
             || type == DWG_TYPE_STYLE_CONTROL
             || type == DWG_TYPE_LTYPE_CONTROL || type == DWG_TYPE_VIEW_CONTROL
             || type == DWG_TYPE_UCS_CONTROL || type == DWG_TYPE_VPORT_CONTROL
             || type == DWG_TYPE_APPID_CONTROL
             || type == DWG_TYPE_DIMSTYLE_CONTROL
             || type == DWG_TYPE_VX_CONTROL);
}

EXPORT int
dwg_obj_is_table (const Dwg_Object *obj)
{
  const unsigned int type = obj->fixedtype;
  return (obj->supertype == DWG_SUPERTYPE_OBJECT)
         && (type == DWG_TYPE_BLOCK_HEADER || type == DWG_TYPE_LAYER
             || type == DWG_TYPE_STYLE || type == DWG_TYPE_LTYPE
             || type == DWG_TYPE_VIEW || type == DWG_TYPE_UCS
             || type == DWG_TYPE_VPORT || type == DWG_TYPE_APPID
             || type == DWG_TYPE_DIMSTYLE || type == DWG_TYPE_VX_TABLE_RECORD);
}

EXPORT int
dwg_obj_is_subentity (const Dwg_Object *obj)
{
  const unsigned int type = obj->fixedtype;
  return (obj->supertype == DWG_SUPERTYPE_ENTITY)
         && (type == DWG_TYPE_ATTRIB || type == DWG_TYPE_VERTEX_2D
             || type == DWG_TYPE_VERTEX_3D || type == DWG_TYPE_VERTEX_MESH
             || type == DWG_TYPE_VERTEX_PFACE
             || type == DWG_TYPE_VERTEX_PFACE_FACE);
}

EXPORT int
dwg_obj_has_subentity (const Dwg_Object *obj)
{
  const unsigned int type = obj->fixedtype;
  return (obj->supertype == DWG_SUPERTYPE_ENTITY)
         && (type == DWG_TYPE_INSERT || type == DWG_TYPE_MINSERT
             || type == DWG_TYPE_ACIDBLOCKREFERENCE
             || type == DWG_TYPE_POLYLINE_2D || type == DWG_TYPE_POLYLINE_3D
             || type == DWG_TYPE_POLYLINE_PFACE
             || type == DWG_TYPE_POLYLINE_MESH);
}

// All entities deriving from 3DSOLID/AcDbModelerGeometry
EXPORT int
dwg_obj_is_3dsolid (const Dwg_Object *obj)
{
  const Dwg_Object_Type type = obj->fixedtype;
  return (obj->supertype == DWG_SUPERTYPE_OBJECT
          && (type == DWG_TYPE_ACSH_BREP_CLASS
              || type == DWG_TYPE_ASSOCASMBODYACTIONPARAM))
         || (obj->supertype == DWG_SUPERTYPE_ENTITY
             && (type == DWG_TYPE__3DSOLID || type == DWG_TYPE_REGION
                 || type == DWG_TYPE_BODY || type == DWG_TYPE_EXTRUDEDSURFACE
                 || type == DWG_TYPE_LOFTEDSURFACE
                 || type == DWG_TYPE_NURBSURFACE
                 || type == DWG_TYPE_PLANESURFACE || type == DWG_TYPE_SURFACE
                 || type == DWG_TYPE_REVOLVEDSURFACE
                 || type == DWG_TYPE_SWEPTSURFACE));
}

/** Returns 1 if the ACIS entity (3DSOLID, REGION, BODY, surfaces) has SAB
    data (version 2), the binary ACIS stream. r2013+ keeps it in the AcDs
    section, older versions inline. Optionally returns the data and its size,
    without a copy. */
EXPORT int
dwg_obj_get_sab (const Dwg_Object *restrict obj,
                 const unsigned char **restrict data,
                 BITCODE_BL *restrict size)
{
  const Dwg_Entity__3DSOLID *sol;
  if (!obj || obj->supertype != DWG_SUPERTYPE_ENTITY || !obj->tio.entity
      || !dwg_obj_is_3dsolid (obj))
    return 0;
  sol = obj->tio.entity->tio._3DSOLID;
  if (!sol || !sol->acis_data || !sol->sab_size || sol->version < 2)
    return 0;
  if (data)
    *data = sol->acis_data;
  if (size)
    *size = sol->sab_size;
  return 1;
}

/** Sets the SAB data (version 2) of the ACIS entity, replacing any other ACIS
    data. Takes ownership of the malloc'ed data. Returns 0 on success. */
EXPORT int
dwg_obj_set_sab (Dwg_Object *restrict obj, unsigned char *restrict data,
                 const BITCODE_BL size)
{
  Dwg_Entity__3DSOLID *sol;
  if (!obj || obj->supertype != DWG_SUPERTYPE_ENTITY || !obj->tio.entity
      || !dwg_obj_is_3dsolid (obj))
    return DWG_ERR_INVALIDTYPE;
  sol = obj->tio.entity->tio._3DSOLID;
  if (!sol)
    return DWG_ERR_INVALIDTYPE;
  // the SAT v1 blocks describe the old data
  if (sol->encr_sat_data)
    {
      for (BITCODE_BL i = 0; i < sol->num_blocks; i++)
        free (sol->encr_sat_data[i]);
      free (sol->encr_sat_data);
      sol->encr_sat_data = NULL;
    }
  free (sol->block_size);
  sol->block_size = NULL;
  sol->num_blocks = 0;
  free (sol->acis_data);
  sol->acis_data = data;
  sol->sab_size = size;
  sol->version = 2;
  sol->acis_empty = 0;
  return 0;
}

EXPORT int
dwg_obj_is_acsh (const Dwg_Object *obj)
{
  const Dwg_Object_Type type = obj->fixedtype;
  return (obj->supertype == DWG_SUPERTYPE_OBJECT
          && (type == DWG_TYPE_ACSH_BOOLEAN_CLASS
              || type == DWG_TYPE_ACSH_BOX_CLASS
              || type == DWG_TYPE_ACSH_BREP_CLASS
              || type == DWG_TYPE_ACSH_CHAMFER_CLASS
              || type == DWG_TYPE_ACSH_CONE_CLASS
              || type == DWG_TYPE_ACSH_CYLINDER_CLASS
              || type == DWG_TYPE_ACSH_EXTRUSION_CLASS
              || type == DWG_TYPE_ACSH_FILLET_CLASS
              || type == DWG_TYPE_ACSH_HISTORY_CLASS
              || type == DWG_TYPE_ACSH_LOFT_CLASS
              || type == DWG_TYPE_ACSH_PYRAMID_CLASS
              || type == DWG_TYPE_ACSH_REVOLVE_CLASS
              || type == DWG_TYPE_ACSH_SPHERE_CLASS
              || type == DWG_TYPE_ACSH_SUBENT_COLOR_CLASS
              || type == DWG_TYPE_ACSH_SUBENT_MATERIAL_CLASS
              || type == DWG_TYPE_ACSH_SWEEP_CLASS
              || type == DWG_TYPE_ACSH_TORUS_CLASS
              || type == DWG_TYPE_ACSH_WEDGE_CLASS));
}

EXPORT Dwg_Section_Type
dwg_section_type (const char *restrict name)
{
  if (name == NULL)
    return SECTION_UNKNOWN; // but could also be INFO or SYSTEM_MAP
  else if (strEQc (name, "AcDb:Header"))
    return SECTION_HEADER;
  else if (strEQc (name, "AcDb:Classes"))
    return SECTION_CLASSES;
  else if (strEQc (name, "AcDb:SummaryInfo"))
    return SECTION_SUMMARYINFO;
  else if (strEQc (name, "AcDb:Preview"))
    return SECTION_PREVIEW;
  else if (strEQc (name, "AcDb:VBAProject"))
    return SECTION_VBAPROJECT;
  else if (strEQc (name, "AcDb:AppInfo"))
    return SECTION_APPINFO;
  else if (strEQc (name, "AcDb:FileDepList"))
    return SECTION_FILEDEPLIST;
  else if (strEQc (name, "AcDb:RevHistory"))
    return SECTION_REVHISTORY;
  else if (strEQc (name, "AcDb:Security"))
    return SECTION_SECURITY;
  else if (strEQc (name, "AcDb:AcDbObjects"))
    return SECTION_OBJECTS;
  else if (strEQc (name, "AcDb:ObjFreeSpace"))
    return SECTION_OBJFREESPACE;
  else if (strEQc (name, "AcDb:Template"))
    return SECTION_TEMPLATE;
  else if (strEQc (name, "AcDb:Handles"))
    return SECTION_HANDLES;
  else if (strEQc (name, "AcDb:AcDsPrototype_1b"))
    // r2013+
    return SECTION_ACDS; // 0xc or 0xd
  else if (strEQc (name, "AcDb:AuxHeader"))
    return SECTION_AUXHEADER;
  else if (strEQc (name, "AcDb:Signature"))
    return SECTION_SIGNATURE;
  else if (strEQc (name, "AcDb:AppInfoHistory"))
    // AC1021
    return SECTION_APPINFOHISTORY;
  return SECTION_UNKNOWN;
}

EXPORT Dwg_Section_Type
dwg_section_wtype (const DWGCHAR *restrict wname)
{
  DWGCHAR *wp;
  char name[24];
  uint16_t c;
  int i = 0;

  if (wname == NULL)
    return SECTION_UNKNOWN; // but could also be INFO or SYSTEM_MAP
  wp = (DWGCHAR *)wname;
  while ((c = *wp++))
    {
      name[i++] = (char)(c & 0xff);
      if (i >= 24)
        return SECTION_UNKNOWN;
    }
  name[i] = '\0';
  return dwg_section_type (name);
}

static const char *const dwg_section_r2004_names[] = {
  "UNKNOWN",               // 0
  "AcDb:Header",           // 1
  "AcDb:AuxHeader",        // 2
  "AcDb:Classes",          // 3
  "AcDb:Handles",          // 4
  "AcDb:Template",         // 5
  "AcDb:ObjFreeSpace",     // 6
  "AcDb:AcDbObjects",      // 7
  "AcDb:RevHistory",       // 8
  "AcDb:SummaryInfo",      // 9
  "AcDb:Preview",          // 10
  "AcDb:AppInfo",          // 11
  "AcDb:AppInfoHistory",   // 12
  "AcDb:FileDepList",      // 13
  "AcDb:Security",         // 14
  "AcDb:VBAProject",       // 15
  "AcDb:Signature",        // 16
  "AcDb:AcDsPrototype_1b", // 17
  "INFO",                  // 18
  "SYSTEM_MAP",            // 19
};
static const char *const dwg_section_r13_names[] = {
  "Header",       // 0
  "Classes",      // 1
  "Handles",      // 2
  "ObjFreeSpace", // 3
  "Template",     // 4
  "AuxHeader",    // 5
  "Thumbnail"     // 6
};
static const char *const dwg_section_r11_names[] = {
  "HEADER",   // 0
  "BLOCK",    // 1
  "LAYER",    // 2
  "STYLE",    // 3
  "LTYPE",    // 4
  "VIEW",     // 5
  "UCS",      // 6
  "VPORT",    // 7
  "APPID",    // 8
  "DIMSTYLE", // 9
  "VX"        // 10
};

const char *
dwg_section_name (const Dwg_Data *dwg, const unsigned int sec_id)
{
  if (dwg->header.version >= R_2004)
    { // Dwg_Section_Type
      return (sec_id <= SECTION_SYSTEM_MAP) ? dwg_section_r2004_names[sec_id]
                                            : NULL;
    }
  else if (dwg->header.version > R_11)
    { // Dwg_Section_Type_r13
      return (sec_id <= SECTION_THUMBNAIL_R13) ? dwg_section_r13_names[sec_id]
                                               : NULL;
    }
  else
    { // Dwg_Section_Type_r11
      return (sec_id <= SECTION_VX) ? dwg_section_r11_names[sec_id] : NULL;
    }
}

EXPORT enum RESBUF_VALUE_TYPE
dwg_resbuf_value_type (short gc)
{
  if (gc >= 300)
    {
      if (gc >= 440)
        {
          if (gc >= 1000) // 1000-1071
            {
              if (gc == 1004)
                return DWG_VT_BINARY;
              if (gc <= 1009)
                return DWG_VT_STRING;
              if (gc <= 1039)
                return DWG_VT_POINT3D;
              if (gc <= 1042)
                return DWG_VT_REAL;
              if (gc <= 1069)
                return DWG_VT_POINT3D;
              if (gc <= 1070)
                return DWG_VT_INT16;
              if (gc == 1071)
                return DWG_VT_INT32;
              // the AutoLISP result types of an AcDbEvalVariant,
              // as ODA's OdDxfCode::_getType
              switch (gc)
                {
                case 5001: // RTREAL
                case 5004: // RTANG
                case 5008: // RTORINT
                  return DWG_VT_REAL;
                case 5002: // RTPOINT
                case 5009: // RT3DPOINT
                  return DWG_VT_POINT3D;
                case 5003: // RTSHORT
                  return DWG_VT_INT16;
                case 5005: // RTSTR
                  return DWG_VT_STRING;
                case 5006: // RTENAME
                  return DWG_VT_OBJECTID;
                case 5010: // RTLONG
                  return DWG_VT_INT32;
                default:
                  break;
                }
            }
          else // 440-999
            {
              if (gc <= 459)
                return DWG_VT_INT32;
              if (gc <= 469)
                return DWG_VT_REAL;
              if (gc <= 479)
                return DWG_VT_STRING;
              if (gc <= 998)
                return DWG_VT_INVALID;
              if (gc == 999) // comparison could be removed
                return DWG_VT_STRING; // lgtm [cpp/constant-comparison]
            }
        }
      else // <440
        {
          if (gc >= 390) // 390-439
            {
              if (gc <= 399)
                return DWG_VT_HANDLE;
              if (gc <= 409)
                return DWG_VT_INT16;
              if (gc <= 419)
                return DWG_VT_STRING;
              if (gc <= 429)
                return DWG_VT_INT32;
              if (gc <= 439) // comparison could be removed
                return DWG_VT_STRING; // lgtm [cpp/constant-comparison]
            }
          else // 330-389
            {
              if (gc <= 309)
                return DWG_VT_STRING;
              if (gc <= 319)
                return DWG_VT_BINARY;
              if (gc <= 329)
                return DWG_VT_HANDLE;
              /* 330-340 SoftPointer, 340-349 HardPointer
                 350-359 SoftOwner, 360-369 HardOwner */
              if (gc <= 369)
                return DWG_VT_OBJECTID;
              if (gc <= 389) // comparison could be removed
                return DWG_VT_INT16; // lgtm [cpp/constant-comparison]
            }
        }
    }
  else if (gc >= 105)
    {
      if (gc >= 210) // 210-299
        {
          if (gc <= 269)
            return DWG_VT_POINT3D;
          if (gc <= 279)
            return DWG_VT_INT16;
          if (gc <= 289)
            return DWG_VT_INT8;
          if (gc <= 299) // comparison could be removed
            return DWG_VT_BOOL; // lgtm [cpp/constant-comparison]
        }
      else // 105-209
        {
          if (gc == 105)
            return DWG_VT_HANDLE;
          if (gc <= 109)
            return DWG_VT_INVALID;
          if (gc <= 139)
            return DWG_VT_POINT3D;
          if (gc <= 149)
            return DWG_VT_REAL;
          if (gc <= 169) // e.g. REQUIREDVERSIONS 160 r2013+
            return DWG_VT_INT64;
          if (gc <= 179)
            return DWG_VT_INT16;
          if (gc <= 209) // comparison could be removed
            return DWG_VT_INVALID; // lgtm [cpp/constant-comparison]
        }
    }
  else // <105
    {
      if (gc >= 38) // 38-102
        {
          if (gc <= 59)
            return DWG_VT_REAL;
          if (gc <= 79)
            return DWG_VT_INT16;
          if (gc <= 99)
            return DWG_VT_INT32;
          if (gc <= 102)
            return DWG_VT_STRING;
        }
      else // 0-37
        {
          if (gc < 0)
            return DWG_VT_HANDLE;
          if (gc <= 4)
            return DWG_VT_STRING;
          if (gc == 5)
            return DWG_VT_HANDLE;
          if (gc <= 9)
            return DWG_VT_STRING; // but 9 never TU
          if (gc <= 37) // comparison could be removed
            return DWG_VT_POINT3D; // lgtm [cpp/constant-comparison]
        }
    }
  return DWG_VT_INVALID;
}

// See acdb.h: 100th of a mm, enum of
const int lweights[] = { 0,
                         5,
                         9,
                         13,
                         15,
                         18,
                         20,
                         25,
                         30,
                         35,
                         40,
                         50,
                         53,
                         60,
                         70,
                         80,
                         90,
                         100,
                         106,
                         120,
                         /*20:*/ 140,
                         158,
                         200,
                         211,
                         /*illegal/reserved:*/ 0,
                         0,
                         0,
                         0,
                         /*28:*/ 0,  // 0x1c
                         /*29:*/ -1, // 0x1d BYLAYER
                         -2,         // BYBLOCK
                         -3 };       // BYLWDEFAULT

EXPORT int
dxf_cvt_lweight (const BITCODE_BSd value)
{
  return lweights[(unsigned)value % 32]; // not negative
}

EXPORT BITCODE_BSd
dxf_revcvt_lweight (const int lw)
{
  for (BITCODE_BSd i = 0; i < (BITCODE_BSd)ARRAY_SIZE (lweights); i++)
    if (lweights[i] == lw)
      return i;
  return 0;
}

/* Does this block belong to a layout, i.e. the model/paperspace
   block or a named layout block? The owner of a VIEWPORT's DXF groups
   68/69 is derived the same way as its group 330. Ordinary blocks
   (e.g. the A$C... paste blocks) carry no sheet view and their
   viewports are written off (0, 0). */
EXPORT int
dxf_block_is_layout (Dwg_Data *dwg, Dwg_Object *blk)
{
  Dwg_Object_BLOCK_HEADER *blkhdr;
  if (blk->fixedtype != DWG_TYPE_BLOCK_HEADER)
    return 0;
  blkhdr = blk->tio.object->tio.BLOCK_HEADER;
  if (dwg->header_vars.BLOCK_RECORD_PSPACE
      && dwg->header_vars.BLOCK_RECORD_PSPACE->obj == blk)
    return 1;
  if (dwg->header_vars.BLOCK_RECORD_MSPACE
      && dwg->header_vars.BLOCK_RECORD_MSPACE->obj == blk)
    return 1;
  {
    const BITCODE_T name = blkhdr->name;
    // Model- and paperspace blocks are named *Model_Space /
    // *Paper_Space; r13/r14 files may have no LAYOUT object. The
    // leading '*' holds in TV and in UTF-16LE (first code unit in the
    // low byte) and in every supported codepage.
    if (name && name->len
        && (T_IS_TU (name) ? T_TU (name)[0] == '*' : name->str[0] == '*'))
      return 1;
    // A named layout references its block record
    for (BITCODE_BL i = 0; i < dwg->num_objects; i++)
      {
        Dwg_Object *o = &dwg->object[i];
        if (o && o->fixedtype == DWG_TYPE_LAYOUT
            && o->tio.object->tio.LAYOUT->block_header
            && o->tio.object->tio.LAYOUT->block_header->obj == blk)
          return 1;
      }
  }
  return 0;
}

void
dwg_set_handle_size (Dwg_Handle *restrict hdl)
{
  if (hdl->value)
    {
      int i;
      /* the number of bytes of the numeric value, independent of the host
         byte order: up to the last non-null (most significant) byte */
      for (i = (int)sizeof (hdl->value) - 1; i >= 0; i--)
        if ((hdl->value >> (8 * i)) & 0xFF)
          break;
      hdl->size = i + 1;
      // printf("handle_size %lu => %u\n", hdl->value, hdl->size);
    }
  else
    hdl->size = 0;
}

/** For encode:
 *  May need obj to shorten the code to a relative offset, but not in
 *  header_vars. There obj is NULL.
 */
EXPORT int
dwg_add_handle (Dwg_Handle *restrict hdl, const BITCODE_RC code,
                const BITCODE_RLL absref, const Dwg_Object *restrict obj)
{
  int offset = obj ? (absref - (int)obj->handle.value) : 0;
  hdl->code = code;
  hdl->value = absref;
  if (obj && (code == 0 || !offset) && absref) // only if same obj
    {
      Dwg_Data *dwg = obj->parent;
      uint64_t hashkey;
      assert (dwg);
      loglevel = dwg->opts & DWG_OPTS_LOGLEVEL;
      if (!dwg->object_map) // for dwg_add_document()
        dwg->object_map = hash_new (100);
      // check if this handle already exists
      hashkey = hash_get (dwg->object_map, absref);
      if (HASH_NOT_FOUND != hashkey && hashkey != obj->index)
        {
          LOG_ERROR ("Duplicate handle " FORMAT_HV " for object " FORMAT_RL
                     " already points to object %" PRIu64,
                     absref, obj->index, hashkey);
          return 1;
        }
      else if (HASH_NOT_FOUND == hashkey)
        hash_set (dwg->object_map, absref, (uint64_t)obj->index);
      LOG_HANDLE ("object_map{" FORMAT_HV "} = %u\n", absref, obj->index);
    }

  dwg_set_handle_size (hdl);
  if ((code == 4 || code > 5) && obj && absref)
    {
      // change code to 6.0.0 or 8.0.0
      if (offset == 1)
        {
          hdl->code = 6;
          hdl->value = 0;
          hdl->size = 0;
        }
      else if (offset == -1)
        {
          hdl->code = 8;
          hdl->value = 0;
          hdl->size = 0;
        }
      else if (offset > 0)
        {
          hdl->code = 10;
          hdl->value = offset;
          dwg_set_handle_size (hdl);
        }
      else if (offset < 0)
        {
          hdl->code = 12;
          if ((unsigned)offset == 0x80000000) // invalid negation
            {
              LOG_ERROR ("HANDLE 12 overflow for object " FORMAT_RL,
                         obj->index);
              hdl->value = 0;
              return 1;
            }
          else
            hdl->value = -offset;
          dwg_set_handle_size (hdl);
        }
    }
  return 0;
}

// Returns an existing ref with the same ownership (hard/soft, owner/pointer)
// or creates it. May return a freshly allocated ref via dwg_new_ref.
EXPORT Dwg_Object_Ref *
dwg_add_handleref (Dwg_Data *restrict dwg, const BITCODE_RC code,
                   const BITCODE_RLL absref, const Dwg_Object *restrict obj)
{
  Dwg_Object_Ref *ref;
  loglevel = dwg->opts & DWG_OPTS_LOGLEVEL;
  // ENTITY, DICTIONARY, XRECORD or class may need to be relative.
  // prev_entity/next_entity also
  // GROUP needs to be absolute. DICTIONARYVAR absolute.
  // skip the search for existing absolute ref then.
  if (code > 5
      || (code == 4 && obj
          && ((obj->supertype == DWG_SUPERTYPE_ENTITY
               || obj->fixedtype == DWG_TYPE_DICTIONARY
               || obj->fixedtype == DWG_TYPE_XRECORD
               || (obj->fixedtype > DWG_TYPE_GROUP
                   && obj->fixedtype != DWG_TYPE_DICTIONARYVAR)))))
    ;
  else if (dwg->header.from_version > R_12 || absref)
    {
      // search of this code-absref pair already exists
      // lsearch is slow,use bsearch
      /*
      for (BITCODE_BL i = 0; i < dwg->num_object_refs; i++)
        {
          Dwg_Object_Ref *refi = dwg->object_ref[i];
          if (refi->absolute_ref == absref && refi->handleref.code == code)
            {
              LOG_HANDLE ("[existing handleref " FORMAT_REF "][%u] ",
                          ARGS_REF (refi), (unsigned)i)
              return refi;
            }
        }
      */
      Dwg_Object_Ref *refi
          = (Dwg_Object_Ref *)ordered_ref_find (dwg, code, absref);
      if (NULL != refi)
        {
          LOG_HANDLE ("[use handleref " FORMAT_REF "] ", ARGS_REF (refi));
          return refi;
        }
    }
  // else create a new global ref
  ref = dwg_new_ref (dwg);
  ref->handleref.is_global = 1;
  dwg_add_handle (&ref->handleref, code, absref, obj);
  if (dwg->header.from_version <= R_12)
    {
      ref->handleref.size = 2;
      if (dwg->header_vars.HANDSEED && dwg->header_vars.HANDSEED->absolute_ref
          && absref > dwg->header_vars.HANDSEED->absolute_ref
          && absref <= 0xFFFFFFFF)
        {
          dwg->header_vars.HANDSEED->absolute_ref = absref;
        }
    }
  ref->absolute_ref = absref;
  ref->obj = NULL;
  LOG_HANDLE ("[add handleref " FORMAT_REF "] ", ARGS_REF (ref));
  // fill ->obj later
  ordered_ref_add (dwg, ref);
  return ref;
}

/** Return a link to the global ref or a new one. Or a NULLHDL. */
EXPORT Dwg_Object_Ref *
dwg_dup_handleref (Dwg_Data *restrict dwg, const Dwg_Object_Ref *restrict ref)
{
  if (ref)
    return dwg_add_handleref (dwg, ref->handleref.code, ref->absolute_ref,
                              NULL);
  else
    return dwg_add_handleref (dwg, 5, 0, NULL);
}

// Creates a non-global, free'able handle ref.
EXPORT Dwg_Object_Ref *
dwg_add_handleref_free (const BITCODE_RC code, const BITCODE_RLL absref)
{
  Dwg_Object_Ref *ref = (Dwg_Object_Ref *)calloc (1, sizeof (Dwg_Object_Ref));
  dwg_add_handle (&ref->handleref, code, absref, NULL);
  return ref;
}

BITCODE_RLL
dwg_new_handseed (Dwg_Data *restrict dwg)
{
  if (!dwg->header_vars.HANDSEED)
    dwg_init_handseed (dwg);
  dwg->header_vars.HANDSEED->handleref.value++;
  dwg->header_vars.HANDSEED->absolute_ref++;
  return dwg->header_vars.HANDSEED->absolute_ref - 1;
}

// Not checking the header_vars entry, only searching the objects
// Returning a hardowner ref (code 3) to it, as stored in header_vars.
EXPORT BITCODE_H
dwg_find_table_control (Dwg_Data *restrict dwg, const char *restrict table)
{
  BITCODE_BL i;
  loglevel = dwg->opts & DWG_OPTS_LOGLEVEL;
  for (i = 0; i < dwg->num_objects; i++)
    {
      if (dwg->object[i].name && strEQ (dwg->object[i].name, table))
        {
          Dwg_Handle *hdl = &dwg->object[i].handle;
          if (hdl->value)
            return dwg_add_handleref (dwg, 3, hdl->value, NULL);
          else
            {
              // probably importing from a minimal DXF
              LOG_TRACE ("dwg_find_table_control: table control object %s has "
                         "no handle\n",
                         table);
              return NULL;
            }
        }
    }
  // if we haven't read all objects yet, ignore this error
  LOG_TRACE ("dwg_find_table_control: table control object %s not found\n",
             table);
  return NULL;
}

/** Finds the NOD (Named Object Dictionary), the root DICTIONARY.
    Not necessarily the first DICTIONARY object, nor the one with the lowest
    handle: an extension dictionary may precede it.
    Uses HEADER.DICTIONARY_NAMED_OBJECT. Else the only DICTIONARY without an
    owner. Else, if ambiguous, the first DICTIONARY.
 */
EXPORT Dwg_Object *
dwg_find_nod (Dwg_Data *restrict dwg)
{
  Dwg_Object *unowned = NULL;
  unsigned num_unowned = 0;

  if (dwg->header_vars.DICTIONARY_NAMED_OBJECT)
    {
      Dwg_Object *obj = dwg_ref_object_silent (
          dwg, dwg->header_vars.DICTIONARY_NAMED_OBJECT);
      if (obj && obj->tio.object && obj->fixedtype == DWG_TYPE_DICTIONARY)
        return obj;
    }
  for (BITCODE_BL i = 0; i < dwg->num_objects; i++)
    {
      Dwg_Object *const o = &dwg->object[i];
      if (o->fixedtype != DWG_TYPE_DICTIONARY || !o->tio.object)
        continue;
      if (!o->tio.object->ownerhandle
          || !o->tio.object->ownerhandle->absolute_ref)
        {
          unowned = o;
          num_unowned++;
        }
    }
  if (num_unowned == 1)
    return unowned;
  return dwg_get_first_object (dwg, DWG_TYPE_DICTIONARY);
}

// Searching for a named dictionary entry, name is utf8.
// Returning a hardpointer ref (5) to it, as stored in header_vars.
// Usually another dictionary.
EXPORT BITCODE_H
dwg_find_dictionary (Dwg_Data *restrict dwg, const char *restrict name)
{
  // The NOD (Named Object Dict) must be always the very first DICTIONARY
  Dwg_Object_DICTIONARY *nod;
  Dwg_Object *obj = dwg_get_first_object (dwg, DWG_TYPE_DICTIONARY);
  loglevel = dwg->opts & DWG_OPTS_LOGLEVEL;
  if (!obj || !obj->tio.object || obj->fixedtype != DWG_TYPE_DICTIONARY)
    {
      LOG_ERROR ("dwg_find_dictionary: 1st NOD DICTIONARY not found");
      return NULL;
    }
  nod = obj->tio.object->tio.DICTIONARY;
  for (BITCODE_BL j = 0; j < nod->numitems; j++)
    {
      if (!nod->texts || !nod->itemhandles)
        continue;
      if (bit_eq_T (nod->texts[j], name))
        {
          Dwg_Object_Ref *ref = nod->itemhandles[j];
          if (!ref)
            continue;
          // relative? (8.0.0, 6.0.0, ...)
          dwg_resolve_handleref (ref, obj);
          return dwg_add_handleref (dwg, 5, ref->absolute_ref, NULL);
        }
    }
  LOG_TRACE ("dwg_find_dictionary: DICTIONARY with %s not found\n", name);
  return NULL;
}

// find the named dict entry
EXPORT BITCODE_H
dwg_find_dicthandle (Dwg_Data *restrict dwg, BITCODE_H dict,
                     const char *restrict name)
{
  BITCODE_BL i;
  Dwg_Object_DICTIONARY *_obj;
  Dwg_Object *obj = dwg_resolve_handle (dwg, dict->absolute_ref);

  loglevel = dwg->opts & DWG_OPTS_LOGLEVEL;
  if (!obj || !obj->tio.object)
    {
      LOG_TRACE ("dwg_find_dicthandle: Could not resolve dict " FORMAT_REF
                 "\n",
                 ARGS_REF (dict));
      return NULL;
    }
  if (obj->fixedtype != DWG_TYPE_DICTIONARY)
    {
      LOG_ERROR ("dwg_find_dicthandle: dict not a DICTIONARY");
      return NULL;
    }

  _obj = obj->tio.object->tio.DICTIONARY;
  if (!_obj->numitems)
    return NULL;
  for (i = 0; i < _obj->numitems; i++)
    {
      ATTRIBUTE_ALIGNED (2) BITCODE_T *texts = _obj->texts;
      BITCODE_H *hdlv = _obj->itemhandles;

      if (!hdlv || !texts || !texts[i])
        continue;
      if (bit_eq_T (texts[i], name))
        return hdlv[i];
    }
  return NULL;
}

// find dict entry and match its name
EXPORT BITCODE_H
dwg_find_dicthandle_objname (Dwg_Data *restrict dwg, BITCODE_H dict,
                             const char *restrict name)
{
  BITCODE_BL i;
  Dwg_Object_DICTIONARY *_obj;
  Dwg_Object *obj = dwg_resolve_handle (dwg, dict->absolute_ref);

  loglevel = dwg->opts & DWG_OPTS_LOGLEVEL;
  if (!obj || !obj->tio.object)
    {
      LOG_TRACE ("dwg_find_dicthandle: Could not resolve dict " FORMAT_REF
                 "\n",
                 ARGS_REF (dict));
      return NULL;
    }
  if (obj->fixedtype != DWG_TYPE_DICTIONARY)
    {
      LOG_ERROR ("dwg_find_dicthandle: dict not a DICTIONARY");
      return NULL;
    }

  _obj = obj->tio.object->tio.DICTIONARY;
  if (!_obj->numitems)
    return 0;
  for (i = 0; i < _obj->numitems; i++)
    {
      char *hdlname = NULL;
      BITCODE_H *hdlv = _obj->itemhandles;
      Dwg_Object *hobj;
      Dwg_Object_APPID *_o; // just some random type
      int isnew = 0;
      bool ok;

      if (!hdlv || !hdlv[i])
        continue;
      hobj = dwg_resolve_handle (dwg, hdlv[i]->absolute_ref);
      if (!hobj || !hobj->tio.object || !hobj->tio.object->tio.APPID
          || !hobj->name)
        continue;
      // objects without a name field, like LAYOUT or XRECORD
      if (!dwg_dynapi_entity_field (hobj->name, "name"))
        continue;
      _o = hobj->tio.object->tio.APPID;
      ok = dwg_dynapi_entity_utf8text (_o, hobj->name, "name", &hdlname,
                                       &isnew, NULL);
      LOG_HANDLE (" %s.%s[%d] => %s.name: %s\n", obj->name, "entries", i,
                  hobj->name, hdlname ? hdlname : "NULL");
      if (ok && hdlname
          && (strEQ (name, hdlname) || !strcasecmp (name, hdlname)))
        {
          if (isnew)
            free (hdlname);
          return hdlv[i];
        }
      if (ok && isnew && hdlname)
        free (hdlname);
    }
  return NULL;
}

/* Return the first object of the given type. */
Dwg_Object *
dwg_find_first_type (const Dwg_Data *restrict dwg,
                     const enum DWG_OBJECT_TYPE type)
{
  for (BITCODE_BL i = 0; i < dwg->num_objects; i++)
    {
      if (dwg->object[i].fixedtype == type)
        return &dwg->object[i];
    }
  return NULL;
}

/* Return the last object of the given type. */
Dwg_Object *
dwg_find_last_type (const Dwg_Data *restrict dwg,
                    const enum DWG_OBJECT_TYPE type)
{
  if (dwg->num_objects)
    {
      for (BITCODE_BL i = dwg->num_objects - 1; i != 0; i--)
        {
          if (dwg->object[i].fixedtype == type)
            return &dwg->object[i];
        }
      if (dwg->object[0].fixedtype == type)
        return &dwg->object[0];
    }
  return NULL;
}

/* Return the handle of the first object of the given type. */
Dwg_Handle *
dwg_find_first_type_handle (const Dwg_Data *restrict dwg,
                            const enum DWG_OBJECT_TYPE type)
{
  for (BITCODE_BL i = 0; i < dwg->num_objects; i++)
    {
      if (dwg->object[i].fixedtype == type)
        return &dwg->object[i].handle;
    }
  return NULL;
}

BITCODE_H
dwg_find_tablehandle_silent (Dwg_Data *restrict dwg, const char *restrict name,
                             const char *restrict table)
{
  BITCODE_H ref;
  int oldopts = dwg->opts;
  dwg->opts &= ~(DWG_OPTS_LOGLEVEL);
  loglevel = 0;

  ref = dwg_find_tablehandle (dwg, name, table);

  dwg->opts = oldopts;
  loglevel = oldopts & DWG_OPTS_LOGLEVEL;
  return ref;
}

// return the matching _CONTROL table, DICTIONARY entry, or NULL
EXPORT BITCODE_H
dwg_ctrl_table (Dwg_Data *restrict dwg, const char *restrict table)
{
  BITCODE_H ctrl = NULL;
  Dwg_Header_Variables *vars = &dwg->header_vars;

  if (!dwg || !table)
    return NULL;
  if (strEQc (table, "BLOCK") || strEQc (table, "BLOCK_HEADER"))
    {
      if (!(ctrl = vars->BLOCK_CONTROL_OBJECT))
        vars->BLOCK_CONTROL_OBJECT = ctrl
            = dwg_find_table_control (dwg, "BLOCK_CONTROL");
    }
  else if (strEQc (table, "LAYER"))
    {
      if (!(ctrl = vars->LAYER_CONTROL_OBJECT))
        vars->LAYER_CONTROL_OBJECT = ctrl
            = dwg_find_table_control (dwg, "LAYER_CONTROL");
    }
  else if (strEQc (table, "STYLE"))
    {
      if (!(ctrl = vars->STYLE_CONTROL_OBJECT))
        vars->STYLE_CONTROL_OBJECT = ctrl
            = dwg_find_table_control (dwg, "STYLE_CONTROL");
    }
  else if (strEQc (table, "LTYPE"))
    {
      if (!(ctrl = vars->LTYPE_CONTROL_OBJECT))
        vars->LTYPE_CONTROL_OBJECT = ctrl
            = dwg_find_table_control (dwg, "LTYPE_CONTROL");
    }
  else if (strEQc (table, "VIEW"))
    {
      if (!(ctrl = vars->VIEW_CONTROL_OBJECT))
        vars->VIEW_CONTROL_OBJECT = ctrl
            = dwg_find_table_control (dwg, "VIEW_CONTROL");
    }
  else if (strEQc (table, "UCS"))
    {
      if (!(ctrl = vars->UCS_CONTROL_OBJECT))
        vars->UCS_CONTROL_OBJECT = ctrl
            = dwg_find_table_control (dwg, "UCS_CONTROL");
    }
  else if (strEQc (table, "VPORT"))
    {
      if (!(ctrl = vars->VPORT_CONTROL_OBJECT))
        vars->VPORT_CONTROL_OBJECT = ctrl
            = dwg_find_table_control (dwg, "VPORT_CONTROL");
    }
  else if (strEQc (table, "APPID"))
    {
      if (!(ctrl = vars->APPID_CONTROL_OBJECT))
        vars->APPID_CONTROL_OBJECT = ctrl
            = dwg_find_table_control (dwg, "APPID_CONTROL");
    }
  // TODO ACAD_DSTYLE_DIM* are probably different handles
  else if (strEQc (table, "DIMSTYLE") || memBEGINc (table, "ACAD_DSTYLE_DIM"))
    {
      if (!(ctrl = vars->DIMSTYLE_CONTROL_OBJECT))
        vars->DIMSTYLE_CONTROL_OBJECT = ctrl
            = dwg_find_table_control (dwg, "DIMSTYLE_CONTROL");
    }
  else if (strEQc (table, "VX"))
    {
      if (!(ctrl = vars->VX_CONTROL_OBJECT))
        vars->VX_CONTROL_OBJECT = ctrl
            = dwg_find_table_control (dwg, "VX_CONTROL");
    }
  else if (strEQc (table, "GROUP"))
    {
      if (!(ctrl = vars->DICTIONARY_ACAD_GROUP))
        vars->DICTIONARY_ACAD_GROUP = ctrl
            = dwg_find_dictionary (dwg, "ACAD_GROUP");
    }
  else if (strEQc (table, "MLSTYLE") || strEQc (table, "MLINESTYLE"))
    {
      if (!(ctrl = vars->DICTIONARY_ACAD_MLINESTYLE))
        vars->DICTIONARY_ACAD_MLINESTYLE = ctrl
            = dwg_find_dictionary (dwg, "ACAD_MLINESTYLE");
    }
  else if (strEQc (table, "MLEADERSTYLE") || strEQc (table, "ACAD_MLEADERVER"))
    {
      ctrl = dwg_find_dictionary (dwg, "ACAD_MLEADERSTYLE");
    }
  else if (strEQc (table, "NAMED_OBJECT"))
    // The very first DICTIONARY 0.1.C with all the names
    {
      if (!(ctrl = vars->DICTIONARY_NAMED_OBJECT))
        vars->DICTIONARY_NAMED_OBJECT = ctrl
            = dwg_add_handleref (dwg, 3, 0xC, NULL);
    }
  else if (strEQc (table, "LAYOUT"))
    {
      if (!(ctrl = vars->DICTIONARY_LAYOUT))
        vars->DICTIONARY_LAYOUT = ctrl
            = dwg_find_dictionary (dwg, "ACAD_LAYOUT");
    }
  else if (strEQc (table, "PLOTSETTINGS"))
    {
      if (!(ctrl = vars->DICTIONARY_PLOTSETTINGS))
        vars->DICTIONARY_PLOTSETTINGS = ctrl
            = dwg_find_dictionary (dwg, "ACAD_PLOTSETTINGS");
    }
  else if (strEQc (table, "PLOTSTYLENAME"))
    {
      if (!(ctrl = vars->DICTIONARY_PLOTSTYLENAME))
        vars->DICTIONARY_PLOTSTYLENAME = ctrl
            = dwg_find_dictionary (dwg, "ACAD_PLOTSTYLENAME");
    }
  // TODO but maybe the mappers are different
  else if (strEQc (table, "MATERIAL")
           || memBEGINc (table, "ACAD_MATERIAL_MAPPER"))
    {
      if (!(ctrl = vars->DICTIONARY_MATERIAL))
        vars->DICTIONARY_MATERIAL = ctrl
            = dwg_find_dictionary (dwg, "ACAD_MATERIAL");
    }
  else if (strEQc (table, "COLOR"))
    {
      if (!(ctrl = vars->DICTIONARY_COLOR))
        vars->DICTIONARY_COLOR = ctrl
            = dwg_find_dictionary (dwg, "ACAD_COLOR");
    }
  else if (strEQc (table, "VISUALSTYLE"))
    {
      if (!(ctrl = vars->DICTIONARY_VISUALSTYLE))
        vars->DICTIONARY_VISUALSTYLE = ctrl
            = dwg_find_dictionary (dwg, "ACAD_VISUALSTYLE");
    }
  else if (strEQc (table, "LIGHTLIST"))
    {
      if (!(ctrl = vars->DICTIONARY_LIGHTLIST))
        vars->DICTIONARY_LIGHTLIST = ctrl
            = dwg_find_dictionary (dwg, "ACAD_LIGHTLIST");
    }
  else
    {
      LOG_ERROR ("dwg_ctrl_table: Unsupported table %s", table);
      return 0;
    }
  return ctrl;
}

// Search for name in associated table, and return its handle.
// Note that newer tables, like MATERIAL are stored in a DICTIONARY instead.
// Note that we cannot set the ref->obj here, as it may still move by realloc
// dwg->object[]
// See also the silent variant: dwg_find_tablehandle_silent()
EXPORT BITCODE_H
dwg_find_tablehandle (Dwg_Data *restrict dwg, const char *restrict name,
                      const char *restrict table)
{
  BITCODE_BL i;
  BITCODE_BS num_entries = 0; /* read via dynapi, must have the field type */
  BITCODE_H ctrl = NULL, *hdlv = NULL;
  Dwg_Object *obj;
  Dwg_Object_APPID_CONTROL *_obj; // just some random generic type
  Dwg_Header_Variables *vars = &dwg->header_vars;

  if (!dwg || !name || !table)
    return NULL;
  loglevel = dwg->opts & DWG_OPTS_LOGLEVEL;
  // look for the _CONTROL table, and search for name in all entries
  ctrl = dwg_ctrl_table (dwg, table);
  if (strEQc (table, "LTYPE"))
    {
      if (strEQc (name, "BYLAYER") || strEQc (name, "ByLayer"))
        {
          if (vars->LTYPE_BYLAYER)
            return vars->LTYPE_BYLAYER;
        }
      else if (strEQc (name, "BYBLOCK") || strEQc (name, "ByBlock"))
        {
          if (vars->LTYPE_BYBLOCK)
            return vars->LTYPE_BYBLOCK;
        }
      else if (strEQc (name, "CONTINUOUS") || strEQc (name, "Continuous"))
        {
          if (vars->LTYPE_CONTINUOUS)
            return vars->LTYPE_CONTINUOUS;
        }
    }
  if (!ctrl)
    { // TODO: silently search table_control. header_vars can be empty
      LOG_TRACE ("dwg_find_tablehandle: Empty header_vars table %s\n", table);
      return NULL;
    }
  obj = dwg_resolve_handle (dwg, ctrl->absolute_ref);
  if (!obj)
    {
      LOG_TRACE ("dwg_find_tablehandle: Could not resolve table %s\n", table);
      return NULL;
    }
  if (obj->fixedtype == DWG_TYPE_DICTIONARY)
    return dwg_find_dicthandle_objname (dwg, ctrl, name);
  if (!dwg_obj_is_control (obj))
    {
      LOG_ERROR ("dwg_find_tablehandle: Could not resolve CONTROL object %s "
                 "for table %s",
                 obj->name, table);
      return NULL;
    }
  if (!obj->tio.object || !obj->tio.object->tio.APPID_CONTROL)
    return NULL;
  _obj = obj->tio.object->tio.APPID_CONTROL; // just random type
  if (strEQc (table, "APPID"))
    {
      num_entries = _obj->num_entries;
      hdlv = _obj->entries;
    }
  else
    {
      dwg_dynapi_entity_value (_obj, obj->name, "num_entries", &num_entries,
                               NULL);
      dwg_dynapi_entity_value (_obj, obj->name, "entries", &hdlv, NULL);
    }
  // the two spaces are not in the entries
  if (obj->fixedtype == DWG_TYPE_BLOCK_CONTROL)
    {
      const Dwg_Object_BLOCK_CONTROL *bc = obj->tio.object->tio.BLOCK_CONTROL;
      if (bc->model_space && !strcasecmp (name, "*Model_Space"))
        return bc->model_space;
      if (bc->paper_space && !strcasecmp (name, "*Paper_Space"))
        return bc->paper_space;
    }
  if (!num_entries)
    return NULL;
  if (!hdlv)
    {
      LOG_ERROR ("No %s.entries but %u num_entries\n", table,
                 (unsigned)num_entries);
      return NULL;
    }
  for (i = 0; i < num_entries; i++)
    {
      char *hdlname = NULL;
      Dwg_Object *hobj;
      Dwg_Object_APPID *_o;
      int isnew = 0;
      bool ok;

      if (!hdlv[i])
        continue;
      LOG_INSANE ("%s.entries[%u/%u]: resolve_handle " FORMAT_HV "\n",
                  obj->name, i, num_entries, hdlv[i]->absolute_ref);
      hobj = dwg_resolve_handle (dwg, hdlv[i]->absolute_ref);
      // an entry may be the handle of an entity, which is no table record
      if (!hobj || hobj->supertype != DWG_SUPERTYPE_OBJECT || !hobj->tio.object
          || !hobj->tio.object->tio.APPID)
        continue;
      _o = hobj->tio.object->tio.APPID;
      ok = dwg_dynapi_entity_utf8text (_o, hobj->name, "name", &hdlname,
                                       &isnew, NULL);
      LOG_HANDLE (" %s.%s[%d] => %s.name: %s\n", obj->name, "entries", i,
                  hobj->name, hdlname ? hdlname : "NULL");
      // exact match first: gh109_1 has STANDARD and Standard
      if (ok && hdlname && strEQ (name, hdlname))
        {
          LOG_INSANE ("Found exact %s\n", name);
          if (isnew)
            free (hdlname);

          if (strEQc (table, "LTYPE"))
            {
              if (strEQc (name, "BYLAYER") || strEQc (name, "ByLayer"))
                {
                  if (!vars->LTYPE_BYLAYER)
                    vars->LTYPE_BYLAYER = dwg_add_handleref (
                        dwg, 5, hdlv[i]->handleref.value, NULL);
                }
              else if (strEQc (name, "BYBLOCK") || strEQc (name, "ByBlock"))
                {
                  if (!vars->LTYPE_BYBLOCK)
                    vars->LTYPE_BYBLOCK = dwg_add_handleref (
                        dwg, 5, hdlv[i]->handleref.value, NULL);
                }
              else if (strEQc (name, "CONTINUOUS")
                       || strEQc (name, "Continuous"))
                {
                  if (!vars->LTYPE_CONTINUOUS)
                    vars->LTYPE_CONTINUOUS = dwg_add_handleref (
                        dwg, 5, hdlv[i]->handleref.value, NULL);
                }
            }
          return hdlv[i];
        }
      if (ok && isnew && hdlname)
        free (hdlname);
    }

  // then the first ignoring case
  for (i = 0; i < num_entries; i++)
    {
      char *hdlname = NULL;
      Dwg_Object *hobj;
      Dwg_Object_APPID *_o;
      int isnew = 0;
      bool ok;
      if (!hdlv[i])
        continue;
      hobj = dwg_resolve_handle (dwg, hdlv[i]->absolute_ref);
      // an entry may be the handle of an entity, which is no table record
      if (!hobj || hobj->supertype != DWG_SUPERTYPE_OBJECT || !hobj->tio.object
          || !hobj->tio.object->tio.APPID)
        continue;
      _o = hobj->tio.object->tio.APPID;
      ok = dwg_dynapi_entity_utf8text (_o, hobj->name, "name", &hdlname,
                                       &isnew, NULL);
      if (ok && hdlname && !strcasecmp (name, hdlname))
        {
          LOG_INSANE ("Found %s\n", name);
          if (isnew)
            free (hdlname);
          return hdlv[i];
        }
      if (ok && isnew && hdlname)
        free (hdlname);
    }

  LOG_INSANE ("Not found in %u APPID entries\n", num_entries);
  return NULL;
}

// Search for the table entry and return its handle.
// Note that newer tables, like MATERIAL are stored in a DICTIONARY instead.
EXPORT BITCODE_H
dwg_find_tablehandle_index (Dwg_Data *restrict dwg, const int index,
                            const char *restrict table)
{
  BITCODE_BS num_entries = 0; /* read via dynapi, must have the field type */
  BITCODE_H ctrl = NULL, *hdlv = NULL;
  Dwg_Object *obj;
  Dwg_Object_APPID_CONTROL *_obj; // just some random generic type
  Dwg_Header_Variables *vars = &dwg->header_vars;

  loglevel = dwg->opts & DWG_OPTS_LOGLEVEL;
  if (!dwg || !table)
    return NULL;
  // look for the _CONTROL table, and search for name in all entries
  ctrl = dwg_ctrl_table (dwg, table);
  if (strEQc (table, "LTYPE"))
    {
      if (index == 32767)
        {
          if (vars->LTYPE_BYLAYER)
            return vars->LTYPE_BYLAYER;
        }
      else if (index == 32766)
        {
          if (vars->LTYPE_BYBLOCK)
            return vars->LTYPE_BYBLOCK;
        }
      else if (index == 0)
        {
          if (vars->LTYPE_CONTINUOUS)
            return vars->LTYPE_CONTINUOUS;
        }
    }
  if (!ctrl)
    { // TODO: silently search table_control. header_vars can be empty
      LOG_TRACE ("dwg_find_tablehandle: Empty header_vars table %s\n", table);
      return NULL;
    }
  obj = dwg_resolve_handle (dwg, ctrl->absolute_ref);
  if (!obj)
    {
      LOG_TRACE ("dwg_find_tablehandle: Could not resolve table %s\n", table);
      return NULL;
    }
  // if (obj->fixedtype == DWG_TYPE_DICTIONARY)
  //  return dwg_find_dicthandle_objname (dwg, ctrl, name);
  if (!dwg_obj_is_control (obj))
    {
      LOG_ERROR (
          "dwg_find_tablehandle_index: Could not resolve CONTROL object %s "
          "for table %s",
          obj->name, table);
      return NULL;
    }
  _obj = obj->tio.object->tio.APPID_CONTROL; // just random type
  if (strEQc (table, "APPID"))
    {
      num_entries = _obj->num_entries;
      hdlv = _obj->entries;
    }
  else
    {
      dwg_dynapi_entity_value (_obj, obj->name, "num_entries", &num_entries,
                               NULL);
      dwg_dynapi_entity_value (_obj, obj->name, "entries", &hdlv, NULL);
    }
  if (!num_entries)
    return NULL;
  if (!hdlv)
    {
      LOG_ERROR ("No %s.entries but %u num_entries\n", table,
                 (unsigned)num_entries);
      return NULL;
    }
  // before R11 an index 255 (-1) is ByLayer, not an entry
  if (index >= 0 && index < (int)num_entries)
    {
      if (hdlv[index])
        LOG_INSANE ("%s.entries[%u/%u]: " FORMAT_HV "\n", obj->name, index,
                    num_entries, hdlv[index]->absolute_ref);
      return hdlv[index];
    }
  LOG_INSANE ("Not found in %u %s entries\n", num_entries, table);
  return NULL;
}

// Search for handle in associated table, and return its name. (as UTF-8)
// Always returns a copy.
EXPORT char *
dwg_handle_name (Dwg_Data *restrict dwg, const char *restrict table,
                 const BITCODE_H restrict handle)
{
  BITCODE_BL i;
  BITCODE_BS num_entries = 0; /* read via dynapi, must have the field type */
  BITCODE_H ctrl = NULL, *hdlv = NULL;
  Dwg_Object *obj;
  Dwg_Object_APPID_CONTROL *_obj; // just some random generic type
  // Dwg_Header_Variables *vars = &dwg->header_vars;

  if (!dwg || !table || !handle)
    return NULL;
  if (!handle->absolute_ref)
    {
      if (dwg->header.from_version > R_11)
        return NULL;
    }
  loglevel = dwg->opts & DWG_OPTS_LOGLEVEL;
  // R11 special LTYPE sentinels: 32767=BYLAYER, 32766=BYBLOCK
  if (dwg->header.from_version <= R_12 && strEQc (table, "LTYPE"))
    {
      if (handle->r11_idx == 32767)
        return strdup ("BYLAYER");
      else if (handle->r11_idx == 32766)
        return strdup ("BYBLOCK");
    }
  // look for the _CONTROL table, and search for name in all entries
  ctrl = dwg_ctrl_table (dwg, table);
  if (!ctrl)
    { // TODO: silently search table_control. header_vars can be empty
      LOG_TRACE ("dwg_handle_name: Empty header_vars table %s\n", table);
      return 0;
    }
  obj = dwg_resolve_handle (dwg, ctrl->absolute_ref);
  if (!obj)
    {
      LOG_TRACE ("dwg_handle_name: Could not resolve table %s\n", table);
      return 0;
    }
  // if (obj->fixedtype == DWG_TYPE_DICTIONARY)
  //   return dwg_find_dicthandle_objname (dwg, ctrl, name);
  if (!dwg_obj_is_control (obj))
    {
      LOG_ERROR ("dwg_handle_name: Could not resolve CONTROL object %s "
                 "for table %s",
                 obj->name, table);
      return 0;
    }
  _obj = obj->tio.object->tio.APPID_CONTROL; // just a random type
  dwg_dynapi_entity_value (_obj, obj->name, "num_entries", &num_entries, NULL);
  if (!num_entries)
    return NULL;
  dwg_dynapi_entity_value (_obj, obj->name, "entries", &hdlv, NULL);
  if (!hdlv)
    return NULL;
  for (i = 0; i < num_entries; i++)
    {
      char *hdlname, *name;
      Dwg_Object *hobj;
      Dwg_Object_APPID *_o;
      int isnew = 0;
      bool ok;

      if (!hdlv[i])
        continue;
      hobj = dwg_resolve_handle (dwg, hdlv[i]->absolute_ref);
      // an entry may be the handle of an entity, which is no table record
      if (!hobj || hobj->supertype != DWG_SUPERTYPE_OBJECT || !hobj->tio.object
          || !hobj->tio.object->tio.APPID)
        continue;
      if (dwg->header.from_version > R_12)
        {
          if (hdlv[i]->absolute_ref != handle->absolute_ref)
            continue;
        }
      else
        {
          if (i != (BITCODE_BL)handle->r11_idx)
            continue;
        }
      _o = hobj->tio.object->tio.APPID;
      name = hobj->name;
      /* For BLOCK search the BLOCK entities instead.
         The BLOCK_HEADER has only the abbreviated name, but we want "*D30",
         not "*D" */
      if (strEQc (table, "BLOCK") && hobj->fixedtype == DWG_TYPE_BLOCK_HEADER)
        {
          Dwg_Object_BLOCK_HEADER *_bh = hobj->tio.object->tio.BLOCK_HEADER;
          Dwg_Object *bo = dwg_ref_object (dwg, _bh->block_entity);
          if (bo != NULL && bo->fixedtype == DWG_TYPE_BLOCK)
            {
              _o = (Dwg_Object_APPID *)bo->tio.entity->tio.BLOCK;
              name = bo->name;
            }
        }
      ok = dwg_dynapi_entity_utf8text (_o, name, "name", &hdlname, &isnew,
                                       NULL);
      LOG_HANDLE (" %s.%s[%d] => %s.name: %s\n", obj->name, "entries", i,
                  hobj->name, hdlname ? hdlname : "NULL");
      if (ok)
        {
          if (!isnew && hdlname)
            return strdup (hdlname);
          else
            return hdlname;
        }
      else
        return NULL;
    }
  return NULL;
}

/* Returns the string value of the member of the AcDbVariableDictionary, in
   any encoding. NULL if not found. The result is owned by the dwg, don't
   free it. The name is ascii. E.g. LIGHTINGUNITS => "0" */
EXPORT BITCODE_T
dwg_variable_dict (Dwg_Data *restrict dwg, const char *restrict name)
{
  BITCODE_H var_dict = NULL;
  BITCODE_H var;
  Dwg_Object *obj;
  Dwg_Object_DICTIONARYVAR *_obj;

  var_dict = dwg_find_dictionary (dwg, "AcDbVariableDictionary");
  if (!var_dict)
    return NULL;
  var = dwg_find_dicthandle (dwg, var_dict, name);
  if (!var)
    return NULL;
  obj = dwg_ref_object_silent (dwg, var);
  if (!obj || obj->fixedtype != DWG_TYPE_DICTIONARYVAR)
    return NULL;
  _obj = obj->tio.object->tio.DICTIONARYVAR;
  return _obj->strvalue;
}

/* Compares the string of a xdata resbuf with a UTF-8 string */
static bool
xdata_string_match (const Dwg_Resbuf *restrict xdata, int type,
                    const char *restrict str)
{
  if (xdata->type != type || !str)
    return 0;
  if (xdata->value.str.is_tu)
    {
      return xdata->value.str.u.wdata
             && bit_eq_TU (str, xdata->value.str.u.wdata);
    }
  else
    {
      char *data = xdata->value.str.u.data;
      char *u8;
      bool result;
      if (!data)
        return 0;
      // plain ASCII needs no conversion
      u8 = bit_TF_contains_high (data, strlen (data))
               ? bit_TV_to_utf8 (data, xdata->value.str.codepage)
               : data;
      result = u8 && strEQ (u8, str);
      if (u8 != data)
        free (u8);
      return result;
    }
}

static bool
is_extnames_xrecord (Dwg_Data *restrict dwg, Dwg_Object *restrict xrec,
                     Dwg_Object *restrict xdic)
{
  return (xrec && xdic && dwg && xrec->fixedtype == DWG_TYPE_XRECORD
          && xrec->tio.object->ownerhandle
          && xrec->tio.object->ownerhandle->absolute_ref == xdic->handle.value
          && xrec->tio.object->tio.XRECORD->num_xdata >= 2
          && xrec->tio.object->tio.XRECORD->xdata
          && xdata_string_match (xrec->tio.object->tio.XRECORD->xdata, 102,
                                 "EXTNAMES"));
}

// Return a table EXTNAME or NULL. extnames only exist for r13-r14 dwgs.
// As UTF-8, always a malloc'ed copy. Free it.
EXPORT char *
dwg_find_table_extname (Dwg_Data *restrict dwg, Dwg_Object *restrict obj)
{
  BITCODE_T name;
  char *u8name;
  Dwg_Object *xdic;
  Dwg_Object_DICTIONARY *_xdic;
  Dwg_Object_Ref *xdicref;
  Dwg_Object *xrec = NULL;
  Dwg_Object_XRECORD *_xrec;
  Dwg_Resbuf *xdata;
  BITCODE_BL i;

  // (GH #167) via DICTIONARY ACAD_XREC_ROUNDTRIP to XRECORD EXTNAMES
  if (!dwg_obj_is_table (obj))
    return NULL;
  // HACK: we can guarantee that the table name is always the first field. See
  // dwg_obj_table_get_name().
  name = obj->tio.object->tio.LAYER->name;
  xdicref = obj->tio.object->xdicobjhandle;
  if (!xdicref)
    return NULL;
  xdic = dwg_ref_object (dwg, xdicref);
  if (!xdic || xdic->fixedtype != DWG_TYPE_DICTIONARY)
    return NULL;
  _xdic = xdic->tio.object->tio.DICTIONARY;
  if (_xdic->numitems < 1 || !_xdic->texts || !_xdic->texts[0]
      || !_xdic->itemhandles)
    return NULL;
  if (!xdic->tio.object->ownerhandle
      || xdic->tio.object->ownerhandle->absolute_ref != obj->handle.value)
    return NULL;
  for (i = 0; i < _xdic->numitems; i++)
    {
      if (bit_eq_T (_xdic->texts[i], "ACAD_XREC_ROUNDTRIP"))
        break;
    }
  if (i == _xdic->numitems) // not found
    return NULL;
  xrec = dwg_ref_object (dwg, _xdic->itemhandles[i]);
  if (!xrec || !is_extnames_xrecord (dwg, xrec, xdic))
    return NULL;

  _xrec = xrec->tio.object->tio.XRECORD;
  xdata = _xrec->xdata;
  xdata = xdata->nextrb;
  if (xdata && xdata->type == 1) // pairs of 1: old name, 2: new name
    {
      // step to the matching name
      u8name = bit_T_to_utf8 (name);
    cmp:
      if (!xdata_string_match (xdata, 1, u8name))
        {
          xdata = xdata->nextrb;
          while (xdata && xdata->type != 1 && xdata->type != 102)
            xdata = xdata->nextrb;
          if (xdata)
            goto cmp;
        }
      bit_free_T_utf8 (u8name, name);
      if (!xdata)
        return NULL;
      xdata = xdata->nextrb;
      if (xdata && xdata->type == 2) // new name
        {
          char *data = xdata->value.str.u.data;
          char *u8;
          if (xdata->value.str.is_tu)
            return bit_TU_to_utf8 (xdata->value.str.u.wdata);
          if (!data)
            return NULL;
          // plain ASCII needs no conversion
          u8 = bit_TF_contains_high (data, strlen (data))
                   ? bit_TV_to_utf8 (data, xdata->value.str.codepage)
                   : data;
          return u8 == data ? strdup (data) : u8;
        }
    }

  return NULL;
}

static const Dwg_RGB_Palette rgb_palette[256] = {
  { 0x00, 0x00, 0x00 }, // 0
  { 0xFF, 0x00, 0x00 }, { 0xFF, 0xFF, 0x00 }, { 0x00, 0xFF, 0x00 },
  { 0x00, 0xFF, 0xFF }, { 0x00, 0x00, 0xFF }, // 5
  { 0xFF, 0x00, 0xFF }, { 0xFF, 0xFF, 0xFF }, { 0x80, 0x80, 0x80 },
  { 0xC0, 0xC0, 0xC0 }, { 0xFF, 0x00, 0x00 }, // 10
  { 0xFF, 0x7F, 0x7F }, { 0xA5, 0x00, 0x00 }, { 0xA5, 0x52, 0x52 },
  { 0x7F, 0x00, 0x00 }, { 0x7F, 0x3F, 0x3F }, // 15
  { 0x4C, 0x00, 0x00 }, { 0x4C, 0x26, 0x26 }, { 0x26, 0x00, 0x00 },
  { 0x26, 0x13, 0x13 }, { 0xFF, 0x3F, 0x00 }, // 20
  { 0xFF, 0x9F, 0x7F }, { 0xA5, 0x29, 0x00 }, { 0xA5, 0x67, 0x52 },
  { 0x7F, 0x1F, 0x00 }, { 0x7F, 0x4F, 0x3F }, // 25
  { 0x4C, 0x13, 0x00 }, { 0x4C, 0x2F, 0x26 }, { 0x26, 0x09, 0x00 },
  { 0x26, 0x17, 0x13 }, { 0xFF, 0x7F, 0x00 }, // 30
  { 0xFF, 0xBF, 0x7F }, { 0xA5, 0x52, 0x00 }, { 0xA5, 0x7C, 0x52 },
  { 0x7F, 0x3F, 0x00 }, { 0x7F, 0x5F, 0x3F }, // 35
  { 0x4C, 0x26, 0x00 }, { 0x4C, 0x39, 0x26 }, { 0x26, 0x13, 0x00 },
  { 0x26, 0x1C, 0x13 }, { 0xFF, 0xBF, 0x00 }, // 40
  { 0xFF, 0xDF, 0x7F }, { 0xA5, 0x7C, 0x00 }, { 0xA5, 0x91, 0x52 },
  { 0x7F, 0x5F, 0x00 }, { 0x7F, 0x6F, 0x3F }, // 45
  { 0x4C, 0x39, 0x00 }, { 0x4C, 0x42, 0x26 }, { 0x26, 0x1C, 0x00 },
  { 0x26, 0x21, 0x13 }, { 0xFF, 0xFF, 0x00 }, // 50
  { 0xFF, 0xFF, 0x7F }, { 0xA5, 0xA5, 0x00 }, { 0xA5, 0xA5, 0x52 },
  { 0x7F, 0x7F, 0x00 }, { 0x7F, 0x7F, 0x3F }, // 55
  { 0x4C, 0x4C, 0x00 }, { 0x4C, 0x4C, 0x26 }, { 0x26, 0x26, 0x00 },
  { 0x26, 0x26, 0x13 }, { 0xBF, 0xFF, 0x00 }, // 60
  { 0xDF, 0xFF, 0x7F }, { 0x7C, 0xA5, 0x00 }, { 0x91, 0xA5, 0x52 },
  { 0x5F, 0x7F, 0x00 }, { 0x6F, 0x7F, 0x3F }, // 65
  { 0x39, 0x4C, 0x00 }, { 0x42, 0x4C, 0x26 }, { 0x1C, 0x26, 0x00 },
  { 0x21, 0x26, 0x13 }, { 0x7F, 0xFF, 0x00 }, // 70
  { 0xBF, 0xFF, 0x7F }, { 0x52, 0xA5, 0x00 }, { 0x7C, 0xA5, 0x52 },
  { 0x3F, 0x7F, 0x00 }, { 0x5F, 0x7F, 0x3F }, // 75
  { 0x26, 0x4C, 0x00 }, { 0x39, 0x4C, 0x26 }, { 0x13, 0x26, 0x00 },
  { 0x1C, 0x26, 0x13 }, { 0x3F, 0xFF, 0x00 }, // 80
  { 0x9F, 0xFF, 0x7F }, { 0x29, 0xA5, 0x00 }, { 0x67, 0xA5, 0x52 },
  { 0x1F, 0x7F, 0x00 }, { 0x4F, 0x7F, 0x3F }, // 85
  { 0x13, 0x4C, 0x00 }, { 0x2F, 0x4C, 0x26 }, { 0x09, 0x26, 0x00 },
  { 0x17, 0x26, 0x13 }, { 0x00, 0xFF, 0x00 }, // 90
  { 0x7F, 0xFF, 0x7F }, { 0x00, 0xA5, 0x00 }, { 0x52, 0xA5, 0x52 },
  { 0x00, 0x7F, 0x00 }, { 0x3F, 0x7F, 0x3F }, // 95
  { 0x00, 0x4C, 0x00 }, { 0x26, 0x4C, 0x26 }, { 0x00, 0x26, 0x00 },
  { 0x13, 0x26, 0x13 }, { 0x00, 0xFF, 0x3F }, // 100
  { 0x7F, 0xFF, 0x9F }, { 0x00, 0xA5, 0x29 }, { 0x52, 0xA5, 0x67 },
  { 0x00, 0x7F, 0x1F }, { 0x3F, 0x7F, 0x4F }, // 105
  { 0x00, 0x4C, 0x13 }, { 0x26, 0x4C, 0x2F }, { 0x00, 0x26, 0x09 },
  { 0x13, 0x58, 0x17 }, { 0x00, 0xFF, 0x7F }, // 110
  { 0x7F, 0xFF, 0xBF }, { 0x00, 0xA5, 0x52 }, { 0x52, 0xA5, 0x7C },
  { 0x00, 0x7F, 0x3F }, { 0x3F, 0x7F, 0x5F }, // 115
  { 0x00, 0x4C, 0x26 }, { 0x26, 0x4C, 0x39 }, { 0x00, 0x26, 0x13 },
  { 0x13, 0x58, 0x1C }, { 0x00, 0xFF, 0xBF }, // 120
  { 0x7F, 0xFF, 0xDF }, { 0x00, 0xA5, 0x7C }, { 0x52, 0xA5, 0x91 },
  { 0x00, 0x7F, 0x5F }, { 0x3F, 0x7F, 0x6F }, // 125
  { 0x00, 0x4C, 0x39 }, { 0x26, 0x4C, 0x42 }, { 0x00, 0x26, 0x1C },
  { 0x13, 0x58, 0x58 }, { 0x00, 0xFF, 0xFF }, // 130
  { 0x7F, 0xFF, 0xFF }, { 0x00, 0xA5, 0xA5 }, { 0x52, 0xA5, 0xA5 },
  { 0x00, 0x7F, 0x7F }, { 0x3F, 0x7F, 0x7F }, // 135
  { 0x00, 0x4C, 0x4C }, { 0x26, 0x4C, 0x4C }, { 0x00, 0x26, 0x26 },
  { 0x13, 0x58, 0x58 }, { 0x00, 0xBF, 0xFF }, // 140
  { 0x7F, 0xDF, 0xFF }, { 0x00, 0x7C, 0xA5 }, { 0x52, 0x91, 0xA5 },
  { 0x00, 0x5F, 0x7F }, { 0x3F, 0x6F, 0x7F }, // 145
  { 0x00, 0x39, 0x4C }, { 0x26, 0x42, 0x7E }, { 0x00, 0x1C, 0x26 },
  { 0x13, 0x58, 0x58 }, { 0x00, 0x7F, 0xFF }, // 150
  { 0x7F, 0xBF, 0xFF }, { 0x00, 0x52, 0xA5 }, { 0x52, 0x7C, 0xA5 },
  { 0x00, 0x3F, 0x7F }, { 0x3F, 0x5F, 0x7F }, // 155
  { 0x00, 0x26, 0x4C }, { 0x26, 0x39, 0x7E }, { 0x00, 0x13, 0x26 },
  { 0x13, 0x1C, 0x58 }, { 0x00, 0x3F, 0xFF }, // 160
  { 0x7F, 0x9F, 0xFF }, { 0x00, 0x29, 0xA5 }, { 0x52, 0x67, 0xA5 },
  { 0x00, 0x1F, 0x7F }, { 0x3F, 0x4F, 0x7F }, // 165
  { 0x00, 0x13, 0x4C }, { 0x26, 0x2F, 0x7E }, { 0x00, 0x09, 0x26 },
  { 0x13, 0x17, 0x58 }, { 0x00, 0x00, 0xFF }, // 170
  { 0x7F, 0x7F, 0xFF }, { 0x00, 0x00, 0xA5 }, { 0x52, 0x52, 0xA5 },
  { 0x00, 0x00, 0x7F }, { 0x3F, 0x3F, 0x7F }, // 175
  { 0x00, 0x00, 0x4C }, { 0x26, 0x26, 0x7E }, { 0x00, 0x00, 0x26 },
  { 0x13, 0x13, 0x58 }, { 0x3F, 0x00, 0xFF }, // 180
  { 0x9F, 0x7F, 0xFF }, { 0x29, 0x00, 0xA5 }, { 0x67, 0x52, 0xA5 },
  { 0x1F, 0x00, 0x7F }, { 0x4F, 0x3F, 0x7F }, // 185
  { 0x13, 0x00, 0x4C }, { 0x2F, 0x26, 0x7E }, { 0x09, 0x00, 0x26 },
  { 0x17, 0x13, 0x58 }, { 0x7F, 0x00, 0xFF }, // 190
  { 0xBF, 0x7F, 0xFF }, { 0x52, 0x00, 0xA5 }, { 0x7C, 0x52, 0xA5 },
  { 0x3F, 0x00, 0x7F }, { 0x5F, 0x3F, 0x7F }, // 195
  { 0x26, 0x00, 0x4C }, { 0x39, 0x26, 0x7E }, { 0x13, 0x00, 0x26 },
  { 0x1C, 0x13, 0x58 }, { 0xBF, 0x00, 0xFF }, // 200
  { 0xDF, 0x7F, 0xFF }, { 0x7C, 0x00, 0xA5 }, { 0x91, 0x52, 0xA5 },
  { 0x5F, 0x00, 0x7F }, { 0x6F, 0x3F, 0x7F }, // 205
  { 0x39, 0x00, 0x4C }, { 0x42, 0x26, 0x4C }, { 0x1C, 0x00, 0x26 },
  { 0x58, 0x13, 0x58 }, { 0xFF, 0x00, 0xFF }, // 210
  { 0xFF, 0x7F, 0xFF }, { 0xA5, 0x00, 0xA5 }, { 0xA5, 0x52, 0xA5 },
  { 0x7F, 0x00, 0x7F }, { 0x7F, 0x3F, 0x7F }, // 215
  { 0x4C, 0x00, 0x4C }, { 0x4C, 0x26, 0x4C }, { 0x26, 0x00, 0x26 },
  { 0x58, 0x13, 0x58 }, { 0xFF, 0x00, 0xBF }, // 220
  { 0xFF, 0x7F, 0xDF }, { 0xA5, 0x00, 0x7C }, { 0xA5, 0x52, 0x91 },
  { 0x7F, 0x00, 0x5F }, { 0x7F, 0x3F, 0x6F }, // 225
  { 0x4C, 0x00, 0x39 }, { 0x4C, 0x26, 0x42 }, { 0x26, 0x00, 0x1C },
  { 0x58, 0x13, 0x58 }, { 0xFF, 0x00, 0x7F }, // 230
  { 0xFF, 0x7F, 0xBF }, { 0xA5, 0x00, 0x52 }, { 0xA5, 0x52, 0x7C },
  { 0x7F, 0x00, 0x3F }, { 0x7F, 0x3F, 0x5F }, // 235
  { 0x4C, 0x00, 0x26 }, { 0x4C, 0x26, 0x39 }, { 0x26, 0x00, 0x13 },
  { 0x58, 0x13, 0x1C }, { 0xFF, 0x00, 0x3F }, // 240
  { 0xFF, 0x7F, 0x9F }, { 0xA5, 0x00, 0x29 }, { 0xA5, 0x52, 0x67 },
  { 0x7F, 0x00, 0x1F }, { 0x7F, 0x3F, 0x4F }, // 245
  { 0x4C, 0x00, 0x13 }, { 0x4C, 0x26, 0x2F }, { 0x26, 0x00, 0x09 },
  { 0x58, 0x13, 0x17 }, { 0x33, 0x33, 0x33 }, // 250, grays as AutoCAD
  { 0x50, 0x50, 0x50 }, { 0x69, 0x69, 0x69 }, { 0x82, 0x82, 0x82 },
  { 0xBE, 0xBE, 0xBE }, { 0xFF, 0xFF, 0xFF }, // 255
};

EXPORT const Dwg_RGB_Palette *
dwg_rgb_palette (void)
{
  return rgb_palette;
}

EXPORT BITCODE_BL
dwg_rgb_palette_index (BITCODE_BS index)
{
  // BS in unsigned
  if (index >= 256)
    return 0;
  else
    {
      Dwg_RGB_Palette rgb;
      assert (index < 256);
      rgb = rgb_palette[index];
      return (rgb.r << 16) | (rgb.g << 8) | rgb.b;
    }
}

EXPORT BITCODE_BS
dwg_find_color_index (BITCODE_BL rgb)
{
  Dwg_RGB_Palette pal;
  rgb &= 0x00ffffff;
  pal.r = (rgb >> 16) & 0xFF;
  pal.g = (rgb >> 8) & 0xFF;
  pal.b = rgb & 0xFF;
  // linear search is good enough for 256. the palette is unsorted.
  for (BITCODE_BS i = 0; i < 256; i++)
    {
      if (memcmp (&pal, &rgb_palette[i], 3) == 0)
        return i;
    }
  return 256;
}

// the names of the DWG_ERR_* bits
static const char *const dwg_err_names[]
    = { "WRONGCRC",         "NOTYETSUPPORTED", "UNHANDLEDCLASS",
        "INVALIDTYPE",      "INVALIDHANDLE",   "INVALIDEED",
        "VALUEOUTOFBOUNDS", "CLASSESNOTFOUND", "SECTIONNOTFOUND",
        "PAGENOTFOUND",     "INTERNALERROR",   "INVALIDDWG",
        "IOERROR",          "OUTOFMEM" };
#define NUM_DWG_ERR_NAMES                                                     \
  (sizeof (dwg_err_names) / sizeof (dwg_err_names[0]))

// print errors as string to stderr
EXPORT void
dwg_errstrings (int error)
{
  unsigned i;
  for (i = 0; i < NUM_DWG_ERR_NAMES; i++)
    {
      // -- critical --
      if (1 << i == DWG_ERR_CRITICAL && error >= DWG_ERR_CRITICAL)
        HANDLER (OUTPUT, "\nCritical: ");
      if (error & (1 << i))
        HANDLER (OUTPUT, "%s ", dwg_err_names[i]);
    }
  HANDLER (OUTPUT, "\n");
}

EXPORT const char *
dwg_errstr (const int error)
{
  // all 14 names with a space each: 180
  static char buf[192];
  size_t n = 0;
  unsigned i;
  for (i = 0; i < NUM_DWG_ERR_NAMES; i++)
    {
      if (error & (1 << i))
        {
          const size_t len = strlen (dwg_err_names[i]);
          if (n)
            buf[n++] = ' ';
          memcpy (&buf[n], dwg_err_names[i], len);
          n += len;
        }
    }
  buf[n] = '\0';
  return buf;
}

EXPORT int
dwg_last_error (const Dwg_Data *dwg)
{
  return dwg ? dwg->last_error : 0;
}

EXPORT const char *
dwg_last_errmsg (const Dwg_Data *dwg)
{
  return dwg ? dwg->last_errmsg : NULL;
}

EXPORT void
dwg_clear_error (Dwg_Data *dwg)
{
  if (!dwg)
    return;
  free (dwg->last_errmsg);
  dwg->last_errmsg = NULL;
  dwg->last_error = 0;
}

// return name of color.method
EXPORT const char *
dwg_color_method_name (unsigned m)
{
  switch (m)
    {
    case 0xc0:
      return "ByLayer";
    case 0xc1:
      return "ByBlock";
    case 0xc2:
      return "entity (default)";
    case 0xc3:
      return "Truecolor";
    case 0xc5:
      return "Foreground";
    case 0xc8:
      return "none";
    default:
      return "";
    }
}

// not utf-8 converted, native (TV or TU)
const char *
dwg_ref_objname (const Dwg_Data *restrict dwg, Dwg_Object_Ref *restrict ref)
{
  Dwg_Object *restrict obj = dwg_ref_object_silent ((Dwg_Data *)dwg, ref);
  return obj ? obj->name : "";
}

// supports tables entries and everything with a name.
// r2007 names are returned as malloc'ed utf-8
// TV names in the resp. charset.
ATTRIBUTE_MALLOC
const char *
dwg_ref_tblname (const Dwg_Data *restrict dwg, Dwg_Object_Ref *restrict ref,
                 int *alloced)
{
  const char *restrict name = dwg_dynapi_handle_name (dwg, ref, alloced);
  if (!name)
    *alloced = 0;
  return name ? name : "";
}

static Dwg_Object *
search_r11_section (const Dwg_Data *dwg,
                    const Dwg_Entity_Sections jump_section,
                    const BITCODE_RL jump_address)
{
  BITCODE_RL section_addr, abs_addr;
  switch (jump_section)
    {
    case DWG_ENTITY_SECTION:
      // absolute, only the other two are offsets into their section
      section_addr = 0;
      break;
    case DWG_BLOCKS_SECTION:
      section_addr = dwg->header.blocks_start;
      break;
    case DWG_EXTRA_SECTION:
      section_addr = dwg->header.extras_start;
      break;
    default:
      LOG_ERROR ("Invalid jump_section %u", jump_section);
      section_addr = 0;
    }
  abs_addr = jump_address + section_addr;
  loglevel = dwg->opts & DWG_OPTS_LOGLEVEL;
  LOG_HANDLE ("resolve JUMP %u %x => addr %x\n", jump_section, jump_address,
              abs_addr);
  for (BITCODE_BL i = 0; i < dwg->num_objects; i++)
    {
      Dwg_Object *obj = &dwg->object[i];
      if (obj->address == abs_addr)
        return obj;
    }
  LOG_WARN ("JUMP %u %x not found", jump_section, jump_address);
  return NULL;
}

EXPORT Dwg_Object *
dwg_resolve_jump (const Dwg_Object *obj)
{
  Dwg_Entity_JUMP *_obj = obj->tio.entity->tio.JUMP;
  if (obj->fixedtype != DWG_TYPE_JUMP)
    return (Dwg_Object *)obj;
  else
    return search_r11_section (obj->parent, _obj->jump_entity_section,
                               _obj->jump_address);
}

EXPORT BITCODE_RLL
dwg_next_handseed (Dwg_Data *dwg)
{
  if (dwg->header_vars.HANDSEED && dwg->header_vars.HANDSEED->absolute_ref)
    {
      BITCODE_RLL seed;
      seed = dwg->header_vars.HANDSEED->absolute_ref + 1;
      // skip handles already in the object_map (GH #1229)
      if (dwg->object_map)
        {
          while (hash_get (dwg->object_map, seed) != HASH_NOT_FOUND)
            seed++;
        }
      dwg->header_vars.HANDSEED->absolute_ref
          = dwg->header_vars.HANDSEED->handleref.value = seed;
      dwg->auxheader.HANDSEED = seed;
      return seed;
    }
  else
    return dwg_next_handle (dwg);
}

EXPORT BITCODE_RLL
dwg_next_handle (const Dwg_Data *dwg)
{
  long j;
  BITCODE_RLL seed = 0;
  // check the objects for the highest handle
  for (j = dwg->num_objects; j > 0; j--)
    {
      Dwg_Object *o = &dwg->object[j - 1];
      if (o && o->handle.value > seed)
        seed = o->handle.value;
    }
  // compare against relative handles (deleted and purged?)
  LOG_INSANE ("compute HANDSEED " FORMAT_HV, seed);
  for (BITCODE_BL i = 0; i < dwg->num_object_refs; i++)
    {
      Dwg_Object_Ref *ref = dwg->object_ref[i];
      if (ref && ref->absolute_ref > seed)
        seed = ref->absolute_ref;
    }
  LOG_INSANE (" => " FORMAT_HV "\n", seed + 1);
  return seed + 1;
}

// on init some handles have holes on purpose.
void dwg_set_next_hdl (Dwg_Data *dwg, const BITCODE_RLL value);
void dwg_set_next_objhandle (Dwg_Object *obj);

void
dwg_set_next_hdl (Dwg_Data *dwg, const BITCODE_RLL value)
{
  dwg->next_hdl = value;
}

static void
dwg_init_handseed (Dwg_Data *dwg)
{
  if (!dwg->num_objects)
    {
      dwg->header_vars.HANDSEED = dwg_add_handleref (dwg, 0, 0xC, NULL);
      return;
    }
  else
    {
      Dwg_Object *lastobj = &dwg->object[dwg->num_objects - 1];
      /* ADD_OBJECT might have just added a zeroed object */
      if (!lastobj->handle.value && dwg->num_objects > 1)
        lastobj = &dwg->object[dwg->num_objects - 2];
      dwg->header_vars.HANDSEED
          = dwg_add_handleref (dwg, 0, lastobj->handle.value + 1, NULL);
    }
}

void
dwg_set_next_objhandle (Dwg_Object *obj)
{
  Dwg_Data *dwg = obj->parent;
  BITCODE_RLL seed;
  if (dwg->next_hdl)
    {
      /* Check that the candidate handle is not already in use.
         When a table record is added after the main DXF import pass,
         next_hdl may point to a handle already owned by another object.  */
      if (dwg->object_map
          && hash_get (dwg->object_map, dwg->next_hdl) != HASH_NOT_FOUND)
        {
          LOG_WARN ("next_hdl " FORMAT_HV " already in object_map",
                    dwg->next_hdl);
          dwg->next_hdl = 0;
        }
      else
        {
          obj->handle.value = dwg->next_hdl;
          dwg_set_handle_size (&obj->handle);
          hash_set (dwg->object_map, obj->handle.value, (uint64_t)obj->index);
          dwg->next_hdl = 0;
          return;
        }
    }
  seed = dwg_new_handseed (dwg);
  if (!dwg->object_map)
    dwg->object_map = hash_new (200);
  else
    {
      bool found = true;
      while (found)
        {
          uint64_t i = hash_get (dwg->object_map, seed);
          if (i != HASH_NOT_FOUND)
            {
              LOG_WARN ("HANDSEED " FORMAT_HV " already exists: " FORMAT_BLL,
                        seed, i);
              seed = dwg_new_handseed (dwg);
            }
          else
            found = false;
        }
    }
  obj->handle.value = seed;
  dwg_set_handle_size (&obj->handle);
  hash_set (dwg->object_map, obj->handle.value, (uint64_t)obj->index);
}

// <path-to>/dxf.ext => copy of "dxf", "ext"
// returns a malloc'ed copy of basename without extension, and
// sets ext to the char behind the last "." of basename
ATTRIBUTE_MALLOC
char *
split_filepath (const char *filepath, char **extp)
{
  char *copy, *base, *dot;
  // int len;
#ifndef HAVE_NONNULL
  if (!filepath)
    return NULL;
#endif
  copy = strdup (filepath);
  // basename ("") returns the static ".", longer than the copy
  if (!copy || !*copy)
    return copy;
#ifdef HAVE_BASENAME
  base = basename (copy);
#else
  base = strrchr (copy, '/');
#endif
  if (!base)
    base = copy;
  else if (base != copy) // skip the directory, so that the copy is free'able
    {
      if (*base == '/')
        base++;
      memmove (copy, base, strlen (base) + 1);
      base = copy;
    }
  // len = strlen (base);
  if ((dot = strrchr (base, '.')) && *dot)
    {
      *extp = dot + 1;
      *dot = '\0';
    }
  return base;
}

// The number of the header variables of a pre-R13 version, as written by
// AutoCAD.
static void
default_numheader_vars (Dwg_Data *dwg, const Dwg_Version_Type version)
{
  if (version < R_2_20b)
    ;
  else if (version <= R_2_20b)
    dwg->header.numheader_vars = 74;
  else if (version <= R_2_22)
    dwg->header.numheader_vars = 83;
  else if (version <= R_2_4)
    dwg->header.numheader_vars = 101;
  else if (version <= R_2_5)
    dwg->header.numheader_vars = 104;
  // dead code
  else if (version <= R_2_5 && dwg->header.maint_version > 9)
    dwg->header.numheader_vars = 114;
  else if (version <= R_2_6)
    dwg->header.numheader_vars = 120;
  // dead code
  else if (version <= R_2_6 && dwg->header.maint_version > 10)
    dwg->header.numheader_vars = 122;
  else if (version <= R_9)
    dwg->header.numheader_vars = 129;
  else if (version <= R_9c1)
    dwg->header.numheader_vars = 158;
  else if (version <= R_10)
    dwg->header.numheader_vars = 160;
  else if (version < R_11)
    dwg->header.numheader_vars = 204;
  else if (version <= R_13b1)
    dwg->header.numheader_vars = 205;
}

int
dwg_sections_init (Dwg_Data *dwg)
{
  loglevel = dwg->opts & DWG_OPTS_LOGLEVEL;
  // num_sections: how many sections we need to allocate internally (with
  // holes)
  if (dwg->header.version < R_13b1)
    {
      // a R13+ source has its own section counts, e.g. 30 with r2004+, and
      // another pre-R13 version its own header variables and tables
      if (dwg->header.from_version != dwg->header.version)
        dwg->header.num_sections = dwg->header.sections
            = dwg->header.numheader_vars = 0;
      if (!dwg->header.numheader_vars)
        default_numheader_vars (dwg, dwg->header.version);
      if (!dwg->header.num_sections)
        dwg->header.num_sections = 5;
      if (!dwg->header.sections)
        dwg->header.sections = 5;
      // HEADER.sections is always 3 or 5 even if it needs to be 8 or 10,
      // probably because the additional sections are embedded in HEADER_VARS.
      // 5 tables + header + block. VIEW = 6
      if (dwg->header.numheader_vars > 129) // r10
        // UCS, VPORT
        dwg->header.num_sections += 2;
      if (dwg->header.numheader_vars > 158) // r10 one
        // APPID
        dwg->header.num_sections += 1;
      if (dwg->header.numheader_vars > 160) // r11
        // DIMSTYLE, VX
        dwg->header.num_sections += 2;
      // and there is one hole 1,2,3,5,6 we need to skip over.
      dwg->header.num_sections += 1;
    }
  else
    {
      /* section 0: header vars
       *         1: class section
       *         2: object map (i.e. handles)
       *         3: optional ObjFreeSpace (r13+, no sentinels) + 2ndheader
       * (r13+, sentinels) 4: optional: Template (MEASUREMENT) 5: optional:
       * AuxHeader (no sentinels, since R_2000b) 6: optional: THUMBNAIL (not a
       * section, but treated as one)
       */
      if (!dwg->header.num_sections
          || ((dwg->header.from_version > R_2000)
              != (dwg->header.version > R_2000)))
        {
          dwg->header.num_sections = dwg->header.version < R_13c3    ? 3
                                     : dwg->header.version < R_2000b ? 5
                                                                     : 6;
          if (dwg->header.num_sections == 3 && dwg->objfreespace.numnums)
            dwg->header.num_sections = 5;
        }
      if (!dwg->header.sections
          || ((dwg->header.from_version > R_2000)
              != (dwg->header.version > R_2000)))
        // ODA writes zeros
        dwg->header.sections = dwg->header.num_sections;
      // newer DWG's have proper HEADER.sections
      if (dwg->header.num_sections != dwg->header.sections)
        dwg->header.num_sections = dwg->header.sections;
    }
  LOG_TRACE ("num_sections => " FORMAT_RL "\n", dwg->header.num_sections);
  if (dwg->header.num_sections < 3)
    {
      LOG_ERROR ("Not enough sections: " FORMAT_RL, dwg->header.num_sections);
      return DWG_ERR_INVALIDDWG;
    }
  else if (dwg->header.num_sections > 28)
    {
      LOG_ERROR ("Too many sections: " FORMAT_RL, dwg->header.num_sections);
      return DWG_ERR_INVALIDDWG;
    }

  free (dwg->header.section);
  // zero-based, including THUMBNAIL
  dwg->header.section = (Dwg_Section *)calloc (dwg->header.num_sections + 2,
                                               sizeof (Dwg_Section));
  if (!dwg->header.section)
    {
      LOG_ERROR ("Out of memory");
      return DWG_ERR_OUTOFMEM;
    }
  return 0;
}

void
dwg_log_proxyflag (const int _loglevel, const int maxlevel,
                   const BITCODE_BS flag)
{
  if (flag > 0 && _loglevel >= maxlevel)
    {
      if (flag & 1)
        HANDLER (OUTPUT, "  erase allowed (1)\n");
      if (flag & 2)
        HANDLER (OUTPUT, "  transform allowed (2)\n");
      if (flag & 4)
        HANDLER (OUTPUT, "  color change allowed (4)\n");
      if (flag & 8)
        HANDLER (OUTPUT, "  layer change allowed (8)\n");
      if (flag & 16)
        HANDLER (OUTPUT, "  LTYPE change allowed (16)\n");
      if (flag & 32)
        HANDLER (OUTPUT, "  LTYPE.scale change allowed (32)\n");
      if (flag & 64)
        HANDLER (OUTPUT, "  visibility change allowed (64)\n");
      if (flag & 128)
        HANDLER (OUTPUT, "  PLOTSTYLE.name change allowed (128)\n");
      if (flag & 256)
        HANDLER (OUTPUT, "  layer change allowed (256)\n");
      if (flag & 512)
        HANDLER (OUTPUT, "  layer change allowed (512)\n");
      if (flag & 1024)
        HANDLER (OUTPUT, "  Disables proxy warning dialog (1024)\n");
      if (flag == 32768)
        HANDLER (OUTPUT, "  is R13 format proxy (32768)\n");
    }
}

void
dwg_log_dataflags (const int _loglevel, const int maxlevel,
                   const BITCODE_RC flag)
{
  if (flag > 0 && _loglevel >= maxlevel)
    {
      if (flag & 1)
        HANDLER (OUTPUT, "  elevation (1)\n");
      if (flag & 2)
        HANDLER (OUTPUT, "  alignment_pt (2)\n");
      if (flag & 4)
        HANDLER (OUTPUT, "  oblique_angle (4)\n");
      if (flag & 8)
        HANDLER (OUTPUT, "  rotation (8)\n");
      if (flag & 16)
        HANDLER (OUTPUT, "  width_factor (16)\n");
      if (flag & 32)
        HANDLER (OUTPUT, "  generation (32)\n");
      if (flag & 64)
        HANDLER (OUTPUT, "  horiz_alignment (64)\n");
      if (flag & 128)
        HANDLER (OUTPUT, "  vert_alignment (128)\n");
    }
}

bool
dwg_has_eed_appid (Dwg_Object_Object *restrict obj, const BITCODE_RLL absref)
{
  if (!obj->num_eed)
    return false;
  for (unsigned i = 0; i < obj->num_eed; i++)
    if (obj->eed[i].handle.value == absref)
      return true;
  return false;
}

// Note that ODA doesn't spec it. ODA's code does take bit 1 from
// path_type instead
// Hook lines appears if the last leader line segment is at an angle
// greater than 15 degrees from horizontal.  If the leader has no
// annotation (annot_type & 0x3) or a spline path (path_type & 0x1),
// it has no hook line.
void
dwg_calc_hookline_on (Dwg_Entity_LEADER *_obj)
{
  const double hookline_offsetR = M_PI / 12;
  double angleR = M_PI / 2;
  if (_obj->num_points > 2)
    {
      BITCODE_3DPOINT pt1 = _obj->points[_obj->num_points - 2];
      BITCODE_3DPOINT pt2 = _obj->points[_obj->num_points - 1];
      angleR = atan2 (pt1.y - pt2.y, pt1.x - pt2.x);
    }
  _obj->hookline_on = (_obj->annot_type & 0x3 || _obj->path_type & 0x1
                       || fabs (angleR) <= hookline_offsetR
                       || fabs (angleR - M_PI) <= hookline_offsetR)
                          ? 0
                          : 1;
}

EXPORT int
dwg_supports_eed (const Dwg_Data *dwg)
{
  return dwg->header.version >= R_11;
}

EXPORT int
dwg_supports_obj (const Dwg_Data *restrict dwg, const Dwg_Object *restrict obj)
{
  const Dwg_Object_Type type = obj->fixedtype;
  Dwg_Version_Type ver;
  if (type == DWG_TYPE_UNUSED || type == DWG_TYPE_UNKNOWN_OBJ
      || type == DWG_TYPE_UNKNOWN_ENT || type == DWG_TYPE_FREED)
    return 0;
  ver = dwg->header.version;
  if (type > DWG_TYPE_GROUP)
    {
      // WIPEOUT causes hang, TABLEGEOMETRY crash on encode
      if (dwg->opts & DWG_OPTS_IN
          && (/*type == DWG_TYPE_WIPEOUT || */ type == DWG_TYPE_TABLEGEOMETRY))
        return 0;
      return ver >= R_13b1 && is_type_stable (type);
    }
  else if (type == DWG_TYPE_GROUP)
    return ver >= R_13b1;
  /*
  else if (type == DWG_TYPE_LWPOLYLINE)
    return ver >= R_13b1;
  else if (type == DWG_TYPE_REGION || type == DWG_TYPE__3DSOLID
           || type == DWG_TYPE_BODY)
    return ver >= R_13b1;
  else if (type == DWG_TYPE_RAY || type == DWG_TYPE_XLINE
           || type == DWG_TYPE_ELLIPSE)
    return ver >= R_13b1;
  else if (type == DWG_TYPE_DICTIONARY || type == DWG_TYPE_OLEFRAME
           || type == DWG_TYPE_MTEXT || type == DWG_TYPE_LEADER
           || type == DWG_TYPE_TOLERANCE || type == DWG_TYPE_MLINE)
    return ver >= R_13b1;
  else if (type == DWG_TYPE_HATCH || type == DWG_TYPE_XRECORD
           || type == DWG_TYPE_PLACEHOLDER || type == DWG_TYPE_VBA_PROJECT
           || type == DWG_TYPE_LAYOUT || type == DWG_TYPE_PROXY_ENTITY
           || type == DWG_TYPE_PROXY_OBJECT)
    return ver >= R_13b1;
  */
  // preR13:
  else if (type == DWG_TYPE_JUMP)
    return ver >= R_2_20b && ver < R_13b1;
  else if (type == DWG_TYPE__3DLINE)
    return ver >= R_2_4 && ver <= R_10;
  else if (type == DWG_TYPE_LOAD)
    return ver < R_2_20b;
  else if (type == DWG_TYPE_ENDREP || type == DWG_TYPE_REPEAT)
    return ver < R_2_10;
  else if (type == DWG_TYPE_ATTRIB || type == DWG_TYPE_ATTDEF)
    return ver >= R_2_20b;
  else if (type == DWG_TYPE_VPORT || type == DWG_TYPE_VPORT_CONTROL
           || type == DWG_TYPE_UCS || type == DWG_TYPE_UCS_CONTROL)
    return ver >= R_10;
  else if (type == DWG_TYPE_APPID || type == DWG_TYPE_APPID_CONTROL
           || type == DWG_TYPE_DIMSTYLE || type == DWG_TYPE_DIMSTYLE_CONTROL)
    return ver >= R_11;
  else if (type == DWG_TYPE_VX_TABLE_RECORD || type == DWG_TYPE_VX_CONTROL)
    return ver >= R_11 && ver < R_2004;
  else if (type == DWG_TYPE__3DFACE)
    return ver >= R_2_20b;
  else if (type == DWG_TYPE_DIMENSION_RADIUS
           || type == DWG_TYPE_DIMENSION_ORDINATE
           || type == DWG_TYPE_DIMENSION_LINEAR
           || type == DWG_TYPE_DIMENSION_ALIGNED
           || type == DWG_TYPE_DIMENSION_ANG3PT
           || type == DWG_TYPE_DIMENSION_ANG2LN
           || type == DWG_TYPE_DIMENSION_RADIUS
           || type == DWG_TYPE_DIMENSION_DIAMETER)
    return ver >= R_2_20b;
  else if (type == DWG_TYPE_POLYLINE_2D || type == DWG_TYPE_POLYLINE_3D
           || type == DWG_TYPE_POLYLINE_MESH || type == DWG_TYPE_POLYLINE_PFACE
           || type == DWG_TYPE_VERTEX_2D || type == DWG_TYPE_VERTEX_3D
           || type == DWG_TYPE_VERTEX_MESH || type == DWG_TYPE_VERTEX_PFACE
           || type == DWG_TYPE_VERTEX_PFACE_FACE || type == DWG_TYPE_SEQEND)
    return ver >= R_2_20b;
  else if (type == DWG_TYPE_MINSERT)
    return ver >= R_2_20b;
  else if (type == DWG_TYPE_SPLINE)
    return ver >= R_9;
  return 1;
}

static const void *
bsearch_ex (const void *pKey, const void *pBase, size_t numBase,
            size_t nItemWidth,
            int (*compare) (const void *pItemL, const void *pItemR),
            const void **ppBefore)
{
  size_t numNow = numBase;
  char *pLo = (char *)pBase;
  char *pHi;
  if (NULL != ppBefore)
    {
      *ppBefore = NULL;
    }
  if (0 == numBase)
    {
      return NULL;
    }
  pHi = (char *)pBase + (numNow - 1) * nItemWidth;
  for (; pLo <= pHi;)
    {
      if (0 == numNow)
        {
          break;
        }
      if (1 == numNow)
        {
          if (0 == compare (pKey, pLo))
            {
              // pKey == pLo
              return pLo;
            }
          break;
        }
      else
        {
          size_t numHalf;
          char *pMid = NULL;
          int result;

          numHalf = numNow / 2;
          pMid = pLo + (numNow & 1 ? numHalf : (numHalf - 1)) * nItemWidth;
          result = compare (pKey, pMid);
          if (0 == result)
            {
              // pKey == pMid
              return pMid;
            }
          if (result < 0)
            {
              // pKey < pMid
              pHi = pMid - nItemWidth;
              numNow = numNow & 1 ? numHalf : numHalf - 1;
            }
          else
            {
              // pKey > pMid
              pLo = pMid + nItemWidth;
              numNow = numHalf;
            }
        }
    }
  if (NULL != ppBefore)
    {
      if (compare (pKey, pLo) > 0)
        {
          // pKey > pLo
          pLo += nItemWidth;
          if (pLo < (char *)pBase + numBase * nItemWidth)
            {
              *ppBefore = pLo;
            }
        }
      else
        {
          // pKey < pLo
          *ppBefore = pLo;
        }
    }
  return NULL;
}

static int
Ref_cmp (const void *key, const void *elem)
{
  const Dwg_Object_Ref *pKey = (const Dwg_Object_Ref *)key;
  const Dwg_Object_Ref *pR = *(const Dwg_Object_Ref **)elem;
  // absolute_ref as the primary key: a new ref (highest handle so far)
  // lands at the end, so ordered_ref_add's memmove copies nothing.
  int retVal = pKey->absolute_ref > pR->absolute_ref    ? 1
               : pKey->absolute_ref == pR->absolute_ref ? 0
                                                        : -1;
  if (0 != retVal)
    return retVal;
  return (int)pKey->handleref.code - (int)pR->handleref.code;
}

void
ordered_ref_add (Dwg_Data *dwg, Dwg_Object_Ref *ref)
{
  Dwg_Object_Ref **pBefore = NULL;
  Dwg_Object_Ref **pFound = NULL;
  if (DWG_HDL_OWNER != ref->handleref.code
      && DWG_HDL_SOFTOWN != ref->handleref.code
      && DWG_HDL_HARDOWN != ref->handleref.code
      && DWG_HDL_SOFTPTR != ref->handleref.code
      && DWG_HDL_HARDPTR != ref->handleref.code)
    {
      return;
    }
  if ((BITCODE_BL)-1 == dwg->num_object_ordered_refs)
    {
      return;
    }
  if (0 == dwg->num_object_ordered_refs)
    {
      dwg->object_ordered_ref = (Dwg_Object_Ref **)calloc (
          REFS_PER_REALLOC, sizeof (Dwg_Object_Ref *));
    }
  else
    {
      if (0 == (dwg->num_object_ordered_refs % REFS_PER_REALLOC))
        {
          Dwg_Object_Ref **pNew = (Dwg_Object_Ref **)realloc (
              dwg->object_ordered_ref,
              sizeof (Dwg_Object_Ref *)
                  * (dwg->num_object_ordered_refs + REFS_PER_REALLOC));
          if (NULL == pNew)
            {
              // realloc failure,back to linear search
              if (NULL != dwg->object_ordered_ref)
                {
                  free (dwg->object_ordered_ref);
                  dwg->object_ordered_ref = NULL;
                }
              dwg->num_object_ordered_refs = (BITCODE_BL)-1;
              return;
            }
          else
            {
              dwg->object_ordered_ref = pNew;
              memset (&dwg->object_ordered_ref[dwg->num_object_ordered_refs],
                      0, REFS_PER_REALLOC * sizeof (Dwg_Object_Ref *));
            }
        }
    }
  pFound = (Dwg_Object_Ref **)bsearch_ex (
      ref, dwg->object_ordered_ref, dwg->num_object_ordered_refs,
      sizeof (Dwg_Object_Ref *), Ref_cmp, (const void **)&pBefore);
  if (NULL == pFound)
    {
      // OK, no duplicates
      if (NULL != pBefore)
        {
          // Find the insertion point and insert before it
          size_t numCopy = dwg->num_object_ordered_refs
                           - (pBefore - dwg->object_ordered_ref);
          memmove (&pBefore[1], pBefore, sizeof (Dwg_Object_Ref *) * numCopy);
          *pBefore = ref;
        }
      else
        {
          // The new key is the largest and attached to the last
          dwg->object_ordered_ref[dwg->num_object_ordered_refs] = ref;
        }
      dwg->num_object_ordered_refs++;
    }
  else
    {
      // Duplicate (code, absref) pair. This DOES happen: dwg_add_handleref
      // only dedupes via ordered_ref_find on some paths (e.g. obj == NULL),
      // yet always calls ordered_ref_add. Disabling the index here demoted
      // every later lookup to a linear scan over all refs — quadratic DXF
      // import (minutes for a 19 MB file). Refs with the same key are
      // interchangeable by design (the dedupe branch returns any of them),
      // so just skip the duplicate and keep the index alive.
      return;
    }
}

static int
Ref_sort_cmp (const void *a, const void *b)
{
  return Ref_cmp (*(const Dwg_Object_Ref **)a, b);
}

/* The order again, after references got another handle. */
void
ordered_ref_sort (Dwg_Data *dwg)
{
  if (dwg->object_ordered_ref
      && dwg->num_object_ordered_refs != (BITCODE_BL)-1)
    qsort (dwg->object_ordered_ref, dwg->num_object_ordered_refs,
           sizeof (Dwg_Object_Ref *), Ref_sort_cmp);
}

const Dwg_Object_Ref *
ordered_ref_find (Dwg_Data *dwg, const BITCODE_RC code,
                  const BITCODE_RLL absref)
{
  Dwg_Object_Ref nKey;
  if (0 == dwg->num_object_refs)
    {
      return NULL;
    }

  nKey.handleref.code = code;
  nKey.absolute_ref = absref;

  // bsearch first, if possible and useful
  if (dwg->object_ordered_ref && dwg->num_object_ordered_refs > 4)
    {
      Dwg_Object_Ref **pFound = (Dwg_Object_Ref **)bsearch (
          &nKey, dwg->object_ordered_ref, dwg->num_object_ordered_refs,
          sizeof (Dwg_Object_Ref *), Ref_cmp);
      if (NULL != pFound)
        {
          return *pFound;
        }
      return NULL;
    }

  // lsearch, if can't bsearch
  for (BITCODE_BL i = 0; i < dwg->num_object_refs; i++)
    {
      const Dwg_Object_Ref *pRef = dwg->object_ref[i];
      if (0 == Ref_cmp (&nKey, &pRef))
        {
          return pRef;
        }
    }

  return NULL;
}

/* Entity (proxy) graphics, ODA chapter 29. The graphics data of an entity, the
   preview of the common entity data (DXF 92/310 for entities), starts with
   RL size (of all, with these two RL) and RL number of chunks, followed by the
   chunks RL size (with the 8 byte chunk header), RL type, and the payload. */
typedef struct
{
  const unsigned char *p; // payload start
  size_t pos;
  size_t end;
} Gfx_Reader;

static bool
gfx_need (const Gfx_Reader *restrict r, const size_t n)
{
  return n <= r->end && r->pos <= r->end - n;
}

static bool
gfx_RL (Gfx_Reader *restrict r, BITCODE_RL *restrict out)
{
  if (!gfx_need (r, 4))
    return false;
  *out = (BITCODE_RL)r->p[r->pos] | ((BITCODE_RL)r->p[r->pos + 1] << 8)
         | ((BITCODE_RL)r->p[r->pos + 2] << 16)
         | ((BITCODE_RL)r->p[r->pos + 3] << 24);
  r->pos += 4;
  return true;
}

static bool
gfx_RD (Gfx_Reader *restrict r, BITCODE_RD *restrict out)
{
  uint64_t u = 0;
  if (!gfx_need (r, 8))
    return false;
  for (int i = 7; i >= 0; i--) // little-endian bytes on any host
    u = (u << 8) | r->p[r->pos + i];
  memcpy (out, &u, 8);
  r->pos += 8;
  return true;
}

static bool
gfx_3RD (Gfx_Reader *restrict r, BITCODE_3RD *restrict out)
{
  return gfx_RD (r, &out->x) && gfx_RD (r, &out->y) && gfx_RD (r, &out->z);
}

static bool
gfx_matrix (Gfx_Reader *restrict r, BITCODE_RD *restrict m)
{
  for (int i = 0; i < 16; i++)
    if (!gfx_RD (r, &m[i]))
      return false;
  return true;
}

// zero terminated and padded to 4 bytes (PS), codepage encoded
static bool
gfx_PS (Gfx_Reader *restrict r, char **restrict out, const BITCODE_RS cp)
{
  size_t len = 0;
  char *u8;
  while (gfx_need (r, len + 1) && r->p[r->pos + len])
    len++;
  if (!gfx_need (r, len + 1)) // no terminator
    return false;
  *out = (char *)malloc (len + 1);
  if (!*out)
    return false;
  memcpy (*out, &r->p[r->pos], len);
  (*out)[len] = '\0';
  r->pos += (len + 1 + 3) & ~(size_t)3;
  if (r->pos > r->end)
    r->pos = r->end;
  u8 = bit_TV_to_utf8 (*out, cp);
  if (u8 && u8 != *out)
    {
      free (*out);
      *out = u8;
    }
  return true;
}

// zero terminated 2 byte pairs, padded to 4 bytes (PUS)
static bool
gfx_PUS (Gfx_Reader *restrict r, char **restrict out)
{
  size_t n = 0;
  BITCODE_TU wstr;
  while (gfx_need (r, 2 * n + 2)
         && (r->p[r->pos + 2 * n] || r->p[r->pos + 2 * n + 1]))
    n++;
  if (!gfx_need (r, 2 * n + 2))
    return false;
  wstr = (BITCODE_TU)calloc (n + 1, sizeof (DWGCHAR));
  if (!wstr)
    return false;
  for (size_t i = 0; i < n; i++)
    wstr[i]
        = (DWGCHAR)(r->p[r->pos + 2 * i] | (r->p[r->pos + 2 * i + 1] << 8));
  r->pos += (2 * n + 2 + 3) & ~(size_t)3;
  if (r->pos > r->end)
    r->pos = r->end;
  *out = bit_TU_to_utf8 (wstr);
  free (wstr);
  return *out != NULL;
}

static bool
gfx_points (Gfx_Reader *restrict r, Dwg_Proxy_Graphic *restrict g)
{
  if (!gfx_RL (r, &g->num_points) || g->num_points > (r->end - r->pos) / 24)
    {
      g->num_points = 0;
      return false;
    }
  if (!g->num_points)
    return true;
  g->points = (BITCODE_3RD *)calloc (g->num_points, sizeof (BITCODE_3RD));
  if (!g->points)
    {
      g->num_points = 0;
      return false;
    }
  for (BITCODE_RL i = 0; i < g->num_points; i++)
    if (!gfx_3RD (r, &g->points[i]))
      return false;
  return true;
}

// the payload of a chunk r->p[0 .. end], false on a short or invalid chunk
static bool
gfx_decode_chunk (Gfx_Reader *restrict r, Dwg_Proxy_Graphic *restrict g,
                  const BITCODE_RS cp)
{
  BITCODE_RL i, len, raw;

  switch (g->type)
    {
    case DWG_PROXY_GFX_EXTENTS:
    case DWG_PROXY_GFX_XLINE:
    case DWG_PROXY_GFX_RAY:
      return gfx_3RD (r, &g->pt1) && gfx_3RD (r, &g->pt2);
    case DWG_PROXY_GFX_CIRCLE:
      return gfx_3RD (r, &g->pt1) && gfx_RD (r, &g->radius)
             && gfx_3RD (r, &g->normal);
    case DWG_PROXY_GFX_CIRCLE3PT:
      return gfx_3RD (r, &g->pt1) && gfx_3RD (r, &g->pt2)
             && gfx_3RD (r, &g->pt3);
    case DWG_PROXY_GFX_CIRCULARARC:
      return gfx_3RD (r, &g->pt1) && gfx_RD (r, &g->radius)
             && gfx_3RD (r, &g->normal) && gfx_3RD (r, &g->direction)
             && gfx_RD (r, &g->sweep) && gfx_RL (r, &g->arc_type);
    case DWG_PROXY_GFX_CIRCULARARC3PT:
      return gfx_3RD (r, &g->pt1) && gfx_3RD (r, &g->pt2)
             && gfx_3RD (r, &g->pt3) && gfx_RL (r, &g->arc_type);
    case DWG_PROXY_GFX_POLYLINE:
    case DWG_PROXY_GFX_POLYGON:
      return gfx_points (r, g);
    case DWG_PROXY_GFX_POLYLINE_NORMAL:
      return gfx_points (r, g) && gfx_3RD (r, &g->normal);
    case DWG_PROXY_GFX_TEXT:
      return gfx_3RD (r, &g->pt1) && gfx_3RD (r, &g->normal)
             && gfx_3RD (r, &g->direction) && gfx_RD (r, &g->height)
             && gfx_RD (r, &g->width_factor) && gfx_RD (r, &g->oblique_angle)
             && gfx_PS (r, &g->text, cp);
    case DWG_PROXY_GFX_UTEXT:
      return gfx_3RD (r, &g->pt1) && gfx_3RD (r, &g->normal)
             && gfx_3RD (r, &g->direction) && gfx_RD (r, &g->height)
             && gfx_RD (r, &g->width_factor) && gfx_RD (r, &g->oblique_angle)
             && gfx_PUS (r, &g->text);
    case DWG_PROXY_GFX_TEXT2:
    case DWG_PROXY_GFX_UTEXT2:
      if (!gfx_3RD (r, &g->pt1) || !gfx_3RD (r, &g->normal)
          || !gfx_3RD (r, &g->direction))
        return false;
      if (g->type == DWG_PROXY_GFX_TEXT2 ? !gfx_PS (r, &g->text, cp)
                                         : !gfx_PUS (r, &g->text))
        return false;
      if (!gfx_RL (r, &len) || !gfx_RL (r, &raw) || !gfx_RD (r, &g->height)
          || !gfx_RD (r, &g->width_factor) || !gfx_RD (r, &g->oblique_angle)
          || !gfx_RD (r, &g->tracking))
        return false;
      // backwards, upside down, vertical, underlined, overlined
      g->text_flags = 0;
      for (i = 0; i < 5; i++)
        {
          if (!gfx_RL (r, &raw))
            return false;
          if (raw)
            g->text_flags |= 1U << i;
        }
      // the font names and true type descriptor are not decoded
      return true;
    case DWG_PROXY_GFX_SUBENT_COLOR:
    case DWG_PROXY_GFX_SUBENT_LAYER:
    case DWG_PROXY_GFX_SUBENT_LINETYPE:
    case DWG_PROXY_GFX_SUBENT_MARKER:
    case DWG_PROXY_GFX_SUBENT_FILLON:
    case DWG_PROXY_GFX_SUBENT_LNWEIGHT:
      return gfx_RL (r, &g->value);
    case DWG_PROXY_GFX_SUBENT_TRUECOLOR:
      if (!gfx_RL (r, &g->value))
        return false;
      g->rgb[0] = g->value & 0xff;
      g->rgb[1] = (g->value >> 8) & 0xff;
      g->rgb[2] = (g->value >> 16) & 0xff;
      return true;
    case DWG_PROXY_GFX_SUBENT_LTSCALE:
    case DWG_PROXY_GFX_SUBENT_THICKNESS:
      return gfx_RD (r, &g->dvalue);
    case DWG_PROXY_GFX_SUBENT_PLSTNAME:
      return gfx_RL (r, &g->value) && gfx_RL (r, &g->value2);
    case DWG_PROXY_GFX_PUSH_CLIP:
      if (!gfx_3RD (r, &g->normal) || !gfx_3RD (r, &g->pt1))
        return false;
      if (!gfx_RL (r, &g->num_points)
          || g->num_points > (r->end - r->pos) / 16)
        {
          g->num_points = 0;
          return false;
        }
      if (g->num_points)
        {
          g->points
              = (BITCODE_3RD *)calloc (g->num_points, sizeof (BITCODE_3RD));
          if (!g->points)
            {
              g->num_points = 0;
              return false;
            }
        }
      for (i = 0; i < g->num_points; i++)
        if (!gfx_RD (r, &g->points[i].x) || !gfx_RD (r, &g->points[i].y))
          return false;
      {
        BITCODE_RL front, back, draw;
        // value: 1 front clip on, 2 back clip on, 4 draw boundary
        if (!gfx_matrix (r, g->matrix) || !gfx_matrix (r, g->matrix2)
            || !gfx_RL (r, &front) || !gfx_RL (r, &back)
            || !gfx_RD (r, &g->height) || !gfx_RD (r, &g->radius)
            || !gfx_RL (r, &draw))
          return false;
        g->value = (front ? 1 : 0) | (back ? 2 : 0) | (draw ? 4 : 0);
        return true;
      }
    case DWG_PROXY_GFX_PUSH_MODELXFORM:
    case DWG_PROXY_GFX_PUSH_MODELXFORM2:
      return gfx_matrix (r, g->matrix);
    case DWG_PROXY_GFX_POP_CLIP:
    case DWG_PROXY_GFX_POP_MODELXFORM:
    case DWG_PROXY_GFX_UNKNOWN37:
      return true;
    default: // MESH, SHELL, LWPOLYLINE, MAPPER, MATERIAL, unknown: raw
      return false;
    }
}

EXPORT void
dwg_free_proxy_graphics (Dwg_Proxy_Graphic *graphics, const BITCODE_BL num)
{
  if (!graphics)
    return;
  for (BITCODE_BL i = 0; i < num; i++)
    {
      free (graphics[i].points);
      free (graphics[i].text);
      free (graphics[i].data);
    }
  free (graphics);
}

EXPORT int
dwg_proxy_graphics (const Dwg_Object_Entity *restrict ent,
                    Dwg_Proxy_Graphic **restrict graphics,
                    BITCODE_BL *restrict num)
{
  const unsigned char *d;
  Gfx_Reader hdr;
  BITCODE_RL total, count, n = 0;
  BITCODE_RS cp = 0;
  size_t o = 8;
  Dwg_Proxy_Graphic *g;

  *graphics = NULL;
  *num = 0;
  if (!ent || !ent->preview_exists || !ent->preview || ent->preview_size < 8
      || ent->preview_size > 0xffffffffUL)
    return 0; // none
  d = (const unsigned char *)ent->preview;
  hdr = (Gfx_Reader){ d, 0, (size_t)ent->preview_size };
  if (!gfx_RL (&hdr, &total) || !gfx_RL (&hdr, &count))
    return DWG_ERR_VALUEOUTOFBOUNDS;
  if (total < 8 || total != ent->preview_size
      || count > (total - 8) / 8) // each chunk has at least 8 bytes
    {
      LOG_ERROR ("Invalid proxy graphics size %u, count %u, data %u",
                 (unsigned)total, (unsigned)count,
                 (unsigned)ent->preview_size);
      return DWG_ERR_VALUEOUTOFBOUNDS;
    }
  if (ent->dwg)
    cp = ent->dwg->header.codepage;
  g = (Dwg_Proxy_Graphic *)calloc (count ? count : 1, sizeof (*g));
  if (!g)
    return DWG_ERR_OUTOFMEM;
  while (n < count)
    {
      Gfx_Reader r;
      BITCODE_RL size, type;
      Gfx_Reader h = { d, o, total };
      if (!gfx_RL (&h, &size) || !gfx_RL (&h, &type) || size < 8
          || size > total - o)
        {
          LOG_ERROR ("Invalid proxy graphics chunk %u at %" PRIuSIZE,
                     (unsigned)n, o);
          break;
        }
      g[n].type = type;
      g[n].size = size;
      r = (Gfx_Reader){ d, o + 8, o + size };
      if (!gfx_decode_chunk (&r, &g[n], cp))
        {
          // not decodable or truncated: keep the raw payload
          free (g[n].points);
          free (g[n].text);
          g[n].points = NULL;
          g[n].text = NULL;
          g[n].num_points = 0;
          g[n].data_size = size - 8;
          if (g[n].data_size)
            {
              g[n].data = (BITCODE_RC *)malloc (g[n].data_size);
              if (!g[n].data)
                {
                  dwg_free_proxy_graphics (g, n);
                  return DWG_ERR_OUTOFMEM;
                }
              memcpy (g[n].data, &d[o + 8], g[n].data_size);
            }
        }
      o += size;
      n++;
    }
  if (n != count) // invalid chunk, no partial result
    {
      dwg_free_proxy_graphics (g, n);
      return DWG_ERR_VALUEOUTOFBOUNDS;
    }
  *graphics = g;
  *num = n;
  return 0;
}

/* The fields of a proxy object or entity */
typedef struct
{
  BITCODE_BL class_id;
  BITCODE_B *from_dxf;
  BITCODE_B *raw_data; // PROXY_OBJECT only
  BITCODE_BL *data_numbits;
  BITCODE_BL *data_size;
  BITCODE_RC **data;
  BITCODE_BL *num_objids;
  BITCODE_H **objids;
} Proxy_Fields;

static bool
proxy_fields (const Dwg_Object *restrict obj, Proxy_Fields *restrict f)
{
  memset (f, 0, sizeof (Proxy_Fields));
  if (!obj || !obj->parent)
    return false;
  if (obj->fixedtype == DWG_TYPE_PROXY_OBJECT
      && obj->supertype == DWG_SUPERTYPE_OBJECT && obj->tio.object
      && obj->tio.object->tio.PROXY_OBJECT)
    {
      Dwg_Object_PROXY_OBJECT *o = obj->tio.object->tio.PROXY_OBJECT;
      f->class_id = o->class_id;
      f->from_dxf = &o->from_dxf;
      f->raw_data = &o->raw_data;
      f->data_numbits = &o->data_numbits;
      f->data_size = &o->data_size;
      f->data = &o->data;
      f->num_objids = &o->num_objids;
      f->objids = &o->objids;
      return true;
    }
  if (obj->fixedtype == DWG_TYPE_PROXY_ENTITY
      && obj->supertype == DWG_SUPERTYPE_ENTITY && obj->tio.entity
      && obj->tio.entity->tio.PROXY_ENTITY)
    {
      Dwg_Entity_PROXY_ENTITY *o = obj->tio.entity->tio.PROXY_ENTITY;
      f->class_id = o->class_id;
      f->from_dxf = &o->from_dxf;
      f->data_numbits = &o->data_numbits;
      f->data_size = &o->data_size;
      f->data = &o->data;
      f->num_objids = &o->num_objids;
      f->objids = &o->objids;
      return true;
    }
  return false;
}

/* The value type of a DXF group in the DXF format data of a proxy. It
   differs from dwg_resbuf_value_type() of the XRECORD and EED groups: every
   group which starts a point is a point, and its other coordinates are no
   groups of their own.
 */
EXPORT Dwg_Resbuf_Value_Type
dwg_proxy_dxf_value_type (short gc)
{
  if (gc < 0)
    return DWG_VT_INVALID;
  if (gc <= 9)
    return DWG_VT_STRING;
  if (gc <= 19)
    return DWG_VT_POINT3D;
  if (gc <= 59)
    return DWG_VT_REAL; // 50-59 angles
  if (gc <= 79)
    return DWG_VT_INT16;
  if (gc <= 89)
    return DWG_VT_INVALID;
  if (gc <= 99)
    return DWG_VT_INT32;
  if (gc <= 109)
    return DWG_VT_STRING; // 100 subclass, 102 group, 105 handle
  if (gc <= 119)
    return DWG_VT_POINT3D;
  if (gc <= 149)
    return DWG_VT_REAL;
  if (gc <= 159)
    return DWG_VT_INVALID;
  if (gc <= 169)
    return DWG_VT_INT64;
  if (gc <= 179)
    return DWG_VT_INT16;
  if (gc <= 209)
    return DWG_VT_INVALID;
  if (gc <= 219)
    return DWG_VT_POINT3D;
  if (gc <= 239)
    return DWG_VT_REAL;
  if (gc <= 269)
    return DWG_VT_INVALID;
  if (gc <= 279)
    return DWG_VT_INT16;
  if (gc <= 289)
    return DWG_VT_INT8;
  if (gc <= 299)
    return DWG_VT_BOOL;
  if (gc <= 309)
    return DWG_VT_STRING;
  if (gc <= 319)
    return DWG_VT_BINARY;
  if (gc <= 329)
    return DWG_VT_HANDLE;
  if (gc <= 369)
    return DWG_VT_OBJECTID;
  if (gc <= 389)
    return DWG_VT_INT16;
  if (gc <= 399)
    return DWG_VT_HANDLE;
  if (gc <= 409)
    return DWG_VT_INT16;
  if (gc <= 419)
    return DWG_VT_STRING;
  if (gc <= 429)
    return DWG_VT_INT32;
  if (gc <= 439)
    return DWG_VT_STRING;
  if (gc <= 459)
    return DWG_VT_INT32;
  if (gc <= 469)
    return DWG_VT_REAL;
  if (gc <= 479)
    return DWG_VT_STRING;
  if (gc <= 481)
    return DWG_VT_HANDLE;
  if (gc < 999)
    return DWG_VT_INVALID;
  if (gc == 1004)
    return DWG_VT_BINARY;
  if (gc <= 1009)
    return DWG_VT_STRING; // 999 comment, 1005 handle
  if (gc <= 1013)
    return DWG_VT_POINT3D;
  if (gc <= 1059)
    return DWG_VT_REAL;
  if (gc <= 1070)
    return DWG_VT_INT16;
  if (gc == 1071)
    return DWG_VT_INT32;
  return DWG_VT_INVALID;
}

EXPORT void
dwg_free_proxy_dxf (Dwg_Resbuf *rbuf)
{
  while (rbuf)
    {
      Dwg_Resbuf *next = rbuf->nextrb;
      const Dwg_Resbuf_Value_Type type = dwg_proxy_dxf_value_type (rbuf->type);
      if (type == DWG_VT_STRING || type == DWG_VT_BINARY)
        free (rbuf->value.str.u.data);
      free (rbuf);
      rbuf = next;
    }
}

/* The DXF format data of a proxy (from_dxf 1): the type of the proxy as BL
   (498 or 499), the class number as BL, and then each DXF group of the
   object after its handle and owner: the code as BS, and the value by the
   type of its code. A string as T (r2007+ in the string stream of the object,
   after the "cn:" class name), a point as 3BD, a real as BD (an angle in
   radians), an int16, int8 and bool as BS, an int32 as BL, an int64 as BLL, a
   binary chunk as BS length and the bytes. A handle has no value there, they
   are the objids in the handle stream, in the order of the groups. The code 0
   ends the groups.
 */
EXPORT Dwg_Resbuf *
dwg_decode_proxy_dxf (const Dwg_Object *restrict obj, int *restrict error)
{
  Proxy_Fields f;
  Bit_Chain dat = EMPTY_CHAIN (0);
  Bit_Chain str = EMPTY_CHAIN (0);
  const Dwg_Data *dwg;
  Dwg_Resbuf *root = NULL, *last = NULL;
  size_t end, str_end = 0;
  BITCODE_BL numbits, proxy_id, class_id, objid = 0;
  bool has_str_stream;
  int err = 0;

  if (error)
    *error = 0;
  if (!proxy_fields (obj, &f))
    {
      if (error)
        *error = DWG_ERR_INVALIDTYPE;
      return NULL;
    }
  dwg = obj->parent;
  loglevel = dwg->opts & DWG_OPTS_LOGLEVEL;
  numbits = *f.data_numbits;
  if (!*f.from_dxf || !*f.data || numbits < 4)
    {
      if (error)
        *error = DWG_ERR_INVALIDTYPE;
      return NULL;
    }
  // the data is in the format of the DWG it came from
  dat.chain = *f.data;
  dat.size = ((size_t)numbits + 7) / 8;
  dat.version = dat.from_version = dwg->header.from_version;
  dat.opts = dwg->opts & DWG_OPTS_LOGLEVEL;
  dat.codepage = dwg->header.codepage;
  end = numbits;
  has_str_stream = dat.from_version >= R_2007;
  if (has_str_stream)
    {
      // the string stream is at the end, before its size and the flag
      bit_set_position (&dat, numbits - 1);
      if (bit_read_B (&dat))
        {
          size_t pos;
          BITCODE_RL size;
          if (numbits < 17)
            goto invalid;
          pos = numbits - 17;
          bit_set_position (&dat, pos);
          size = bit_read_RS (&dat);
          if (size & 0x8000)
            {
              if (pos < 16)
                goto invalid;
              pos -= 16;
              bit_set_position (&dat, pos);
              size = (size & 0x7fff) | ((BITCODE_RL)bit_read_RS (&dat) << 15);
            }
          if (size > pos)
            goto invalid;
          str = dat;
          bit_set_position (&str, pos - size);
          str_end = pos;
          end = pos - size;
        }
      else
        end = numbits - 1;
      bit_set_position (&dat, 0);
      if (str_end)
        { // the "cn:" class name of the proxy itself
          BITCODE_TU cn = bit_read_TU (&str);
          free (cn);
        }
    }
  proxy_id = bit_read_BL (&dat);
  class_id = bit_read_BL (&dat);
  if ((proxy_id != DWG_TYPE_PROXY_ENTITY && proxy_id != DWG_TYPE_PROXY_OBJECT)
      || bit_position (&dat) > end)
    {
      LOG_ERROR ("Invalid DXF data of the proxy " FORMAT_HV
                 ": type " FORMAT_BL,
                 obj->handle.value, proxy_id);
      goto invalid;
    }
  LOG_TRACE ("proxy dxf: proxy_id " FORMAT_BL ", class_id " FORMAT_BL "\n",
             proxy_id, class_id);

  while (bit_position (&dat) + 2 <= end)
    {
      Dwg_Resbuf *rb;
      const BITCODE_BS code = bit_read_BS (&dat);
      if (!code)
        break;
      rb = (Dwg_Resbuf *)calloc (1, sizeof (Dwg_Resbuf));
      if (!rb)
        {
          err = DWG_ERR_OUTOFMEM;
          goto fail;
        }
      rb->type = (short)code;
      if (last)
        last->nextrb = rb;
      else
        root = rb;
      last = rb;
      switch (dwg_proxy_dxf_value_type (rb->type))
        {
        case DWG_VT_STRING:
          if (has_str_stream)
            {
              if (str_end && bit_position (&str) < str_end)
                {
                  BITCODE_TU ws = bit_read_TU (&str);
                  const size_t len = ws ? bit_wcs2len (ws) : 0;
                  rb->value.str.u.wdata = ws;
                  rb->value.str.size
                      = len > 0xffff ? 0xffff : (unsigned short)len;
                }
              rb->value.str.is_tu = 1;
              if (loglevel >= 3)
                {
                  char *u8 = rb->value.str.u.wdata
                                 ? bit_TU_to_utf8 (rb->value.str.u.wdata)
                                 : NULL;
                  LOG_TRACE ("proxy dxf: %d \"%s\"\n", rb->type, u8 ? u8 : "");
                  free (u8);
                }
            }
          else
            {
              BITCODE_TV s = bit_read_TV (&dat);
              if (s)
                {
                  const size_t len = s->len > 0xffff ? 0xffff : s->len;
                  rb->value.str.u.data = (char *)malloc (len + 1);
                  if (!rb->value.str.u.data)
                    {
                      free (s);
                      err = DWG_ERR_OUTOFMEM;
                      goto fail;
                    }
                  memcpy (rb->value.str.u.data, s->str, len);
                  rb->value.str.u.data[len] = '\0';
                  rb->value.str.size = (unsigned short)len;
                  free (s);
                }
              rb->value.str.codepage = dat.codepage & 0x7fff;
              LOG_TRACE ("proxy dxf: %d \"%s\"\n", rb->type,
                         rb->value.str.u.data ? rb->value.str.u.data : "");
            }
          break;
        case DWG_VT_POINT3D:
          rb->value.pt[0] = bit_read_BD (&dat);
          rb->value.pt[1] = bit_read_BD (&dat);
          rb->value.pt[2] = bit_read_BD (&dat);
          LOG_TRACE ("proxy dxf: %d (%f, %f, %f)\n", rb->type, rb->value.pt[0],
                     rb->value.pt[1], rb->value.pt[2]);
          break;
        case DWG_VT_REAL:
          rb->value.dbl = bit_read_BD (&dat);
          if (rb->type >= 50 && rb->type <= 59) // an angle
            rb->value.dbl = rad2deg (rb->value.dbl);
          LOG_TRACE ("proxy dxf: %d %f\n", rb->type, rb->value.dbl);
          break;
        case DWG_VT_INT16:
          rb->value.i16 = (short)bit_read_BS (&dat);
          LOG_TRACE ("proxy dxf: %d %d\n", rb->type, (int)rb->value.i16);
          break;
        case DWG_VT_INT8:
        case DWG_VT_BOOL:
          rb->value.i8 = (char)bit_read_BS (&dat);
          LOG_TRACE ("proxy dxf: %d %d\n", rb->type,
                     (int)(signed char)rb->value.i8);
          break;
        case DWG_VT_INT32:
          rb->value.i32 = (int)bit_read_BL (&dat);
          LOG_TRACE ("proxy dxf: %d %d\n", rb->type, rb->value.i32);
          break;
        case DWG_VT_INT64:
          rb->value.i64 = bit_read_BLL (&dat);
          LOG_TRACE ("proxy dxf: %d " FORMAT_BLL "\n", rb->type,
                     rb->value.i64);
          break;
        case DWG_VT_BINARY:
          {
            const BITCODE_BS len = bit_read_BS (&dat);
            if (bit_position (&dat) + (size_t)len * 8 > end)
              goto invalid;
            if (len)
              {
                rb->value.str.u.data = (char *)bit_read_TF (&dat, len);
                if (!rb->value.str.u.data)
                  goto invalid;
              }
            rb->value.str.size = len;
            LOG_TRACE ("proxy dxf: %d binary[%u]\n", rb->type, (unsigned)len);
          }
          break;
        case DWG_VT_HANDLE:
        case DWG_VT_OBJECTID:
          // in the order of the groups. Some writers omit the 320 and 390
          if (*f.objids && objid < *f.num_objids)
            {
              const BITCODE_H ref = (*f.objids)[objid++];
              if (ref)
                rb->value.absref = ref->absolute_ref ? ref->absolute_ref
                                                     : ref->handleref.value;
            }
          LOG_TRACE ("proxy dxf: %d " FORMAT_HV "\n", rb->type,
                     rb->value.absref);
          break;
        case DWG_VT_INVALID:
        default:
          LOG_ERROR ("Invalid DXF code %d in the proxy " FORMAT_HV, rb->type,
                     obj->handle.value);
          goto invalid;
        }
      if (bit_position (&dat) > end)
        goto invalid;
    }
  return root;

invalid:
  err = DWG_ERR_VALUEOUTOFBOUNDS;
fail:
  dwg_free_proxy_dxf (root);
  if (error)
    *error = err;
  return NULL;
}

/* The DXF format data of a proxy for the DXF groups, in the format of the
   DWG version. With objids also the handles of the groups.
   A text is UTF-8, or with is_tu wide, or in its codepage.
 */
static int
proxy_dxf_bits (const Dwg_Object *restrict obj,
                const Dwg_Resbuf *restrict rbuf,
                const Dwg_Version_Type version, Bit_Chain *restrict out,
                BITCODE_H **restrict objidsp, BITCODE_BL *restrict num_objidsp)
{
  Proxy_Fields f;
  Bit_Chain dat = EMPTY_CHAIN (0);
  Bit_Chain str = EMPTY_CHAIN (0);
  Dwg_Data *dwg;
  const Dwg_Resbuf *rb;
  BITCODE_H *objids = NULL;
  BITCODE_BL num_objids = 0;
  bool has_str_stream;
  int error = 0;

  if (!proxy_fields (obj, &f))
    return DWG_ERR_INVALIDTYPE;
  dwg = obj->parent;
  loglevel = dwg->opts & DWG_OPTS_LOGLEVEL;
  dat.version = dat.from_version = version;
  dat.opts = dwg->opts & DWG_OPTS_LOGLEVEL;
  dat.codepage = dwg->header.codepage;
  bit_chain_init (&dat, 64);
  if (!dat.chain)
    return DWG_ERR_OUTOFMEM;
  has_str_stream = dat.from_version >= R_2007;
  if (has_str_stream)
    {
      const BITCODE_BL i = f.class_id - 500;
      char name[256];
      BITCODE_T cn;
      str.version = str.from_version = dat.version;
      str.opts = dat.opts;
      str.codepage = dat.codepage;
      bit_chain_init (&str, 64);
      if (!str.chain)
        {
          bit_chain_free (&dat);
          return DWG_ERR_OUTOFMEM;
        }
      // the name of the proxy itself
      strcpy (name, "cn:");
      if (f.class_id >= 500 && i < dwg->num_classes && dwg->dwg_class
          && dwg->dwg_class[i].cppname)
        {
          char *u8 = bit_T_to_utf8 (dwg->dwg_class[i].cppname);
          if (u8)
            {
              strncat (name, u8, sizeof (name) - 4);
              bit_free_T_utf8 (u8, dwg->dwg_class[i].cppname);
            }
        }
      cn = bit_utf8_to_T (name);
      bit_write_T (&str, cn);
      free (cn);
    }
  bit_write_BL (&dat, obj->fixedtype == DWG_TYPE_PROXY_ENTITY
                          ? (BITCODE_BL)DWG_TYPE_PROXY_ENTITY
                          : (BITCODE_BL)DWG_TYPE_PROXY_OBJECT);
  bit_write_BL (&dat, f.class_id);

  for (rb = rbuf; rb; rb = rb->nextrb)
    {
      const Dwg_Resbuf_Value_Type type = dwg_proxy_dxf_value_type (rb->type);
      if (type == DWG_VT_INVALID || rb->type <= 0)
        {
          LOG_ERROR ("Invalid DXF code %d for the proxy " FORMAT_HV, rb->type,
                     obj->handle.value);
          error = DWG_ERR_INVALIDTYPE;
          goto fail;
        }
      bit_write_BS (&dat, (BITCODE_BS)rb->type);
      switch (type)
        {
        case DWG_VT_STRING:
          {
            BITCODE_T s;
            if (rb->value.str.is_tu)
              s = bit_TU_to_T (rb->value.str.u.wdata);
            else if (rb->value.str.codepage)
              s = bit_TV_to_T (rb->value.str.u.data ? rb->value.str.u.data
                                                    : "",
                               (BITCODE_RS)rb->value.str.codepage);
            else
              s = bit_utf8_to_T (rb->value.str.u.data ? rb->value.str.u.data
                                                      : "");
            bit_write_T (has_str_stream ? &str : &dat, s);
            free (s);
          }
          break;
        case DWG_VT_POINT3D:
          bit_write_BD (&dat, rb->value.pt[0]);
          bit_write_BD (&dat, rb->value.pt[1]);
          bit_write_BD (&dat, rb->value.pt[2]);
          break;
        case DWG_VT_REAL:
          if (rb->type >= 50 && rb->type <= 59) // an angle
            bit_write_BD (&dat, deg2rad (rb->value.dbl));
          else
            bit_write_BD (&dat, rb->value.dbl);
          break;
        case DWG_VT_INT16:
          bit_write_BS (&dat, (BITCODE_BS)rb->value.i16);
          break;
        case DWG_VT_INT8:
        case DWG_VT_BOOL:
          bit_write_BS (&dat, (BITCODE_BS)(short)(signed char)rb->value.i8);
          break;
        case DWG_VT_INT32:
          bit_write_BL (&dat, (BITCODE_BL)rb->value.i32);
          break;
        case DWG_VT_INT64:
          bit_write_BLL (&dat, rb->value.i64);
          break;
        case DWG_VT_BINARY:
          {
            const unsigned short len
                = rb->value.str.u.data ? rb->value.str.size : 0;
            bit_write_BS (&dat, len);
            for (unsigned short k = 0; k < len; k++)
              bit_write_RC (&dat, (BITCODE_RC)rb->value.str.u.data[k]);
          }
          break;
        case DWG_VT_HANDLE:
        case DWG_VT_OBJECTID:
          {
            // soft pointer 330, hard pointer 340, soft owner 350, hard
            // owner 360. The others are pointers.
            const BITCODE_RC code = rb->type >= 360 && rb->type <= 369   ? 3
                                    : rb->type >= 350 && rb->type <= 359 ? 2
                                    : rb->type >= 340 && rb->type <= 349 ? 5
                                    : rb->type >= 390 && rb->type <= 399 ? 5
                                                                         : 4;
            BITCODE_H *tmp;
            if (!objidsp)
              break;
            tmp = (BITCODE_H *)realloc (objids, ((size_t)num_objids + 1)
                                                    * sizeof (BITCODE_H));
            if (!tmp)
              {
                error = DWG_ERR_OUTOFMEM;
                goto fail;
              }
            objids = tmp;
            objids[num_objids++]
                = dwg_add_handleref (dwg, code, rb->value.absref, NULL);
          }
          break;
        case DWG_VT_INVALID:
        default:
          break;
        }
    }
  bit_write_BS (&dat, 0);
  if (has_str_stream)
    {
      const size_t size = bit_position (&str);
      bit_write_bits (&dat, str.chain, size);
      if (size > 0x7fff)
        {
          bit_write_RS (&dat, (BITCODE_RS)(size >> 15));
          bit_write_RS (&dat, (BITCODE_RS)((size & 0x7fff) | 0x8000));
        }
      else
        bit_write_RS (&dat, (BITCODE_RS)size);
      bit_write_B (&dat, 1);
      bit_chain_free (&str);
    }
  if (bit_position (&dat) > 0xffffffffUL)
    {
      error = DWG_ERR_VALUEOUTOFBOUNDS;
      goto fail;
    }
  *out = dat;
  if (objidsp)
    {
      *objidsp = objids;
      *num_objidsp = num_objids;
    }
  return 0;

fail:
  free (objids);
  bit_chain_free (&dat);
  if (str.chain)
    bit_chain_free (&str);
  return error;
}

/* Sets the data and the objids of the proxy to the DXF groups, see
   dwg_decode_proxy_dxf(), and from_dxf to 1.
 */
EXPORT int
dwg_encode_proxy_dxf (Dwg_Object *restrict obj,
                      const Dwg_Resbuf *restrict rbuf)
{
  Proxy_Fields f;
  Bit_Chain dat = EMPTY_CHAIN (0);
  BITCODE_H *objids = NULL;
  BITCODE_BL num_objids = 0, numbits;
  Dwg_Version_Type version;
  int error;

  if (!proxy_fields (obj, &f))
    return DWG_ERR_INVALIDTYPE;
  // in the format of the source DWG, as all proxy data
  version = obj->parent->header.from_version;
  error = proxy_dxf_bits (obj, rbuf, version, &dat, &objids, &num_objids);
  if (error)
    return error;
  numbits = (BITCODE_BL)bit_position (&dat);
  free (*f.data);
  *f.data = dat.chain;
  *f.data_numbits = numbits;
  *f.data_size = (numbits + 7) / 8;
  *f.from_dxf = 1;
  if (f.raw_data)
    *f.raw_data = version >= R_2007;
  free (*f.objids);
  *f.objids = objids;
  *f.num_objids = num_objids;
  return 0;
}

/* The DXF format data of the proxy in the format of another DWG version:
   the texts are in the data until r2004, and in a string stream after it
   since r2007. Returns the new data, to be freed, and its size in bits.
 */
EXPORT int
dwg_proxy_dxf_data (const Dwg_Object *restrict obj,
                    const Dwg_Version_Type version,
                    BITCODE_RC **restrict datap, BITCODE_BL *restrict numbitsp)
{
  Bit_Chain dat = EMPTY_CHAIN (0);
  Dwg_Resbuf *rbuf;
  int error = 0;

  if (!datap || !numbitsp)
    return DWG_ERR_INVALIDTYPE;
  rbuf = dwg_decode_proxy_dxf (obj, &error);
  if (error)
    return error;
  error = proxy_dxf_bits (obj, rbuf, version, &dat, NULL, NULL);
  dwg_free_proxy_dxf (rbuf);
  if (error)
    return error;
  *datap = dat.chain;
  *numbitsp = (BITCODE_BL)bit_position (&dat);
  return 0;
}
