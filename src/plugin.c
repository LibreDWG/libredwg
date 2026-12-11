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
 * plugin.c: the loader of the plugins with the classes of the verticals.
 * written by Reini Urban
 *
 * With a shared libredwg the classes of a vertical are in a plugin, the
 * shared library libredwg-NAME: libredwg-aec, libredwg-aecc, libredwg-am,
 * libredwg-acid.
 * They have unstable and debugging classes. The debugging classes are only
 * used with --enable-debug.
 * It is loaded with the first object of its classes.
 * The plugin is compiled from the sources with the specs, decode2.c,
 * encode2.c, free.c, print.c, out_json.c, out_dxf.c and out_dxfb.c with
 * NAME_PLUGIN defined, which then only include NAME.c. It has one entry per
 * action, dwg_decode_NAME and so on, which dispatches by the type of the
 * object.
 * The static libredwg has these classes built in, via dwg2.spec.
 */

#include "config.h"
#if defined USE_PLUGINS && !defined _GNU_SOURCE
#  define _GNU_SOURCE 1 /* for dladdr */
#endif
#if defined USE_PLUGINS && defined __APPLE__ && !defined _DARWIN_C_SOURCE
#  define _DARWIN_C_SOURCE 1 /* for dladdr, with our _POSIX_C_SOURCE */
#endif
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "common.h"
#include "bits.h"
#include "dwg.h"
#include "classes.h"
#define DWG_LOGLEVEL loglevel
#include "logging.h"

#ifdef USE_PLUGINS

/* after codepages.h, windows.h defines CP_UTF8 */
#  ifdef _WIN32
#    define WIN32_LEAN_AND_MEAN
#    include <windows.h>
#  else
#    include <dlfcn.h>
#  endif

/* The file name of a plugin is PREFIX name EXT */
#  if defined __CYGWIN__
#    define PLUGIN_PREFIX "cygredwg-"
#    define PLUGIN_EXT ".dll"
#  elif defined __MSYS__
#    define PLUGIN_PREFIX "msys-redwg-"
#    define PLUGIN_EXT ".dll"
#  elif defined _WIN32
#    define PLUGIN_PREFIX "libredwg-"
#    define PLUGIN_EXT ".dll"
#  elif defined __APPLE__
#    define PLUGIN_PREFIX "libredwg-"
#    define PLUGIN_EXT ".dylib"
#  else
#    define PLUGIN_PREFIX "libredwg-"
#    define PLUGIN_EXT ".so"
#  endif

typedef int (*plugin_action_t) (Bit_Chain *restrict dat,
                                Dwg_Object *restrict obj);
typedef unsigned long (*plugin_abi_t) (void);

/* The entries of a plugin are dwg_ACTION_NAME and dwg_free_NAME_private */
static const char *const plugin_actions[]
    = { "decode", "encode", "free", "free_private",
        "print",  "json",   "dxf",  "dxfb" };
#  define NUM_ACTIONS (sizeof (plugin_actions) / sizeof (plugin_actions[0]))

static struct
{
  const char *const file; /* libredwg-FILE */
  const char *const name; /* dwg_decode_NAME */
  void *lib;
  bool tried;
  plugin_action_t funcs[NUM_ACTIONS];
} plugins[DWG_PLUGIN_MAX] = {
  { "aec", "AEC", NULL, false, { NULL } },   /* DWG_PLUGIN_AEC */
  { "aecc", "AECC", NULL, false, { NULL } }, /* DWG_PLUGIN_AECC */
  { "am", "AM", NULL, false, { NULL } },     /* DWG_PLUGIN_AM */
  { "acid", "ACID", NULL, false, { NULL } }, /* DWG_PLUGIN_ACID */
};

#  ifdef _WIN32

/* path is absolute: its dependencies from its own and the system
   directories, never the current one */
static void *
plugin_dlopen (const char *path)
{
#    ifdef LOAD_LIBRARY_SEARCH_DLL_LOAD_DIR
  return (void *)LoadLibraryExA (path, NULL,
                                 LOAD_LIBRARY_SEARCH_DLL_LOAD_DIR
                                     | LOAD_LIBRARY_SEARCH_DEFAULT_DIRS);
#    else
  return (void *)LoadLibraryA (path);
#    endif
}

static void
plugin_dlclose (void *lib)
{
  FreeLibrary ((HMODULE)lib);
}

/* A function of the plugin, or NULL */
static void (*plugin_dlsym (void *lib, const char *symbol)) (void)
{
  return (void (*) (void))GetProcAddress ((HMODULE)lib, symbol);
}

/* The path of this library */
static size_t
plugin_self (char *path, const size_t size)
{
  HMODULE self;
  DWORD len;
  if (!GetModuleHandleExA (GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS
                               | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                           (LPCSTR)&plugins, &self))
    return 0;
  len = GetModuleFileNameA (self, path, (DWORD)size);
  return len < size ? len : 0;
}

