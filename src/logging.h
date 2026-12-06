/*****************************************************************************/
/*  LibreDWG - free implementation of the DWG file format                    */
/*                                                                           */
/*  Copyright (C) 2010-2019 Free Software Foundation, Inc.                   */
/*                                                                           */
/*  This library is free software, licensed under the terms of the GNU       */
/*  General Public License as published by the Free Software Foundation,     */
/*  either version 3 of the License, or (at your option) any later version.  */
/*  You should have received a copy of the GNU General Public License        */
/*  along with this program.  If not, see <http://www.gnu.org/licenses/>.    */
/*****************************************************************************/

/*
 * logging.h: logging macros
 * written by Rodrigo Rodrigues da Silva
 * modified by Reini Urban
 */

// Reduce logging code through macros. In the future, this file can be used as
// an interface to use more sophisticated logging libraries such as gnu nana

#ifndef LOGGING_H
#define LOGGING_H

#include <stdio.h>
#include <string.h>

#ifdef IN_DXF_H
#  error in_dxf.h must be included after logging.h because of FORMAT_BD
#endif

#include "codepages.h"
#include "common.h"

/*
 * If more logging levels are necessary, put them in the right place and
 * update the numbering, keeping it a 0,1,...n sequence, where n corresponds
 * to LOGLEVEL_ALL. If LOGLEVEL is set to k, all messages with LOGLEVEL < k
 * will be displayed
 */

#define DWG_LOGLEVEL_NONE 0   // no log
#define DWG_LOGLEVEL_ERROR 1  // only error and warning messages
#define DWG_LOGLEVEL_INFO 2   // only general info and object codes/names
#define DWG_LOGLEVEL_TRACE 3  // eg for each field value parsed
#define DWG_LOGLEVEL_HANDLE 4 // print all referenced objects (handles)
#define DWG_LOGLEVEL_INSANE 5 // print all vector data (string content)
// #define LOGLEVEL_FOO ..     //if more codes are necessary
#define DWG_LOGLEVEL_ALL 9

#ifndef DWG_LOGLEVEL
#  define DWG_LOGLEVEL DWG_LOGLEVEL_ERROR
#endif

#if !defined COMMON_C && !defined COMMON_TEST_C && !defined DECODE_TEST_C     \
    && !defined ENCODE_TEST_C
#  if defined _WIN32 && defined ENABLE_SHARED && defined DWG_PLUGIN_SPEC
/* a plugin imports it from libredwg */
__declspec (dllimport) extern unsigned int loglevel;
#  else
EXPORT extern unsigned int loglevel;
#  endif
#endif

/* Logging functions defined in logging.c (use runtime loglevel from common.c)
 */
EXPORT void ATTRIBUTE_FORMAT (2, 3)
    logger (const unsigned int minlevel, const char *restrict fmt, ...);

EXPORT void ATTRIBUTE_FORMAT (1, 2) log_error (const char *restrict fmt, ...);

EXPORT void ATTRIBUTE_FORMAT (1, 2) log_warn (const char *restrict fmt, ...);

EXPORT void log_text32 (const unsigned int minlevel, const BITCODE_TU wstr);

/* The name of a field for the trace, with the indices of the enclosing
   vectors and REPEATs. */
EXPORT const char *trace_idx_name (char *restrict buf, const size_t size,
                                   const char *restrict nam, const long v0,
                                   const long r1, const long r2, const long r3,
                                   const long r4) __nonnull_all;

#define HANDLER fprintf
#define OUTPUT stderr

#define LOG(level, ...) logger (DWG_LOGLEVEL_##level, __VA_ARGS__)
#ifndef LOG_ERROR
#  define LOG_ERROR(...) log_error (__VA_ARGS__)
#endif
#define LOG_WARN(...) log_warn (__VA_ARGS__)

// speed up fuzzing, avoid unnecessary branches
#ifdef __AFL_COMPILER
#  undef DWG_LOGLEVEL
#  define DWG_LOGLEVEL DWG_LOGLEVEL_NONE
#  undef LOG
#  undef LOG_WARN
#  undef LOG_ERROR
#  define LOG(...)                                                      \
    ({                                                                  \
    })
#  define LOG_WARN(...)                                                 \
    ({                                                                  \
    })
#  define LOG_ERROR(...)                                                \
    ({                                                                  \
    })
#endif

#define LOG_INFO(...) LOG (INFO, __VA_ARGS__)
#define LOG_TRACE(...) LOG (TRACE, __VA_ARGS__)
#define LOG_HANDLE(...) LOG (HANDLE, __VA_ARGS__)
#define LOG_INSANE(...) LOG (INSANE, __VA_ARGS__)
#define LOG_ALL(...) LOG (ALL, __VA_ARGS__)

#ifndef LOG_POS
#  define LOG_POS                                                             \
    LOG_INSANE (" @%" PRIuSIZE ".%u", dat->byte, dat->bit);                   \
    LOG_TRACE ("\n")
#endif

