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

/*
 * dwgadd.c: Interpret a small language to add entities to a DWG or DXF.
 * written by Reini Urban
 */

#include "../src/config.h"
#ifdef HAVE_SSCANF_S
#  define __STDC_WANT_LIB_EXT1__ 1
#endif
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/stat.h>
#ifdef HAVE_UNISTD_H
#  include <unistd.h>
#endif
#include <getopt.h>

#include "logging.h"
// #define DWG_LOGLEVEL loglevel
#include "common.h"

#include <dwg.h>
#include <dwg_api.h>

#include "decode.h"
#include "encode.h"
#include "bits.h"
#include "classes.h"
#include "dynapi.h"
#ifndef DISABLE_JSON
#  include "in_json.h"
#  include "out_json.h"
#endif
#ifndef DISABLE_DXF
#  include "out_dxf.h"
#  include "in_dxf.h"
#endif

static int dwg_add_dat (Dwg_Data **dwgp, Bit_Chain *dat);
// the ADDFILE, to find the files it references
static const char *addfile;

struct opt_s
{
  unsigned dwg : 1;
  unsigned dxf : 1;
  unsigned binary : 1;
  unsigned json : 1;
  unsigned geojson : 1;
  unsigned verify : 1;
  unsigned force_free : 1;
};

/* sscanf returns EOF on an input failure before the first conversion,
   which must not count as a match */
static inline int
scanned (const int n)
{
  return n == EOF ? 0 : n;
}

// accepts only ASCII strings, for fuzzing only
#ifdef HAVE_SSCANF_S
#  define SSCANF_S(...) scanned (sscanf_s (__VA_ARGS__))
// clang-format off
#  define SZ ,119
// clang-format on
#  define FMT_NAME "%[a-zA-Z0-9_]"
#  define FMT_TAG "%[^ !]"
#  define FMT_TBL "\"%[a-zA-Z0-9._ -]\""
#  define FMT_PATH "\"%[a-zA-Z0-9_. \\-/]\""
#  define FMT_ANY "\"%[^\"]\""
#else
#  define SSCANF_S(...) scanned (sscanf (__VA_ARGS__))
#  define SZ
#  define FMT_NAME "%119[a-zA-Z0-9_]"
#  define FMT_TAG "%119[^ !]"
#  define FMT_TBL "\"%119[a-zA-Z0-9._ -]\""
#  define FMT_PATH "\"%119[a-zA-Z0-9_. \\-/]\""
#  define FMT_ANY "\"%119[^\"]\""
#endif

static int
usage (void)
{
  printf ("\nUsage: dwgadd [-v[0-9]] [--as rNNNN] [--dxf|--binary|--json] -o "
          "OUTFILE "
          "ADDFILE\n");
  return 1;
}
static int
fn_version (void)
{
  printf ("dwgadd %s\n", dwg_api_version_string ());
  return 0;
}

static void
log_p (unsigned level, char *p)
{
  char *n = strchr (p, '\n');
  int size = n ? n - p : (int)strlen (p);
  if (DWG_LOGLEVEL >= level)
    {
      HANDLER (OUTPUT, "%.*s\n", size, p);
    }
}

static int
help (struct opt_s *opt)
{
  printf ("\nUsage: dwgadd [OPTIONS] -o outfile addfile\n");
  printf ("Create a DWG (or DXF, JSON) by adding entities with instructions "
          "from a special dwgadd file.\n"
          "See `man 5 dwgadd`\n");
#ifndef DISABLE_DXF
  printf ("  --dxf:    write DXF, not DWG\n");
  printf ("  --binary: write binary DXF, not DWG\n");
#endif
#ifndef DISABLE_JSON
  printf ("  --json:   write JSON, not DWG\n");
#endif
#ifdef HAVE_GETOPT_LONG
  printf ("  -v[0-9], --verbose [0-9]  verbosity\n");
  printf ("  --as rNNNN                save as version\n");
  printf ("           Valid versions:\n");
  printf ("             r1.1, r1.2, r1.40, r2.6, r2.10, r9, r10, r11, r13, "
          "r14, r2000, r2004, r2007, r2010, r2013, r2018 (default)\n");
  if (!opt->dxf && !opt->binary && !opt->json)
    printf ("           Planned versions:\n");
  printf ("             r2007, r2010, r2013, r2018\n");
  printf ("  -o outfile, --file outfile (default: stdout)\n");
#else
  printf ("  -v[0-9]     verbosity\n");
  printf ("  -a rNNNN    save as version\n");
  printf ("              Valid versions:\n");
  printf ("                r1.1, r1.2, r1.40, r2.6, r2.10, r9, r10, r11, r13, "
          "r14, r2000, r2004, r2007, r2010, r2013, r2018 (default)\n");
  printf ("                \n");
  printf ("  -o outfile (default: stdout)\n");
#endif
  printf ("\n"
          " --version        display the version and exit\n");
  printf (" --help           display this help and exit\n");
  return 0;
}

static int opts = 1;

int
main (int argc, char *argv[])
{
  int i = 0;
  Dwg_Data dwg;
  Dwg_Data *dwgp;
  Bit_Chain dat = { 0 };
  Bit_Chain out_dat = { 0 };
  const char *outfile = NULL;
  Dwg_Version_Type dwg_version = R_2018;
  struct opt_s opt;
  // boolean options
  int retval = 0;
  int c;
  FILE *fp;
  struct stat attrib;
#ifdef HAVE_GETOPT_LONG
  int option_index = 0;
  static struct option long_options[]
      = { { "verbose", 1, &opts, 1 }, // optional
          { "file", 1, 0, 'o' },      { "as", 1, 0, 'a' },
#  ifndef DISABLE_JSON
          { "dxf", 0, 0, 0 },         { "binary", 0, 0, 0 },
#  endif
#  ifndef DISABLE_JSON
          { "json", 0, 0, 0 },        { "geojson", 0, 0, 0 },
#  endif
          { "verify", 0, 0, 0 },      { "help", 0, 0, 0 },
          { "version", 0, 0, 0 },     { "force-free", 0, 0, 0 },
          { NULL, 0, NULL, 0 } };
#endif

  if (argc <= 1 || !*argv[1])
    return usage ();
  memset (&opt, 0, sizeof (struct opt_s));

  while
#ifdef HAVE_GETOPT_LONG
      ((c = getopt_long (argc, argv, "a:v::o:h", long_options, &option_index))
       != -1)
#else
      ((c = getopt (argc, argv, "a:v::o:hi")) != -1)
#endif
    {
      if (c == -1)
        break;
      switch (c)
        {
        case ':': // missing arg
          if (optarg && !strcmp (optarg, "v"))
            {
              opts = 1;
              break;
            }
          fprintf (stderr, "%s: option '-%c' requires an argument\n", argv[0],
                   optopt);
          break;
#ifdef HAVE_GETOPT_LONG
        case 0:
          /* This option sets a flag */
          if (!strcmp (long_options[option_index].name, "verbose"))
            {
              if (opts < 0 || opts > 9)
                return usage ();
#  if defined(USE_TRACING) && defined(HAVE_SETENV)
              {
                char v[2];
                *v = opts + '0';
                *(v + 1) = 0;
                setenv ("LIBREDWG_TRACE", v, 1);
              }
#  endif
              break;
            }
          if (strEQc (long_options[option_index].name, "version"))
            return fn_version ();
          else if (strEQc (long_options[option_index].name, "help"))
            return help (&opt);
          else if (strEQc (long_options[option_index].name, "force-free"))
            opt.force_free = 1;
#  ifndef DISABLE_DXF
          else if (strEQc (long_options[option_index].name, "dxf"))
            opt.dxf = 1;
          else if (strEQc (long_options[option_index].name, "binary"))
            opt.binary = 1;
#  endif
#  ifndef DISABLE_JSON
          else if (strEQc (long_options[option_index].name, "json"))
            opt.json = 1;
#  endif
          else if (!strcmp (long_options[option_index].name, "verify"))
            opt.verify = 1;
          break;
#else
        case 'i':
          return opt_version ();
#endif
        case 'o':
          outfile = optarg;
          break;
        case 'a':
          dwg_version = dwg_version_as (optarg);
          if (dwg_version == R_INVALID)
            {
              i = (optind > 0 && optind < argc) ? optind - 1 : 1;
              fprintf (stderr, "Invalid version '%s'\n", argv[i]);
              return usage ();
            }
          break;
        case 'v': // support -v3 and -v
          i = (optind > 0 && optind < argc) ? optind - 1 : 1;
          if (!memcmp (argv[i], "-v", 2))
            {
              opts = argv[i][2] ? argv[i][2] - '0' : 3;
            }
          if (opts < 0 || opts > 9)
            return usage ();
#if defined(USE_TRACING) && defined(HAVE_SETENV)
          {
            char v[2];
            *v = opts + '0';
            *(v + 1) = 0;
            setenv ("LIBREDWG_TRACE", v, 1);
          }
#endif
          break;
        case 'h':
          return help (&opt);
        case '?':
          fprintf (stderr, "%s: invalid option '-%c' ignored\n", argv[0],
                   optopt);
          break;
        default:
          return usage ();
        }
    }
  i = optind;

  memset (&dwg, 0, sizeof (dwg));
  loglevel = opts & DWG_OPTS_LOGLEVEL;
  dwg.header.version = dwg_version;
  dwg.header.from_version = dwg_version;
  dwg.opts = opts;
  dat.chain = NULL;
  dat.size = 0;
  dat.opts = opts;
  fp = fopen (argv[i], "rb");
  if (!fp)
    {
      LOG_ERROR ("Could not read %s", argv[i]);
      exit (1);
    }
  LOG_INFO ("dwgadd read %s\n", argv[i]);
  addfile = argv[i];
  dat_read_file (&dat, fp, argv[i]);
  if (dat.size == 0)
    {
      LOG_ERROR ("empty %s", argv[i]);
      free (dat.chain);
      exit (1);
    }

  dwgp = &dwg;
  LOG_INFO ("dwgadd process %s\n", argv[i]);
  if ((retval = dwg_add_dat (&dwgp, &dat)) == 0)
    {
      int error;
      fclose (fp);
      dwg = *dwgp;
      out_dat.byte = 0;
      out_dat.bit = 0;
      if (!outfile)
        {
#ifdef _WIN32
          outfile = "CON";
#else
          outfile = "/dev/stdout";
#endif
          if (opt.verify)
            LOG_ERROR ("Cannot --verify with %s\n", outfile);
          opt.verify = false;
        }
      LOG_INFO ("\ndwgadd write %s\n", outfile);
      out_dat.fh = fopen (outfile, "wb");
      if (!out_dat.fh)
        {
          LOG_ERROR ("Could not write %s", outfile);
          free (dat.chain);
          exit (1);
        }
      out_dat.from_version = dwg.header.from_version;
      out_dat.version = dwg.header.version;
      out_dat.opts = dwg.opts;

#ifndef DISABLE_DXF
      if (opt.dxf && opt.binary)
        error = dwg_write_dxfb (&out_dat, &dwg);
      else if (opt.dxf)
        error = dwg_write_dxf (&out_dat, &dwg);
      else
#endif
#ifndef DISABLE_JSON
          if (opt.json)
        error = dwg_write_json_dat (&out_dat, &dwg);
      else if (opt.geojson)
        error = dwg_write_geojson_dat (&out_dat, &dwg);
      else
#endif
        {
          if (out_dat.fh)
            fclose (out_dat.fh);
          opt.dwg = 1;
          unlink (outfile);
          error = dwg_write_file (outfile, &dwg);
        }
      if (error >= DWG_ERR_CRITICAL)
        {
          LOG_ERROR ("dwgadd -o %s failed with error 0x%x", outfile, error);
          retval = error;
        }
      if (!opt.dwg)
        fclose (out_dat.fh);
      free (out_dat.chain);
      free (dat.chain);
      dwg_free (&dwg);

      if (opt.verify)
        {
          dat.byte = 0;
          dat.bit = 0;
          dat.size = 0;
          dat.opts = opts;
          dat.fh = fopen (outfile, "rb");
          memset (&dwg, 0, sizeof (Dwg_Data));
          dwg.opts = opts;
          LOG_INFO ("\ndwgadd verify %s\n", outfile);
          dat_read_file (&dat, dat.fh, outfile);

#ifndef DISABLE_DXF
          if (opt.dxf && opt.binary)
            error = dwg_read_dxfb (&dat, &dwg);
          else if (opt.dxf)
            error = dwg_read_dxf (&dat, &dwg);
          else
#endif
#ifndef DISABLE_JSON
              if (opt.json)
            error = dwg_read_json (&dat, &dwg);
          else if (opt.geojson)
            LOG_ERROR ("--verify skipped with --geojson");
          else
#endif
            error = dwg_decode (&dat, &dwg); // dat -> dwg
          if (error >= DWG_ERR_CRITICAL)
            {
              LOG_ERROR ("--verify failed with error 0x%x", error);
              retval = error;
            }
          fclose (dat.fh);
          dwg_free (&dwg);
          free (dat.chain);
        }
    }
  else
    {
      fclose (fp);
      dwg_free (&dwg);
      free (dat.chain);
      LOG_ERROR ("dwgadd failed to add objects");
    }

  return retval;
}

/* Read one "(x y)" or "(x y z)" tuple of dim doubles at p.
   With strtod, not sscanf, which does a strlen() of its whole input for
   every point (GH #1700). Returns the position after the ')' or NULL. */
static char *
scan_tuple (char *p, unsigned dim, double *xyz)
{
  char *q;
  while (isspace ((unsigned char)*p))
    p++;
  if (*p != '(')
    return NULL;
  p++;
  for (unsigned d = 0; d < dim; d++)
    {
      xyz[d] = strtod (p, &q);
      if (q == p)
        return NULL;
      p = q;
    }
  while (isspace ((unsigned char)*p))
    p++;
  if (*p != ')')
    return NULL;
  return p + 1;
}

static dwg_point_2d *
scan_pts2d (unsigned num_pts, char **pp)
{
  char *p = *pp;
  dwg_point_2d *pts;

  p = strchr (p, '(');
  if (!p)
    return NULL;
  p++;
  if (num_pts > 5000)
    exit (0);
  pts = (dwg_point_2d *)calloc (num_pts, 16);
  if (!pts)
    exit (0);
  for (unsigned i = 0; i < num_pts; i++)
    {
      double xy[2];
      char *q = scan_tuple (p, 2, xy);
      if (!q)
        {
          *pp = p;
          p = NULL;
          break;
        }
      pts[i].x = xy[0];
      pts[i].y = xy[1];
      p = q;
    }

  if (p)
    {
      while (isspace ((unsigned char)*p) && *p != '\n')
        p++;
      if (*p == ')')
        p++;
      while (isspace ((unsigned char)*p) && *p != '\n')
        p++;
      *pp = p;
      return pts;
    }
  else
    {
      free (pts);
      return NULL;
    }
}

static dwg_point_3d *
scan_pts3d (unsigned num_pts, char **pp)
{
  char *p = *pp;
  dwg_point_3d *pts;

  p = strchr (p, '(');
  if (!p)
    return NULL;
  p++;
  if (num_pts > 5000)
    exit (0);
  pts = (dwg_point_3d *)calloc (num_pts, 24);
  if (!pts)
    exit (0);
  for (unsigned i = 0; i < num_pts; i++)
    {
      double xyz[3];
      char *q = scan_tuple (p, 3, xyz);
      if (!q)
        {
          *pp = p;
          p = NULL;
          break;
        }
      pts[i].x = xyz[0];
      pts[i].y = xyz[1];
      pts[i].z = xyz[2];
      p = q;
    }

  if (p && num_pts)
    {
      while (isspace ((unsigned char)*p) && *p != '\n')
        p++;
      if (*p == ')')
        p++;
      while (isspace ((unsigned char)*p) && *p != '\n')
        p++;
      *pp = p;
      return pts;
    }
  else
    {
      free (pts);
      return NULL;
    }
}

static dwg_face *
scan_faces (unsigned num, char **pp)
{
  char *p = *pp;
  dwg_face *faces;

  p = strchr (p, '(');
  if (!p)
    return NULL;
  p++;
  if (num > 5000)
    exit (0);
  faces = (dwg_face *)calloc (num, 4 * sizeof (int));
  if (!faces)
    exit (0);
  for (unsigned i = 0; i < num; i++)
    {
      // "(a b c d)" or "(a b c)", with strtol as in scan_tuple
      unsigned n = 0;
      while (isspace ((unsigned char)*p))
        p++;
      if (*p == '(')
        {
          p++;
          for (; n < 4; n++)
            {
              char *q;
              long l = strtol (p, &q, 10);
              if (q == p)
                break;
              faces[i][n] = (BITCODE_BSd)l;
              p = q;
            }
          while (isspace ((unsigned char)*p))
            p++;
        }
      if (n < 3 || *p != ')')
        {
          *pp = p;
          p = NULL;
          break;
        }
      p++;
    }

  if (p && num)
    {
      while (isspace ((unsigned char)*p) && *p != '\n')
        p++;
      if (*p == ')')
        p++;
      while (isspace ((unsigned char)*p) && *p != '\n')
        p++;
      *pp = p;
      return faces;
    }
  else
    {
      free (faces);
      return NULL;
    }
}

static ATTRIBUTE_NORETURN void fn_error (const char *msg);

/* The BLOCK_HEADER of the block name, or exits */
static Dwg_Object_BLOCK_HEADER *
find_block (Dwg_Data *restrict dwg, const char *restrict name)
{
  BITCODE_H ref = dwg_find_tablehandle (dwg, name, "BLOCK");
  Dwg_Object *obj = ref ? dwg_resolve_handle (dwg, ref->absolute_ref) : NULL;
  if (!obj || obj->fixedtype != DWG_TYPE_BLOCK_HEADER)
    {
      LOG_ERROR ("block \"%s\" not found", name);
      exit (1);
    }
  return obj->tio.object->tio.BLOCK_HEADER;
}

/* The n-th (1-based) "(" of the line p, or exits */
static char *
nth_paren (char *p, int n)
{
  for (; *p && *p != '\n'; p++)
    if (*p == '(' && !--n)
      return p;
  LOG_ERROR ("Missing (...) list");
  exit (1);
}

/* Scans the dynamic block selection set list "(ref ...)" at *pp with num
   refs: a 0-based entity index of the block blkhdr (its AcDbBlockRepETag
   id), or "param" or "action" for the last added parameter or action.
   Returns the malloc'ed objects, valid until the next add, and advances
   *pp after the list. Exits on errors. */
static const Dwg_Object **
scan_dynrefs (Dwg_Object_BLOCK_HEADER *blkhdr, void *param, void *action,
              unsigned num, char **pp)
{
  char *p = *pp;
  const Dwg_Object **ents;
  int error;
  Dwg_Object *blkobj;

  p = strchr (p, '(');
  if (!p || num > 5000 || !blkhdr)
    fn_error ("Invalid dynamic block selection set\n");
  p++;
  ents = (const Dwg_Object **)calloc (num ? num : 1, sizeof (Dwg_Object *));
  if (!ents)
    exit (1);
  blkobj = dwg_obj_generic_to_object (blkhdr, &error);
  for (unsigned i = 0; i < num; i++)
    {
      while (*p == ' ' || *p == '\t')
        p++;
      if (memBEGINc (p, "param") || memBEGINc (p, "action"))
        {
          void *elem = *p == 'p' ? param : action;
          if (!elem)
            fn_error ("Missing dynamic block param or action\n");
          ents[i] = dwg_obj_generic_to_object (elem, &error);
          p += *p == 'p' ? 5 : 6;
        }
      else if (isdigit ((unsigned char)*p))
        {
          unsigned long idx = strtoul (p, &p, 10);
          Dwg_Object *ent = get_first_owned_entity (blkobj);
          for (; ent && idx; idx--)
            ent = get_next_owned_entity (blkobj, ent);
          if (!ent)
            fn_error ("Invalid dynamic block entity index\n");
          ents[i] = ent;
        }
      else
        fn_error ("Invalid dynamic block selection set\n");
    }
  while (*p == ' ' || *p == '\t')
    p++;
  if (*p != ')')
    fn_error ("Invalid dynamic block selection set count\n");
  *pp = p + 1;
  return ents;
}

/* Scans the list "(double ...)" with num doubles at *pp. Returns the
   malloc'ed values. Exits on errors. */
static double *
scan_doubles (unsigned num, char **pp)
{
  char *p = strchr (*pp, '(');
  double *values;
  if (!p || num > 5000)
    fn_error ("Invalid value list\n");
  p++;
  values = (double *)calloc (num ? num : 1, sizeof (double));
  if (!values)
    exit (1);
  for (unsigned i = 0; i < num; i++)
    {
      char *q;
      values[i] = strtod (p, &q);
      if (q == p)
        fn_error ("Invalid value list\n");
      p = q;
    }
  *pp = p;
  return values;
}

static char *
next_line (char *restrict p, const char *restrict end)
{
  // the current line is terminated by '\0' in dwg_add_dat
  while (p < end && *p != '\n' && *p != '\0')
    p++;
  if (p < end)
    p++;
  return p;
}

static int
match_line_cmd (const char *restrict p, const char *restrict cmd)
{
  const size_t len = strlen (cmd);
  return memBEGIN (p, cmd, len)
         && (p[len] == '\n' || p[len] == '\r' || p[len] == '\0');
}

static ATTRIBUTE_NORETURN void
fn_error (const char *msg)
{
  fprintf (stderr, "%s", msg);
  exit (1);
}

/* Returns the malloced content of the file, relative to the current
   directory or else to the directory of the ADDFILE. */
static char *
slurp_file (const char *restrict path)
{
  FILE *fp = fopen (path, "rb");
  char *buf;
  long size;
  if (!fp && *path != '/' && addfile && strrchr (addfile, '/'))
    {
      const size_t dirlen = strrchr (addfile, '/') - addfile + 1;
      char *full = (char *)malloc (dirlen + strlen (path) + 1);
      if (!full)
        return NULL;
      memcpy (full, addfile, dirlen);
      strcpy (&full[dirlen], path);
      fp = fopen (full, "rb");
      free (full);
    }
  if (!fp)
    return NULL;
  if (fseek (fp, 0, SEEK_END) || (size = ftell (fp)) <= 0
      || fseek (fp, 0, SEEK_SET))
    {
      fclose (fp);
      return NULL;
    }
  buf = (char *)malloc (size + 1);
  if (buf && fread (buf, 1, size, fp) != (size_t)size)
    {
      free (buf);
      buf = NULL;
    }
  if (buf)
    buf[size] = '\0';
  fclose (fp);
  return buf;
}

/* If the number token at s has a dot, an exponent, or is inf or nan */
static int
is_float_literal (const char *s)
{
  while (*s == ' ' || *s == '\t')
    s++;
  for (; *s && !isspace ((unsigned char)*s); s++)
    if (strchr (".eEnN", *s))
      return 1;
  return 0;
}

/* The setters copy f->size bytes from the value. Only accept a value of
   the kind and size of the field: no pointers, arrays, counts or
   structs from the script. */
typedef union
{
  BITCODE_RC rc;
  BITCODE_RS rs;
  BITCODE_RL rl;
  BITCODE_RLL rll;
} int_value_t;