#  else

static void *
plugin_dlopen (const char *path)
{
  return dlopen (path, RTLD_NOW | RTLD_LOCAL);
}

static void
plugin_dlclose (void *lib)
{
  dlclose (lib);
}

/* A function of the plugin, or NULL */
static void (*plugin_dlsym (void *lib, const char *symbol)) (void)
{
  void (*func) (void) = NULL;
  void *sym = dlsym (lib, symbol);
  /* ISO C forbids the cast of a pointer to a function */
  memcpy (&func, &sym, sizeof (func));
  return func;
}

/* The path of this library */
static size_t
plugin_self (char *path, const size_t size)
{
#    ifdef HAVE_DLADDR
  Dl_info info;
  size_t len;
  if (!dladdr (&plugins, &info) || !info.dli_fname)
    return 0;
  len = strlen (info.dli_fname);
  if (len >= size)
    return 0;
  memcpy (path, info.dli_fname, len + 1);
  return len;
#    else
  (void)path;
  (void)size;
  return 0;
#    endif
}

#  endif

/* Loads the plugin once, from the directory of this library. A bare name
   would search the current directory on some systems, so it is only used
   where the directory of this library is unknown, as without dladdr, and
   dlopen never searches the current directory for it. Returns false if it
   is not installed, or from another libredwg. */
bool
dwg_plugin_load (const Dwg_Plugin plugin)
{
  char path[4096];
  char file[64];
  char symbol[64];
  size_t len, flen;
  plugin_abi_t abi;

  if (plugins[plugin].tried)
    return plugins[plugin].lib != NULL;
  plugins[plugin].tried = true;
  snprintf (file, sizeof (file), PLUGIN_PREFIX "%s" PLUGIN_EXT,
            plugins[plugin].file);
  flen = strlen (file) + 1;
  len = plugin_self (path, sizeof (path));
  while (len && path[len - 1] != '/' && path[len - 1] != '\\')
    len--;
  if (len && len + flen <= sizeof (path))
    {
      memcpy (&path[len], file, flen);
      plugins[plugin].lib = plugin_dlopen (path);
    }
#  if !defined _WIN32 && !defined __APPLE__ && !defined HAVE_DLADDR
  if (!plugins[plugin].lib)
    plugins[plugin].lib = plugin_dlopen (file);
#  endif
  if (!plugins[plugin].lib)
    {
      LOG_WARN ("The %s plugin %s is not installed", plugins[plugin].name,
                file);
      return false;
    }
  snprintf (symbol, sizeof (symbol), "dwg_abi_%s", plugins[plugin].name);
  abi = (plugin_abi_t)plugin_dlsym (plugins[plugin].lib, symbol);
  if (!abi || abi () != DWG_PLUGIN_ABI)
    {
      LOG_ERROR ("The %s plugin %s is from another libredwg",
                 plugins[plugin].name, file);
      plugin_dlclose (plugins[plugin].lib);
      plugins[plugin].lib = NULL;
      return false;
    }
  LOG_INFO ("Loaded the %s plugin %s\n", plugins[plugin].name, file);
  return true;
}

/* Calls the action of the plugin: "decode", "encode", "free",
   "free_private", "print", "json", "dxf" or "dxfb". */
int
dwg_plugin_call (const Dwg_Plugin plugin, const char *restrict action,
                 Bit_Chain *restrict dat, Dwg_Object *restrict obj)
{
  if (!dwg_plugin_load (plugin))
    return DWG_ERR_UNHANDLEDCLASS;
  for (unsigned i = 0; i < NUM_ACTIONS; i++)
    {
      if (strEQ (plugin_actions[i], action))
        {
          if (!plugins[plugin].funcs[i])
            {
              char symbol[64];
              if (strEQc (action, "free_private"))
                snprintf (symbol, sizeof (symbol), "dwg_free_%s_private",
                          plugins[plugin].name);
              else
                snprintf (symbol, sizeof (symbol), "dwg_%s_%s", action,
                          plugins[plugin].name);
              plugins[plugin].funcs[i] = (plugin_action_t)plugin_dlsym (
                  plugins[plugin].lib, symbol);
            }
          if (plugins[plugin].funcs[i])
            return plugins[plugin].funcs[i](dat, obj);
          break;
        }
    }
  return DWG_ERR_UNHANDLEDCLASS;
}

#else /* !USE_PLUGINS */

/* The classes are built in, or not supported */
bool
dwg_plugin_load (const Dwg_Plugin plugin)
{
  (void)plugin;
  return false;
}

int
dwg_plugin_call (const Dwg_Plugin plugin, const char *restrict action,
                 Bit_Chain *restrict dat, Dwg_Object *restrict obj)
{
  (void)plugin;
  (void)action;
  (void)dat;
  (void)obj;
  return DWG_ERR_UNHANDLEDCLASS;
}

#endif /* USE_PLUGINS */