#define LOG_TRACE_TV_DO(str, stmt)                                            \
  if (dwg_codepage_isasian ((Dwg_Codepage)dat->codepage))                     \
    {                                                                         \
      char *nstr = bit_TV_to_utf8 (str, dat->codepage);                       \
      const char *_tv_str = nstr;                                             \
      stmt;                                                                   \
      if (nstr && nstr != str)                                                \
        free (nstr);                                                          \
    }                                                                         \
  else                                                                        \
    {                                                                         \
      const char *_tv_str = str;                                              \
      stmt;                                                                   \
    }                                                                         \
  LOG_POS;                                                                    \
  if (DWG_LOGLEVEL >= DWG_LOGLEVEL_INSANE && str                              \
      && dat->codepage != CP_ANSI_1252 && !(dat->codepage < CP_ISO_8859_1)    \
      && strlen (str) && bit_TF_contains_high (str, strlen (str)))            \
    {                                                                         \
      LOG_INSANE_TF (str, strlen (str));                                      \
    }

#define LOG_TRACE_TV(fmt, str, dxf)                                           \
  LOG_TRACE_TV_DO (str, LOG_TRACE (fmt, _tv_str, dxf))

#define LOG_TRACE_TV_N(name, str, dxf)                                        \
  LOG_TRACE_TV_DO (str, LOG_TRACE ("%s: \"%s\" [TV %d]", name, _tv_str, dxf))

#ifdef HAVE_NATIVE_WCHAR2
#  define LOG_TRACE_TU(s, wstr, dxf)                                          \
    LOG_TRACE ("%s: \"%ls\" [TU %d]", s, (wchar_t *)wstr, dxf);               \
    LOG_POS
#  define LOG_TRACE_TU_AS(s, wstr, type, dxf)                                 \
    LOG_TRACE ("%s: \"%ls\" [%s %d]", s, (wchar_t *)wstr, #type, dxf);        \
    LOG_POS
#  define LOG_TRACE_TU_I(s, i, wstr, type, dxf)                               \
    LOG_TRACE ("%s[%d]: \"%ls\" [%s %d]", s, (int)i, (wchar_t *)wstr, #type,  \
               dxf);                                                          \
    LOG_POS
#  define LOG_TEXT_UNICODE(level, args) LOG (level, args)
#else
#  define LOG_TRACE_TU(s, wstr, dxf)                                          \
    {                                                                         \
      LOG_TRACE ("%s: \"", s);                                                \
      LOG_TEXT_UNICODE (TRACE, (BITCODE_TU)wstr);                             \
      LOG_TRACE ("\" [TU %d]", dxf);                                          \
      LOG_POS;                                                                \
    }
#  define LOG_TRACE_TU_AS(s, wstr, type, dxf)                                 \
    {                                                                         \
      LOG_TRACE ("%s: \"", s);                                                \
      LOG_TEXT_UNICODE (TRACE, (BITCODE_TU)wstr);                             \
      LOG_TRACE ("\" [%s %d]", #type, dxf);                                   \
      LOG_POS;                                                                \
    }
#  define LOG_TRACE_TU_I(s, i, wstr, type, dxf)                               \
    {                                                                         \
      LOG_TRACE ("%s[%d]: \"", s, (int)i);                                    \
      LOG_TEXT_UNICODE (TRACE, (BITCODE_TU)wstr);                             \
      LOG_TRACE ("\" [" #type " %d]", dxf);                                   \
      LOG_POS;                                                                \
    }
#  define LOG_TEXT_UNICODE(level, wstr)                                       \
    {                                                                         \
      if (DWG_LOGLEVEL >= DWG_LOGLEVEL_##level && wstr)                       \
        {                                                                     \
          ATTRIBUTE_ALIGNED (2) char *_u8 = bit_TU_to_utf8 (wstr);            \
          HANDLER (OUTPUT, "%s", _u8);                                        \
          free (_u8);                                                         \
        }                                                                     \
    }
#endif
#define LOG_TRACE_TW(s, wstr, dxf)                                            \
  LOG_TRACE ("%s: \"", s);                                                    \
  LOG_TEXT32 (TRACE, (BITCODE_TW)wstr);                                       \
  LOG_TRACE ("\" [TW %d]", dxf);                                              \
  LOG_POS

/* A Dwg_String of any encoding */
#define LOG_TRACE_T_AS(name, s, type, dxf)                                    \
  if (DWG_LOGLEVEL >= DWG_LOGLEVEL_TRACE)                                     \
    {                                                                         \
      const BITCODE_T _ts = (s);                                              \
      if (T_IS_TU (_ts))                                                      \
        {                                                                     \
          LOG_TRACE_TU_AS (name, T_TU (_ts), type, dxf);                      \
        }                                                                     \
      else                                                                    \
        {                                                                     \
          LOG_TRACE ("%s: \"%s\" [" #type " %d]", name,                       \
                     _ts ? _ts->str : "", dxf);                               \
          LOG_POS;                                                            \
        }                                                                     \
    }
#define LOG_TEXT32(level, wstr) dwg_log_text32 (level, wstr)

#endif