/* Returns the value i converted to the integer field f, or NULL */
static const void *
int_field_value (const Dwg_DYNAPI_field *f, const int i, int_value_t *v)
{
  static const char *const types[]
      = { "B",   "BB",  "3B",  "4BITS", "BS",  "BSd", "BSx", "BL",
          "BLd", "BLx", "RC",  "RCd",   "RCx", "RS",  "RSd", "RSx",
          "RL",  "RLd", "RLx", "RLL",   "BLL", "MS",  NULL };
  int ok = 0;
  if (!f || f->is_malloc || f->is_string || !strncmp (f->name, "num_", 4))
    return NULL;
  for (int k = 0; types[k]; k++)
    if (strEQ (f->type, types[k]))
      ok = 1;
  if (!ok)
    return NULL;
  switch (f->size)
    {
    case 1:
      v->rc = (BITCODE_RC)((unsigned)i & 0xFF);
      return &v->rc;
    case 2:
      v->rs = (BITCODE_RS)((unsigned)i & 0xFFFF);
      return &v->rs;
    case 4:
      v->rl = (BITCODE_RL)i;
      return &v->rl;
    case 8:
      v->rll = (BITCODE_RLL)i;
      return &v->rll;
    default:
      return NULL;
    }
}

/* A point field taking n doubles */
static int
point_field_ok (const Dwg_DYNAPI_field *f, const int n)
{
  if (!f || f->is_malloc || f->is_string)
    return 0;
  if (f->size == 2 * sizeof (double))
    return n == 2
           && (strEQc (f->type, "2RD") || strEQc (f->type, "2BD")
               || strEQc (f->type, "2DPOINT"));
  return f->size == 3 * sizeof (double)
         && (strEQc (f->type, "3BD") || strEQc (f->type, "3RD")
             || strEQc (f->type, "3DPOINT") || strEQc (f->type, "BE"));
}

static ATTRIBUTE_NORETURN void
field_error (char *restrict p, const char *restrict obj,
             const char *restrict field)
{
  log_p (DWG_LOGLEVEL_ERROR, p);
  LOG_ERROR ("Invalid field or value for %s.%s", obj, field);
  exit (1);
}

/* Field paths: ENT.vec[i].field, ENT.sub.field, ENT.num_vec */

#define MAX_VECTOR_SIZE 0x100000

enum value_kind
{
  KIND_NONE,
  KIND_INT,
  KIND_FLOAT,
  KIND_2D,
  KIND_3D,
  KIND_HANDLE,
  KIND_TEXT
};

/* A resolved field path of an entity or object */
typedef struct
{
  char *addr;        /* address of the value */
  char type[80];     /* dynapi type of the value */
  size_t size;       /* size of the value */
  char *ctxbase;     /* the struct holding the last field */
  char ctxname[80];  /* its entity, object or subclass name */
  int ctx_is_sub;    /* 1: ctxname is a subclass, 2: the common entity
                        fields, 3: the common object fields */
  int is_angle;      /* a direct angle field of the entity */
  const char *field; /* the last field name */
} field_path_t;

static enum value_kind
value_kind (const char *type)
{
  static const char *const ints[]
      = { "B",   "BB",  "3B",  "4BITS", "BS",  "BSd", "BSx", "BL",
          "BLd", "BLx", "RC",  "RCd",   "RCx", "RS",  "RSd", "RSx",
          "RL",  "RLd", "RLx", "RLL",   "BLL", "MS",  NULL };
  for (int k = 0; ints[k]; k++)
    if (strEQ (type, ints[k]))
      return KIND_INT;
  if (strEQc (type, "BD") || strEQc (type, "RD"))
    return KIND_FLOAT;
  if (strEQc (type, "2RD") || strEQc (type, "2BD") || strEQc (type, "2DPOINT"))
    return KIND_2D;
  if (strEQc (type, "3RD") || strEQc (type, "3BD") || strEQc (type, "3DPOINT")
      || strEQc (type, "BE"))
    return KIND_3D;
  if (strEQc (type, "H"))
    return KIND_HANDLE;
  if (strEQc (type, "T") || strEQc (type, "TV") || strEQc (type, "TU"))
    return KIND_TEXT;
  return KIND_NONE;
}

/* The size of a scalar vector element, or 0 */
static size_t
scalar_size (const char *type)
{
  switch (value_kind (type))
    {
    case KIND_INT:
      if (strEQc (type, "BLL") || strEQc (type, "RLL"))
        return 8;
      if (type[1] == 'L')
        return 4;
      if (strEQc (type, "MS"))
        return sizeof (BITCODE_MS);
      if (type[1] == 'S')
        return 2;
      return 1;
    case KIND_FLOAT:
      return sizeof (double);
    case KIND_2D:
      return 2 * sizeof (double);
    case KIND_3D:
      return 3 * sizeof (double);
    case KIND_HANDLE:
      return sizeof (BITCODE_H);
    case KIND_TEXT:
      return sizeof (BITCODE_T);
    case KIND_NONE:
    default:
      return 0;
    }
}

/* The subclass name of a struct type like "Dwg_LWPOLYLINE_width" or
   "struct _dwg_TableCell", without the trailing '*'. 0 if none. */
static int
subclass_name (const char *type, char *sub, const size_t size)
{
  const char *s;
  size_t n;
  if (!strncmp (type, "Dwg_", 4))
    s = type + 4;
  else if (!strncmp (type, "struct _dwg_", 12))
    s = type + 12;
  else
    return 0;
  if (!strncmp (s, "object_", 7) || !strncmp (s, "entity_", 7))
    return 0; // parent pointers
  n = strlen (s);
  if (n && s[n - 1] == '*')
    n--;
  if (!n || n >= size)
    return 0;
  memcpy (sub, s, n);
  sub[n] = '\0';
  return dwg_dynapi_subclass_fields (sub) != NULL;
}

static int
type_is_signed (const char *type)
{
  const size_t n = strlen (type);
  return n > 1 && type[n - 1] == 'd';
}

static long long
get_int (const char *addr, const size_t size, const int is_signed)
{
  switch (size)
    {
    case 1:
      return is_signed ? (long long)*(const signed char *)addr
                       : (long long)*(const unsigned char *)addr;
    case 2:
      {
        uint16_t v;
        memcpy (&v, addr, 2);
        return is_signed ? (long long)(int16_t)v : (long long)v;
      }
    case 4:
      {
        uint32_t v;
        memcpy (&v, addr, 4);
        return is_signed ? (long long)(int32_t)v : (long long)v;
      }
    case 8:
      {
        int64_t v;
        memcpy (&v, addr, 8);
        return (long long)v;
      }
    default:
      return 0;
    }
}

static void
put_int (char *addr, const size_t size, const long long value)
{
  switch (size)
    {
    case 1:
      *(unsigned char *)addr = (unsigned char)value;
      break;
    case 2:
      {
        const uint16_t v = (uint16_t)value;
        memcpy (addr, &v, 2);
      }
      break;
    case 4:
      {
        const uint32_t v = (uint32_t)value;
        memcpy (addr, &v, 4);
      }
      break;
    case 8:
      {
        const int64_t v = (int64_t)value;
        memcpy (addr, &v, 8);
      }
      break;
    default:
      break;
    }
}

static const Dwg_DYNAPI_field *
ctx_field (const field_path_t *fp, const char *field)
{
  switch (fp->ctx_is_sub)
    {
    case 1:
      return dwg_dynapi_subclass_field (fp->ctxname, field);
    case 2:
      return dwg_dynapi_common_entity_field (field);
    case 3:
      return dwg_dynapi_common_object_field (field);
    default:
      return dwg_dynapi_entity_field (fp->ctxname, field);
    }
}

/* The integer count field num_<vec> of the vector field vec */
static const Dwg_DYNAPI_field *
count_field (const field_path_t *fp, const char *vec)
{
  char num[80];
  const Dwg_DYNAPI_field *cf;
  if (strlen (vec) + 5 > sizeof (num))
    return NULL;
  strcpy (num, "num_");
  strcat (num, vec);
  cf = ctx_field (fp, num);
  if (!cf || value_kind (cf->type) != KIND_INT)
    return NULL;
  return cf;
}

/* Resizes the vector field vf of the struct fp->ctxbase to n elements,
   and sets its count field cf. Returns an error message or NULL. */
static const char *
resize_vector (const field_path_t *fp, const Dwg_DYNAPI_field *vf,
               const Dwg_DYNAPI_field *cf, const long long n)
{
  char elem[80];
  char sub[80];
  size_t esize, len;
  long long count;
  char **arrp = (char **)(fp->ctxbase + vf->offset);
  char *arr = *arrp;
  len = strlen (vf->type);
  if (!len || vf->type[len - 1] != '*' || len >= sizeof (elem))
    return "not a vector";
  memcpy (elem, vf->type, len - 1);
  elem[len - 1] = '\0';
  esize = scalar_size (elem);
  if (!esize && subclass_name (elem, sub, sizeof (sub)))
    esize = (size_t)dwg_dynapi_fields_size (sub);
  if (!esize)
    return "unsupported vector type";
  if (n < 0 || n > MAX_VECTOR_SIZE)
    return "invalid vector size";
  count = arr ? get_int (fp->ctxbase + cf->offset, cf->size, 0) : 0;
  if (n < count && value_kind (elem) == KIND_TEXT)
    for (long long k = n; k < count; k++)
      free (*(BITCODE_T *)(arr + k * esize));
  if (n == 0)
    {
      free (arr);
      arr = NULL;
    }
  else
    {
      char *newarr = (char *)realloc (arr, (size_t)n * esize);
      if (!newarr)
        return "out of memory";
      arr = newarr;
      if (n > count)
        memset (arr + count * esize, 0, (size_t)(n - count) * esize);
    }
  *arrp = arr;
  put_int (fp->ctxbase + cf->offset, cf->size, n);
  return NULL;
}

/* Resolves a field path like "vec[2].field" of the entity or object obj
   with the DXF name. Vectors grow to the index when grow is set, and
   their num_vec count follows. Returns an error message or NULL. */
static const char *
resolve_path (void *obj, const char *name, const char *path, const int grow,
              field_path_t *fp)
{
  const char *s = path;
  int first = 1;

  memset (fp, 0, sizeof (*fp));
  fp->ctxbase = (char *)obj;
  if (strlen (name) >= sizeof (fp->ctxname))
    return "invalid name";
  strcpy (fp->ctxname, name);
  for (;;)
    {
      char tok[80];
      size_t n = 0;
      const Dwg_DYNAPI_field *f;
      while (isalnum ((unsigned char)*s) || *s == '_')
        {
          if (n >= sizeof (tok) - 1)
            return "field name too long";
          tok[n++] = *s++;
        }
      tok[n] = '\0';
      if (!n)
        return "missing field name";
      f = ctx_field (fp, tok);
      if (!f && first)
        {
          const int is_entity = is_dwg_entity (name);
          f = is_entity ? dwg_dynapi_common_entity_field (tok)
                        : dwg_dynapi_common_object_field (tok);
          if (f) // the common fields are in the parent struct
            {
              fp->ctxbase = *(char **)obj;
              fp->ctx_is_sub = is_entity ? 2 : 3;
            }
        }
      if (!f || !fp->ctxbase)
        return "unknown field";
      if (strlen (f->type) >= sizeof (fp->type))
        return "unsupported field type";
      strcpy (fp->type, f->type);
      fp->field = f->name;
      fp->addr = fp->ctxbase + f->offset;
      fp->size = f->size;
      fp->is_angle = first && !fp->ctx_is_sub && fp->ctxbase == (char *)obj
                     && dwg_dynapi_is_angle (name, f->name);
      first = 0;
      if (*s == '[')
        {
          char *endp;
          const long idx = strtol (s + 1, &endp, 10);
          const size_t len = strlen (fp->type);
          char sub[80];
          size_t esize;
          if (endp == s + 1 || *endp != ']' || idx < 0
              || idx >= MAX_VECTOR_SIZE)
            return "invalid index";
          s = endp + 1;
          if (len && fp->type[len - 1] == '*' && f->is_malloc)
            { // a vector with a num_ count
              const Dwg_DYNAPI_field *cf = count_field (fp, f->name);
              long long count;
              if (!cf)
                return "vector without count field";
              fp->type[len - 1] = '\0';
              esize = scalar_size (fp->type);
              if (!esize && subclass_name (fp->type, sub, sizeof (sub)))
                esize = (size_t)dwg_dynapi_fields_size (sub);
              if (!esize)
                return "unsupported vector type";
              count = *(char **)fp->addr
                          ? get_int (fp->ctxbase + cf->offset, cf->size, 0)
                          : 0;
              if (idx >= count)
                {
                  const char *err;
                  if (!grow)
                    return "index out of range";
                  err = resize_vector (fp, f, cf, (long long)idx + 1);
                  if (err)
                    return err;
                }
              fp->addr = *(char **)fp->addr + (size_t)idx * esize;
              fp->size = esize;
            }
          else if (!f->is_malloc && (esize = scalar_size (fp->type))
                   && f->size > esize && f->size % esize == 0)
            { // a fixed array, like VERTEX_PFACE_FACE.vertind[4]
              if ((size_t)idx >= f->size / esize)
                return "index out of range";
              fp->addr += (size_t)idx * esize;
              fp->size = esize;
            }
          else
            return "not a vector";
        }
      if (*s != '.')
        break;
      // descend into the struct
      s++;
      {
        char sub[80];
        const size_t len = strlen (fp->type);
        if (!subclass_name (fp->type, sub, sizeof (sub)))
          return "not a struct";
        if (len && fp->type[len - 1] == '*')
          fp->ctxbase = *(char **)fp->addr;
        else
          fp->ctxbase = fp->addr;
        if (!fp->ctxbase)
          return "empty struct";
        strcpy (fp->ctxname, sub);
        fp->ctx_is_sub = 1;
      }
    }
  if (*s)
    return "invalid field path";
  return NULL;
}

static const char *set_handle_by_name (Dwg_Data *restrict dwg, char *addr,
                                       const char *field, const char *name);

/* Assigns the literal value: number, (x y), (x y z), "text", or a handle
   as code.size.ref or "name". Returns an error message or NULL. */
static const char *
assign_value (Dwg_Data *restrict dwg, const field_path_t *fp,
              const char *value)
{
  char *endp;
  switch (value_kind (fp->type))
    {
    case KIND_INT:
      {
        const long long v = strtoll (value, &endp, 10);
        if (endp == value || *endp)
          return "invalid integer";
        if (fp->size > 8)
          return "unsupported field type";
        put_int (fp->addr, fp->size, v);
        return NULL;
      }
    case KIND_FLOAT:
      {
        double v = strtod (value, &endp);
        if (endp == value || *endp)
          return "invalid number";
        if (fp->is_angle)
          v = deg2rad (v);
        memcpy (fp->addr, &v, sizeof (v));
        return NULL;
      }
    case KIND_2D:
    case KIND_3D:
      {
        double pt[3] = { 0.0, 0.0, 0.0 };
        int n = 0;
        const int dim = value_kind (fp->type) == KIND_2D ? 2 : 3;
        if (dim == 3)
          {
            if (3
                    != sscanf (value, "(%lf %lf %lf)%n", &pt[0], &pt[1],
                               &pt[2], &n)
                || value[n])
              return "invalid point, expected (x y z)";
          }
        else if (2 != sscanf (value, "(%lf %lf)%n", &pt[0], &pt[1], &n)
                 || value[n])
          return "invalid point, expected (x y)";
        memcpy (fp->addr, pt, (size_t)dim * sizeof (double));
        return NULL;
      }
    case KIND_HANDLE:
      {
        unsigned code, size;
        unsigned long ref;
        int n = 0;
        BITCODE_H hdl;
        if (value[0] == '"')
          { // a name in its table or dictionary
            char text[256];
            const size_t len = strlen (value);
            if (len < 2 || value[len - 1] != '"' || len - 2 >= sizeof (text))
              return "invalid name, expected \"name\"";
            memcpy (text, value + 1, len - 2);
            text[len - 2] = '\0';
            return set_handle_by_name (dwg, fp->addr, fp->field, text);
          }
        if (3 != sscanf (value, "%u.%u.%lX%n", &code, &size, &ref, &n)
            || value[n] || code > 15)
          return "invalid handle, expected code.size.ref or \"name\"";
        hdl = dwg_add_handleref (dwg, (BITCODE_RC)code, (BITCODE_RLL)ref,
                                 NULL);
        memcpy (fp->addr, &hdl, sizeof (hdl));
        return NULL;
      }
    case KIND_TEXT:
      {
        const size_t len = strlen (value);
        char *text;
        BITCODE_T old, str;
        if (len < 2 || value[0] != '"' || value[len - 1] != '"')
          return "invalid string, expected \"text\"";
        text = strdup (value + 1);
        if (!text)
          return "out of memory";
        text[len - 2] = '\0';
        str = dwg_add_u8_input (dwg, text);
        free (text);
        memcpy (&old, fp->addr, sizeof (old));
        free (old);
        memcpy (fp->addr, &str, sizeof (str));
        return NULL;
      }
    case KIND_NONE:
    default:
      return "unsupported field type";
    }
}

/* Formats the value as dwgadd literal into buf. Returns an error message
   or NULL. */
static const char *
format_value (const field_path_t *fp, char *buf, const size_t size)
{
  int n;
  switch (value_kind (fp->type))
    {
    case KIND_INT:
      if (fp->size > 8)
        return "unsupported field type";
      n = snprintf (buf, size, "%lld",
                    get_int (fp->addr, fp->size, type_is_signed (fp->type)));
      break;
    case KIND_FLOAT:
      {
        double v;
        memcpy (&v, fp->addr, sizeof (v));
        if (fp->is_angle)
          v = rad2deg (v);
        n = snprintf (buf, size, "%.17g", v);
      }
      break;
    case KIND_2D:
      {
        double pt[2];
        memcpy (pt, fp->addr, sizeof (pt));
        n = snprintf (buf, size, "(%.17g %.17g)", pt[0], pt[1]);
      }
      break;
    case KIND_3D:
      {
        double pt[3];
        memcpy (pt, fp->addr, sizeof (pt));
        n = snprintf (buf, size, "(%.17g %.17g %.17g)", pt[0], pt[1], pt[2]);
      }
      break;
    case KIND_HANDLE:
      {
        BITCODE_H hdl;
        memcpy (&hdl, fp->addr, sizeof (hdl));
        if (!hdl)
          return "empty handle";
        n = snprintf (buf, size, "%u.%u.%lX", (unsigned)hdl->handleref.code,
                      (unsigned)hdl->handleref.size,
                      (unsigned long)hdl->absolute_ref);
      }
      break;
    case KIND_TEXT:
      {
        BITCODE_T str;
        int isnew = 0;
        char *u8;
        memcpy (&str, fp->addr, sizeof (str));
        u8 = str ? dwg_string_utf8 (str, &isnew) : NULL;
        n = snprintf (buf, size, "\"%s\"", u8 ? u8 : "");
        if (isnew)
          free (u8);
      }
      break;
    case KIND_NONE:
    default:
      return "unsupported field type";
    }
  if (n < 0 || (size_t)n >= size)
    return "value too long";
  return NULL;
}

/* The table or NOD dictionary a handle field name refers to.
   The more specific names first. */
static const struct
{
  const char *field; /* substring of the lowercase field name */
  const char *table; /* table name, or NULL */
  const char *dict;  /* NOD dictionary name, or NULL */
} handle_hints[] = {
  { "dimstyle", "DIMSTYLE", NULL },
  { "mleaderstyle", NULL, "ACAD_MLEADERSTYLE" },
  { "tablestyle", NULL, "ACAD_TABLESTYLE" },
  { "mlinestyle", NULL, "ACAD_MLINESTYLE" },
  { "mlstyle", NULL, "ACAD_MLINESTYLE" },
  { "visualstyle", NULL, "ACAD_VISUALSTYLE" },
  { "plotstyle", NULL, "ACAD_PLOTSTYLENAME" },
  { "detailviewstyle", NULL, "ACAD_DETAILVIEWSTYLE" },
  { "sectionviewstyle", NULL, "ACAD_SECTIONVIEWSTYLE" },
  { "material", NULL, "ACAD_MATERIAL" },
  { "scale", NULL, "ACAD_SCALELIST" },
  { "group", NULL, "ACAD_GROUP" },
  { "layout", NULL, "ACAD_LAYOUT" },
  { "ltype", "LTYPE", NULL },
  { "linetype", "LTYPE", NULL },
  { "layer", "LAYER", NULL },
  { "style", "STYLE", NULL },
  { "block", "BLOCK", NULL },
  { "ucs", "UCS", NULL },
  { "vport", "VPORT", NULL },
  { "view", "VIEW", NULL },
  { "appid", "APPID", NULL },
};

static const char *const all_tables[]
    = { "BLOCK", "LAYER", "STYLE", "LTYPE",    "VIEW",
        "UCS",   "VPORT", "APPID", "DIMSTYLE", NULL };

/* Search name in the NOD dictionary dictname, by key or by object name */
static BITCODE_H
find_in_nod_dict (Dwg_Data *restrict dwg, const char *dictname,
                  const char *name)
{
  BITCODE_H dict = dwg_find_dictionary (dwg, dictname);
  BITCODE_H ref;
  if (!dict)
    return NULL;
  ref = dwg_find_dicthandle (dwg, dict, name);
  if (!ref)
    ref = dwg_find_dicthandle_objname (dwg, dict, name);
  return ref;
}

/* Returns the absolute handle of the table record or dictionary object
   with this name, for the handle field. Without a hint by the field name,
   all tables and NOD dictionaries are searched, and the name must be
   unique. Returns 0 if not found, with *where set to the searched
   place, or to "ambiguous". */
static BITCODE_RLL
lookup_handle_name (Dwg_Data *restrict dwg, const char *field,
                    const char *name, const char **where)
{
  char lfield[80];
  size_t k;
  BITCODE_H ref = NULL;
  BITCODE_RLL found = 0;
  int num_found = 0;
  Dwg_Object *nod;

  for (k = 0; field[k] && k < sizeof (lfield) - 1; k++)
    lfield[k] = (char)tolower ((unsigned char)field[k]);
  lfield[k] = '\0';
  for (k = 0; k < (size_t)ARRAY_SIZE (handle_hints); k++)
    if (strstr (lfield, handle_hints[k].field))
      {
        if (handle_hints[k].table)
          {
            *where = handle_hints[k].table;
            ref = dwg_find_tablehandle (dwg, name, handle_hints[k].table);
          }
        else
          {
            *where = handle_hints[k].dict;
            ref = find_in_nod_dict (dwg, handle_hints[k].dict, name);
          }
        return ref ? ref->absolute_ref : 0;
      }
  // no hint: search everywhere, the name must be unique
  *where = "all tables and dictionaries";
  for (k = 0; all_tables[k]; k++)
    if ((ref = dwg_find_tablehandle (dwg, name, all_tables[k]))
        && ref->absolute_ref != found)
      {
        found = ref->absolute_ref;
        num_found++;
      }
  nod = dwg_find_nod (dwg);
  if (nod && nod->fixedtype == DWG_TYPE_DICTIONARY)
    {
      const Dwg_Object_DICTIONARY *d = nod->tio.object->tio.DICTIONARY;
      // the NOD entries themselves, like ACAD_GROUP
      if ((ref = dwg_find_dictionary (dwg, name))
          && ref->absolute_ref != found)
        {
          found = ref->absolute_ref;
          num_found++;
        }
      for (BITCODE_BL i = 0; i < d->numitems; i++)
        {
          Dwg_Object *o = d->itemhandles && d->itemhandles[i]
                              ? dwg_ref_object (dwg, d->itemhandles[i])
                              : NULL;
          if (!o || o->fixedtype != DWG_TYPE_DICTIONARY)
            continue;
          if (((ref = dwg_find_dicthandle (dwg, d->itemhandles[i], name))
               || (ref = dwg_find_dicthandle_objname (dwg, d->itemhandles[i],
                                                      name)))
              && ref->absolute_ref != found)
            {
              found = ref->absolute_ref;
              num_found++;
            }
        }
    }
  if (num_found > 1)
    {
      *where = "ambiguous";
      return 0;
    }
  return found;
}

