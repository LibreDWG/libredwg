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
 * logging.c: logging functions
 * written by Reini Urban
 */

/* Reduce logging code size by using functions instead of inline macros. */

#include "config.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include "common.h"
#include "bits.h"
#include "logging.h"

/* The central logging level for all modules. */
// #if !defined COMMON_TEST_C && !defined DECODE_TEST_C && !defined
// ENCODE_TEST_C
EXPORT unsigned int loglevel;
// #endif

void ATTRIBUTE_FORMAT (2, 3)
    logger (const unsigned int minlevel, const char *restrict fmt, ...)
{
  if (loglevel >= minlevel)
    {
      va_list args;
      va_start (args, fmt);
      vfprintf (OUTPUT, fmt, args);
      va_end (args);
    }
}

static Dwg_Error_Handler error_handler;
static void *error_handler_data;

EXPORT void
dwg_set_error_handler (Dwg_Error_Handler handler, void *userdata)
{
  error_handler = handler;
  error_handler_data = userdata;
}

/* Passes the formatted message to the error_handler, without the trailing
   newlines. */
static void ATTRIBUTE_FORMAT (2, 0)
    call_error_handler (const int is_warning, const char *restrict fmt,
                        va_list args)
{
  char buf[1024];
  char *msg = buf;
  size_t len;
  va_list args2;
  int n;
  va_copy (args2, args);
  n = vsnprintf (buf, sizeof (buf), fmt, args);
  if (n < 0)
    n = 0;
  else if ((size_t)n >= sizeof (buf))
    {
      msg = (char *)malloc ((size_t)n + 1);
      if (msg)
        vsnprintf (msg, (size_t)n + 1, fmt, args2);
      else
        {
          msg = buf;
          n = sizeof (buf) - 1;
        }
    }
  va_end (args2);
  len = (size_t)n;
  while (len && msg[len - 1] == '\n')
    msg[--len] = '\0';
  error_handler (is_warning, msg, error_handler_data);
  if (msg != buf)
    free (msg);
}

void ATTRIBUTE_FORMAT (1, 2) log_error (const char *restrict fmt, ...)
{
  va_list args;
  if (error_handler)
    {
      va_start (args, fmt);
      call_error_handler (0, fmt, args);
      va_end (args);
    }
  else if (loglevel >= DWG_LOGLEVEL_ERROR)
    {
      fputs ("ERROR: ", OUTPUT);
      va_start (args, fmt);
      vfprintf (OUTPUT, fmt, args);
      va_end (args);
      fputc ('\n', OUTPUT);
    }
}

void ATTRIBUTE_FORMAT (1, 2) log_warn (const char *restrict fmt, ...)
{
  va_list args;
  if (error_handler)
    {
      va_start (args, fmt);
      call_error_handler (1, fmt, args);
      va_end (args);
    }
  else if (loglevel >= DWG_LOGLEVEL_ERROR)
    {
      fputs ("Warning: ", OUTPUT);
      va_start (args, fmt);
      vfprintf (OUTPUT, fmt, args);
      va_end (args);
      fputc ('\n', OUTPUT);
    }
}

void
log_text32 (const unsigned int minlevel, const BITCODE_TU wstr)
{
  if (loglevel >= minlevel && wstr)
    {
      char *_u8 = bit_TU_to_utf8 (wstr);
      HANDLER (OUTPUT, "%s", _u8);
      free (_u8);
    }
}

/* The name of a field for the trace: the indices of the enclosing vectors
   and REPEATs instead of the [vcount], [rcount1] and [rcount2] in the name.
   Writes into buf. */
const char *
trace_idx_name (char *restrict buf, const size_t size,
                const char *restrict nam, const long v0, const long r1,
                const long r2, const long r3, const long r4)
{
  size_t n = 0;
  while (*nam && n + 1 < size)
    {
      long idx = 0;
      size_t len = 0;
      if (!strncmp (nam, "[vcount]", 8))
        {
          idx = v0;
          len = 8;
        }
      else if (!strncmp (nam, "[rcount1]", 9))
        {
          idx = r1;
          len = 9;
        }
      else if (!strncmp (nam, "[rcount2]", 9))
        {
          idx = r2;
          len = 9;
        }
      else if (!strncmp (nam, "[rcount3]", 9))
        {
          idx = r3;
          len = 9;
        }
      else if (!strncmp (nam, "[rcount4]", 9))
        {
          idx = r4;
          len = 9;
        }
      if (len)
        {
          const int w = snprintf (buf + n, size - n, "[%ld]", idx);
          if (w < 0)
            break;
          n += (size_t)w < size - n ? (size_t)w : size - n - 1;
          nam += len;
        }
      else
        buf[n++] = *nam++;
    }
  buf[n] = '\0';
  return buf;
}