/* Sets the handle field at addr to the object with the name. Keeps the
   ref code of the old handle, default 5 (hard pointer). Returns an error
   message or NULL. */
static const char *
set_handle_by_name (Dwg_Data *restrict dwg, char *addr, const char *field,
                    const char *name)
{
  static char errbuf[160];
  const char *where = "";
  BITCODE_H old, hdl;
  BITCODE_RLL absref = lookup_handle_name (dwg, field, name, &where);
  if (!absref)
    {
      if (strEQc (where, "ambiguous"))
        snprintf (errbuf, sizeof (errbuf),
                  "\"%.100s\" is ambiguous, use code.size.ref", name);
      else
        snprintf (errbuf, sizeof (errbuf), "\"%.100s\" not found in %.40s",
                  name, where);
      return errbuf;
    }
  memcpy (&old, addr, sizeof (old));
  hdl = dwg_add_handleref (dwg, old ? old->handleref.code : 5, absref, NULL);
  memcpy (addr, &hdl, sizeof (hdl));
  return NULL;
}

/* VAR.path = value for paths with vectors or structs, and num_vec resizes.
   obj is the last entity or object if it has the type name, else NULL.
   Returns 1 if the line was such an assignment, 0 if not. */
static int
set_ent_path (Dwg_Data *restrict dwg, char *restrict p, const char *var,
              const char *name, void *obj)
{
  const size_t len = strlen (var);
  const char *nl, *eq, *s;
  char lhs[256];
  char value[1024];
  size_t n;
  field_path_t fp;
  const char *err;
  const Dwg_DYNAPI_field *vf = NULL;

  if (strncmp (p, var, len) || p[len] != '.')
    return 0;
  nl = strchr (p, '\n');
  if (!nl)
    nl = p + strlen (p);
  eq = (const char *)memchr (p, '=', (size_t)(nl - p));
  if (!eq)
    return 0;
  s = p + len + 1;
  n = (size_t)(eq - s);
  while (n && (s[n - 1] == ' ' || s[n - 1] == '\t'))
    n--;
  if (!n || n >= sizeof (lhs))
    return 0;
  memcpy (lhs, s, n);
  lhs[n] = '\0';
  if (!strpbrk (lhs, "[."))
    { // a plain field: only num_vec resizes and common handles are ours
      const Dwg_DYNAPI_field *cf;
      size_t vlen;
      if (strncmp (lhs, "num_", 4))
        { // all handles: code.size.ref or "name"
          const Dwg_DYNAPI_field *hf = dwg_dynapi_entity_field (name, lhs);
          if (!hf)
            hf = is_dwg_entity (name) ? dwg_dynapi_common_entity_field (lhs)
                                      : dwg_dynapi_common_object_field (lhs);
          if (!hf || value_kind (hf->type) != KIND_HANDLE)
            return 0;
        }
      else
        {
          vf = dwg_dynapi_entity_field (name, &lhs[4]);
          cf = dwg_dynapi_entity_field (name, lhs);
          if (!vf && is_dwg_entity (name))
            {
              vf = dwg_dynapi_common_entity_field (&lhs[4]);
              cf = dwg_dynapi_common_entity_field (lhs);
            }
          else if (!vf)
            {
              vf = dwg_dynapi_common_object_field (&lhs[4]);
              cf = dwg_dynapi_common_object_field (lhs);
            }
          vlen = vf ? strlen (vf->type) : 0;
          if (!vf || !cf || !vf->is_malloc || !vlen
              || vf->type[vlen - 1] != '*')
            return 0;
        }
    }
  if (!obj)
    {
      log_p (DWG_LOGLEVEL_ERROR, p);
      LOG_ERROR ("wrong last entity type, needing %s\n", var);
      exit (1);
    }
  s = eq + 1;
  while (*s == ' ' || *s == '\t')
    s++;
  n = (size_t)(nl - s);
  while (n && (s[n - 1] == ' ' || s[n - 1] == '\t' || s[n - 1] == '\r'))
    n--;
  if (n >= sizeof (value))
    n = sizeof (value) - 1;
  memcpy (value, s, n);
  value[n] = '\0';

  err = resolve_path (obj, name, lhs, 1, &fp);
  if (!err && !strncmp (fp.field, "num_", 4)
      && (vf = ctx_field (&fp, &fp.field[4])) && vf->is_malloc)
    {
      char *endp;
      const long long num = strtoll (value, &endp, 10);
      const Dwg_DYNAPI_field *cf = count_field (&fp, vf->name);
      if (endp == value || *endp)
        err = "invalid integer";
      else if (!cf)
        err = "not a vector count";
      else
        err = resize_vector (&fp, vf, cf, num);
    }
  else if (!err)
    err = assign_value (dwg, &fp, value);
  if (err)
    {
      log_p (DWG_LOGLEVEL_ERROR, p);
      LOG_ERROR ("%s.%s: %s", var, lhs, err);
      exit (1);
    }
  LOG_TRACE ("%s.%s = %s\n", var, lhs, value);
  return 1;
}

/* A variable for $(var.path) references */
typedef struct
{
  const char *var;
  const char *name;
  void *obj;
} named_var_t;

/* The first "$(" in the len bytes at s, or NULL */
static const char *
find_ref (const char *s, size_t len)
{
  size_t i;
  for (i = 0; i + 1 < len; i++)
    if (s[i] == '$' && s[i + 1] == '(')
      return &s[i];
  return NULL;
}

/* Returns a malloced copy of the line at p with all $(var.path)
   references replaced by their values, or NULL if it has none. */
static char *
expand_line (char *p, const named_var_t *vars, const int nvars)
{
  const char *nl = strchr (p, '\n');
  const size_t linelen = nl ? (size_t)(nl - p) : strlen (p);
  const char *s = p;
  const char *ref;
  size_t cap = linelen + 256, len = 0;
  char *out;

  ref = find_ref (p, linelen);
  if (!ref)
    return NULL;
  out = (char *)malloc (cap);
  if (!out)
    return NULL;
  while (ref)
    {
      char varname[80];
      char path[256];
      char value[1024];
      const char *close, *dot, *err = NULL;
      const size_t rest = linelen - (size_t)(ref - p);
      size_t vlen;
      int k;
      field_path_t fp;
      close = (const char *)memchr (ref, ')', rest);
      dot = (const char *)memchr (ref, '.', rest);
      if (!close || !dot || dot > close || dot == ref + 2
          || (size_t)(dot - ref - 2) >= sizeof (varname)
          || (size_t)(close - dot - 1) >= sizeof (path))
        err = "invalid $(var.field) reference";
      else
        {
          memcpy (varname, ref + 2, (size_t)(dot - ref - 2));
          varname[dot - ref - 2] = '\0';
          memcpy (path, dot + 1, (size_t)(close - dot - 1));
          path[close - dot - 1] = '\0';
          for (k = 0; k < nvars; k++)
            if (vars[k].obj && strEQ (vars[k].var, varname))
              break;
          if (k == nvars)
            err = "unknown variable";
          else
            err = resolve_path (vars[k].obj, vars[k].name, path, 0, &fp);
          if (!err)
            err = format_value (&fp, value, sizeof (value));
        }
      if (err)
        {
          free (out);
          log_p (DWG_LOGLEVEL_ERROR, p);
          LOG_ERROR ("%.*s: %s", close ? (int)(close - ref + 1) : 2, ref, err);
          exit (1);
        }
      vlen = strlen (value);
      if (len + (size_t)(ref - s) + vlen + linelen + 2 > cap)
        {
          char *newout;
          cap = len + (size_t)(ref - s) + vlen + linelen + 256;
          newout = (char *)realloc (out, cap);
          if (!newout)
            {
              free (out);
              return NULL;
            }
          out = newout;
        }
      memcpy (out + len, s, (size_t)(ref - s));
      len += (size_t)(ref - s);
      memcpy (out + len, value, vlen);
      len += vlen;
      s = close + 1;
      ref = find_ref (s, linelen - (size_t)(s - p));
    }
  // cap always leaves room for the rest of the line
  memcpy (out + len, s, linelen - (size_t)(s - p));
  len += linelen - (size_t)(s - p);
  out[len++] = '\n';
  out[len] = '\0';
  return out;
}

/* The script variable names which differ from the lowercase DXF name */
static const struct
{
  const char *var;
  const char *name;
} var_aliases[] = {
  { "xref", "INSERT" },
  { "dimali", "DIMENSION_ALIGNED" },
  { "dimlin", "DIMENSION_LINEAR" },
  { "dimang2ln", "DIMENSION_ANG2LN" },
  { "dimang3pt", "DIMENSION_ANG3PT" },
  { "dimdia", "DIMENSION_DIAMETER" },
  { "dimord", "DIMENSION_ORDINATE" },
  { "dimrad", "DIMENSION_RADIUS" },
};

#define CHK_MISSING_BLOCK_HEADER                                              \
  if (!hdr)                                                                   \
    fn_error ("Missing block header\n");

#define ADD_INITIAL                                                           \
  mspace = dwg_model_space_object (dwg);                                      \
  hdr = mspace ? mspace->tio.object->tio.BLOCK_HEADER : NULL;                 \
  orig_num = dwg->num_objects;                                                \
  initial = 0

static int
dwg_add_dat (Dwg_Data **dwgp, Bit_Chain *dat)
{
  Dwg_Data *dwg = NULL;
  Dwg_Object *mspace = NULL;
  Dwg_Object_BLOCK_HEADER *hdr = NULL;
  Dwg_Object_BLOCK_HEADER *prev_hdr = NULL; // the space outside the block
  const char *prev_hdr_s = NULL;
  const char *end;
  char *p;
  Dwg_Version_Type version;
  int error;
  int i = 0;
  int initial = 1;
  int imperial = 0;
  int repeat_open = 0;
  BITCODE_BL orig_num = 0;
  typedef struct
  {
    int type;
    union
    {
      Dwg_Entity_ATTDEF *attdef;
      Dwg_Entity_ATTRIB *attrib;
      Dwg_Entity_LINE *line;
      Dwg_Entity__3DLINE *_3dline;
      Dwg_Entity_RAY *ray;
      Dwg_Entity_XLINE *xline;
      Dwg_Entity_CIRCLE *circle;
      Dwg_Entity_ARC *arc;
      Dwg_Entity_POINT *point;
      Dwg_Entity_VIEWPORT *viewport;
      Dwg_Entity_TEXT *text;
      Dwg_Entity_MTEXT *mtext;
      Dwg_Entity_INSERT *insert;
      Dwg_Entity_INSERT *xref;
      Dwg_Entity_MINSERT *minsert;
      Dwg_Entity_DIMENSION_LINEAR *dimlin;
      Dwg_Entity_DIMENSION_ALIGNED *dimali;
      Dwg_Entity_DIMENSION_DIAMETER *dimdia;
      Dwg_Entity_DIMENSION_RADIUS *dimrad;
      Dwg_Entity_DIMENSION_ORDINATE *dimord;
      Dwg_Entity_DIMENSION_ANG2LN *dimang2ln;
      Dwg_Entity_DIMENSION_ANG3PT *dimang3pt;
      Dwg_Entity_ARC_DIMENSION *arc_dimension;
      Dwg_Entity_BLOCK *block;
      Dwg_Entity_ENDBLK *endblk;
      Dwg_Entity_REPEAT *repeat;
      Dwg_Entity_ENDREP *endrep;
      Dwg_Entity__3DFACE *_3dface;
      Dwg_Entity__3DSOLID *_3dsolid;
      Dwg_Entity_REGION *region;
      Dwg_Entity_SOLID *solid;
      Dwg_Entity_TRACE *trace;
      Dwg_Entity_SHAPE *shape;
      Dwg_Entity_ELLIPSE *ellipse;
      Dwg_Entity_SPLINE *spline;
      Dwg_Entity_LEADER *leader;
      Dwg_Entity_MULTILEADER *multileader;
      Dwg_Entity_TOLERANCE *tolerance;
      Dwg_Entity_SECTIONOBJECT *sectionobject;
      Dwg_Entity_POLYLINE_2D *polyline_2d;
      Dwg_Entity_POLYLINE_3D *polyline_3d;
      Dwg_Entity_POLYLINE_MESH *polyline_mesh;
      Dwg_Entity_POLYLINE_PFACE *polyline_pface;
      Dwg_Entity_LWPOLYLINE *lwpolyline;
      Dwg_Entity_MLINE *mline;
      Dwg_Entity_WIPEOUT *wipeout;
      Dwg_Entity_MESH *mesh;
      Dwg_Entity_HELIX *helix;
      Dwg_Entity_LIGHT *light;
      Dwg_Entity_CAMERA *camera;
      Dwg_Entity_PDFUNDERLAY *pdfunderlay;
      Dwg_Entity_DGNUNDERLAY *dgnunderlay;
      Dwg_Entity_DWFUNDERLAY *dwfunderlay;
      Dwg_Object_SUN *sun;
      Dwg_Object_GEODATA *geodata;
      Dwg_Object_PDFDEFINITION *pdfdefinition;
      Dwg_Object_DGNDEFINITION *dgndefinition;
      Dwg_Object_DWFDEFINITION *dwfdefinition;
      Dwg_Object_SCALE *scale;
      Dwg_Object_VISUALSTYLE *visualstyle;
      Dwg_Object_DICTIONARY *dictionary;
      Dwg_Object_XRECORD *xrecord;
      Dwg_Object_MLINESTYLE *mlinestyle;
      Dwg_Object_MLEADERSTYLE *mleaderstyle;
      Dwg_Object_MATERIAL *material;
      Dwg_Object_PLOTSETTINGS *plotsettings;
      Dwg_Object_TABLESTYLE *tablestyle;
      Dwg_Entity_TABLE *table;
      Dwg_Object_DIMSTYLE *dimstyle;
      Dwg_Object_UCS *ucs;
      Dwg_Object_LAYER *layer;
      Dwg_Object_STYLE *style;
      Dwg_Object_LTYPE *ltype;
      Dwg_Object_VPORT *vport;
      Dwg_Object_VIEW *view;
      Dwg_Object_LAYOUT *layout;
      Dwg_Object_GROUP *group;
      Dwg_Object_BLOCKLINEARPARAMETER *blocklinearparameter;
      Dwg_Object_BLOCKPOLARPARAMETER *blockpolarparameter;
      Dwg_Object_BLOCKXYPARAMETER *blockxyparameter;
      Dwg_Object_BLOCKROTATIONPARAMETER *blockrotationparameter;
      Dwg_Object_BLOCKFLIPPARAMETER *blockflipparameter;
      Dwg_Object_BLOCKALIGNMENTPARAMETER *blockalignmentparameter;
      Dwg_Object_BLOCKBASEPOINTPARAMETER *blockbasepointparameter;
      Dwg_Object_BLOCKPOINTPARAMETER *blockpointparameter;
      Dwg_Object_BLOCKVISIBILITYPARAMETER *blockvisibilityparameter;
      Dwg_Object_BLOCKMOVEACTION *blockmoveaction;
      Dwg_Object_BLOCKSTRETCHACTION *blockstretchaction;
      Dwg_Object_BLOCKSCALEACTION *blockscaleaction;
      Dwg_Object_BLOCKROTATEACTION *blockrotateaction;
      Dwg_Object_BLOCKFLIPACTION *blockflipaction;
      Dwg_Object_BLOCKARRAYACTION *blockarrayaction;
      Dwg_Object_BLOCKPOLARSTRETCHACTION *blockpolarstretchaction;
    } u;
  } lastent_t;
  lastent_t ent, insert, dict, mtext, region, tbl;
  // the last dynamic block, its last parameter and action
  Dwg_Object_BLOCK_HEADER *dynblk = NULL;
  void *dynparam = NULL, *dynaction = NULL;
  Dwg_Object_BLOCKLINEARPARAMETER *dynlinear = NULL;
  Dwg_Object_BLOCKVISIBILITYPARAMETER *dynvis = NULL;
  char text[120];
  char prompt[120];
  char tag[120];
  char default_text[120];
  struct
  {
    int type;
    char var[64];
    const char *name;
    void *obj;
  } lasttypes[64];
  int num_lasttypes = 0;
  char *xline = NULL;
  char *line_p = NULL;
  const char *hdr_s = "mspace";

  LOG_TRACE ("==========================================\n");
  if (!dat->chain)
    abort ();
  dwg = *dwgp;
  ent = (lastent_t){ .type = DWG_TYPE_UNUSED, .u.insert = NULL };
  insert = (lastent_t){ .type = DWG_TYPE_UNUSED, .u.insert = NULL };
  dict = (lastent_t){ .type = DWG_TYPE_UNUSED, .u.dictionary = NULL };
  mtext = (lastent_t){ .type = DWG_TYPE_UNUSED, .u.mtext = NULL };
  region = (lastent_t){ .type = DWG_TYPE_UNUSED, .u.region = NULL };
  tbl = (lastent_t){ .type = DWG_TYPE_UNUSED, .u.table = NULL };
  if (!dwg->header.version)
    version = R_2018;
  else
    version = dwg->header.version;
  memset (&ent, 0, sizeof (lastent_t));
  p = (char *)dat->chain;
  end = (char *)&dat->chain[dat->size - 1];

  // read dat line by line and call the matching add API
  while (p && p < end)
    {
      char s1[120];
      dwg_point_2d p2 = { 0.0, 0.0 };
      dwg_point_2d p3 = { 0.0, 0.0 };
      dwg_point_2d p4 = { 0.0, 0.0 };
      dwg_point_3d pt1 = { 0.0, 0.0, 0.0 };
      dwg_point_3d pt2 = { 0.0, 0.0, 0.0 };
      dwg_point_3d pt3 = { 0.0, 0.0, 0.0 };
      dwg_point_3d pt4 = { 0.0, 0.0, 0.0 };
      dwg_point_3d scale = { 0.0, 0.0, 0.0 };
      double height = 0.0, rot = 0.0, len = 0.0, f1 = 0.0, f2 = 0.0;
      int i1 = 0, i2 = 0, flags = 0;
      unsigned u = 0U;

      while (p < end && (*p == ' ' || *p == '\t'))
        p++; // skip spaces
      if (p == end)
        break;
      if (*p == '\n' || *p == '#')
        { // skip empty lines and comments
          p = next_line (p, end);
          continue;
        }
      // Terminate the current line, so that each sscanf() does not
      // strlen() the whole rest of the script (GH #1700).
      {
        char *eol = (char *)memchr (p, '\n', (size_t)(end - p));
        if (eol)
          *eol = '\0';
      }
      LOG_INSANE ("< \"%.*s\"...\n\n", 80, p);
      if (memBEGINc (p, "readdwg"))
        {
          if (!initial || dwg->num_objects)
            {
              LOG_ERROR ("readdwg seen, but DWG already initialized");
              exit (1);
            }
          if (1 == SSCANF_S (p, "readdwg " FMT_PATH, text SZ))
            {
              LOG_INFO ("readdwg %s\n", text);
              if ((error = dwg_read_file (text, *dwgp)) >= DWG_ERR_CRITICAL)
                {
                  LOG_ERROR ("Invalid readdwg \"%s\" => error 0x%x", text,
                             error);
                  exit (1);
                }
              dwg = *dwgp;
              ADD_INITIAL;
              p = next_line (p, end);
              continue;
            }
          else
            {
              LOG_ERROR ("readdwg syntax error");
              exit (1);
            }
        }
      else if (memBEGINc (p, "readdxf"))
        {
          if (!initial || dwg->num_objects)
            {
              LOG_ERROR ("readdxf seen, but DWG already initialized");
              exit (1);
            }
          if (1 == SSCANF_S (p, "readdxf " FMT_PATH, text SZ))
            {
              LOG_INFO ("readdxf %s\n", text);
              if ((error = dxf_read_file (text, *dwgp)) >= DWG_ERR_CRITICAL)
                {
                  LOG_ERROR ("Invalid readdxf \"%s\" => error 0x%x", text,
                             error);
                  exit (1);
                }
              dwg = *dwgp;
              ADD_INITIAL;
              p = next_line (p, end);
              continue;
            }
          else
            {
              LOG_ERROR ("readdxf syntax error");
              exit (1);
            }
        }
      else if (memBEGINc (p, "readjson"))
        {
          if (!initial || dwg->num_objects)
            {
              LOG_ERROR ("readjson seen, but DWG already initialized");
              exit (1);
            }
          if (1 == SSCANF_S (p, "readjson " FMT_PATH, text SZ))
            {
              Bit_Chain in_dat = EMPTY_CHAIN (0);
              LOG_INFO ("readjson %s\n", text);
              in_dat.fh = fopen (text, "rb");
              if (in_dat.fh)
                dat_read_file (&in_dat, in_dat.fh, text);
              if (!in_dat.fh
                  || (error = dwg_read_json (&in_dat, *dwgp))
                         >= DWG_ERR_CRITICAL)
                {
                  LOG_ERROR ("Invalid readjson \"%s\" => error 0x%x", text,
                             error);
                  free (in_dat.chain);
                  exit (1);
                }
              fclose (in_dat.fh);
              free (in_dat.chain);
              dwg = *dwgp;
              ADD_INITIAL;
              p = next_line (p, end);
              continue;
            }
          else
            {
              LOG_ERROR ("readjson syntax error");
              exit (1);
            }
        }
      else if (memBEGINc (p, "imperial"))
        {
          if (!initial || dwg->num_objects)
            {
              LOG_ERROR ("`imperial' directive out of header section");
              exit (1);
            }
          imperial = 1;
          p = next_line (p, end);
          continue;
        }
      else if (memBEGINc (p, "version"))
        {
          int i_ver;
          double f_ver;
          char s_ver[16];

          if (!initial || dwg->num_objects)
            {
              LOG_ERROR ("`version' directive out of header section");
              exit (1);
            }

          i = SSCANF_S (p, "version %d", &i_ver);
          if (i)
            {
              snprintf (s_ver, 16, "r%d", i_ver);
              s_ver[15] = '\0';
              version = dwg_version_as (s_ver);
              p += strlen ("version ");
            }
          else if ((i = SSCANF_S (p, "version %lf", &f_ver)))
            {
              snprintf (s_ver, 16, "r%f", f_ver);
              s_ver[15] = '\0';
              version = dwg_version_as (s_ver);
            }
          if (!i || version >= R_AFTER)
            {
              fprintf (stderr, "Invalid version %.*s\n", 40, p);
              exit (1);
            }
          p = next_line (p, end);
          continue;
        }

      if (initial)
        {
          if (!dwg)
            dwg = dwg_new_Document (version, imperial, 0);
          else
            dwg_add_Document (dwg, imperial);
          *dwgp = dwg;
          ADD_INITIAL;
          LOG_TRACE ("==========================================\n");
        }

// set entity/object field values.
#define SET_ENT(var, name)                                                    \
  if (set_ent_path (dwg, p, #var, #name,                                      \
                    ent.type == DWG_TYPE_##name ? (void *)ent.u.var : NULL))  \
    {                                                                         \
    }                                                                         \
  else if (2 == SSCANF_S (p, #var "." FMT_NAME " = %lf\n", s1 SZ, &f1))       \
    {                                                                         \
      const Dwg_DYNAPI_field *f = dwg_dynapi_entity_field (#name, s1);        \
      if (!ent.u.var || ent.type != DWG_TYPE_##name)                          \
        {                                                                     \
          log_p (DWG_LOGLEVEL_ERROR, p);                                      \
          LOG_ERROR ("wrong last entity type 0x%x, needing " #var, ent.type); \
          exit (1);                                                           \
        }                                                                     \
      if (!f)                                                                 \
        field_error (p, #var, s1);                                            \
      if (2 == SSCANF_S (p, #var "." FMT_NAME " = %d\n", s1 SZ, &i1)          \
          && i1 == f1 && !dwg_dynapi_is_float (f))                            \
        {                                                                     \
          int_value_t v;                                                      \
          const void *val = int_field_value (f, i1, &v);                      \
          if (!val)                                                           \
            field_error (p, #var, s1);                                        \
          dwg_dynapi_entity_set_value (ent.u.var, #name, s1, val, 0);         \
          LOG_TRACE (#var ".%s = %d\n", s1, i1);                              \
        }                                                                     \
      else if (dwg_dynapi_is_float (f))                                       \
        {                                                                     \
          if (dwg_dynapi_is_angle (#name, s1))                                \
            f1 = deg2rad (f1);                                                \
          dwg_dynapi_entity_set_value (ent.u.var, #name, s1, &f1, 0);         \
          LOG_TRACE (#var ".%s = %f\n", s1, f1);                              \
        }                                                                     \
      else                                                                    \
        field_error (p, #var, s1);                                            \
    }                                                                         \
  else if (2                                                                  \
           == SSCANF_S (p, #var "." FMT_NAME " = " FMT_ANY "\n", s1 SZ,       \
                        text SZ))                                             \
    {                                                                         \
      char *str;                                                              \
      if (strlen (text) && text[strlen (text) - 1] == '"')                    \
        text[strlen (text) - 1] = '\0';                                       \
      if (!ent.u.var || ent.type != DWG_TYPE_##name)                          \
        {                                                                     \
          log_p (DWG_LOGLEVEL_ERROR, p);                                      \
          LOG_ERROR ("wrong last entity type 0x%x, needing " #var "\n",       \
                     ent.type);                                               \
          exit (1);                                                           \
        }                                                                     \
      {                                                                       \
        const Dwg_DYNAPI_field *ef                                            \
            = dwg_dynapi_entity_field (#name, s1);                            \
        if (ef && ef->is_string)                                              \
          {                                                                   \
            str = strdup (text);                                              \
            dwg_dynapi_entity_set_value (ent.u.var, #name, s1, &str, 1);      \
            free (str);                                                       \
            LOG_TRACE (#var ".%s = \"%s\"\n", s1, text);                      \
          }                                                                   \
        else                                                                  \
          field_error (p, #var, s1);                                          \
      }                                                                       \
    }

      // replace $(var.path) references by their values
      if (ent.u.insert)
        { // remember the last entity or object of each type
          int k;
          for (k = 0; k < num_lasttypes; k++)
            if (lasttypes[k].type == ent.type)
              break;
          if (k < (int)ARRAY_SIZE (lasttypes))
            {
              const Dwg_Object *eobj
                  = dwg_obj_generic_to_object (ent.u.insert, &error);
              const char *entname = eobj ? eobj->name : NULL;
              size_t j;
              if (k == num_lasttypes && entname
                  && strlen (entname) < sizeof (lasttypes[k].var))
                {
                  for (j = 0; entname[j]; j++)
                    lasttypes[k].var[j]
                        = (char)tolower ((unsigned char)entname[j]);
                  lasttypes[k].var[j] = '\0';
                  lasttypes[k].name = entname;
                  lasttypes[k].type = ent.type;
                  num_lasttypes++;
                }
              if (k < num_lasttypes)
                lasttypes[k].obj = ent.u.insert;
            }
        }
      {
        named_var_t vars[ARRAY_SIZE (lasttypes) * 2 + 5];
        int nvars = 0;
        for (int k = 0; k < num_lasttypes; k++)
          {
            vars[nvars++] = (named_var_t){ lasttypes[k].var, lasttypes[k].name,
                                           lasttypes[k].obj };
            for (size_t j = 0; j < (size_t)ARRAY_SIZE (var_aliases); j++)
              if (strEQ (var_aliases[j].name, lasttypes[k].name)
                  && nvars < (int)ARRAY_SIZE (vars) - 5)
                vars[nvars++]
                    = (named_var_t){ var_aliases[j].var, lasttypes[k].name,
                                     lasttypes[k].obj };
          }
        if (insert.u.insert)
          vars[nvars++] = (named_var_t){ "insert", "INSERT", insert.u.insert };
        if (dict.u.dictionary)
          vars[nvars++]
              = (named_var_t){ "dict", "DICTIONARY", dict.u.dictionary };
        if (mtext.u.mtext)
          vars[nvars++] = (named_var_t){ "mtext", "MTEXT", mtext.u.mtext };
        if (region.u.region)
          vars[nvars++] = (named_var_t){ "region", "REGION", region.u.region };
        if (tbl.u.table)
          vars[nvars++] = (named_var_t){ "tbl", "TABLE", tbl.u.table };
        xline = expand_line (p, vars, nvars);
        if (xline)
          {
            LOG_TRACE ("%s", xline);
            line_p = p;
            p = xline;
          }
      }

      if (match_line_cmd (p, "pspace"))
        {
          Dwg_Object *pspace = dwg_paper_space_object (dwg);
          if (pspace)
            {
              hdr = pspace->tio.object->tio.BLOCK_HEADER;
              hdr_s = "pspace";
              LOG_TRACE ("pspace\n");
            }
          else
            fn_error ("Empty pspace object\n");
        }
      else if (match_line_cmd (p, "mspace"))
        {
          if (mspace)
            {
              // gcc -O2 ubsan bug
              GCC80_DIAG_IGNORE (-Wmaybe-uninitialized)
              hdr = mspace->tio.object->tio.BLOCK_HEADER;
              GCC80_DIAG_RESTORE
              hdr_s = "mspace";
              LOG_TRACE ("mspace\n");
            }
          else
            fn_error ("Empty mspace object\n");
        }
      else if (8
               == SSCANF_S (p,
                            "attdef %lf %d " FMT_ANY " (%lf %lf %lf) " FMT_TAG
                            " " FMT_ANY,
                            &height, &flags, prompt SZ, &pt1.x, &pt1.y, &pt1.z,
                            tag SZ, default_text SZ))
        {
          if (version < R_2_20b)
            fn_error ("Invalid entity ATTDEF <r2.0b\n");
          LOG_TRACE ("add_ATTDEF %s %f %d \"%s\" (%f %f %f) %s \"%s\"\n",
                     hdr_s, height, flags, prompt, pt1.x, pt1.y, pt1.z, tag,
                     default_text);
          CHK_MISSING_BLOCK_HEADER
          GCC80_DIAG_IGNORE (-Wmaybe-uninitialized)
          ent = (lastent_t){ .u.attdef
                             = dwg_add_ATTDEF (hdr, height, flags, prompt,
                                               &pt1, tag, default_text),
                             .type = DWG_TYPE_ATTDEF };
          GCC80_DIAG_RESTORE
        }
      else
        // clang-format off
        SET_ENT (attdef, ATTDEF)
      // clang-format on
      else if (7
               == SSCANF_S (
                   p, "attrib %lf %d (%lf %lf %lf) " FMT_TAG " " FMT_ANY,
                   &height, &flags, &pt1.x, &pt1.y, &pt1.z, tag SZ, text SZ))
      {
        if (version < R_2_20b)
          fn_error ("Invalid entity ATTRIB <r2.0b\n");
        // insert also holds the last minsert, which has another layout
        if (insert.type != DWG_TYPE_INSERT || !insert.u.insert)
          {
            log_p (DWG_LOGLEVEL_ERROR, p);
            fn_error ("Missing INSERT for ATTRIB\n");
          }
        LOG_TRACE ("add_ATTRIB insert %f %d (%f %f %f) %s \"%s\"\n", height,
                   flags, pt1.x, pt1.y, pt1.z, tag, text);
        ent = (lastent_t){ .u.attrib = dwg_add_ATTRIB (insert.u.insert, height,
                                                       flags, &pt1, tag, text),
                           .type = DWG_TYPE_ATTRIB };
      }
      else
          // clang-format off
        SET_ENT (attrib, ATTRIB)
      // clang-format on
      else if (6
               == SSCANF_S (p, "3dline (%lf %lf %lf) (%lf %lf %lf)", &pt1.x,
                            &pt1.y, &pt1.z, &pt2.x, &pt2.y, &pt2.z))
      {
        if (version < R_2_4)
          fn_error ("Invalid entity 3DLINE\n");
        LOG_TRACE ("add_3DLINE %s (%f %f %f) (%f %f %f)\n", hdr_s, pt1.x,
                   pt1.y, pt1.z, pt2.x, pt2.y, pt2.z);
        CHK_MISSING_BLOCK_HEADER
        if (version < R_11)
          ent = (lastent_t){ .u._3dline = dwg_add_3DLINE (hdr, &pt1, &pt2),
                             .type = DWG_TYPE__3DLINE };
        else
          ent = (lastent_t){ .u.line = dwg_add_LINE (hdr, &pt1, &pt2),
                             .type = DWG_TYPE_LINE };
      }
      else
          // clang-format off
        SET_ENT (_3dline, _3DLINE)
      // clang-format on
      else if (6
               == SSCANF_S (p, "line (%lf %lf %lf) (%lf %lf %lf)", &pt1.x,
                            &pt1.y, &pt1.z, &pt2.x, &pt2.y, &pt2.z))
      {
        LOG_TRACE ("add_LINE %s (%f %f %f) (%f %f %f)\n", hdr_s, pt1.x, pt1.y,
                   pt1.z, pt2.x, pt2.y, pt2.z);
        CHK_MISSING_BLOCK_HEADER
        ent = (lastent_t){ .u.line = dwg_add_LINE (hdr, &pt1, &pt2),
                           .type = DWG_TYPE_LINE };
      }
      else
          // clang-format off
        SET_ENT (line, LINE)
      // clang-format on
      else if (6
               == SSCANF_S (p, "ray (%lf %lf %lf) (%lf %lf %lf)", &pt1.x,
                            &pt1.y, &pt1.z, &pt2.x, &pt2.y, &pt2.z))
      {
        if (version <= R_11)
          fn_error ("Invalid entity RAY <r13\n");
        LOG_TRACE ("add_RAY %s (%f %f %f) (%f %f %f)\n", hdr_s, pt1.x, pt1.y,
                   pt1.z, pt2.x, pt2.y, pt2.z);
        CHK_MISSING_BLOCK_HEADER
        ent = (lastent_t){ .u.ray = dwg_add_RAY (hdr, &pt1, &pt2),
                           .type = DWG_TYPE_RAY };
      }
      else
          // clang-format off
        SET_ENT (ray, RAY)
      // clang-format on
      else if (6
               == SSCANF_S (p, "xline (%lf %lf %lf) (%lf %lf %lf)", &pt1.x,
                            &pt1.y, &pt1.z, &pt2.x, &pt2.y, &pt2.z))
      {
        if (version <= R_11)
          fn_error ("Invalid entity XLINE\n");
        LOG_TRACE ("add_XLINE %s (%f %f %f) (%f %f %f)\n", hdr_s, pt1.x, pt1.y,
                   pt1.z, pt2.x, pt2.y, pt2.z);
        CHK_MISSING_BLOCK_HEADER
        ent = (lastent_t){ .u.xline = dwg_add_XLINE (hdr, &pt1, &pt2),
                           .type = DWG_TYPE_XLINE };
      }
      else
          // clang-format off
        SET_ENT (xline, XLINE)
      // clang-format on
      else if ((i = SSCANF_S (p, "text " FMT_ANY " (%lf %lf %lf) %lf\n",
                              text SZ, &pt1.x, &pt1.y, &pt1.z, &height))
               >= 5)
      {
        if (strlen (text) && text[strlen (text) - 1] == '"')
          text[strlen (text) - 1] = '\0'; // strip the \"
        LOG_TRACE ("add_TEXT %s %s (%f %f %f) %f\n", hdr_s, text, pt1.x, pt1.y,
                   pt1.z, height);
        CHK_MISSING_BLOCK_HEADER
        GCC80_DIAG_IGNORE (-Wmaybe-uninitialized)
        ent = (lastent_t){ .u.text = dwg_add_TEXT (hdr, text, &pt1, height),
                           .type = DWG_TYPE_TEXT };
        GCC80_DIAG_RESTORE
      }
      else
          // clang-format off
        SET_ENT (text, TEXT)
      // clang-format on
      else if (5
               == SSCANF_S (p, "mtext (%lf %lf %lf) %lf " FMT_ANY, &pt1.x,
                            &pt1.y, &pt1.z, &height, text SZ))
      {
        if (strlen (text) && text[strlen (text) - 1] == '"')
          text[strlen (text) - 1] = '\0'; // strip the \"
        if (version <= R_11)
          fn_error ("Invalid entity MTEXT\n");
        LOG_TRACE ("add_MTEXT %s (%f %f %f) %f \"%s\"\n", hdr_s, pt1.x, pt1.y,
                   pt1.z, height, text);
        CHK_MISSING_BLOCK_HEADER
        mtext = ent
            = (lastent_t){ .u.mtext = dwg_add_MTEXT (hdr, &pt1, height, text),
                           .type = DWG_TYPE_MTEXT };
      }
      else
          // clang-format off
        SET_ENT (mtext, MTEXT)
      // clang-format on
      else if (1 == SSCANF_S (p, "block " FMT_TBL, text SZ))
      {
        if (strlen (text) && text[strlen (text) - 1] == '"')
          text[strlen (text) - 1] = '\0'; // strip the \"
        CHK_MISSING_BLOCK_HEADER
        if (prev_hdr)
          fn_error ("Nested BLOCK not allowed\n");
        if (!dwg_is_valid_name_u8 (dwg, text))
          fn_error ("Invalid BLOCK name\n");
        else
          {
            Dwg_Object_BLOCK_HEADER *blk = dwg_add_BLOCK_HEADER (dwg, text);
            if (!blk)
              fn_error ("Invalid BLOCK\n");
            // the following entities until endblk go into the block
            prev_hdr = hdr;
            prev_hdr_s = hdr_s;
            hdr = blk;
            hdr_s = "block";
            ent = (lastent_t){ .u.block = dwg_add_BLOCK (hdr, text),
                               .type = DWG_TYPE_BLOCK };
          }
      }
      else
          // clang-format off
        SET_ENT (block, BLOCK)
      // clang-format on
      else if (match_line_cmd (p, "endblk"))
      {
        LOG_TRACE ("add_ENDBLK\n");
        if (!prev_hdr)
          fn_error ("Missing BLOCK for ENDBLK\n");
        dwg_add_ENDBLK (hdr);
        hdr = prev_hdr;
        hdr_s = prev_hdr_s;
        prev_hdr = NULL;
      }
      else
          // clang-format off
        SET_ENT (endblk, ENDBLK)
      // clang-format on
      else if (match_line_cmd (p, "repeat"))
      {
        Dwg_Entity_REPEAT *_repeat;
        if (repeat_open)
          fn_error ("Nested REPEAT not allowed\n");
        LOG_TRACE ("add_REPEAT %s\n", hdr_s);
        CHK_MISSING_BLOCK_HEADER
        _repeat = dwg_add_REPEAT (hdr);
        if (!_repeat)
          return 1;
        ent = (lastent_t){ .u.repeat = _repeat, .type = DWG_TYPE_REPEAT };
        repeat_open = 1;
      }
      else
          // clang-format off
        SET_ENT (repeat, REPEAT)
      // clang-format on
      else if (4 == SSCANF_S (p, "endrep %d %d %lf %lf", &i1, &i2, &f1, &f2))
      {
        Dwg_Entity_ENDREP *_endrep;
        if (!repeat_open)
          fn_error ("Missing REPEAT for ENDREP\n");
        LOG_TRACE ("add_ENDREP %s %d %d %f %f\n", hdr_s, i1, i2, f1, f2);
        CHK_MISSING_BLOCK_HEADER
        _endrep = dwg_add_ENDREP (hdr, i1, i2, f1, f2);
        if (!_endrep)
          return 1;
        ent = (lastent_t){ .u.endrep = _endrep, .type = DWG_TYPE_ENDREP };
        repeat_open = 0;
      }
      else
          // clang-format off
        SET_ENT (endrep, ENDREP)
      // clang-format on
      else if (8
               == SSCANF_S (p,
                            "insert (%lf %lf %lf) " FMT_TBL " %lf %lf %lf %lf",
                            &pt1.x, &pt1.y, &pt1.z, text SZ, &scale.x,
                            &scale.y, &scale.z, &rot))
      {
        LOG_TRACE ("add_INSERT %s (%f %f %f) \"%s\" %f %f %f %f\n", hdr_s,
                   pt1.x, pt1.y, pt1.z, text, scale.x, scale.y, scale.z,
                   deg2rad (rot));
        CHK_MISSING_BLOCK_HEADER
        if (!dwg_is_valid_name_u8 (dwg, text))
          fn_error ("Invalid BLOCK name\n");
        else
          insert = ent = (lastent_t){ .u.insert = dwg_add_INSERT (
                                          hdr, &pt1, text, scale.x, scale.y,
                                          scale.z, deg2rad (rot)),
                                      .type = DWG_TYPE_INSERT };
      }
      else
          // clang-format off
        SET_ENT (insert, INSERT)
      // clang-format on
      else if (12
               == SSCANF_S (p,
                            "minsert (%lf %lf %lf) " FMT_TBL
                            " %lf %lf %lf %lf %d %d "
                            "%lf %lf",
                            &pt1.x, &pt1.y, &pt1.z, text SZ, &scale.x,
                            &scale.y, &scale.z, &rot, &i1, &i2, &f1, &f2))
      {
        if (version <= R_11)
          fn_error ("Invalid entity MINSERT\n");
        LOG_TRACE (
            "add_MINSERT %s (%f %f %f) \"%s\" %f %f %f %f %d %d %f %f\n",
            hdr_s, pt1.x, pt1.y, pt1.z, text, scale.x, scale.y, scale.z,
            deg2rad (rot), i1, i2, f1, f2);
        CHK_MISSING_BLOCK_HEADER
        if (!dwg_is_valid_name_u8 (dwg, text))
          fn_error ("Invalid block name\n");
        insert = ent
            = (lastent_t){ .u.minsert = dwg_add_MINSERT (
                               hdr, &pt1, text, scale.x, scale.y, scale.z,
                               deg2rad (rot), i1, i2, f1, f2),
                           .type = DWG_TYPE_MINSERT };
      }
      else
          // clang-format off
        SET_ENT (minsert, MINSERT)
      // clang-format on
      else if (10
               == SSCANF_S (p,
                            "xref " FMT_PATH " " FMT_TBL
                            " (%lf %lf %lf) %lf %lf %lf %lf %d",
                            s1 SZ, text SZ, &pt1.x, &pt1.y, &pt1.z, &scale.x,
                            &scale.y, &scale.z, &rot, &i1))
      {
        if (version <= R_11)
          fn_error ("Invalid entity XREF <r13\n");
        LOG_TRACE ("add_XREF %s \"%s\" \"%s\" (%f %f %f) %f %f %f %f %d\n",
                   hdr_s, s1, text, pt1.x, pt1.y, pt1.z, scale.x, scale.y,
                   scale.z, deg2rad (rot), i1);
        CHK_MISSING_BLOCK_HEADER
        if (!dwg_is_valid_name_u8 (dwg, text))
          fn_error ("Invalid BLOCK name\n");
        insert = ent = (lastent_t){ .u.xref = dwg_add_XREF (
                                        hdr, s1, text, &pt1, scale.x, scale.y,
                                        scale.z, deg2rad (rot), i1, NULL),
                                    .type = DWG_TYPE_INSERT };
      }
      else
          // clang-format off
        SET_ENT (xref, INSERT)
      // clang-format on
      else if (3
               == SSCANF_S (p, "point (%lf %lf %lf)", &pt1.x, &pt1.y, &pt1.z))
      {
        LOG_INSANE ("> point (%%lf %%lf %%lf)\n");
        LOG_TRACE ("add_POINT %s (%f %f %f)\n", hdr_s, pt1.x, pt1.y, pt1.z);
        CHK_MISSING_BLOCK_HEADER
        ent = (lastent_t){ .u.point = dwg_add_POINT (hdr, &pt1),
                           .type = DWG_TYPE_POINT };
      }
      else
          // clang-format off
        SET_ENT (point, POINT)
      // clang-format on
      else if (4
               == SSCANF_S (p, "circle (%lf %lf %lf) %lf", &pt1.x, &pt1.y,
                            &pt1.z, &f1))
      {
        LOG_TRACE ("add_CIRCLE %s (%f %f %f) %f\n", hdr_s, pt1.x, pt1.y, pt1.z,
                   f1);
        CHK_MISSING_BLOCK_HEADER
        ent = (lastent_t){ .u.circle = dwg_add_CIRCLE (hdr, &pt1, f1),
                           .type = DWG_TYPE_CIRCLE };
      }
      else
          // clang-format off
        SET_ENT (circle, CIRCLE)
      // clang-format on
      else if (6
               == SSCANF_S (p, "arc (%lf %lf %lf) %lf %lf %lf", &pt1.x, &pt1.y,
                            &pt1.z, &len, &f1, &f2))
      {
        LOG_TRACE ("add_ARC %s (%f %f %f) %f %f %f\n", hdr_s, pt1.x, pt1.y,
                   pt1.z, len, deg2rad (f1), deg2rad (f2));
        CHK_MISSING_BLOCK_HEADER
        ent = (lastent_t){ .u.arc = dwg_add_ARC (hdr, &pt1, len, deg2rad (f1),
                                                 deg2rad (f2)),
                           .type = DWG_TYPE_ARC };
      }
      else
          // clang-format off
        SET_ENT (arc, ARC)
      // clang-format on
      else if (9
               == SSCANF_S (
                   p,
                   "dimension_aligned (%lf %lf %lf) (%lf %lf %lf) (%lf "
                   "%lf %lf)",
                   &pt1.x, &pt1.y, &pt1.z, &pt2.x, &pt2.y, &pt2.z, &pt3.x,
                   &pt3.y, &pt3.z))
      {
        LOG_TRACE (
            "add_DIMENSION_ALIGNED %s (%f %f %f) (%f %f %f) (%f %f %f)\n",
            hdr_s, pt1.x, pt1.y, pt1.z, pt2.x, pt2.y, pt2.z, pt3.x, pt3.y,
            pt3.z);
        CHK_MISSING_BLOCK_HEADER
        ent = (lastent_t){ .u.dimali
                           = dwg_add_DIMENSION_ALIGNED (hdr, &pt1, &pt2, &pt3),
                           .type = DWG_TYPE_DIMENSION_ALIGNED };
      }
      else
          // clang-format off
        SET_ENT (dimali, DIMENSION_ALIGNED)
      // clang-format on
      else if (10
               == SSCANF_S (
                   p,
                   "dimension_linear (%lf %lf %lf) (%lf %lf %lf) (%lf %lf "
                   "%lf) %lf",
                   &pt1.x, &pt1.y, &pt1.z, &pt2.x, &pt2.y, &pt2.z, &pt3.x,
                   &pt3.y, &pt3.z, &rot))
      {
        LOG_TRACE (
            "add_DIMENSION_LINEAR %s (%f %f %f) (%f %f %f) (%f %f %f) %f\n",
            hdr_s, pt1.x, pt1.y, pt1.z, pt2.x, pt2.y, pt2.z, pt3.x, pt3.y,
            pt3.z, deg2rad (rot));
        CHK_MISSING_BLOCK_HEADER
        ent = (lastent_t){ .u.dimlin = dwg_add_DIMENSION_LINEAR (
                               hdr, &pt1, &pt2, &pt3, deg2rad (rot)),
                           .type = DWG_TYPE_DIMENSION_LINEAR };
      }
      else
          // clang-format off
        SET_ENT (dimlin, DIMENSION_LINEAR)
      // clang-format on
      else if (12
               == SSCANF_S (
                   p,
                   "dimension_ang2ln (%lf %lf %lf) (%lf %lf %lf) (%lf %lf "
                   "%lf) (%lf %lf %lf)",
                   &pt1.x, &pt1.y, &pt1.z, &pt2.x, &pt2.y, &pt2.z, &pt3.x,
                   &pt3.y, &pt3.z, &pt4.x, &pt4.y, &pt4.z))
      {
        LOG_TRACE ("add_DIMENSION_ANG2LN %s (%f %f %f) (%f %f %f) (%f %f %f) "
                   "(%f %f %f)\n",
                   hdr_s, pt1.x, pt1.y, pt1.z, pt2.x, pt2.y, pt2.z, pt3.x,
                   pt3.y, pt3.z, pt4.x, pt4.y, pt4.z);
        CHK_MISSING_BLOCK_HEADER
        ent = (lastent_t){ .u.dimang2ln = dwg_add_DIMENSION_ANG2LN (
                               hdr, &pt1, &pt2, &pt3, &pt4),
                           .type = DWG_TYPE_DIMENSION_ANG2LN };
      }
      else
          // clang-format off
        SET_ENT (dimang2ln, DIMENSION_ANG2LN)
      // clang-format on
      else if (12
               == SSCANF_S (
                   p,
                   "dimension_ang3pt (%lf %lf %lf) (%lf %lf %lf) (%lf %lf "
                   "%lf) (%lf %lf %lf)",
                   &pt1.x, &pt1.y, &pt1.z, &pt2.x, &pt2.y, &pt2.z, &pt3.x,
                   &pt3.y, &pt3.z, &pt4.x, &pt4.y, &pt4.z))
      {
        LOG_TRACE ("add_DIMENSION_ANG3PT %s (%f %f %f) (%f %f %f) (%f %f %f) "
                   "(%f %f %f)\n",
                   hdr_s, pt1.x, pt1.y, pt1.z, pt2.x, pt2.y, pt2.z, pt3.x,
                   pt3.y, pt3.z, pt4.x, pt4.y, pt4.z);
        CHK_MISSING_BLOCK_HEADER
        ent = (lastent_t){ .u.dimang3pt = dwg_add_DIMENSION_ANG3PT (
                               hdr, &pt1, &pt2, &pt3, &pt4),
                           .type = DWG_TYPE_DIMENSION_ANG3PT };
      }
      else
          // clang-format off
        SET_ENT (dimang3pt, DIMENSION_ANG3PT)
      // clang-format on
      else if (7
               == SSCANF_S (
                   p, "dimension_diameter (%lf %lf %lf) (%lf %lf %lf) %lf",
                   &pt1.x, &pt1.y, &pt1.z, &pt2.x, &pt2.y, &pt2.z, &len))
      {
        LOG_TRACE ("add_DIMENSION_DIAMETER %s (%f %f %f) (%f %f %f) %f\n",
                   hdr_s, pt1.x, pt1.y, pt1.z, pt2.x, pt2.y, pt2.z, len);
        CHK_MISSING_BLOCK_HEADER
        ent = (lastent_t){ .u.dimdia
                           = dwg_add_DIMENSION_DIAMETER (hdr, &pt1, &pt2, len),
                           .type = DWG_TYPE_DIMENSION_DIAMETER };
      }
      else
          // clang-format off
        SET_ENT (dimdia, DIMENSION_DIAMETER)
      // clang-format on
      else if (7
               == SSCANF_S (
                   p, "dimension_ordinate (%lf %lf %lf) (%lf %lf %lf) %d",
                   &pt1.x, &pt1.y, &pt1.z, &pt2.x, &pt2.y, &pt2.z, &i1))
      {
        LOG_TRACE ("add_DIMENSION_ORDINATE %s (%f %f %f) (%f %f %f) %s\n",
                   hdr_s, pt1.x, pt1.y, pt1.z, pt2.x, pt2.y, pt2.z,
                   i1 ? "true" : "false");
        CHK_MISSING_BLOCK_HEADER
        ent = (lastent_t){ .u.dimord = dwg_add_DIMENSION_ORDINATE (
                               hdr, &pt1, &pt2, i1 ? true : false),
                           .type = DWG_TYPE_DIMENSION_ORDINATE };
      }
      else
          // clang-format off
        SET_ENT (dimord, DIMENSION_ORDINATE)
      // clang-format on
      else if (7
               == SSCANF_S (
                   p, "dimension_radius (%lf %lf %lf) (%lf %lf %lf) %lf",
                   &pt1.x, &pt1.y, &pt1.z, &pt2.x, &pt2.y, &pt2.z, &len))
      {
        LOG_TRACE ("add_DIMENSION_RADIUS %s (%f %f %f) (%f %f %f) %f\n", hdr_s,
                   pt1.x, pt1.y, pt1.z, pt2.x, pt2.y, pt2.z, len);
        CHK_MISSING_BLOCK_HEADER
        ent = (lastent_t){ .u.dimrad
                           = dwg_add_DIMENSION_RADIUS (hdr, &pt1, &pt2, len),
                           .type = DWG_TYPE_DIMENSION_RADIUS };
      }
      else
          // clang-format off
        SET_ENT (dimrad, DIMENSION_RADIUS)
      // clang-format on
      else if (12
               == SSCANF_S (
                   p,
                   "arc_dimension (%lf %lf %lf) (%lf %lf %lf) (%lf %lf "
                   "%lf) (%lf %lf %lf)",
                   &pt1.x, &pt1.y, &pt1.z, &pt2.x, &pt2.y, &pt2.z, &pt3.x,
                   &pt3.y, &pt3.z, &pt4.x, &pt4.y, &pt4.z))
      {
        if (version <= R_11)
          fn_error ("Invalid entity ARC_DIMENSION <r13\n");
        LOG_TRACE ("add_ARC_DIMENSION %s (%f %f %f) (%f %f %f) (%f %f %f) "
                   "(%f %f %f)\n",
                   hdr_s, pt1.x, pt1.y, pt1.z, pt2.x, pt2.y, pt2.z, pt3.x,
                   pt3.y, pt3.z, pt4.x, pt4.y, pt4.z);
        CHK_MISSING_BLOCK_HEADER
        ent = (lastent_t){ .u.arc_dimension = dwg_add_ARC_DIMENSION (
                               hdr, &pt1, &pt2, &pt3, &pt4),
                           .type = DWG_TYPE_ARC_DIMENSION };
      }
      else
          // clang-format off
        SET_ENT (arc_dimension, ARC_DIMENSION)
      // clang-format on
      else if (12
               == SSCANF_S (p,
                            "3dface (%lf %lf %lf) (%lf %lf %lf) (%lf %lf "
                            "%lf) (%lf %lf %lf)",
                            &pt1.x, &pt1.y, &pt1.z, &pt2.x, &pt2.y, &pt2.z,
                            &pt3.x, &pt3.y, &pt3.z, &pt4.x, &pt4.y, &pt4.z))
      {
        LOG_TRACE (
            "add_3DFACE %s (%f %f %f) (%f %f %f) (%f %f %f) (%f %f %f)\n",
            hdr_s, pt1.x, pt1.y, pt1.z, pt2.x, pt2.y, pt2.z, pt3.x, pt3.y,
            pt3.z, pt4.x, pt4.y, pt4.z);
        CHK_MISSING_BLOCK_HEADER
        ent = (lastent_t){ .u._3dface
                           = dwg_add_3DFACE (hdr, &pt1, &pt2, &pt3, &pt4),
                           .type = DWG_TYPE__3DFACE };
      }
      else if (9
               == SSCANF_S (p,
                            "3dface (%lf %lf %lf) (%lf %lf %lf) (%lf %lf "
                            "%lf)",
                            &pt1.x, &pt1.y, &pt1.z, &pt2.x, &pt2.y, &pt2.z,
                            &pt3.x, &pt3.y, &pt3.z))
      {
        LOG_TRACE ("add_3DFACE %s (%f %f %f) (%f %f %f) (%f %f %f) NULL\n",
                   hdr_s, pt1.x, pt1.y, pt1.z, pt2.x, pt2.y, pt2.z, pt3.x,
                   pt3.y, pt3.z);
        CHK_MISSING_BLOCK_HEADER
        ent = (lastent_t){ .u._3dface
                           = dwg_add_3DFACE (hdr, &pt1, &pt2, &pt3, NULL),
                           .type = DWG_TYPE__3DFACE };
      }
      else
          // clang-format off
        SET_ENT (_3dface, _3DFACE)
      // clang-format on
      else if (9
               == SSCANF_S (
                   p, "solid (%lf %lf %lf) (%lf %lf) (%lf %lf)  (%lf %lf)",
                   &pt1.x, &pt1.y, &pt1.z, &p2.x, &p2.y, &p3.x, &p3.y, &p4.x,
                   &p4.y))
      {
        LOG_TRACE (
            "add_SOLID %s (%f %f %f) (%f %f %f) (%f %f %f) (%f %f %f)\n",
            hdr_s, pt1.x, pt1.y, pt1.z, pt2.x, pt2.y, pt2.z, pt3.x, pt3.y,
            pt3.z, pt4.x, pt4.y, pt4.z);
        CHK_MISSING_BLOCK_HEADER
        ent = (lastent_t){ .u.solid = dwg_add_SOLID (hdr, &pt1, &p2, &p3, &p4),
                           .type = DWG_TYPE_SOLID };
      }
      else
          // clang-format off
        SET_ENT (solid, SOLID)
      // clang-format on
      else if (9
               == SSCANF_S (
                   p, "trace (%lf %lf %lf) (%lf %lf) (%lf %lf)  (%lf %lf)",
                   &pt1.x, &pt1.y, &pt1.z, &p2.x, &p2.y, &p3.x, &p3.y, &p4.x,
                   &p4.y))
      {
        LOG_TRACE ("add_TRACE %s (%f %f %f) (%f %f) (%f %f) (%f %f)\n", hdr_s,
                   pt1.x, pt1.y, pt1.z, p2.x, p2.y, p3.x, p3.y, p4.x, p4.y);
        CHK_MISSING_BLOCK_HEADER
        ent = (lastent_t){ .u.trace = dwg_add_TRACE (hdr, &pt1, &p2, &p3, &p4),
                           .type = DWG_TYPE_TRACE };
      }
      else
          // clang-format off
        SET_ENT (trace, TRACE)
      // clang-format on
      else if (3
               == SSCANF_S (p, "polyline_2d %d ((%lf %lf)", &i1, &pt1.x,
                            &pt1.y))
      {
        dwg_point_2d *pts = scan_pts2d (i1, &p);
        if (i1 && pts)
          {
            LOG_TRACE ("add_POLYLINE_2D %s %d ((%f %f)", hdr_s, i1, pt1.x,
                       pt1.y);
            for (i = 1; i < i1; i++)
              {
                LOG_TRACE (" (%f %f)", pts[i].x, pts[i].y);
              }
            LOG_TRACE (")\n");
            CHK_MISSING_BLOCK_HEADER
            ent = (lastent_t){ .u.polyline_2d
                               = dwg_add_POLYLINE_2D (hdr, i1, pts),
                               .type = DWG_TYPE_POLYLINE_2D };
            free (pts);
          }
      }
      else
          // clang-format off
        SET_ENT (polyline_2d, POLYLINE_2D)
      // clang-format on
      else if (4
               == SSCANF_S (p, "polyline_3d %d ((%lf %lf %lf)", &i1, &pt1.x,
                            &pt1.y, &pt1.z))
      {
        dwg_point_3d *pts = scan_pts3d (i1, &p);
        if (i1 && pts)
          {
            LOG_TRACE ("add_POLYLINE_3D %s %d ((%f %f %f)", hdr_s, i1, pt1.x,
                       pt1.y, pt1.z);
            for (i = 1; i < i1; i++)
              {
                LOG_TRACE (" (%f %f %f)", pts[i].x, pts[i].y, pts[i].z);
              }
            LOG_TRACE (")\n");
            CHK_MISSING_BLOCK_HEADER
            ent = (lastent_t){ .u.polyline_3d
                               = dwg_add_POLYLINE_3D (hdr, i1, pts),
                               .type = DWG_TYPE_POLYLINE_3D };
            free (pts);
          }
      }
      else
          // clang-format off
        SET_ENT (polyline_3d, POLYLINE_3D)
      // clang-format on
      else if (5
               == SSCANF_S (p, "polyline_mesh %d %d ((%lf %lf %lf)", &i1, &i2,
                            &pt1.x, &pt1.y, &pt1.z))
      {
        dwg_point_3d *pts = scan_pts3d (i1 * i2, &p);
        if (i1 && i2 && pts)
          {
            LOG_TRACE ("add_POLYLINE_MESH %s %d %d ((%f %f %f)", hdr_s, i1, i2,
                       pt1.x, pt1.y, pt1.z);
            for (i = 1; i < i1; i++)
              {
                LOG_TRACE (" (%f %f %f)", pts[i].x, pts[i].y, pts[i].z);
              }
            LOG_TRACE (")\n");
            CHK_MISSING_BLOCK_HEADER
            ent = (lastent_t){ .u.polyline_mesh
                               = dwg_add_POLYLINE_MESH (hdr, i1, i2, pts),
                               .type = DWG_TYPE_POLYLINE_MESH };
            free (pts);
          }
      }
      else
          // clang-format off
        SET_ENT (polyline_mesh, POLYLINE_MESH)
      // clang-format on
      else if (5
               == SSCANF_S (p, "polyline_pface %d %d ((%lf %lf %lf)", &i1, &i2,
                            &pt1.x, &pt1.y, &pt1.z))
      {
        int face[4];
        dwg_face *faces = NULL;
        dwg_point_3d *verts = scan_pts3d (i1, &p);
        if (4
            == SSCANF_S (p, "((%d %d %d %d)", &face[0], &face[1], &face[2],
                         &face[3]))
          faces = scan_faces (i2, &p);
        else if (3
                 == SSCANF_S (p, "((%d %d %d)", &face[0], &face[1], &face[2]))
          faces = scan_faces (i2, &p);
        else if (i2) // else no faces
          {
            log_p (DWG_LOGLEVEL_ERROR, p);
            LOG_ERROR ("reading faces");
          }
        if (i1 && i2 && verts && faces)
          {
            LOG_TRACE ("add_POLYLINE_PFACE %s %d %d ((%f %f %f)", hdr_s, i1,
                       i2, pt1.x, pt1.y, pt1.z);
            for (i = 1; i < i1; i++)
              {
                LOG_TRACE (" (%f %f %f)", verts[i].x, verts[i].y, verts[i].z);
              }
            LOG_TRACE (") (");
            for (i = 0; i < i2; i++)
              {
                if (faces[i][3])
                  {
                    LOG_TRACE (" (%d %d %d %d)", faces[i][0], faces[i][1],
                               faces[i][2], faces[i][3]);
                  }
                else
                  {
                    LOG_TRACE (" (%d %d %d)", faces[i][0], faces[i][1],
                               faces[i][2]);
                  }
              }
            LOG_TRACE (")\n");
            CHK_MISSING_BLOCK_HEADER
            ent = (lastent_t){ .u.polyline_pface = dwg_add_POLYLINE_PFACE (
                                   hdr, i1, i2, verts, faces),
                               .type = DWG_TYPE_POLYLINE_PFACE };
            free (verts);
            free (faces);
          }
      }
      else
          // clang-format off
        SET_ENT (polyline_pface, POLYLINE_PFACE)
      // clang-format on
      else if (3
               == SSCANF_S (p, "lwpolyline %d ((%lf %lf)", &i1, &pt1.x,
                            &pt1.y))
      {
        dwg_point_2d *pts = scan_pts2d (i1, &p);
        if (i1 && pts)
          {
            LOG_TRACE ("add_LWPOLYLINE %s %d ((%f %f)", hdr_s, i1, pt1.x,
                       pt1.y);
            for (i = 1; i < i1; i++)
              {
                LOG_TRACE (" (%f %f)", pts[i].x, pts[i].y);
              }
            LOG_TRACE (")\n");
            CHK_MISSING_BLOCK_HEADER
            ent = (lastent_t){ .u.lwpolyline
                               = dwg_add_LWPOLYLINE (hdr, i1, pts),
                               .type = DWG_TYPE_LWPOLYLINE };
            free (pts);
          }
      }
      else
          // clang-format off
        SET_ENT (lwpolyline, LWPOLYLINE)
      // clang-format on
      else if (4
               == SSCANF_S (p, "mline %d ((%lf %lf %lf)", &i1, &pt1.x, &pt1.y,
                            &pt1.z))
      {
        dwg_point_3d *pts = scan_pts3d (i1, &p);
        if (i1 && pts)
          {
            LOG_TRACE ("add_MLINE %s %d ((%f %f %f)", hdr_s, i1, pt1.x, pt1.y,
                       pt1.z);
            for (i = 1; i < i1; i++)
              {
                LOG_TRACE (" (%f %f %f)", pts[i].x, pts[i].y, pts[i].z);
              }
            LOG_TRACE (")\n");
            CHK_MISSING_BLOCK_HEADER
            ent = (lastent_t){ .u.mline = dwg_add_MLINE (hdr, i1, pts),
                               .type = DWG_TYPE_MLINE };
            free (pts);
          }
      }
      else
          // clang-format off
        SET_ENT (mline, MLINE)
      // clang-format on
      else if (4
               == SSCANF_S (p, "multileader %d ((%lf %lf %lf)", &i1, &pt1.x,
                            &pt1.y, &pt1.z))
      {
        dwg_point_3d *pts;
        if (version < R_2000)
          fn_error ("Invalid entity MULTILEADER <r2000\n");
        pts = scan_pts3d (i1, &p);
        if (i1 && pts)
          {
            LOG_TRACE ("add_MULTILEADER %s %d ((%f %f %f)", hdr_s, i1, pt1.x,
                       pt1.y, pt1.z);
            for (i = 1; i < i1; i++)
              {
                LOG_TRACE (" (%f %f %f)", pts[i].x, pts[i].y, pts[i].z);
              }
            LOG_TRACE (")\n");
            CHK_MISSING_BLOCK_HEADER
            ent = (lastent_t){ .u.multileader
                               = dwg_add_MULTILEADER (hdr, i1, pts, NULL),
                               .type = DWG_TYPE_MULTILEADER };
          }
        free (pts);
      }
      else
          // clang-format off
        SET_ENT (multileader, MULTILEADER)
      // clang-format on
      else if (3
               == SSCANF_S (p, "dictionary " FMT_TBL " " FMT_TBL " %u",
                            text SZ, s1 SZ, &u))
      {
        LOG_TRACE ("add_DICTIONARY \"%s\" \"%s\" %u\n", text, s1, u);
        if (!dwg_is_valid_name_u8 (dwg, text))
          fn_error ("Invalid dictionary name\n");
        dict = ent = (lastent_t){ .u.dictionary = dwg_add_DICTIONARY (
                                      dwg, text, s1, (unsigned long)u),
                                  .type = DWG_TYPE_DICTIONARY };
      }
      else
          // clang-format off
        SET_ENT (dictionary, DICTIONARY)
      // clang-format on
      else if (1 == SSCANF_S (p, "xrecord dictionary " FMT_TBL, text SZ))
      {
        if (dict.type != DWG_TYPE_DICTIONARY)
          fn_error ("xrecord: missing dictionary\n");
        LOG_TRACE ("add_XRECORD dictionary \"%s\"\n", text);
        if (!dwg_is_valid_name_u8 (dwg, text))
          fn_error ("Invalid dictionary name\n");
        ent = (lastent_t){ .u.xrecord
                           = dwg_add_XRECORD (dict.u.dictionary, text),
                           .type = DWG_TYPE_XRECORD };
      }
      else
          // clang-format off
        SET_ENT (xrecord, XRECORD)
      // clang-format on
      else if (6
               == SSCANF_S (p, "shape " FMT_PATH " (%lf %lf %lf) %lf %lf",
                            text SZ, &pt1.x, &pt1.y, &pt1.z, &scale.x, &rot))
      {
        LOG_TRACE ("add_SHAPE %s \"%s\" (%f %f %f) %f %f\n", hdr_s, text,
                   pt1.x, pt1.y, pt1.z, scale.x, deg2rad (rot));
        CHK_MISSING_BLOCK_HEADER
        ent = (lastent_t){ .u.shape = dwg_add_SHAPE (hdr, text, &pt1, scale.x,
                                                     deg2rad (rot)),
                           .type = DWG_TYPE_SHAPE };
      }
      else
          // clang-format off
        SET_ENT (shape, SHAPE)
      // clang-format on
      else if (1 == SSCANF_S (p, "viewport " FMT_TBL, text SZ))
      {
        LOG_TRACE ("add_VIEWPORT %s \"%s\"\n", hdr_s, text);
        CHK_MISSING_BLOCK_HEADER
        if (!dwg_is_valid_name_u8 (dwg, text))
          fn_error ("Invalid table record name\n");
        // add's a VX also if <r2004
        ent = (lastent_t){ .u.viewport = dwg_add_VIEWPORT (hdr, text),
                           .type = DWG_TYPE_VIEWPORT };
      }
      else
          // clang-format off
        SET_ENT (viewport, VIEWPORT)
      // clang-format on
      else if (5
               == SSCANF_S (p, "ellipse (%lf %lf %lf) %lf %lf", &pt1.x, &pt1.y,
                            &pt1.z, &f1, &f2))
      {
        if (version <= R_11)
          fn_error ("Invalid entity ELLIPSE <r13\n");
        LOG_TRACE ("add_ELLIPSE %s (%f %f %f) %f %f\n", hdr_s, pt1.x, pt1.y,
                   pt1.z, f1, f2);
        CHK_MISSING_BLOCK_HEADER
        ent = (lastent_t){ .u.ellipse = dwg_add_ELLIPSE (hdr, &pt1, f1, f2),
                           .type = DWG_TYPE_ELLIPSE };
      }
      else
          // clang-format off
        SET_ENT (ellipse, ELLIPSE)
      // clang-format on
      else if (4
               == SSCANF_S (p, "spline %d ((%lf %lf %lf)", &i1, &pt1.x, &pt1.y,
                            &pt1.z))
      {
        dwg_point_3d *fitpts;
        if (version <= R_11)
          fn_error ("Invalid entity SPLINE <r13\n");
        fitpts = scan_pts3d (i1, &p);
        if (i1 && fitpts
            && SSCANF_S (p, ") (%lf %lf %lf) (%lf %lf %lf)", &pt2.x, &pt2.y,
                         &pt2.z, &pt3.x, &pt3.y, &pt3.z))
          {
            LOG_TRACE ("add_SPLINE %s %d ((%f %f %f)", hdr_s, i1, pt1.x, pt1.y,
                       pt1.z);
            for (i = 1; i < i1; i++)
              {
                LOG_TRACE (" (%f %f %f)", fitpts[i].x, fitpts[i].y,
                           fitpts[i].z);
              }
            LOG_TRACE (" (%f %f %f) (%f %f %f)\n", pt2.x, pt2.y, pt2.z, pt3.x,
                       pt3.y, pt3.z);
            CHK_MISSING_BLOCK_HEADER
            ent = (lastent_t){ .u.spline
                               = dwg_add_SPLINE (hdr, i1, fitpts, &pt2, &pt3),
                               .type = DWG_TYPE_SPLINE };
          }
        free (fitpts);
      }
      else
          // clang-format off
        SET_ENT (spline, SPLINE)
      // clang-format on
      else if (ent.type == DWG_TYPE_MTEXT
               && SSCANF_S (p, "leader %d ((%lf %lf %lf)", &i1, &pt1.x, &pt1.y,
                            &pt1.z))
      {
        dwg_point_3d *pts;
        if (version <= R_11)
          fn_error ("Invalid entity LEADER <r13\n");
        if (mtext.type != DWG_TYPE_MTEXT)
          fn_error ("LEADER: Missing mtext\n");
        pts = scan_pts3d (i1, &p);
        if (i1 && pts && SSCANF_S (p, ") mtext %d", &i2))
          {
            LOG_TRACE ("add_LEADER %s %d ((%f %f %f)", hdr_s, i1, pt1.x, pt1.y,
                       pt1.z);
            for (i = 1; i < i1; i++)
              {
                LOG_TRACE (" (%f %f %f)", pts[i].x, pts[i].y, pts[i].z);
              }
            LOG_TRACE (" mtext %d\n", i2);
            CHK_MISSING_BLOCK_HEADER
            ent = (lastent_t){ .u.leader = dwg_add_LEADER (hdr, i1, pts,
                                                           mtext.u.mtext, i2),
                               .type = DWG_TYPE_LEADER };
          }
        free (pts);
      }
      else
          // clang-format off
        SET_ENT (leader, LEADER)
      // clang-format on
      else if (7
               == SSCANF_S (
                   p, "tolerance " FMT_TBL " (%lf %lf %lf) (%lf %lf %lf)",
                   text SZ, &pt1.x, &pt1.y, &pt1.z, &pt2.x, &pt2.y, &pt2.z))
      {
        if (version <= R_11)
          fn_error ("Invalid entity TOLERANCE <r13\n");
        LOG_TRACE ("add_TOLERANCE %s \"%s\" (%f %f %f) (%f %f %f)\n", hdr_s,
                   text, pt1.x, pt1.y, pt1.z, pt2.x, pt2.y, pt2.z);
        CHK_MISSING_BLOCK_HEADER
        ent = (lastent_t){ .u.tolerance
                           = dwg_add_TOLERANCE (hdr, text, &pt1, &pt2),
                           .type = DWG_TYPE_TOLERANCE };
      }
      else
          // clang-format off
        SET_ENT (tolerance, TOLERANCE)
      // clang-format on
      else if (9
               == SSCANF_S (p,
                            "sectionobject (%lf %lf %lf) (%lf %lf %lf) (%lf "
                            "%lf %lf)",
                            &pt1.x, &pt1.y, &pt1.z, &pt2.x, &pt2.y, &pt2.z,
                            &pt3.x, &pt3.y, &pt3.z))
      {
        if (version < R_2000)
          fn_error ("Invalid entity SECTIONOBJECT <r2000\n");
        LOG_TRACE ("add_SECTIONOBJECT %s (%f %f %f) (%f %f %f) (%f %f %f)\n",
                   hdr_s, pt1.x, pt1.y, pt1.z, pt2.x, pt2.y, pt2.z, pt3.x,
                   pt3.y, pt3.z);
        CHK_MISSING_BLOCK_HEADER
        ent = (lastent_t){ .u.sectionobject
                           = dwg_add_SECTIONOBJECT (hdr, &pt1, &pt2, &pt3),
                           .type = DWG_TYPE_SECTIONOBJECT };
      }
      else
          // clang-format off
        SET_ENT (sectionobject, SECTIONOBJECT)
      // clang-format on
      else if (1 == SSCANF_S (p, "mlinestyle " FMT_TBL, text SZ))
      {
        if (version <= R_11)
          fn_error ("Invalid entity MLINESTYLE <r13\n");
        LOG_TRACE ("add_MLINESTYLE \"%s\"\n", text);
        if (!dwg_is_valid_name_u8 (dwg, text))
          fn_error ("Invalid style name\n");
        ent = (lastent_t){ .u.mlinestyle = dwg_add_MLINESTYLE (dwg, text),
                           .type = DWG_TYPE_MLINESTYLE };
      }
      else
          // clang-format off
        SET_ENT (mlinestyle, MLINESTYLE)
      // clang-format on
      else if (1 == SSCANF_S (p, "mleaderstyle " FMT_TBL, text SZ))
      {
        if (version < R_2000)
          fn_error ("Invalid object MLEADERSTYLE <r2000\n");
        LOG_TRACE ("add_MLEADERSTYLE \"%s\"\n", text);
        if (!dwg_is_valid_name_u8 (dwg, text))
          fn_error ("Invalid style name\n");
        ent = (lastent_t){ .u.mleaderstyle = dwg_add_MLEADERSTYLE (dwg, text),
                           .type = DWG_TYPE_MLEADERSTYLE };
      }
      else
          // clang-format off
        SET_ENT (mleaderstyle, MLEADERSTYLE)
      // clang-format on
      else if (1 == SSCANF_S (p, "material " FMT_TBL, text SZ))
      {
        if (version < R_2000)
          fn_error ("Invalid object MATERIAL <r2000\n");
        LOG_TRACE ("add_MATERIAL \"%s\"\n", text);
        if (!dwg_is_valid_name_u8 (dwg, text))
          fn_error ("Invalid material name\n");
        ent = (lastent_t){ .u.material = dwg_add_MATERIAL (dwg, text),
                           .type = DWG_TYPE_MATERIAL };
      }
      else
          // clang-format off
        SET_ENT (material, MATERIAL)
      // clang-format on
      else if (2 == SSCANF_S (p, "plotsettings " FMT_TBL " %d", text SZ, &i1))
      {
        if (version < R_2000)
          fn_error ("Invalid object PLOTSETTINGS <r2000\n");
        LOG_TRACE ("add_PLOTSETTINGS \"%s\" %d\n", text, i1);
        if (!dwg_is_valid_name_u8 (dwg, text))
          fn_error ("Invalid plotsettings name\n");
        ent = (lastent_t){ .u.plotsettings
                           = dwg_add_PLOTSETTINGS (dwg, text, i1),
                           .type = DWG_TYPE_PLOTSETTINGS };
      }
      else
          // clang-format off
        SET_ENT (plotsettings, PLOTSETTINGS)
      // clang-format on
      else if (1 == SSCANF_S (p, "tablestyle " FMT_TBL, text SZ))
      {
        if (version < R_2000)
          fn_error ("Invalid object TABLESTYLE <r2000\n");
        LOG_TRACE ("add_TABLESTYLE \"%s\"\n", text);
        if (!dwg_is_valid_name_u8 (dwg, text))
          fn_error ("Invalid style name\n");
        ent = (lastent_t){ .u.tablestyle = dwg_add_TABLESTYLE (dwg, text),
                           .type = DWG_TYPE_TABLESTYLE };
      }
      else
          // clang-format off
        SET_ENT (tablestyle, TABLESTYLE)
      // clang-format on
      else if (3 == SSCANF_S (p, "wipeout %d ((%lf %lf)", &i1, &pt1.x, &pt1.y))
      {
        dwg_point_2d *pts;
        if (version <= R_11)
          fn_error ("Invalid entity WIPEOUT <r13\n");
        if (i1 < 3)
          fn_error ("Invalid WIPEOUT: needs at least 3 points\n");
        pts = scan_pts2d (i1, &p);
        if (!pts)
          fn_error ("Invalid WIPEOUT points\n");
        LOG_TRACE ("add_WIPEOUT %s %d ((%f %f) ...)\n", hdr_s, i1, pt1.x,
                   pt1.y);
        CHK_MISSING_BLOCK_HEADER
        ent = (lastent_t){ .u.wipeout = dwg_add_WIPEOUT (hdr, i1, pts),
                           .type = DWG_TYPE_WIPEOUT };
        free (pts);
      }
      else
          // clang-format off
        SET_ENT (wipeout, WIPEOUT)
      // clang-format on
      else if (4
               == SSCANF_S (p, "mesh %d ((%lf %lf %lf)", &i1, &pt1.x, &pt1.y,
                            &pt1.z))
      {
        BITCODE_BL *faces;
        dwg_point_3d *verts;
        char *q;
        if (version <= R_11)
          fn_error ("Invalid entity MESH <r13\n");
        verts = scan_pts3d (i1, &p);
        if (!verts)
          fn_error ("Invalid MESH vertices\n");
        i2 = (int)strtol (p, &q, 10);
        if (q == p || i2 <= 0 || i2 > 5000)
          fn_error ("Invalid MESH num_faces\n");
        p = strchr (q, '(');
        if (!p)
          fn_error ("Invalid MESH faces\n");
        p++;
        faces = (BITCODE_BL *)calloc (i2, sizeof (BITCODE_BL));
        if (!faces)
          fn_error ("Out of memory\n");
        for (i = 0; i < i2; i++)
          {
            faces[i] = (BITCODE_BL)strtoul (p, &q, 10);
            if (q == p)
              fn_error ("Invalid MESH faces\n");
            p = q;
          }
        while (isspace ((unsigned char)*p) && *p != '\n')
          p++;
        if (*p != ')')
          fn_error ("Invalid MESH faces\n");
        p++;
        u = (unsigned)strtoul (p, &q, 10);
        if (q == p)
          fn_error ("Missing MESH subdiv_level\n");
        p = q;
        LOG_TRACE ("add_MESH %s %d ((%f %f %f) ...) %d (...) %u\n", hdr_s, i1,
                   pt1.x, pt1.y, pt1.z, i2, u);
        CHK_MISSING_BLOCK_HEADER
        ent = (lastent_t){ .u.mesh
                           = dwg_add_MESH (hdr, i1, verts, i2, faces, u),
                           .type = DWG_TYPE_MESH };
        free (verts);
        free (faces);
      }
      else
          // clang-format off
        SET_ENT (mesh, MESH)
      // clang-format on
      else if (12
               == SSCANF_S (p,
                            "helix (%lf %lf %lf) (%lf %lf %lf) %lf %lf %lf "
                            "%lf %d %d",
                            &pt1.x, &pt1.y, &pt1.z, &pt2.x, &pt2.y, &pt2.z,
                            &f1, &f2, &len, &height, &i1, &i2))
      {
        if (version <= R_11)
          fn_error ("Invalid entity HELIX <r13\n");
        LOG_TRACE ("add_HELIX %s (%f %f %f) (%f %f %f) %f %f %f %f %d %d\n",
                   hdr_s, pt1.x, pt1.y, pt1.z, pt2.x, pt2.y, pt2.z, f1, f2,
                   len, height, i1, i2);
        CHK_MISSING_BLOCK_HEADER
        ent = (lastent_t){ .u.helix = dwg_add_HELIX (hdr, &pt1, &pt2, f1, f2,
                                                     len, height, i1, i2),
                           .type = DWG_TYPE_HELIX };
      }
      else
          // clang-format off
        SET_ENT (helix, HELIX)
      // clang-format on
      else if (11
               == SSCANF_S (p,
                            "light " FMT_TBL
                            " %d (%lf %lf %lf) (%lf %lf %lf) %lf %lf %lf",
                            text SZ, &i1, &pt1.x, &pt1.y, &pt1.z, &pt2.x,
                            &pt2.y, &pt2.z, &f1, &f2, &rot))
      {
        if (version < R_2000)
          fn_error ("Invalid entity LIGHT <r2000\n");
        LOG_TRACE ("add_LIGHT %s \"%s\" %d (%f %f %f) (%f %f %f) %f %f %f\n",
                   hdr_s, text, i1, pt1.x, pt1.y, pt1.z, pt2.x, pt2.y, pt2.z,
                   f1, deg2rad (f2), deg2rad (rot));
        CHK_MISSING_BLOCK_HEADER
        ent = (lastent_t){ .u.light
                           = dwg_add_LIGHT (hdr, text, i1, &pt1, &pt2, f1,
                                            deg2rad (f2), deg2rad (rot)),
                           .type = DWG_TYPE_LIGHT };
      }
      else
          // clang-format off
        SET_ENT (light, LIGHT)
      // clang-format on
      else if (4 == SSCANF_S (p, "sun %d %u %d %lf", &i1, &u, &i2, &f1))
      {
        if (version < R_2000)
          fn_error ("Invalid object SUN <r2000\n");
        LOG_TRACE ("add_SUN %d %u %d %f\n", i1, u, i2, f1);
        ent = (lastent_t){ .u.sun = dwg_add_SUN (dwg, NULL, i1, u,
                                                 (BITCODE_BL)i2, f1),
                           .type = DWG_TYPE_SUN };
      }
      else
          // clang-format off
        SET_ENT (sun, SUN)
      // clang-format on
      else if (1 == SSCANF_S (p, "camera " FMT_TBL, text SZ))
      {
        Dwg_Object_VIEW *view = NULL;
        BITCODE_H ref;
        if (version < R_2000)
          fn_error ("Invalid entity CAMERA <r2000\n");
        if (!dwg_is_valid_name_u8 (dwg, text))
          fn_error ("Invalid view name\n");
        LOG_TRACE ("add_CAMERA %s \"%s\"\n", hdr_s, text);
        CHK_MISSING_BLOCK_HEADER
        ref = dwg_find_tablehandle (dwg, text, "VIEW");
        if (ref)
          {
            Dwg_Object *vobj = dwg_ref_object (dwg, ref);
            if (vobj && vobj->fixedtype == DWG_TYPE_VIEW)
              view = vobj->tio.object->tio.VIEW;
          }
        if (!view)
          view = dwg_add_VIEW (dwg, text);
        if (!view)
          fn_error ("Invalid CAMERA view\n");
        ent = (lastent_t){ .u.camera = dwg_add_CAMERA (hdr, view),
                           .type = DWG_TYPE_CAMERA };
      }
      else
          // clang-format off
        SET_ENT (camera, CAMERA)
      // clang-format on
      else if (10
               == SSCANF_S (p,
                            "geodata %d " FMT_ANY
                            " (%lf %lf %lf) (%lf %lf %lf) %lf %d",
                            &i1, text SZ, &pt1.x, &pt1.y, &pt1.z, &pt2.x,
                            &pt2.y, &pt2.z, &f1, &i2))
      {
        if (version < R_2000)
          fn_error ("Invalid object GEODATA <r2000\n");
        LOG_TRACE ("add_GEODATA %s %d \"%s\" (%f %f %f) (%f %f %f) %f %d\n",
                   hdr_s, i1, text, pt1.x, pt1.y, pt1.z, pt2.x, pt2.y, pt2.z,
                   f1, i2);
        CHK_MISSING_BLOCK_HEADER
        ent = (lastent_t){ .u.geodata
                           = dwg_add_GEODATA (hdr, (BITCODE_BS)i1, text, &pt1,
                                              &pt2, f1, (BITCODE_BL)i2),
                           .type = DWG_TYPE_GEODATA };
      }
      else
          // clang-format off
        SET_ENT (geodata, GEODATA)
      // clang-format on
      else if (6
               == SSCANF_S (p,
                            "pdfunderlay " FMT_PATH " (%lf %lf %lf) %lf %lf",
                            text SZ, &pt1.x, &pt1.y, &pt1.z, &f1, &rot))
      {
        if (version < R_2000)
          fn_error ("Invalid entity PDFUNDERLAY <r2000\n");
        LOG_TRACE ("add_PDFUNDERLAY %s \"%s\" (%f %f %f) %f %f\n", hdr_s, text,
                   pt1.x, pt1.y, pt1.z, f1, deg2rad (rot));
        CHK_MISSING_BLOCK_HEADER
        ent = (lastent_t){ .u.pdfunderlay = dwg_add_PDFUNDERLAY (
                               hdr, text, &pt1, f1, deg2rad (rot)),
                           .type = DWG_TYPE_PDFUNDERLAY };
      }
      else
          // clang-format off
        SET_ENT (pdfunderlay, PDFUNDERLAY)
      // clang-format on
      else if (6
               == SSCANF_S (p,
                            "dgnunderlay " FMT_PATH " (%lf %lf %lf) %lf %lf",
                            text SZ, &pt1.x, &pt1.y, &pt1.z, &f1, &rot))
      {
        if (version < R_2000)
          fn_error ("Invalid entity DGNUNDERLAY <r2000\n");
        LOG_TRACE ("add_DGNUNDERLAY %s \"%s\" (%f %f %f) %f %f\n", hdr_s, text,
                   pt1.x, pt1.y, pt1.z, f1, deg2rad (rot));
        CHK_MISSING_BLOCK_HEADER
        ent = (lastent_t){ .u.dgnunderlay = dwg_add_DGNUNDERLAY (
                               hdr, text, &pt1, f1, deg2rad (rot)),
                           .type = DWG_TYPE_DGNUNDERLAY };
      }
      else
          // clang-format off
        SET_ENT (dgnunderlay, DGNUNDERLAY)
      // clang-format on
      else if (6
               == SSCANF_S (p,
                            "dwfunderlay " FMT_PATH " (%lf %lf %lf) %lf %lf",
                            text SZ, &pt1.x, &pt1.y, &pt1.z, &f1, &rot))
      {
        if (version < R_2000)
          fn_error ("Invalid entity DWFUNDERLAY <r2000\n");
        LOG_TRACE ("add_DWFUNDERLAY %s \"%s\" (%f %f %f) %f %f\n", hdr_s, text,
                   pt1.x, pt1.y, pt1.z, f1, deg2rad (rot));
        CHK_MISSING_BLOCK_HEADER
        ent = (lastent_t){ .u.dwfunderlay = dwg_add_DWFUNDERLAY (
                               hdr, text, &pt1, f1, deg2rad (rot)),
                           .type = DWG_TYPE_DWFUNDERLAY };
      }
      else
          // clang-format off
        SET_ENT (dwfunderlay, DWFUNDERLAY)
      // clang-format on
      else if (2
               == SSCANF_S (p, "pdfdefinition " FMT_PATH " " FMT_TBL, text SZ,
                            s1 SZ))
      {
        if (version < R_2000)
          fn_error ("Invalid object PDFDEFINITION <r2000\n");
        LOG_TRACE ("add_PDFDEFINITION \"%s\" \"%s\"\n", text, s1);
        ent = (lastent_t){ .u.pdfdefinition
                           = dwg_add_PDFDEFINITION (dwg, text, s1),
                           .type = DWG_TYPE_PDFDEFINITION };
      }
      else
          // clang-format off
        SET_ENT (pdfdefinition, PDFDEFINITION)
      // clang-format on
      else if (2
               == SSCANF_S (p, "dgndefinition " FMT_PATH " " FMT_TBL, text SZ,
                            s1 SZ))
      {
        if (version < R_2000)
          fn_error ("Invalid object DGNDEFINITION <r2000\n");
        LOG_TRACE ("add_DGNDEFINITION \"%s\" \"%s\"\n", text, s1);
        ent = (lastent_t){ .u.dgndefinition
                           = dwg_add_DGNDEFINITION (dwg, text, s1),
                           .type = DWG_TYPE_DGNDEFINITION };
      }
      else
          // clang-format off
        SET_ENT (dgndefinition, DGNDEFINITION)
      // clang-format on
      else if (2
               == SSCANF_S (p, "dwfdefinition " FMT_PATH " " FMT_TBL, text SZ,
                            s1 SZ))
      {
        if (version < R_2000)
          fn_error ("Invalid object DWFDEFINITION <r2000\n");
        LOG_TRACE ("add_DWFDEFINITION \"%s\" \"%s\"\n", text, s1);
        ent = (lastent_t){ .u.dwfdefinition
                           = dwg_add_DWFDEFINITION (dwg, text, s1),
                           .type = DWG_TYPE_DWFDEFINITION };
      }
      else
          // clang-format off
        SET_ENT (dwfdefinition, DWFDEFINITION)
      // clang-format on
      else if (1 == SSCANF_S (p, "draworder " FMT_NAME, s1 SZ))
      {
        Dwg_Object_SORTENTSTABLE *sortents;
        const Dwg_Object *ents[1];
        Dwg_Object *obj;
        if (version < R_2000)
          fn_error ("Invalid draworder <r2000\n");
        if (!strEQc (s1, "top") && !strEQc (s1, "bottom"))
          fn_error ("Invalid draworder, needs top or bottom\n");
        if (!ent.u.line)
          fn_error ("draworder: missing last entity\n");
        obj = dwg_obj_generic_to_object (ent.u.line, &error);
        if (!obj || error || obj->supertype != DWG_SUPERTYPE_ENTITY)
          fn_error ("draworder: last object is not an entity\n");
        LOG_TRACE ("draworder %s %s\n", hdr_s, s1);
        CHK_MISSING_BLOCK_HEADER
        sortents = dwg_add_SORTENTSTABLE (hdr);
        if (!sortents)
          fn_error ("draworder: no SORTENTSTABLE\n");
        ents[0] = obj;
        if (strEQc (s1, "top"))
          error = dwg_SORTENTSTABLE_moveToTop (sortents, 1, ents);
        else
          error = dwg_SORTENTSTABLE_moveToBottom (sortents, 1, ents);
        if (error)
          fn_error ("draworder failed\n");
      }
      else if (3
               == SSCANF_S (p, "scale " FMT_ANY " %lf %lf", text SZ, &f1, &f2))
      {
        if (version < R_2000)
          fn_error ("Invalid object SCALE <r2000\n");
        LOG_TRACE ("add_SCALE \"%s\" %f %f\n", text, f1, f2);
        ent = (lastent_t){ .u.scale = dwg_add_SCALE (dwg, text, f1, f2),
                           .type = DWG_TYPE_SCALE };
      }
      else
          // clang-format off
        SET_ENT (scale, SCALE)
      // clang-format on
      else if (2 == SSCANF_S (p, "visualstyle " FMT_TBL " %d", text SZ, &i1))
      {
        if (version < R_2000)
          fn_error ("Invalid object VISUALSTYLE <r2000\n");
        LOG_TRACE ("add_VISUALSTYLE \"%s\" %d\n", text, i1);
        if (!dwg_is_valid_name_u8 (dwg, text))
          fn_error ("Invalid visualstyle name\n");
        ent = (lastent_t){ .u.visualstyle
                           = dwg_add_VISUALSTYLE (dwg, text, i1),
                           .type = DWG_TYPE_VISUALSTYLE };
      }
      else
          // clang-format off
        SET_ENT (visualstyle, VISUALSTYLE)
      // clang-format on
      else if (7
               == SSCANF_S (p, "table (%lf %lf %lf) %d %d %lf %lf", &pt1.x,
                            &pt1.y, &pt1.z, &i1, &i2, &f1, &f2))
      {
        if (version < R_2000)
          fn_error ("Invalid entity TABLE <r2000\n");
        if (i1 < 1 || i2 < 1 || i1 > 5000 || i2 > 5000)
          fn_error ("Invalid TABLE num_rows or num_cols\n");
        LOG_TRACE ("add_TABLE %s (%f %f %f) %d %d %f %f\n", hdr_s, pt1.x,
                   pt1.y, pt1.z, i1, i2, f1, f2);
        CHK_MISSING_BLOCK_HEADER
        tbl = ent = (lastent_t){ .u.table
                                 = dwg_add_TABLE (hdr, &pt1, i1, i2, f1, f2),
                                 .type = DWG_TYPE_TABLE };
      }
      else
          // clang-format off
        SET_ENT (table, TABLE)
      // clang-format on
      // The TABLE cell methods, without =
      else if (memBEGINc (p, "table.")
               && 1 == SSCANF_S (p, "table." FMT_NAME, s1 SZ))
      {
        const char *q = p + strlen ("table.") + strlen (s1);
        Dwg_Entity_TABLE *_tbl = tbl.u.table;
        unsigned r1 = 0, r2 = 0, c1 = 0, c2 = 0;
        int err = -1;
        if (!_tbl || tbl.type != DWG_TYPE_TABLE)
          {
            log_p (DWG_LOGLEVEL_ERROR, p);
            fn_error ("Missing table\n");
          }
        if (strEQc (s1, "text")
            && 3 == SSCANF_S (q, " %u %u " FMT_ANY, &r1, &c1, text SZ))
          err = dwg_ent_table_set_text (_tbl, r1, c1, text);
        else if (strEQc (s1, "value")
                 && 3 == SSCANF_S (q, " %u %u " FMT_ANY, &r1, &c1, text SZ))
          err = dwg_ent_table_set_cell_value_string (_tbl, r1, c1, text);
        else if (strEQc (s1, "value")
                 && 3 == SSCANF_S (q, " %u %u %lf", &r1, &c1, &f1))
          {
            // the number after row and col
            char *v;
            strtoul (q, &v, 10);
            strtoul (v, &v, 10);
            if (is_float_literal (v) || f1 < -2147483648.0 || f1 > 2147483647.0
                || f1 != (double)(int32_t)f1)
              err = dwg_ent_table_set_cell_value_double (_tbl, r1, c1, f1);
            else
              err = dwg_ent_table_set_cell_value_long (_tbl, r1, c1,
                                                       (int32_t)f1);
          }
        else if (strEQc (s1, "row_height")
                 && 2 == SSCANF_S (q, " %u %lf", &r1, &f1))
          err = dwg_ent_table_set_row_height (_tbl, r1, f1);
        else if (strEQc (s1, "column_width")
                 && 2 == SSCANF_S (q, " %u %lf", &c1, &f1))
          err = dwg_ent_table_set_column_width (_tbl, c1, f1);
        else if (strEQc (s1, "cell_text_height")
                 && 3 == SSCANF_S (q, " %u %u %lf", &r1, &c1, &f1))
          err = dwg_ent_table_set_cell_text_height (_tbl, r1, c1, f1);
        else if (strEQc (s1, "cell_alignment")
                 && 3 == SSCANF_S (q, " %u %u %u", &r1, &c1, &u))
          err = dwg_ent_table_set_cell_alignment (_tbl, r1, c1, (BITCODE_BS)u);
        else if (strEQc (s1, "cell_text_style")
                 && 3 == SSCANF_S (q, " %u %u " FMT_TBL, &r1, &c1, text SZ))
          err = dwg_ent_table_set_cell_text_style (_tbl, r1, c1, text);
        else if ((strEQc (s1, "cell_content_color")
                  || strEQc (s1, "cell_background_color"))
                 && 3 == SSCANF_S (q, " %u %u %d", &r1, &c1, &i1))
          {
            Dwg_Color color;
            memset (&color, 0, sizeof (color));
            color.index = (BITCODE_BSd)i1;
            if (strEQc (s1, "cell_content_color"))
              err = dwg_ent_table_set_cell_content_color (_tbl, r1, c1,
                                                          &color);
            else
              err = dwg_ent_table_set_cell_background_color (_tbl, r1, c1,
                                                             &color);
          }
        else if (strEQc (s1, "cell_grid_visibility")
                 && 4 == SSCANF_S (q, " %u %u %u %d", &r1, &c1, &u, &i1))
          err = dwg_ent_table_set_cell_grid_visibility (_tbl, r1, c1,
                                                        (BITCODE_BS)u, i1);
        else if (strEQc (s1, "cell_grid_lineweight")
                 && 4 == SSCANF_S (q, " %u %u %u %d", &r1, &c1, &u, &i1))
          err = dwg_ent_table_set_cell_grid_lineweight (
              _tbl, r1, c1, (BITCODE_BS)u, (BITCODE_BSd)i1);
        else if (strEQc (s1, "merge")
                 && 4 == SSCANF_S (q, " %u %u %u %u", &r1, &r2, &c1, &c2))
          err = dwg_ent_table_merge_cells (_tbl, r1, r2, c1, c2);
        else if (strEQc (s1, "unmerge")
                 && 4 == SSCANF_S (q, " %u %u %u %u", &r1, &r2, &c1, &c2))
          err = dwg_ent_table_unmerge_cells (_tbl, r1, r2, c1, c2);
        else if (strEQc (s1, "insert_rows")
                 && 3 == SSCANF_S (q, " %u %lf %u", &r1, &f1, &r2))
          err = dwg_ent_table_insert_rows (_tbl, r1, f1, r2);
        else if (strEQc (s1, "delete_rows")
                 && 2 == SSCANF_S (q, " %u %u", &r1, &r2))
          err = dwg_ent_table_delete_rows (_tbl, r1, r2);
        else if (strEQc (s1, "insert_columns")
                 && 3 == SSCANF_S (q, " %u %lf %u", &c1, &f1, &c2))
          err = dwg_ent_table_insert_columns (_tbl, c1, f1, c2);
        else if (strEQc (s1, "delete_columns")
                 && 2 == SSCANF_S (q, " %u %u", &c1, &c2))
          err = dwg_ent_table_delete_columns (_tbl, c1, c2);
        else if (strEQc (s1, "style_name")
                 && 1 == SSCANF_S (q, " " FMT_TBL, text SZ))
          err = dwg_ent_table_set_style_name (_tbl, text);
        if (err)
          {
            log_p (DWG_LOGLEVEL_ERROR, p);
            if (err < 0)
              {
                LOG_ERROR ("Invalid table.%s", s1);
              }
            else
              {
                LOG_ERROR ("table.%s failed with error 0x%x", s1, err);
              }
            exit (1);
          }
        {
          const char *n = strchr (q, '\n');
          LOG_TRACE ("table.%s%.*s\n", s1, n ? (int)(n - q) : (int)strlen (q),
                     q);
        }
      }
// Dynamic blocks: parameters on the block text, the actions on the last
// parameter.
#define DYNBLOCK_PARAM(var, NAME, call)                                       \
  {                                                                           \
    if (version < R_2000)                                                     \
      fn_error ("Invalid dynamic block <r2000\n");                            \
    LOG_TRACE ("add_" #NAME " \"%s\"\n", text);                               \
    dynblk = find_block (dwg, text);                                          \
    ent = (lastent_t){ .u.var = call, .type = DWG_TYPE_##NAME };              \
    if (!ent.u.var)                                                           \
      fn_error ("add_" #NAME " failed\n");                                    \
    dynparam = ent.u.var;                                                     \
  }
#define DYNBLOCK_ACTION_PREP(NAME)                                            \
  if (!dynparam || !dynblk)                                                   \
    fn_error ("Missing dynamic block parameter for " #NAME "\n");             \
  LOG_TRACE ("add_" #NAME "\n")
#define DYNBLOCK_DISPLAY_PT(q)                                                \
  if (3 != SSCANF_S (q, " (%lf %lf %lf)", &pt4.x, &pt4.y, &pt4.z))             \
  fn_error ("Missing dynamic block action display point\n")
#define DYNBLOCK_ACTION(var, NAME, call)                                      \
  {                                                                           \
    ent = (lastent_t){ .u.var = call, .type = DWG_TYPE_##NAME };              \
    free (ents);                                                              \
    if (!ent.u.var)                                                           \
      fn_error ("add_" #NAME " failed\n");                                    \
    dynaction = ent.u.var;                                                    \
  }
      else if (1 == SSCANF_S (p, "dynblock " FMT_TBL, text SZ))
      {
        if (version < R_2000)
          fn_error ("Invalid dynamic block <r2000\n");
        LOG_TRACE ("add_dynblock \"%s\"\n", text);
        dynblk = find_block (dwg, text);
        if (!dwg_add_dynblock (dynblk))
          fn_error ("add_dynblock failed\n");
      }
      else if (10
               == SSCANF_S (p,
                            "blocklinearparameter " FMT_TBL " " FMT_ANY
                            " (%lf %lf %lf) (%lf %lf %lf) %lf %d",
                            text SZ, prompt SZ, &pt1.x, &pt1.y, &pt1.z, &pt2.x,
                            &pt2.y, &pt2.z, &f1, &i1))
      {
        DYNBLOCK_PARAM (
            blocklinearparameter, BLOCKLINEARPARAMETER,
            dwg_add_BLOCKLINEARPARAMETER (dynblk, prompt, &pt1, &pt2, f1, i1));
        dynlinear = ent.u.blocklinearparameter;
      }
      else if (memBEGINc (p, "blocklinearparameter.valueset ")
               && 5
                      == SSCANF_S (p,
                                   "blocklinearparameter.valueset %u %lf %lf "
                                   "%lf %d",
                                   &u, &f1, &f2, &len, &i2))
      {
        char *q = nth_paren (p, 1);
        double *values = scan_doubles ((unsigned)i2, &q);
        LOG_TRACE ("blocklinearparameter.valueset %u %f %f %f %d\n", u, f1, f2,
                   len, i2);
        if (!dynlinear
            || dwg_set_BLOCKLINEARPARAMETER_valueset (
                dynlinear, u, f1, f2, len, (unsigned)i2, values))
          fn_error ("blocklinearparameter.valueset failed\n");
        free (values);
      }
      else
          // clang-format off
        SET_ENT (blocklinearparameter, BLOCKLINEARPARAMETER)
      // clang-format on
      else if (11
               == SSCANF_S (p,
                            "blockpolarparameter " FMT_TBL " " FMT_ANY
                            " " FMT_ANY " (%lf %lf %lf) (%lf %lf %lf) %lf %d",
                            text SZ, prompt SZ, tag SZ, &pt1.x, &pt1.y, &pt1.z,
                            &pt2.x, &pt2.y, &pt2.z, &f1, &i1))
      {
        DYNBLOCK_PARAM (blockpolarparameter, BLOCKPOLARPARAMETER,
                        dwg_add_BLOCKPOLARPARAMETER (dynblk, prompt, tag, &pt1,
                                                     &pt2, f1, i1));
      }
      else
          // clang-format off
        SET_ENT (blockpolarparameter, BLOCKPOLARPARAMETER)
      // clang-format on
      else if (10
               == SSCANF_S (p,
                            "blockxyparameter " FMT_TBL " " FMT_ANY " " FMT_ANY
                            " (%lf %lf %lf) (%lf %lf %lf) %d",
                            text SZ, prompt SZ, tag SZ, &pt1.x, &pt1.y, &pt1.z,
                            &pt2.x, &pt2.y, &pt2.z, &i1))
      {
        DYNBLOCK_PARAM (
            blockxyparameter, BLOCKXYPARAMETER,
            dwg_add_BLOCKXYPARAMETER (dynblk, prompt, tag, &pt1, &pt2, i1));
      }
      else
          // clang-format off
        SET_ENT (blockxyparameter, BLOCKXYPARAMETER)
      // clang-format on
      else if (9
               == SSCANF_S (p,
                            "blockrotationparameter " FMT_TBL " " FMT_ANY
                            " (%lf %lf %lf) (%lf %lf %lf) %lf",
                            text SZ, prompt SZ, &pt1.x, &pt1.y, &pt1.z, &pt2.x,
                            &pt2.y, &pt2.z, &f1))
      {
        DYNBLOCK_PARAM (blockrotationparameter, BLOCKROTATIONPARAMETER,
                        dwg_add_BLOCKROTATIONPARAMETER (dynblk, prompt, &pt1,
                                                        &pt2, deg2rad (f1)));
      }
      else
          // clang-format off
        SET_ENT (blockrotationparameter, BLOCKROTATIONPARAMETER)
      // clang-format on
      else if (13
               == SSCANF_S (
                   p,
                   "blockflipparameter " FMT_TBL " " FMT_ANY
                   " (%lf %lf %lf) (%lf %lf %lf) (%lf %lf %lf) " FMT_ANY
                   " " FMT_ANY,
                   text SZ, prompt SZ, &pt1.x, &pt1.y, &pt1.z, &pt2.x, &pt2.y,
                   &pt2.z, &pt3.x, &pt3.y, &pt3.z, tag SZ, default_text SZ))
      {
        DYNBLOCK_PARAM (blockflipparameter, BLOCKFLIPPARAMETER,
                        dwg_add_BLOCKFLIPPARAMETER (dynblk, prompt, &pt1, &pt2,
                                                    &pt3, tag, default_text));
      }
      else
          // clang-format off
        SET_ENT (blockflipparameter, BLOCKFLIPPARAMETER)
      // clang-format on
      else if (9
               == SSCANF_S (p,
                            "blockalignmentparameter " FMT_TBL " " FMT_ANY
                            " (%lf %lf %lf) (%lf %lf %lf) %d",
                            text SZ, prompt SZ, &pt1.x, &pt1.y, &pt1.z, &pt2.x,
                            &pt2.y, &pt2.z, &i1))
      {
        DYNBLOCK_PARAM (
            blockalignmentparameter, BLOCKALIGNMENTPARAMETER,
            dwg_add_BLOCKALIGNMENTPARAMETER (dynblk, prompt, &pt1, &pt2, i1));
      }
      else
          // clang-format off
        SET_ENT (blockalignmentparameter, BLOCKALIGNMENTPARAMETER)
      // clang-format on
      else if (4
               == SSCANF_S (
                   p, "blockbasepointparameter " FMT_TBL " (%lf %lf %lf)",
                   text SZ, &pt1.x, &pt1.y, &pt1.z))
      {
        DYNBLOCK_PARAM (blockbasepointparameter, BLOCKBASEPOINTPARAMETER,
                        dwg_add_BLOCKBASEPOINTPARAMETER (dynblk, &pt1));
      }
      else
          // clang-format off
        SET_ENT (blockbasepointparameter, BLOCKBASEPOINTPARAMETER)
      // clang-format on
      else if (8
               == SSCANF_S (p,
                            "blockpointparameter " FMT_TBL " " FMT_ANY
                            " (%lf %lf %lf) (%lf %lf %lf)",
                            text SZ, prompt SZ, &pt1.x, &pt1.y, &pt1.z, &pt2.x,
                            &pt2.y, &pt2.z))
      {
        DYNBLOCK_PARAM (
            blockpointparameter, BLOCKPOINTPARAMETER,
            dwg_add_BLOCKPOINTPARAMETER (dynblk, prompt, &pt1, &pt2));
      }
      else
          // clang-format off
        SET_ENT (blockpointparameter, BLOCKPOINTPARAMETER)
      // clang-format on
      else if (5
               == SSCANF_S (p,
                            "blockvisibilityparameter " FMT_TBL " " FMT_ANY
                            " (%lf %lf %lf)",
                            text SZ, prompt SZ, &pt1.x, &pt1.y, &pt1.z))
      {
        DYNBLOCK_PARAM (
            blockvisibilityparameter, BLOCKVISIBILITYPARAMETER,
            dwg_add_BLOCKVISIBILITYPARAMETER (dynblk, prompt, &pt1));
        dynvis = ent.u.blockvisibilityparameter;
      }
      else if (2
               == SSCANF_S (p, "blockvisibilityparameter.state " FMT_ANY " %u",
                            text SZ, &u))
      {
        // the list after the quoted state name
        char *q = strchr (strchr (p, '"') + 1, '"') + 1;
        const Dwg_Object **ents;
        LOG_TRACE ("blockvisibilityparameter.state \"%s\" %u\n", text, u);
        if (!dynvis)
          fn_error ("Missing blockvisibilityparameter\n");
        ents = scan_dynrefs (dynblk, dynparam, dynaction, u, &q);
        if (dwg_add_BLOCKVISIBILITYPARAMETER_state (dynvis, text, u, ents))
          fn_error ("blockvisibilityparameter.state failed\n");
        free (ents);
      }
      else if (1
               == SSCANF_S (p, "blockvisibilityparameter.current " FMT_ANY,
                            text SZ))
      {
        LOG_TRACE ("blockvisibilityparameter.current \"%s\"\n", text);
        if (!dynvis || dwg_set_BLOCKVISIBILITYPARAMETER_current (dynvis, text))
          fn_error ("blockvisibilityparameter.current failed\n");
      }
      else
          // clang-format off
        SET_ENT (blockvisibilityparameter, BLOCKVISIBILITYPARAMETER)
      // clang-format on
      else if (2 == SSCANF_S (p, "blockmoveaction %d %u", &i1, &u))
      {
        char *q = nth_paren (p, 1);
        const Dwg_Object **ents;
        DYNBLOCK_ACTION_PREP (BLOCKMOVEACTION);
        ents = scan_dynrefs (dynblk, dynparam, dynaction, u, &q);
        DYNBLOCK_DISPLAY_PT (q);
        DYNBLOCK_ACTION (blockmoveaction, BLOCKMOVEACTION,
                         dwg_add_BLOCKMOVEACTION (
                             dwg_obj_generic_to_object (dynparam, &error), i1,
                             u, ents, &pt4))
      }
      else
          // clang-format off
        SET_ENT (blockmoveaction, BLOCKMOVEACTION)
      // clang-format on
      else if (6
               == SSCANF_S (p, "blockstretchaction %d (%lf %lf) (%lf %lf) %u",
                            &i1, &p2.x, &p2.y, &p3.x, &p3.y, &u))
      {
        char *q = nth_paren (p, 3);
        const Dwg_Object **ents;
        DYNBLOCK_ACTION_PREP (BLOCKSTRETCHACTION);
        ents = scan_dynrefs (dynblk, dynparam, dynaction, u, &q);
        DYNBLOCK_DISPLAY_PT (q);
        DYNBLOCK_ACTION (blockstretchaction, BLOCKSTRETCHACTION,
                         dwg_add_BLOCKSTRETCHACTION (
                             dwg_obj_generic_to_object (dynparam, &error), i1,
                             &p2, &p3, u, ents, &pt4))
      }
      else
          // clang-format off
        SET_ENT (blockstretchaction, BLOCKSTRETCHACTION)
      // clang-format on
      else if (1 == SSCANF_S (p, "blockscaleaction %u", &u))
      {
        char *q = nth_paren (p, 1);
        const Dwg_Object **ents;
        DYNBLOCK_ACTION_PREP (BLOCKSCALEACTION);
        ents = scan_dynrefs (dynblk, dynparam, dynaction, u, &q);
        DYNBLOCK_DISPLAY_PT (q);
        DYNBLOCK_ACTION (
            blockscaleaction, BLOCKSCALEACTION,
            dwg_add_BLOCKSCALEACTION (
                dwg_obj_generic_to_object (dynparam, &error), u, ents, &pt4))
      }
      else
          // clang-format off
        SET_ENT (blockscaleaction, BLOCKSCALEACTION)
      // clang-format on
      else if (1 == SSCANF_S (p, "blockrotateaction %u", &u))
      {
        char *q = nth_paren (p, 1);
        const Dwg_Object **ents;
        DYNBLOCK_ACTION_PREP (BLOCKROTATEACTION);
        ents = scan_dynrefs (dynblk, dynparam, dynaction, u, &q);
        DYNBLOCK_DISPLAY_PT (q);
        DYNBLOCK_ACTION (
            blockrotateaction, BLOCKROTATEACTION,
            dwg_add_BLOCKROTATEACTION (
                dwg_obj_generic_to_object (dynparam, &error), u, ents, &pt4))
      }
      else
          // clang-format off
        SET_ENT (blockrotateaction, BLOCKROTATEACTION)
      // clang-format on
      else if (1 == SSCANF_S (p, "blockflipaction %u", &u))
      {
        char *q = nth_paren (p, 1);
        const Dwg_Object **ents;
        DYNBLOCK_ACTION_PREP (BLOCKFLIPACTION);
        ents = scan_dynrefs (dynblk, dynparam, dynaction, u, &q);
        DYNBLOCK_DISPLAY_PT (q);
        DYNBLOCK_ACTION (
            blockflipaction, BLOCKFLIPACTION,
            dwg_add_BLOCKFLIPACTION (
                dwg_obj_generic_to_object (dynparam, &error), u, ents, &pt4))
      }
      else
          // clang-format off
        SET_ENT (blockflipaction, BLOCKFLIPACTION)
      // clang-format on
      else if (1 == SSCANF_S (p, "blockarrayaction %u", &u))
      {
        char *q = nth_paren (p, 1);
        const Dwg_Object **ents;
        DYNBLOCK_ACTION_PREP (BLOCKARRAYACTION);
        ents = scan_dynrefs (dynblk, dynparam, dynaction, u, &q);
        if (2 != SSCANF_S (q, " %lf %lf", &f1, &f2))
          fn_error ("Missing blockarrayaction offsets\n");
        q = nth_paren (q, 1);
        DYNBLOCK_DISPLAY_PT (q);
        DYNBLOCK_ACTION (blockarrayaction, BLOCKARRAYACTION,
                         dwg_add_BLOCKARRAYACTION (
                             dwg_obj_generic_to_object (dynparam, &error), u,
                             ents, f1, f2, &pt4))
      }
      else
          // clang-format off
        SET_ENT (blockarrayaction, BLOCKARRAYACTION)
      // clang-format on
      else if (5
               == SSCANF_S (p,
                            "blockpolarstretchaction (%lf %lf) (%lf %lf) %u",
                            &p2.x, &p2.y, &p3.x, &p3.y, &u))
      {
        char *q = nth_paren (p, 3);
        const Dwg_Object **ents, **rents;
        unsigned nrot = 0;
        DYNBLOCK_ACTION_PREP (BLOCKPOLARSTRETCHACTION);
        ents = scan_dynrefs (dynblk, dynparam, dynaction, u, &q);
        if (1 != SSCANF_S (q, " %u", &nrot))
          fn_error ("Missing blockpolarstretchaction rotate set\n");
        rents = scan_dynrefs (dynblk, dynparam, dynaction, nrot, &q);
        DYNBLOCK_DISPLAY_PT (q);
        ent = (lastent_t){ .u.blockpolarstretchaction
                           = dwg_add_BLOCKPOLARSTRETCHACTION (
                               dwg_obj_generic_to_object (dynparam, &error),
                               &p2, &p3, u, ents, nrot, rents, &pt4),
                           .type = DWG_TYPE_BLOCKPOLARSTRETCHACTION };
        free (rents);
        free (ents);
        if (!ent.u.blockpolarstretchaction)
          fn_error ("add_BLOCKPOLARSTRETCHACTION failed\n");
        dynaction = ent.u.blockpolarstretchaction;
      }
      else
          // clang-format off
        SET_ENT (blockpolarstretchaction, BLOCKPOLARSTRETCHACTION)
      // clang-format on
      else if (1
               == SSCANF_S (p, "insert.dynblock_visibility " FMT_ANY, text SZ))
      {
        LOG_TRACE ("insert.dynblock_visibility \"%s\"\n", text);
        if (insert.type != DWG_TYPE_INSERT || !insert.u.insert)
          fn_error ("Missing insert for insert.dynblock_visibility\n");
        if (dwg_set_INSERT_dynblock_visibility (insert.u.insert, text))
          fn_error ("insert.dynblock_visibility failed\n");
      }
#undef DYNBLOCK_PARAM
#undef DYNBLOCK_ACTION_PREP
#undef DYNBLOCK_DISPLAY_PT
#undef DYNBLOCK_ACTION
      else if (1 == SSCANF_S (p, "layer " FMT_TBL, text SZ))
      {
        LOG_TRACE ("add_LAYER \"%s\"\n", text);
        if (!dwg_is_valid_name_u8 (dwg, text))
          fn_error ("Invalid table record name\n");
        ent = (lastent_t){ .u.layer = dwg_add_LAYER (dwg, text),
                           .type = DWG_TYPE_LAYER };
      }
      else
          // clang-format off
        SET_ENT (layer, LAYER)
      // clang-format on
      else if (1 == SSCANF_S (p, "style " FMT_TBL, text SZ))
      {
        LOG_TRACE ("add_STYLE \"%s\"\n", text);
        ent = (lastent_t){ .u.style = dwg_add_STYLE (dwg, text),
                           .type = DWG_TYPE_STYLE };
      }
      else
          // clang-format off
        SET_ENT (style, STYLE)
      // clang-format on
      else if (1 == SSCANF_S (p, "ltype " FMT_TBL, text SZ))
      {
        LOG_TRACE ("add_LTYPE \"%s\"\n", text);
        ent = (lastent_t){ .u.ltype = dwg_add_LTYPE (dwg, text),
                           .type = DWG_TYPE_LTYPE };
      }
      else
          // clang-format off
        SET_ENT (ltype, LTYPE)
      // clang-format on
      else if (1 == SSCANF_S (p, "view " FMT_TBL, text SZ))
      {
        LOG_TRACE ("add_VIEW \"%s\"\n", text);
        ent = (lastent_t){ .u.view = dwg_add_VIEW (dwg, text),
                           .type = DWG_TYPE_VIEW };
      }
      else
          // clang-format off
        SET_ENT (view, VIEW)
      // clang-format on
      else if (1 == SSCANF_S (p, "vport " FMT_TBL, text SZ))
      {
        LOG_TRACE ("add_VPORT \"%s\"\n", text);
        ent = (lastent_t){ .u.vport = dwg_add_VPORT (dwg, text),
                           .type = DWG_TYPE_VPORT };
      }
      else
          // clang-format off
        SET_ENT (vport, VPORT)
      // clang-format on
      else if (1 == SSCANF_S (p, "dimstyle " FMT_TBL, text SZ))
      {
        if (version < R_11)
          fn_error ("Invalid table DIMSTYLE <r11\n");
        LOG_TRACE ("add_DIMSTYLE \"%s\"\n", text);
        if (!dwg_is_valid_name_u8 (dwg, text))
          fn_error ("Invalid table record name\n");
        ent = (lastent_t){ .u.dimstyle = dwg_add_DIMSTYLE (dwg, text),
                           .type = DWG_TYPE_DIMSTYLE };
      }
      else
          // clang-format off
        SET_ENT (dimstyle, DIMSTYLE)
      // clang-format on
      else if (1 == SSCANF_S (p, "group " FMT_TBL, text SZ))
      {
        if (version <= R_11)
          fn_error ("Invalid object GROUP < r13\n");
        LOG_TRACE ("add_GROUP \"%s\"\n", text);
        if (!dwg_is_valid_name_u8 (dwg, text))
          fn_error ("Invalid group name\n");
        ent = (lastent_t){ .u.group = dwg_add_GROUP (dwg, text),
                           .type = DWG_TYPE_GROUP };
      }
      else
          // clang-format off
        SET_ENT (group, GROUP)
      // clang-format on
      else if (10
               == SSCANF_S (
                   p, "ucs (%lf %lf %lf) (%lf %lf %lf) (%lf %lf %lf) " FMT_TBL,
                   &pt1.x, &pt1.y, &pt1.z, &pt2.x, &pt2.y, &pt2.z, &pt3.x,
                   &pt3.y, &pt3.z, text SZ))
      {
        if (version < R_10)
          fn_error ("Invalid table UCS <r10\n");
        LOG_TRACE ("add_UCS (%f %f %f) (%f %f %f) (%f %f %f) \"%s\"\n", pt1.x,
                   pt1.y, pt1.z, pt2.x, pt2.y, pt2.z, pt3.x, pt3.y, pt3.z,
                   text);
        ent = (lastent_t){ .u.ucs = dwg_add_UCS (dwg, &pt1, &pt2, &pt3, text),
                           .type = DWG_TYPE_UCS };
      }
      else
          // clang-format off
        SET_ENT (ucs, UCS)
      // clang-format on
      else if (2
               == SSCANF_S (p, "layout viewport " FMT_TBL " " FMT_ANY, text SZ,
                            s1 SZ))
      {
        Dwg_Object *obj = dwg_ent_generic_to_object (ent.u.viewport, &error);
        LOG_INSANE ("> layout viewport FMT_TBL FMT_ANY\n");
        if (version <= R_11)
          fn_error ("Invalid object LAYOUT <r13\n");
        if (ent.type != DWG_TYPE_VIEWPORT)
          fn_error ("layout viewport: last entity is not a viewport\n");
        if (strlen (s1) && text[strlen (s1) - 1] == '"')
          text[strlen (s1) - 1] = '\0'; // strip the \"
        if (!dwg_is_valid_name_u8 (dwg, text))
          fn_error ("Invalid table record name\n");
        if (!error)
          ent = (lastent_t){ .u.layout = dwg_add_LAYOUT (obj, text, s1),
                             .type = DWG_TYPE_LAYOUT };
      }
      else if (8
               == SSCANF_S (p, "torus (%lf %lf %lf) (%lf %lf %lf) %lf %lf",
                            &pt1.x, &pt1.y, &pt1.z, &pt2.x, &pt2.y, &pt2.z,
                            &f1, &f2))
      {
        if (version <= R_11)
          fn_error ("Invalid entity TORUS <r13\n");
        LOG_TRACE ("add_TORUS %s (%f %f %f) (%f %f %f) %f %f\n", hdr_s, pt1.x,
                   pt1.y, pt1.z, pt2.x, pt2.y, pt2.z, f1, f2);
        CHK_MISSING_BLOCK_HEADER
        ent = (lastent_t){ .u._3dsolid
                           = dwg_add_TORUS (hdr, &pt1, &pt2, f1, f2),
                           .type = DWG_TYPE__3DSOLID };
      }
      else if (7
               == SSCANF_S (p, "sphere (%lf %lf %lf) (%lf %lf %lf) %lf",
                            &pt1.x, &pt1.y, &pt1.z, &pt2.x, &pt2.y, &pt2.z,
                            &f1))
      {
        if (version <= R_11)
          fn_error ("Invalid entity SPHERE <r13\n");
        LOG_TRACE ("add_SPHERE %s (%f %f %f) (%f %f %f) %f\n", hdr_s, pt1.x,
                   pt1.y, pt1.z, pt2.x, pt2.y, pt2.z, f1);
        CHK_MISSING_BLOCK_HEADER
        ent = (lastent_t){ .u._3dsolid = dwg_add_SPHERE (hdr, &pt1, &pt2, f1),
                           .type = DWG_TYPE__3DSOLID };
      }
      else if (10
               == SSCANF_S (
                   p, "cylinder (%lf %lf %lf) (%lf %lf %lf) %lf %lf %lf %lf",
                   &pt1.x, &pt1.y, &pt1.z, &pt2.x, &pt2.y, &pt2.z, &height,
                   &f1, &f2, &len))
      {
        if (version <= R_11)
          fn_error ("Invalid entity CYLINDER <r13\n");
        LOG_TRACE ("add_CYLINDER %s (%f %f %f) (%f %f %f) %f %f %f %f", hdr_s,
                   pt1.x, pt1.y, pt1.z, pt2.x, pt2.y, pt2.z, height, f1, f2,
                   len);
        CHK_MISSING_BLOCK_HEADER
        ent = (lastent_t){ .u._3dsolid = dwg_add_CYLINDER (
                               hdr, &pt1, &pt2, height, f1, f2, len),
                           .type = DWG_TYPE__3DSOLID };
      }
      else if (10
               == SSCANF_S (p,
                            "cone (%lf %lf %lf) (%lf %lf %lf) %lf %lf %lf %lf",
                            &pt1.x, &pt1.y, &pt1.z, &pt2.x, &pt2.y, &pt2.z,
                            &height, &f1, &f2, &len))
      {
        if (version <= R_11)
          fn_error ("Invalid entity CONE <r13\n");
        LOG_TRACE ("add_CONE %s (%f %f %f) (%f %f %f) %f %f %f %f", hdr_s,
                   pt1.x, pt1.y, pt1.z, pt2.x, pt2.y, pt2.z, height, f1, f2,
                   len);
        CHK_MISSING_BLOCK_HEADER
        ent = (lastent_t){ .u._3dsolid = dwg_add_CONE (hdr, &pt1, &pt2, height,
                                                       f1, f2, len),
                           .type = DWG_TYPE__3DSOLID };
      }
      else if (9
               == SSCANF_S (p, "wedge (%lf %lf %lf) (%lf %lf %lf) %lf %lf %lf",
                            &pt1.x, &pt1.y, &pt1.z, &pt2.x, &pt2.y, &pt2.z,
                            &len, &f1, &height))
      {
        if (version <= R_11)
          fn_error ("Invalid entity WEDGE <r13\n");
        LOG_TRACE ("add_WEDGE %s (%f %f %f) (%f %f %f) %f %f %f", hdr_s, pt1.x,
                   pt1.y, pt1.z, pt2.x, pt2.y, pt2.z, len, f1, height);
        CHK_MISSING_BLOCK_HEADER
        ent = (lastent_t){ .u._3dsolid
                           = dwg_add_WEDGE (hdr, &pt1, &pt2, len, f1, height),
                           .type = DWG_TYPE__3DSOLID };
      }
      else if (9
               == SSCANF_S (p, "box (%lf %lf %lf) (%lf %lf %lf) %lf %lf %lf",
                            &pt1.x, &pt1.y, &pt1.z, &pt2.x, &pt2.y, &pt2.z,
                            &len, &f1, &height))
      {
        if (version <= R_11)
          fn_error ("Invalid entity BOX <r13\n");
        LOG_TRACE ("add_BOX %s (%f %f %f) (%f %f %f) %f %f %f", hdr_s, pt1.x,
                   pt1.y, pt1.z, pt2.x, pt2.y, pt2.z, len, f1, height);
        CHK_MISSING_BLOCK_HEADER
        ent = (lastent_t){ .u._3dsolid
                           = dwg_add_BOX (hdr, &pt1, &pt2, len, f1, height),
                           .type = DWG_TYPE__3DSOLID };
      }
      else if (10
               == SSCANF_S (
                   p, "pyramid (%lf %lf %lf) (%lf %lf %lf) %lf %d %lf %lf",
                   &pt1.x, &pt1.y, &pt1.z, &pt2.x, &pt2.y, &pt2.z, &height,
                   &i1, &f1, &f2))
      {
        if (version <= R_11)
          fn_error ("Invalid entity PYRAMID <r13\n");
        LOG_TRACE ("add_PYRAMID %s (%f %f %f) (%f %f %f) %f %d %f %f", hdr_s,
                   pt1.x, pt1.y, pt1.z, pt2.x, pt2.y, pt2.z, height, i1, f1,
                   f2);
        CHK_MISSING_BLOCK_HEADER
        ent = (lastent_t){ .u._3dsolid = dwg_add_PYRAMID (hdr, &pt1, &pt2,
                                                          height, i1, f1, f2),
                           .type = DWG_TYPE__3DSOLID };
      }
      else if (9
               == SSCANF_S (
                   p,
                   "elliptical_cone (%lf %lf %lf) (%lf %lf %lf) %lf %lf %lf",
                   &pt1.x, &pt1.y, &pt1.z, &pt2.x, &pt2.y, &pt2.z, &f1, &f2,
                   &height))
      {
        if (version <= R_11)
          fn_error ("Invalid entity ELLIPTICAL_CONE <r13\n");
        LOG_TRACE ("add_ELLIPTICAL_CONE %s (%f %f %f) (%f %f %f) %f %f %f\n",
                   hdr_s, pt1.x, pt1.y, pt1.z, pt2.x, pt2.y, pt2.z, f1, f2,
                   height);
        CHK_MISSING_BLOCK_HEADER
        ent = (lastent_t){ .u._3dsolid = dwg_add_ELLIPTICAL_CONE (
                               hdr, &pt1, &pt2, f1, f2, height),
                           .type = DWG_TYPE__3DSOLID };
      }
      else if (9
               == SSCANF_S (p,
                            "elliptical_cylinder (%lf %lf %lf) (%lf %lf %lf) "
                            "%lf %lf %lf",
                            &pt1.x, &pt1.y, &pt1.z, &pt2.x, &pt2.y, &pt2.z,
                            &f1, &f2, &height))
      {
        if (version <= R_11)
          fn_error ("Invalid entity ELLIPTICAL_CYLINDER <r13\n");
        LOG_TRACE (
            "add_ELLIPTICAL_CYLINDER %s (%f %f %f) (%f %f %f) %f %f %f\n",
            hdr_s, pt1.x, pt1.y, pt1.z, pt2.x, pt2.y, pt2.z, f1, f2, height);
        CHK_MISSING_BLOCK_HEADER
        ent = (lastent_t){ .u._3dsolid = dwg_add_ELLIPTICAL_CYLINDER (
                               hdr, &pt1, &pt2, f1, f2, height),
                           .type = DWG_TYPE__3DSOLID };
      }
      else if (2 == SSCANF_S (p, "extruded_solid %lf %lf", &height, &f1))
      {
        Dwg_Object *profile;
        if (version <= R_11)
          fn_error ("Invalid entity EXTRUDED_SOLID <r13\n");
        if (region.type != DWG_TYPE_REGION || !region.u.region)
          fn_error ("extruded_solid: missing region\n");
        LOG_TRACE ("add_EXTRUDED_SOLID %s region %f %f\n", hdr_s, height,
                   deg2rad (f1));
        CHK_MISSING_BLOCK_HEADER
        profile = dwg_obj_generic_to_object (region.u.region, &error);
        if (!profile || error)
          fn_error ("extruded_solid: invalid region\n");
        ent = (lastent_t){ .u._3dsolid = dwg_add_EXTRUDED_SOLID (
                               hdr, profile, height, deg2rad (f1)),
                           .type = DWG_TYPE__3DSOLID };
      }
      else if (match_line_cmd (p, "extruded_path"))
      {
        Dwg_Object *profile, *path;
        if (version <= R_11)
          fn_error ("Invalid entity EXTRUDED_PATH <r13\n");
        if (region.type != DWG_TYPE_REGION || !region.u.region)
          fn_error ("extruded_path: missing region\n");
        if ((ent.type != DWG_TYPE_LINE && ent.type != DWG_TYPE_LWPOLYLINE)
            || !ent.u.line)
          fn_error ("extruded_path: last entity is not a line or "
                    "lwpolyline\n");
        LOG_TRACE ("add_EXTRUDED_PATH %s region %s\n", hdr_s,
                   ent.type == DWG_TYPE_LINE ? "line" : "lwpolyline");
        CHK_MISSING_BLOCK_HEADER
        profile = dwg_obj_generic_to_object (region.u.region, &error);
        if (!profile || error)
          fn_error ("extruded_path: invalid region\n");
        path = dwg_obj_generic_to_object (ent.u.line, &error);
        if (!path || error)
          fn_error ("extruded_path: invalid path\n");
        ent = (lastent_t){ .u._3dsolid
                           = dwg_add_EXTRUDED_PATH (hdr, profile, path),
                           .type = DWG_TYPE__3DSOLID };
      }
      else if (7
               == SSCANF_S (
                   p, "revolved_solid (%lf %lf %lf) (%lf %lf %lf) %lf", &pt1.x,
                   &pt1.y, &pt1.z, &pt2.x, &pt2.y, &pt2.z, &rot))
      {
        Dwg_Object *profile;
        if (version <= R_11)
          fn_error ("Invalid entity REVOLVED_SOLID <r13\n");
        if (region.type != DWG_TYPE_REGION || !region.u.region)
          fn_error ("revolved_solid: missing region\n");
        LOG_TRACE ("add_REVOLVED_SOLID %s region (%f %f %f) (%f %f %f) %f\n",
                   hdr_s, pt1.x, pt1.y, pt1.z, pt2.x, pt2.y, pt2.z,
                   deg2rad (rot));
        CHK_MISSING_BLOCK_HEADER
        profile = dwg_obj_generic_to_object (region.u.region, &error);
        if (!profile || error)
          fn_error ("revolved_solid: invalid region\n");
        ent = (lastent_t){ .u._3dsolid = dwg_add_REVOLVED_SOLID (
                               hdr, profile, &pt1, &pt2, deg2rad (rot)),
                           .type = DWG_TYPE__3DSOLID };
      }
      else
          // clang-format off
        SET_ENT (_3dsolid, _3DSOLID)
      // clang-format on
      else if (1 == SSCANF_S (p, "region " FMT_PATH, text SZ))
      {
        char *sat;
        if (version <= R_11)
          fn_error ("Invalid entity REGION <r13\n");
        LOG_TRACE ("add_REGION %s \"%s\"\n", hdr_s, text);
        CHK_MISSING_BLOCK_HEADER
        sat = slurp_file (text);
        if (!sat)
          {
            log_p (DWG_LOGLEVEL_ERROR, p);
            fn_error ("region: cannot read the SAT file\n");
          }
        region = ent = (lastent_t){ .u.region = dwg_add_REGION (hdr, sat),
                                    .type = DWG_TYPE_REGION };
        free (sat);
      }
      else
          // clang-format off
        SET_ENT (region, REGION)
      // clang-format on
      else if (2 == SSCANF_S (p, "HEADER." FMT_NAME " = %lf\n", s1 SZ, &f1))
      {
        const Dwg_DYNAPI_field *f = dwg_dynapi_header_field (s1);
        LOG_INSANE ("> HEADER.FMT_NAME = %%lf\n");
        if (!f)
          field_error (p, "HEADER", s1);
        if (2 == SSCANF_S (p, "HEADER." FMT_NAME " = %d\n", s1 SZ, &i1)
            && i1 == f1 && !dwg_dynapi_is_float (f))
          {
            int_value_t v;
            const void *val = int_field_value (f, i1, &v);
            LOG_INSANE ("> HEADER.FMT_NAME = %%d\n");
            if (!val)
              field_error (p, "HEADER", s1);
            dwg_dynapi_header_set_value (dwg, s1, val, 0);
            LOG_TRACE ("HEADER.%s = %d\n", s1, i1);
          }
        else if (dwg_dynapi_is_float (f))
          {
            if (i1 == f1 && f->dxf >= 50 && f->dxf < 60) /* is_angle */
              f1 = deg2rad (f1);
            dwg_dynapi_header_set_value (dwg, s1, &f1, 0);
            LOG_TRACE ("HEADER.%s = %lf\n", s1, f1);
          }
        else
          field_error (p, "HEADER", s1);
      }
      else if (2
               == SSCANF_S (p, "HEADER." FMT_NAME " = " FMT_ANY "\n", s1 SZ,
                            text SZ))
      {
        char *str;
        const Dwg_DYNAPI_field *f = dwg_dynapi_header_field (s1);
        if (!f || !f->is_string)
          field_error (p, "HEADER", s1);
        if (strlen (text) && text[strlen (text) - 1] == '"')
          text[strlen (text) - 1] = '\0'; // strip the \"
        str = strdup (text);
        dwg_dynapi_header_set_value (dwg, s1, &str, 1);
        free (str);
        LOG_TRACE ("HEADER.%s = \"%s\"\n", s1, text);
      }
      else if (4
               == SSCANF_S (p, "HEADER." FMT_NAME " = (%lf %lf %lf)", s1 SZ,
                            &pt1.x, &pt1.y, &pt1.z))
      {
        if (!point_field_ok (dwg_dynapi_header_field (s1), 3))
          field_error (p, "HEADER", s1);
        LOG_TRACE ("HEADER.%s = (%f %f %f)\n", s1, pt1.x, pt1.y, pt1.z);
        dwg_dynapi_header_set_value (dwg, s1, &pt1, 0);
      }
      else if (3
               == SSCANF_S (p, "HEADER." FMT_NAME " = (%lf %lf)", s1 SZ,
                            &pt1.x, &pt1.y))
      {
        if (!point_field_ok (dwg_dynapi_header_field (s1), 2))
          field_error (p, "HEADER", s1);
        pt1.z = 0.0;
        LOG_TRACE ("HEADER.%s = (%f %f)\n", s1, pt1.x, pt1.y);
        dwg_dynapi_header_set_value (dwg, s1, &pt1, 0);
      }
      else
      {
        char *n = strchr (p, '\n');
        int size = n ? n - p : (int)strlen (p);
        LOG_WARN ("Ignored %.*s", size, p);
      }

      if (xline)
        {
          free (xline);
          xline = NULL;
          p = line_p;
        }
      p = next_line (p, end);
    }
  if (repeat_open)
    fn_error ("Missing ENDREP for REPEAT\n");
  // if we added at least one object
  return (dwg->num_objects > orig_num ? 0 : 1);
}
