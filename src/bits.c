/*****************************************************************************/
/*  LibreDWG - free implementation of the DWG file format                    */
/*                                                                           */
/*  Copyright (C) 2009,2018-2025 Free Software Foundation, Inc.              */
/*                                                                           */
/*  This library is free software, licensed under the terms of the GNU       */
/*  General Public License as published by the Free Software Foundation,     */
/*  either version 3 of the License, or (at your option) any later version.  */
/*  You should have received a copy of the GNU General Public License        */
/*  along with this program.  If not, see <http://www.gnu.org/licenses/>.    */
/*****************************************************************************/

/*
 * bits.c: low level read and write functions
 * written by Felipe Castro
 * modified by Felipe Corrêa da Silva Sances
 * modified by Rodrigo Rodrigues da Silva
 * modified by James Mike Dupont
 * modified by Reini Urban
 */

#include "config.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdint.h>
#include <inttypes.h>
#ifdef HAVE_UNISTD_H
#  include <unistd.h> // ftruncate, fileno
#endif
#include "mman.h"
#include <math.h>
#include <assert.h>
#include <errno.h>
#include <limits.h>
#ifdef HAVE_NATIVE_WCHAR2
#  include <wchar.h>
#endif
// else we roll our own, Latin-1 only.
#ifdef HAVE_ICONV_H
#  include <iconv.h>
#endif

#ifdef DWG_ABORT
static unsigned int errors = 0;
#  ifndef DWG_ABORT_LIMIT
#    define DWG_ABORT_LIMIT 200
#  endif
#endif
#define CHAIN_BLOCK 4096

#define DWG_LOGLEVEL loglevel
#include "logging.h"
#include "bits.h"
#include "common.h"
#include "codepages.h"

/*------------------------------------------------------------------------------
 * Public functions
 */

/* Advance bits (forward or backward)
 */
void
bit_advance_position (Bit_Chain *dat, long advance)
{
  const size_t pos = bit_position (dat);
  const size_t endpos = dat->size * 8;
  long bits = (long)dat->bit + advance;

  if (dat->byte >= MAX_MEM_ALLOC || pos + advance > endpos)
    {
      loglevel = dat->opts & DWG_OPTS_LOGLEVEL;
      LOG_ERROR ("%s buffer overflow at pos %" PRIuSIZE ".%u, size %" PRIuSIZE
                 ", advance by %ld",
                 __FUNCTION__, dat->byte, dat->bit, dat->size, advance);
    }
  else if ((long)(pos + advance) < 0)
    {
      loglevel = dat->opts & DWG_OPTS_LOGLEVEL;
      LOG_ERROR ("buffer underflow at pos %" PRIuSIZE ".%u, size %" PRIuSIZE
                 ", advance by %ld",
                 dat->byte, dat->bit, dat->size, advance);
      dat->byte = 0;
      dat->bit = 0;
      return;
    }
  dat->byte += (bits >> 3);
  dat->bit = bits & 7;
}

/* Absolute get in bits
 */
size_t
bit_position (Bit_Chain *dat)
{
  return (dat->byte * 8) + (dat->bit & 7);
}

/* Absolute set in bits
 */
void
bit_set_position (Bit_Chain *dat, size_t bitpos)
{
  dat->byte = bitpos >> 3;
  dat->bit = bitpos & 7;
  if (dat->byte > dat->size || (dat->byte == dat->size && dat->bit))
    {
      loglevel = dat->opts & DWG_OPTS_LOGLEVEL;
      LOG_ERROR ("%s buffer overflow at %" PRIuSIZE ", have %" PRIuSIZE,
                 __FUNCTION__, dat->byte, dat->size);
    }
}

/* Set the chain so that dat->byte starts at 0 */
void
bit_reset_chain (Bit_Chain *dat)
{
  size_t pos = dat->byte;
  dat->byte = 0;
  if (pos < dat->size) // not already overflowed
    dat->chain += pos;
  if (dat->size > 0)
    dat->size -= pos;
}

#ifdef DWG_ABORT
#  define CHK_OVERFLOW(func, retval)                                          \
    if (dat->byte >= MAX_MEM_ALLOC                                            \
        || (dat->bit ? ((dat->byte * 8) + dat->bit >= dat->size * 8)          \
                     : (dat->byte >= dat->size)))                             \
      {                                                                       \
        static size_t _last_pos = 0;                                          \
        static int _same_pos_count = 0;                                       \
        loglevel = dat->opts & DWG_OPTS_LOGLEVEL;                             \
        LOG_ERROR ("%s buffer overflow at %" PRIuSIZE ".%u >= %" PRIuSIZE,    \
                   func, dat->byte, dat->bit, dat->size);                     \
        if (dat->byte == _last_pos && dat->bit == 0)                          \
          _same_pos_count++;                                                  \
        else                                                                  \
          {                                                                   \
            _last_pos = dat->byte;                                            \
            _same_pos_count = 1;                                              \
          }                                                                   \
        if (++errors > DWG_ABORT_LIMIT || _same_pos_count > 100)              \
          abort ();                                                           \
        return retval;                                                        \
      }
#else
#  define CHK_OVERFLOW(func, retval)                                          \
    if (dat->byte >= MAX_MEM_ALLOC                                            \
        || (dat->bit ? ((dat->byte * 8) + dat->bit >= dat->size * 8)          \
                     : (dat->byte >= dat->size)))                             \
      {                                                                       \
        loglevel = dat->opts & DWG_OPTS_LOGLEVEL;                             \
        LOG_ERROR ("%s buffer overflow at %" PRIuSIZE ".%u >= %" PRIuSIZE,    \
                   func, dat->byte, dat->bit, dat->size);                     \
        return retval;                                                        \
      }
#endif

#define CHK_OVERFLOW_PLUS(plus, func, retval)                                 \
  if (dat->byte >= MAX_MEM_ALLOC                                              \
      || (dat->bit ? (((dat->byte + plus) * 8) + dat->bit > dat->size * 8)    \
                   : (dat->byte + plus > dat->size)))                         \
    {                                                                         \
      loglevel = dat->opts & DWG_OPTS_LOGLEVEL;                               \
      LOG_ERROR ("%s buffer overflow at %" PRIuSIZE ".%u + %ld > %" PRIuSIZE, \
                 func, dat->byte, dat->bit, (long)(plus), dat->size);         \
      return retval;                                                          \
    }

/** Read 1 bit.
 */
BITCODE_B
bit_read_B (Bit_Chain *dat)
{
  unsigned char result;
  unsigned char byte;

  CHK_OVERFLOW (__FUNCTION__, 0)
  byte = dat->chain[dat->byte];
  result = (byte & (0x80 >> dat->bit)) >> (7 - dat->bit);

  bit_advance_position (dat, 1);
  return result;
}

/** Write 1 bit.
 */
void
bit_write_B (Bit_Chain *dat, unsigned char value)
{
  if (dat->byte >= dat->size)
    bit_chain_alloc (dat);
  if (dat->byte >= dat->size)
    return;

  if (value)
    dat->chain[dat->byte] |= 0x80 >> dat->bit;
  else
    dat->chain[dat->byte] &= ~(0x80 >> dat->bit);

  bit_advance_position (dat, 1);
}

/** Read 2 bits.
 */
BITCODE_BB
bit_read_BB (Bit_Chain *dat)
{
  unsigned char result;
  unsigned char byte;

  CHK_OVERFLOW (__FUNCTION__, 0)
  byte = dat->chain[dat->byte];
  if (dat->bit < 7)
    result = (byte & (0xc0 >> dat->bit)) >> (6 - dat->bit);
  else
    {
      result = (byte & 0x01) << 1;
      if (dat->byte < dat->size - 1)
        {
          byte = dat->chain[dat->byte + 1];
          result |= (byte & 0x80) >> 7;
        }
    }

  bit_advance_position (dat, 2);
  return result;
}

void
bit_write_BB (Bit_Chain *dat, unsigned char value)
{
  unsigned char mask;
  unsigned char byte;

  if (dat->byte >= dat->size)
    bit_chain_alloc (dat);
  if (dat->byte >= dat->size)
    return;
  byte = dat->chain[dat->byte];
  if (dat->bit < 7)
    {
      mask = 0xc0 >> dat->bit;
      dat->chain[dat->byte] = (byte & ~mask) | (value << (6 - dat->bit));
    }
  else
    {
      dat->chain[dat->byte] = (byte & 0xfe) | (value >> 1);
      if (dat->byte + 1 >= dat->size)
        bit_chain_alloc (dat);
      if (dat->byte + 1 >= dat->size)
        return;
      byte = dat->chain[dat->byte + 1];
      dat->chain[dat->byte + 1] = (byte & 0x7f) | ((value & 0x01) << 7);
    }

  bit_advance_position (dat, 2);
}

/** Read 4 bits.
 */
BITCODE_4BITS
bit_read_4BITS (Bit_Chain *dat)
{
  // clang-format off
  BITCODE_4BITS b =
         bit_read_B (dat) << 3 |
         bit_read_B (dat) << 2 |
         bit_read_B (dat) << 1 |
         bit_read_B (dat);
  // clang-format on
  return b;
}

/** Write 4 bits.
 */
void
bit_write_4BITS (Bit_Chain *dat, unsigned char value)
{
  bit_write_B (dat, value & 8);
  bit_write_B (dat, value & 4);
  bit_write_B (dat, value & 2);
  bit_write_B (dat, value & 1);
}

/** Read 1 byte (raw char).
 */
BITCODE_RC
bit_read_RC (Bit_Chain *dat)
{
  unsigned char result;
  unsigned char byte;

  CHK_OVERFLOW (__FUNCTION__, 0)
  byte = dat->chain[dat->byte];
  if (dat->bit == 0)
    {
      result = byte;
      dat->byte++;
    }
  else
    {
      CHK_OVERFLOW_PLUS (1, __FUNCTION__, 0)
      result = byte << dat->bit;
      byte = dat->chain[dat->byte + 1];
      result |= byte >> (8 - dat->bit);
      bit_advance_position (dat, 8);
    }

  return ((unsigned char)result);
}

/** Write 1 byte (raw char).
 */
void
bit_write_RC (Bit_Chain *dat, unsigned char value)
{
  unsigned char byte;
  unsigned char remainder;

  if (dat->bit == 0)
    {
      if (dat->byte >= dat->size)
        bit_chain_alloc (dat);
      if (dat->byte >= dat->size)
        return;
      dat->chain[dat->byte] = value;
    }
  else
    {
      if (dat->byte + 1 >= dat->size)
        bit_chain_alloc (dat);
      if (dat->byte >= dat->size)
        return;
      byte = dat->chain[dat->byte];
      remainder = byte & (0xff << (8 - dat->bit));
      dat->chain[dat->byte] = remainder | (value >> dat->bit);
      if (dat->byte + 1 >= dat->size)
        return;
      byte = dat->chain[dat->byte + 1];
      remainder = byte & (0xff >> dat->bit);
      dat->chain[dat->byte + 1] = remainder | (value << (8 - dat->bit));
    }

  bit_advance_position (dat, 8);
}

/** Read 1 raw short (LE).
 */
BITCODE_RS
bit_read_RS (Bit_Chain *dat)
{
  unsigned char byte1, byte2;

  // least significant byte first
  byte1 = bit_read_RC (dat);
  CHK_OVERFLOW (__FUNCTION__, 0)
  byte2 = bit_read_RC (dat);
  return (BITCODE_RS)(((BITCODE_RS)byte2 << 8) | byte1);
}

/** Write 1 raw short (LE).
 */
void
bit_write_RS (Bit_Chain *dat, BITCODE_RS value)
{
  // least significant byte first
  bit_write_RC (dat, value & 0xFF);
  bit_write_RC (dat, value >> 8);
}

/** Read 1 raw short (BE).
 */
BITCODE_RS
bit_read_RS_BE (Bit_Chain *dat)
{
  unsigned char byte1, byte2;

  // most significant byte first
  byte1 = bit_read_RC (dat);
  CHK_OVERFLOW (__FUNCTION__, 0)
  byte2 = bit_read_RC (dat);
  return (BITCODE_RS)(((BITCODE_RS)byte1 << 8) | byte2);
}

/** Write 1 raw short (BE).
 */
void
bit_write_RS_BE (Bit_Chain *dat, BITCODE_RS value)
{
  // most significant byte first
  bit_write_RC (dat, value >> 8);
  bit_write_RC (dat, value & 0xFF);
}

/** Read 1 raw long (4 byte, LE).
 */
BITCODE_RL
bit_read_RL (Bit_Chain *dat)
{
  BITCODE_RS word1, word2;

  // least significant word first
  word1 = bit_read_RS (dat);
  CHK_OVERFLOW (__FUNCTION__, 0)
  word2 = bit_read_RS (dat);
  return ((((uint32_t)word2) << 16) | ((uint32_t)word1));
}

/** Write 1 raw long (4 byte, LE).
 */
void
bit_write_RL (Bit_Chain *dat, BITCODE_RL value)
{
  const uint32_t l = value;
  // least significant word first
  bit_write_RS (dat, l & 0xFFFF);
  bit_write_RS (dat, l >> 16);
}

/** Read 1 raw long (4 byte, BE).
 */
BITCODE_RL
bit_read_RL_BE (Bit_Chain *dat)
{
  BITCODE_RS word1, word2;

  // most significant word first
  word1 = bit_read_RS_BE (dat);
  CHK_OVERFLOW (__FUNCTION__, 0)
  word2 = bit_read_RS_BE (dat);
  return ((((uint32_t)word1) << 16) | ((uint32_t)word2));
}

/** Write 1 raw long (4 byte, BE).
 */
void
bit_write_RL_BE (Bit_Chain *dat, BITCODE_RL value)
{
  // most significant word first
  const uint32_t l = value;
  bit_write_RS_BE (dat, l >> 16);
  bit_write_RS_BE (dat, l & 0xFFFF);
}

/** Read 1 raw 64bit long (8 byte, LE).
 */
BITCODE_RLL
bit_read_RLL (Bit_Chain *dat)
{
  if (!dat->bit &&
#ifdef HAVE_ALIGNED_ACCESS_REQUIRED
      !((intptr_t)&dat->chain[dat->byte] % 8)
#else
      !(dat->byte % 8)
#endif
  )
    {
      BITCODE_RLL v;
      CHK_OVERFLOW_PLUS (8, __FUNCTION__, 0)
      v = le64toh (*(uint64_t *)&dat->chain[dat->byte]);
      dat->byte += 8;
      return v;
    }
  else
    {
      BITCODE_RL word1, word2;
      // least significant word first
      word1 = bit_read_RL (dat);
      CHK_OVERFLOW (__FUNCTION__, 0)
      word2 = bit_read_RL (dat);
      return ((((uint64_t)word2) << 32) | ((uint64_t)word1));
    }
}

/** Read 1 raw 64bit long (8 byte, BE).
 */
BITCODE_RLL
bit_read_RLL_BE (Bit_Chain *dat)
{
  if (!dat->bit &&
#ifdef HAVE_ALIGNED_ACCESS_REQUIRED
      !((intptr_t)&dat->chain[dat->byte] % 8)
#else
      !(dat->byte % 8)
#endif
  )
    {
      BITCODE_RLL v;
      CHK_OVERFLOW_PLUS (8, __FUNCTION__, 0)
      v = be64toh (*(uint64_t *)&dat->chain[dat->byte]);
      dat->byte += 8;
      return v;
    }
  else
    {
      // most significant word first
      BITCODE_RL word1, word2;
      word1 = bit_read_RL_BE (dat);
      CHK_OVERFLOW (__FUNCTION__, 0)
      word2 = bit_read_RL_BE (dat);
      return ((((uint64_t)word1) << 32) | ((uint64_t)word2));
    }
}

/** Write 1 raw 64bit long  (8 byte, LE).
 */
void
bit_write_RLL (Bit_Chain *dat, BITCODE_RLL value)
{
  // least significant word first
  bit_write_RL (dat, value & 0xFFFFFFFF);
  bit_write_RL (dat, value >> 32);
}

/** Write 1 raw 64bit long  (8 byte, BE).
 */
void
bit_write_RLL_BE (Bit_Chain *dat, BITCODE_RLL value)
{
  // most significant byte first
  bit_write_RL_BE (dat, value >> 32);
  bit_write_RL_BE (dat, value & 0xFFFFFFFF);
}

/** Read 1 raw double (8 bytes, IEEE-754).
 */
BITCODE_RD
bit_read_RD (Bit_Chain *dat)
{
  union
  {
    uint64_t u;
    double d;
  } u;
  CHK_OVERFLOW_PLUS (8, __FUNCTION__, bit_nan ())
  if (!dat->bit &&
#ifdef HAVE_ALIGNED_ACCESS_REQUIRED
      !((intptr_t)&dat->chain[dat->byte] % 8)
#else
      !(dat->byte % 8)
#endif
  )
    {
      u.u = le64toh (*(uint64_t *)&dat->chain[dat->byte]);
      dat->byte += 8;
      return u.d;
    }
  else
    {
      u.u = bit_read_RLL (dat);
      return u.d;
    }
}

/** Write 1 raw double (8 bytes, IEEE-754).
 */
void
bit_write_RD (Bit_Chain *dat, double value)
{
  union
  {
    uint64_t u;
    double d;
  } u;
  u.d = value;
  bit_write_RLL (dat, u.u);
}

/** Read 1 bitshort (compacted data).
 */
BITCODE_BS
bit_read_BS (Bit_Chain *dat)
{
  const unsigned char two_bit_code = bit_read_BB (dat);
  if (two_bit_code == 0)
    {
      CHK_OVERFLOW (__FUNCTION__, 0)
      return bit_read_RS (dat);
    }
  else if (two_bit_code == 1)
    return (BITCODE_BS)bit_read_RC (dat) & 0xFF;
  else if (two_bit_code == 2)
    return 0;
  else /* if (two_bit_code == 3) */
    return 256;
}

/** Write 1 bitshort (compacted data).
 */
void
bit_write_BS (Bit_Chain *dat, BITCODE_BS value)
{
  const uint16_t l = value;
  if (l > 256)
    {
      bit_write_BB (dat, 0);
      bit_write_RS (dat, value);
    }
  else if (value == 0)
    bit_write_BB (dat, 2);
  else if (value == 256)
    bit_write_BB (dat, 3);
  else
    {
      bit_write_BB (dat, 1);
      bit_write_RC (dat, value);
    }
}

/** Read 1 bitlong (compacted data).
 */
BITCODE_BL
bit_read_BL (Bit_Chain *dat)
{
  const unsigned char two_bit_code = bit_read_BB (dat);
  if (two_bit_code == 0)
    {
      CHK_OVERFLOW (__FUNCTION__, 0)
      return bit_read_RL (dat);
    }
  else if (two_bit_code == 1)
    return (BITCODE_BL)bit_read_RC (dat) & 0xFF;
  else if (two_bit_code == 2)
    return 0;
  else /* if (two_bit_code == 3) */
    {
      loglevel = dat->opts & DWG_OPTS_LOGLEVEL;
      LOG_ERROR ("bit_read_BL: unexpected 2-bit code: '11'");
      return 256;
    }
}

/** Write 1 bitlong (compacted data).
 */
void
bit_write_BL (Bit_Chain *dat, BITCODE_BL value)
{
  // BITCODE_BL is signed int32_t
  const uint32_t l = value;
  if (l > 255)
    {
      bit_write_BB (dat, 0);
      bit_write_RL (dat, value);
    }
  else if (l == 0)
    bit_write_BB (dat, 2);
  else
    {
      bit_write_BB (dat, 1);
      bit_write_RC (dat, value);
    }
}

/** Write signed bitlong (compacted data).
 */
void
bit_write_BLd (Bit_Chain *dat, BITCODE_BLd value)
{
  const BITCODE_BL l = value;
  if (l > 255)
    {
      bit_write_BB (dat, 0);
      bit_write_RL (dat, (BITCODE_RL)value);
    }
  else if (l == 0)
    bit_write_BB (dat, 2);
  else
    {
      bit_write_BB (dat, 1);
      bit_write_RC (dat, value);
    }
}

/** Read object type 2010+ (BB + 1 or 2 bytes).
 *  par 2.12
 */
BITCODE_BS
bit_read_BOT (Bit_Chain *dat)
{
  unsigned char two_bit_code;

  two_bit_code = bit_read_BB (dat);

  if (two_bit_code == 0)
    {
      CHK_OVERFLOW (__FUNCTION__, 0)
      return bit_read_RC (dat);
    }
  else if (two_bit_code == 1)
    return bit_read_RC (dat) + 0x1f0;
  else
    return bit_read_RS (dat);
}

/** Write object type 2010+ (BB + 1 or 2 bytes).
 */
void
bit_write_BOT (Bit_Chain *dat, BITCODE_BS value)
{
  if (value < 256)
    {
      bit_write_BB (dat, 0);
      bit_write_RC (dat, value);
    }
  else if (value >= 0x1f0 && value <= 0x2ef)
    {
      bit_write_BB (dat, 1);
      bit_write_RC (dat, value - 0x1f0);
    }
  else
    {
      bit_write_BB (dat, 2);
      bit_write_RS (dat, value);
    }
}

/** Read 1 bitlonglong (compacted uint64_t) for REQUIREDVERSIONS, preview_size.
 *  ODA doc bug. ODA say 1-3 bits until the first 0 bit. See 3BLL below.
 *  The first 3 bits indicate the length len (see paragraph 2.1). Then
 *  len bytes follow, which represent the number (the least significant
 *  byte is first).
 */
BITCODE_BLL
bit_read_BLL (Bit_Chain *dat)
{
  unsigned int i, len;
  BITCODE_BLL result = 0ULL;
  len = (bit_read_BB (dat) << 1) | bit_read_B (dat);
  switch (len)
    {
    case 1:
      return bit_read_RC (dat);
    case 2:
      return bit_read_RS (dat);
    // case 3:
    //   return (bit_read_RC (dat) << 16) + bit_read_RS (dat);
    case 4:
      return bit_read_RL (dat);
    default:
      CHK_OVERFLOW_PLUS (len, __FUNCTION__, 0)
      // least significant byte first
      for (i = 0; i < len && i < 8; i++)
        result |= (BITCODE_BLL)bit_read_RC (dat) << (8 * i);
      return result;
    }
}

/** Write 1 bitlonglong (compacted data). max 7 byte by design.
 */
void
bit_write_BLL (Bit_Chain *dat, BITCODE_BLL value)
{
  int i;
  unsigned len = 0;
  // 64bit into how many bytes? max 8 (count leading zeros)
  BITCODE_BLL umax = 0xff00000000000000ULL;
  if (value)
    for (i = 8; i; i--, umax >>= 8)
      {
        if (value & umax)
          {
            len = (unsigned)i;
            break;
          }
      }
  // max len: 7
  bit_write_B (dat, len & 4);
  bit_write_B (dat, len & 2);
  // or just bit_write_BB (dat, len >> 1);
  bit_write_B (dat, len & 1);
  switch (len)
    {
    case 1:
      bit_write_RC (dat, value);
      break;
    case 2:
      bit_write_RS (dat, value);
      break;
    case 4:
      bit_write_RL (dat, value);
      break;
    default:
      for (i = 0; i < (int)len; i++)
        {
          // least significant byte first
          bit_write_RC (dat, value & 0xFF);
          value >>= 8;
        }
    }
}

#if 0
/** Read 1-3 bits. As falsely documented in ODA for BLL, but unused.
 *  Keep reading bits until a zero bit is encountered, => 0,2,6,7.
 *  0: 0, 10: 2, 110: 6, 111: 7. 100 for 4 or 101 for 5 is invalid.
 */
BITCODE_3B
bit_read_3B (Bit_Chain *dat)
{
  BITCODE_3B result = bit_read_B (dat);
  if (result)
    {
      BITCODE_3B next = bit_read_B (dat);
      if (next)
        {
          next = bit_read_B (dat);
          return next ? 7 : 6;
        }
      else
        {
          return 2;
        }
    }
  else
    {
      return 0;
    }
}
/** Write 1-3 bits
 */
void
bit_write_3B (Bit_Chain *dat, unsigned char value)
{
  if (value > 7)
    {
      loglevel = dat->opts & DWG_OPTS_LOGLEVEL;
      LOG_ERROR ("Invalid bit_write_3B value %u > 7", value);
      bit_write_B (dat, 0);
      return;
    }
  bit_write_B (dat, value & 1);
  if (value)
    {
      value >>= 1;
      bit_write_B (dat, value & 1);
      if (value)
        {
          value >>= 1;
          bit_write_B (dat, value & 1);
        }
    }
}
/** Read 1 bitlonglong (compacted uint64_t) as documented (but unused).
 *  The first 1-3 bits indicate the length l (see paragraph 2.1). Then
 *  l bytes follow, which represent the number (the least significant
 *  byte is first).
 */
BITCODE_BLL
bit_read_3BLL (Bit_Chain *dat)
{
  unsigned int i, len;
  BITCODE_BLL result = 0ULL;
  len = bit_read_3B (dat);
  CHK_OVERFLOW (__FUNCTION__, 0)
  switch (len)
    {
    case 1:
      return bit_read_RC (dat);
    case 2:
      return bit_read_RS (dat);
    case 4:
      return bit_read_RL (dat);
    default:
      for (i = 0; i < len; i++)
        {
          // least significant byte first
          result |= bit_read_RC (dat);
          result >>= 8;
        }
      return result;
    }
}

void
bit_write_3BLL (Bit_Chain *dat, BITCODE_BLL value)
{
  // 64bit into how many bytes?
  int i;
  int len = 0;
  BITCODE_BLL umax = 0xf000000000000000ULL;
  for (i = 16; i; i--, umax >>= 8)
    {
      if (value & umax)
        {
          len = i;
          break;
        }
    }
  bit_write_3B (dat, len);
  for (i = 0; i < len; i++)
    {
      // least significant byte first
      bit_write_RC (dat, value & 0xFF);
      value >>= 8;
    }
}
#endif

/** Read 1 bitdouble (compacted data).
 */
BITCODE_BD
bit_read_BD (Bit_Chain *dat)
{
  unsigned char two_bit_code;

  two_bit_code = bit_read_BB (dat);
  if (two_bit_code == 0)
    {
      CHK_OVERFLOW (__FUNCTION__, bit_nan ())
      return bit_read_RD (dat);
    }
  else if (two_bit_code == 1)
    return 1.0;
  else if (two_bit_code == 2)
    return 0.0;
  else /* if (two_bit_code == 3) */
    {
      loglevel = dat->opts & DWG_OPTS_LOGLEVEL;
      LOG_ERROR ("bit_read_BD: unexpected 2-bit code: '11'");
      return bit_nan ();
    }
}

/* Create a Not-A-Number (NaN) without libm dependency.
   For releases this returns 0.0, nan is only used for errors during
   development.
 */
BITCODE_BD
bit_nan (void)
{
#ifdef IS_RELEASE
  return 0.0;
#else
  double result = 0;
  int32_t *res = (int32_t *)&result;
  res[0] = -1;
  res[1] = -1;
  return result;
#endif
}

int
bit_isnan (BITCODE_BD number)
{
  int32_t *res = (int32_t *)&number;
  return (res[0] == -1 && res[1] == -1);
}

/** Write 1 bitdouble (compacted data).
 */
void
bit_write_BD (Bit_Chain *dat, double value)
{
  if (value == 0.0)
    bit_write_BB (dat, 2);
  else if (value == 1.0)
    bit_write_BB (dat, 1);
  else
    {
      bit_write_BB (dat, 0);
      bit_write_RD (dat, value);
    }
}

/** Read 1 modular char (max 5 bytes, signed).
    Read bytes until the high bit of the byte is 0, drop the highest bit and
 pad with 0. If the last byte has 0x40 set, it's negative. Since the result is
 int32_t (4 byte), but there needs to be the high/follow bit set, the stream
 can be max 5 byte long (5*7 = 35 bit) 10000000 10000000 10000000 10000000
 00000100
 =>  0000000  0000000  0000000  0000000  0000100 (5*7 = 35)
 => 00001000 00000000 00000000 00000000          (4*8 = 32)
 */
BITCODE_MC
bit_read_MC (Bit_Chain *dat)
{
  int i, j;
  int negative;
  unsigned char byte[8];
  BITCODE_UMC result;

  negative = 0;
  result = 0;
  for (i = 4, j = 0; i >= 0; i--, j += 7)
    {
      byte[i] = bit_read_RC (dat);
      if (!(byte[i] & 0x80))
        {
          if ((byte[i] & 0x40))
            {
              negative = 1;
              byte[i] &= 0xbf;
            }
          result |= (((BITCODE_UMC)byte[i]) << j);
          if (result > (BITCODE_UMC)INT32_MAX) // GH #1153 negation overflow
            goto err_mc;
          return (negative ? -(BITCODE_MC)result : (BITCODE_MC)result);
        }
      else
        byte[i] &= 0x7f;

      result |= ((BITCODE_UMC)byte[i]) << j;
    }

err_mc:
  loglevel = dat->opts & DWG_OPTS_LOGLEVEL;
  LOG_ERROR (
      "bit_read_MC: error parsing modular char. i=%d, j=%d, result=" FORMAT_UMC
      ",\n"
      " @%" PRIuSIZE ".@%u: [0x%x 0x%x 0x%x 0x%x 0x%x]",
      i, j, result, dat->byte - 5, dat->bit, dat->chain[dat->byte - 5],
      dat->chain[dat->byte - 4], dat->chain[dat->byte - 3],
      dat->chain[dat->byte - 2], dat->chain[dat->byte - 1]);
  return 0; /* error... */
}

/** Write 1 modular char (max 5 bytes, signed).
 */
void
bit_write_MC (Bit_Chain *dat, BITCODE_MC val)
{
  int i, j;
  int negative = 0;
  unsigned char byte[5] = { 0, 0, 0, 0, 0 };
  BITCODE_UMC mask = 0x0000007f;
  BITCODE_UMC value = (BITCODE_UMC)val;

  if (val < 0)
    {
      negative = 1;
      value = (BITCODE_UMC)-val;
    }
  for (i = 4, j = 0; i >= 0; i--, j += 7)
    {
      byte[i] = (unsigned char)((value & mask) >> j);
      byte[i] |= 0x80;
      mask = mask << 7;
    }
  for (i = 0; i < 4; i++)
    if (byte[i] & 0x7f)
      break;

  if (byte[i] & 0x40 && i > 0)
    i--;
  byte[i] &= 0x7f;
  if (negative)
    byte[i] |= 0x40;
  for (j = 4; j >= i; j--)
    bit_write_RC (dat, byte[j]);
}

/** Read unsigned modular char (max 10 bytes).
    Can be quite large if there are many deleted handles.
 */
BITCODE_UMC
bit_read_UMC (Bit_Chain *dat)
{
  unsigned int shift;
  BITCODE_UMC result = 0;

  for (shift = 0; shift < 64; shift += 7)
    {
      const size_t pos = dat->byte;
      const unsigned char byte = bit_read_RC (dat);
      // The tenth byte may only contain bit 63, with no continuation.
      if (dat->byte == pos || (shift == 63 && byte > 1))
        break;
      result |= (BITCODE_UMC)(byte & 0x7f) << shift;
      if (!(byte & 0x80))
        return result;
    }

  loglevel = dat->opts & DWG_OPTS_LOGLEVEL;
  LOG_ERROR ("bit_read_UMC: invalid modular char at %" PRIuSIZE ".%u",
             dat->byte, dat->bit);
  return 0;
}

/** Write unsigned modular char (max 10 bytes).
 */
void
bit_write_UMC (Bit_Chain *dat, BITCODE_UMC val)
{
  while (val > 0x7f)
    {
      bit_write_RC (dat, (unsigned char)((val & 0x7f) | 0x80));
      val >>= 7;
    }
  bit_write_RC (dat, (unsigned char)val);
}

/** Read 1 modular short (max 2 words).
 */
BITCODE_MS
bit_read_MS (Bit_Chain *dat)
{
  int i, j;
  BITCODE_RS word[2] = { 0, 0 };
  BITCODE_MS result;

  result = 0;
  for (i = 1, j = 0; i >= 0; i--, j += 15)
    {
      word[i] = bit_read_RS (dat);
      if (!(word[i] & 0x8000))
        {
          result |= ((BITCODE_MS)word[i] << j);
          return result;
        }
      else
        word[i] &= 0x7fff;
      result |= ((BITCODE_MS)word[i] << j);
    }
  loglevel = dat->opts & DWG_OPTS_LOGLEVEL;
  LOG_ERROR (
      "bit_read_MS: error parsing modular short, i=%d,j=%d,result=" FORMAT_MS,
      i, j, result);
  return 0; /* error... */
}

/** Write 1 modular short (max 2 words).
 */
void
bit_write_MS (Bit_Chain *dat, BITCODE_MS value)
{
  if (value > 0x7fff)
    {
      bit_write_RS (dat, (value & 0x7fff) | 0x8000);
      bit_write_RS (dat, value >> 15);
    }
  else
    bit_write_RS (dat, value);
}

/** Read bit-extrusion.
 */
void
bit_read_BE (Bit_Chain *restrict dat, double *restrict x, double *restrict y,
             double *restrict z)
{
  if (dat->from_version >= R_2000 && bit_read_B (dat))
    {
      *x = 0.0;
      *y = 0.0;
      *z = 1.0;
    }
  else
    {
      *x = bit_read_BD (dat);
      *y = bit_read_BD (dat);
      *z = bit_read_BD (dat);
      // normalize
      if (*x == 0.0 && *y == 0.0)
        *z = (*z <= 0.0) ? -1.0 : 1.0;
    }
}

/** Write bit-extrusion.
 */
void
bit_write_BE (Bit_Chain *dat, double x, double y, double z)
{
  if (dat->version >= R_2000 && x == 0.0 && y == 0.0 && z == 1.0)
    bit_write_B (dat, 1);
  else
    {
      if (dat->version >= R_2000)
        bit_write_B (dat, 0);
      bit_write_BD (dat, x);
      bit_write_BD (dat, y);
      // normalize
      if (x == 0.0 && y == 0.0)
        z = (z <= 0.0) ? -1.0 : 1.0;
      bit_write_BD (dat, z);
    }
}

// TODO ensure length 1, dwg_geom_normalize()
void
normalize_BE (BITCODE_3BD ext)
{
  if (ext.x == 0.0 && ext.y == 0.0)
    ext.z = (ext.z <= 0.0) ? -1.0 : 1.0;
}

/** Read bit-double with default.
 */
BITCODE_DD
bit_read_DD (Bit_Chain *dat, double default_value)
{
  unsigned char two_bit_code;
  uint64_t u;

  two_bit_code = bit_read_BB (dat);
  if (two_bit_code == 0)
    {
      return default_value;
    }
  if (two_bit_code == 3)
    return bit_read_RD (dat);
  /* Work on the numeric value of the IEEE double, so that the result is the
     same on little- and big-endian hosts. byte 0 is the least significant
     one. */
  memcpy (&u, &default_value, 8);
  if (two_bit_code == 2)
    {
      // first 2 bytes (6-7) eq, the rest not: 4,5, then 0-3
      static const int order[6] = { 4, 5, 0, 1, 2, 3 };
      CHK_OVERFLOW_PLUS (6, __FUNCTION__, bit_nan ())
      for (int i = 0; i < 6; i++)
        {
          const int shift = 8 * order[i];
          u = (u & ~(UINT64_C (0xFF) << shift))
              | ((uint64_t)bit_read_RC (dat) << shift);
        }
    }
  else /* if (two_bit_code == 1) */
    {
      // first 4 bytes eq, only the last 4
      CHK_OVERFLOW_PLUS (4, __FUNCTION__, bit_nan ())
      for (int i = 0; i < 4; i++)
        {
          const int shift = 8 * i;
          u = (u & ~(UINT64_C (0xFF) << shift))
              | ((uint64_t)bit_read_RC (dat) << shift);
        }
      CHK_OVERFLOW (__FUNCTION__, bit_nan ())
    }
  memcpy (&default_value, &u, 8);
  return default_value;
}

int
bit_eq_DD (double value, double default_value)
{
  return fabs (value - default_value) < 1e-12;
}

/** Write bit-double with default.
 */
BITCODE_BB
bit_write_DD (Bit_Chain *dat, double value, double default_value)
{
  BITCODE_BB bits = 0;

  if (value == default_value)
    bit_write_BB (dat, 0);
  else
    {
      /* Work on the numeric value of the IEEE double, so that the result is
         the same on little- and big-endian hosts. byte 0 is the least
         significant one. */
      uint64_t uv, ud;
      memcpy (&uv, &value, 8);
      memcpy (&ud, &default_value, 8);
      /* bit_read_DD keeps the HIGH-order bytes of the default_value, so the
         mode selection compares those, the highest first */
      if ((uv >> 48) == (ud >> 48))
        {
          if (((uv >> 32) & 0xFFFF) == ((ud >> 32) & 0xFFFF))
            {
              bits = 1;
              bit_write_BB (dat, 1);
              for (int i = 0; i < 4; i++)
                bit_write_RC (dat, (BITCODE_RC)(uv >> (8 * i)));
            }
          else
            {
              static const int order[6] = { 4, 5, 0, 1, 2, 3 };
              bits = 2;
              bit_write_BB (dat, 2);
              for (int i = 0; i < 6; i++)
                bit_write_RC (dat, (BITCODE_RC)(uv >> (8 * order[i])));
            }
        }
      else
        {
          bits = 3;
          bit_write_BB (dat, 3);
          bit_write_RD (dat, value);
        }
    }
  return bits;
}

/** Read bit-thickness.
 */
BITCODE_BT
bit_read_BT (Bit_Chain *dat)
{
  int mode = 0;

  if (dat->from_version >= R_2000)
    mode = bit_read_B (dat);

  return (mode ? 0.0 : bit_read_BD (dat));
}

/** Write bit-thickness.
 */
void
bit_write_BT (Bit_Chain *dat, double value)
{
  if (dat->version >= R_2000)
    {
      if (value == 0.0)
        bit_write_B (dat, 1);
      else
        {
          bit_write_B (dat, 0);
          bit_write_BD (dat, value);
        }
    }
  else
    bit_write_BD (dat, value);
}

/** Read handle-references. Returns error code: DWG_ERR_INVALIDHANDLE
 *  or 0 on success.
 */
int
bit_read_H (Bit_Chain *restrict dat, Dwg_Handle *restrict handle)
{
  union
  {
    unsigned char c[8];
    uint64_t v;
  } u;
  size_t pos = dat->byte;
  handle->code = bit_read_RC (dat);
  if (pos == dat->byte)
    return DWG_ERR_INVALIDHANDLE;
  handle->is_global = 0;
  handle->value = 0;
  if (dat->from_version < R_13b1)
    {
      handle->size = handle->code;
      if (handle->size > sizeof (u.c))
        {
          loglevel = dat->opts & DWG_OPTS_LOGLEVEL;
          LOG_WARN ("Invalid handle-reference, longer than 8 bytes: " FORMAT_H,
                    ARGS_H (*handle));
          return DWG_ERR_INVALIDHANDLE;
        }
      handle->code = 0;
    }
  else
    {
      handle->size = handle->code & 0xf;
      handle->code = (handle->code >> 4) & 0xf;
    }

  // size must not exceed 8
  if (handle->size > sizeof (u.c) || handle->code > 14)
    {
      loglevel = dat->opts & DWG_OPTS_LOGLEVEL;
      LOG_WARN ("Invalid handle-reference, longer than 8 bytes: " FORMAT_H,
                ARGS_H (*handle));
      return DWG_ERR_INVALIDHANDLE;
    }

  u.v = UINT64_C (0);
  /*
  for (int i = handle->size - 1; i >= 0; i--)
    u.c[i] = bit_read_RC (dat);
  */
  for (int i = 0; i < handle->size; i++)
    u.v = (u.v << 8) | bit_read_RC (dat);
  handle->value = u.v; /* already the numeric value, no swap */
  return 0;
}

/** Write handle-references.
 * TODO
 * separate SoftPtr:   BB 0 + RL
 *          HardPtr:   BB 1 + RL
 *          SoftOwner: BB 2 + RL
 *          HardOwner: BB 3 + RL
 * downconvert relative handles to abs. 4 to r2000
 */
void
bit_write_H (Bit_Chain *restrict dat, Dwg_Handle *restrict handle)
{
  int i;
  union
  {
    unsigned char p[8];
    uint64_t v;
  } val;
  unsigned char size;

  if (!handle)
    {
      bit_write_RC (dat, 0);
      return;
    }
  if (dat->version <= R_13b1)
    {
      bit_write_RC (dat, handle->size);
      bit_H_to_dat (dat, handle);
      return;
    }
  if (handle->value == 0)
    {
      bit_write_RC (dat, handle->code << 4);
      return;
    }

  assert (sizeof (val) <= 8);
  memset (&val, 0, sizeof (val));
  val.v = htole64 (handle->value);
  for (i = 7; i >= 0; i--)
    if (val.p[i])
      break;
  size = handle->code << 4;
  size |= i + 1;
  bit_write_RC (dat, size);

  for (; i >= 0; i--)
    bit_write_RC (dat, val.p[i]);
}

void
bit_H_to_dat (Bit_Chain *restrict dat, Dwg_Handle *restrict handle)
{
  if (handle->size == 1)
    bit_write_RC (dat, handle->value);
  else if (handle->size == 2)
    bit_write_RS_BE (dat, handle->value);
  else if (handle->size == 4)
    bit_write_RL_BE (dat, handle->value);
  else if (handle->size == 8)
    bit_write_RLL_BE (dat, handle->value);
  else if (handle->size < 8)
    {
      for (int i = handle->size - 1; i >= 0; i--)
        bit_write_RC (dat, (BITCODE_RC)(handle->value >> (8 * i)));
    }
  else
    {
      LOG_ERROR ("Invalid handle size %u with " FORMAT_HV, handle->size,
                 handle->value);
      bit_write_RL_BE (dat, handle->value);
    }
  return;
}

/** Only read old 16bit CRC-numbers, without checking, only in order
 *  to go to the next byte, while skipping non-aligned bits.
 */
uint16_t
bit_read_CRC (Bit_Chain *dat)
{
  uint16_t result;
  loglevel = dat->opts & DWG_OPTS_LOGLEVEL;

  if (dat->bit > 0)
    {
      dat->byte++;
      dat->bit = 0;
    }
  result = bit_read_RS (dat);
  LOG_TRACE ("read CRC at %" PRIuSIZE ": %04X\n", dat->byte, result);

  return result;
}

/** Read and check old 16bit CRC.
 */
int
bit_check_CRC (Bit_Chain *dat, size_t start_address, uint16_t seed)
{
  uint16_t calculated;
  uint16_t read;
  size_t size;
  loglevel = dat->opts & DWG_OPTS_LOGLEVEL;

  if (dat->bit > 0)
    {
      dat->byte++;
      dat->bit = 0;
    }

  if (start_address > dat->byte || dat->byte >= dat->size)
    {
      loglevel = dat->opts & DWG_OPTS_LOGLEVEL;
      LOG_ERROR ("%s buffer overflow at pos %" PRIuSIZE "-%" PRIuSIZE
                 ", size %" PRIuSIZE,
                 __FUNCTION__, start_address, dat->byte, dat->size);
      return 0;
    }
  assert (dat->byte >= start_address);
  size = dat->byte - start_address;
  calculated = bit_calc_CRC (seed, &dat->chain[start_address], size);
  read = bit_read_RS (dat);
  LOG_TRACE ("crc: %04X [RSx]\n", read);
  if (calculated == read)
    {
      if (DWG_LOGLEVEL >= DWG_LOGLEVEL_HANDLE)
        {
          LOG_HANDLE (" check_CRC %" PRIuSIZE "-%" PRIuSIZE " = %" PRIuSIZE
                      ": %04X == %04X\n",
                      start_address, dat->byte - 2, size, calculated, read);
        }
      else
        {
          LOG_TRACE (" check_CRC %" PRIuSIZE ": %04X == %04X\n", size,
                     calculated, read);
        }
      return 1;
    }
  else
    {
      LOG_WARN ("check_CRC mismatch %" PRIuSIZE "-%" PRIuSIZE " = %" PRIuSIZE
                ": %04X <=> %04X\n",
                start_address, dat->byte - 2, size, calculated, read);
      return 0;
    }
}

/** Create and write old 16bit CRC.
 */
uint16_t
bit_write_CRC (Bit_Chain *dat, size_t start_address, uint16_t seed)
{
  uint16_t crc;
  size_t size;
  loglevel = dat->opts & DWG_OPTS_LOGLEVEL;

  while (dat->bit > 0)
    bit_write_B (dat, 0);

  if (start_address > dat->byte || (dat->byte + 2) >= dat->size)
    bit_chain_alloc (dat);
  if (start_address > dat->byte || dat->byte >= dat->size)
    {
      loglevel = dat->opts & DWG_OPTS_LOGLEVEL;
      LOG_ERROR ("%s buffer overflow at pos %" PRIuSIZE "-%" PRIuSIZE
                 ", size %" PRIuSIZE,
                 __FUNCTION__, start_address, dat->byte, dat->size);
      return 0;
    }
  assert (dat->byte >= start_address);
  size = dat->byte - start_address;
  crc = bit_calc_CRC (seed, &dat->chain[start_address], size);

  LOG_TRACE ("write CRC %04X [RSx] from %" PRIuSIZE "-%" PRIuSIZE
             " = %" PRIuSIZE "\n",
             crc, start_address, dat->byte, size);
  bit_write_RS (dat, crc);
  return crc;
}

uint16_t
bit_write_CRC_BE (Bit_Chain *dat, size_t start_address, uint16_t seed)
{
  uint16_t crc;
  size_t size;

  while (dat->bit > 0)
    bit_write_B (dat, 0);

  if (start_address > dat->byte || (dat->byte + 2) >= dat->size)
    bit_chain_alloc (dat);
  if (start_address > dat->byte || dat->byte >= dat->size)
    {
      loglevel = dat->opts & DWG_OPTS_LOGLEVEL;
      LOG_ERROR ("%s buffer overflow at pos %" PRIuSIZE "-%" PRIuSIZE
                 ", size %" PRIuSIZE,
                 __FUNCTION__, start_address, dat->byte, dat->size);
      return 0;
    }
  assert (dat->byte >= start_address);
  size = dat->byte - start_address;
  crc = bit_calc_CRC (seed, &dat->chain[start_address], size);

  loglevel = dat->opts & DWG_OPTS_LOGLEVEL;
  LOG_TRACE ("write CRC %04X [RSx_BE] from %" PRIuSIZE "-%" PRIuSIZE
             " = %" PRIuSIZE "\n",
             crc, start_address, dat->byte, size);
  bit_write_RS_BE (dat, crc);
  return crc;
}

int
bit_read_fixed (Bit_Chain *restrict dat, BITCODE_RC *restrict dest,
                size_t length)
{
  if (dat->byte >= MAX_MEM_ALLOC || length >= MAX_MEM_ALLOC
      || (dat->bit ? (((dat->byte + length) * 8) + dat->bit > dat->size * 8)
                   : (dat->byte + length > dat->size)))
    {
      loglevel = dat->opts & DWG_OPTS_LOGLEVEL;
      LOG_ERROR ("%s buffer overflow at pos %" PRIuSIZE " > size %" PRIuSIZE,
                 __FUNCTION__, dat->byte + length, dat->size);
      if (dat->byte < dat->size && length < dat->size - dat->byte)
        memset (dest, 0, length);
      else if (length)
        memset (dest, 0, length < 2 ? length : 2);
      return 1;
    }
  if (dat->bit == 0)
    {
      assert (dat->byte + length <= dat->size);
      memcpy (dest, &dat->chain[dat->byte], length);
      dat->byte += length;
    }
  else
    {
      for (size_t i = 0; i < length; i++)
        dest[i] = bit_read_RC (dat);
    }
  return 0;
}

/** Read fixed text with zero-termination.
 *  After usage, the allocated memory must be properly freed.
 *  preR11
 */
ATTRIBUTE_MALLOC
BITCODE_TF
bit_read_TF (Bit_Chain *restrict dat, size_t length)
{
  BITCODE_RC *chain;
  if (length >= INT32_MAX)
    {
      loglevel = dat->opts & DWG_OPTS_LOGLEVEL;
      LOG_ERROR ("%s buffer overflow at %" PRIuSIZE ".%u + %ld > %" PRIuSIZE,
                 __FUNCTION__, dat->byte, dat->bit, (long)length, dat->size);
      return NULL;
    }
  CHK_OVERFLOW_PLUS (length, __FUNCTION__, NULL)
  chain = (BITCODE_RC *)malloc (length + 1);
  if (!chain)
    {
      loglevel = dat->opts & DWG_OPTS_LOGLEVEL;
      LOG_ERROR ("Out of memory");
      return NULL;
    }
  if (bit_read_fixed (dat, chain, length))
    {
      free (chain);
      return NULL;
    }
  chain[length] = '\0';

  return (BITCODE_TF)chain;
}

/** Read fixed text with zero-termination.
 *  After usage, the allocated memory must be properly freed.
 *  preR11
 */
ATTRIBUTE_MALLOC
BITCODE_TF
bit_read_bits (Bit_Chain *dat, size_t bits)
{
  unsigned bytes = (bits / 8) & UINT_MAX;
  int rest = bits % 8;
  BITCODE_RC *restrict chain;
  CHK_OVERFLOW_PLUS (bytes, __FUNCTION__, NULL)
  chain = (BITCODE_RC *)calloc (bytes + (rest ? 2 : 1), 1);
  if (!chain)
    {
      loglevel = dat->opts & DWG_OPTS_LOGLEVEL;
      LOG_ERROR ("Out of memory");
      return NULL;
    }

  if (bit_read_fixed (dat, chain, bytes))
    {
      free (chain);
      return NULL;
    }
  chain[bytes] = '\0';
  if (rest)
    {
      // protect against the last bit_advance error
      dat->size++;
      chain[bytes + 1] = '\0';
      for (int i = 0; i < rest; i++)
        {
          BITCODE_RC last = bit_read_B (dat);
          chain[bytes] |= last << i;
        }
      dat->size--;
      // we are now in overflow state
    }
  return (BITCODE_TF)chain;
}

/** Write fixed-length text.
 */
void
bit_write_TF (Bit_Chain *restrict dat, BITCODE_TF restrict chain,
              size_t length)
{
  if (!chain || (uintptr_t)chain < 4096)
    {
      loglevel = dat->opts & DWG_OPTS_LOGLEVEL;
      if (length > 0)
        LOG_ERROR ("Empty TF with length %" PRIuSIZE, length);
      if (length <= 128) // either chain or length is wrong
        {
          for (size_t i = 0; i < length; i++)
            bit_write_RC (dat, 0);
        }
      return;
    }
  if (dat->byte + length > dat->size)
    bit_chain_alloc_size (dat, (dat->byte + length) - dat->size);
  if (dat->byte + length > dat->size)
    return;
  if (dat->bit == 0)
    {
      memcpy (&dat->chain[dat->byte], chain, length);
      dat->byte += length;
    }
  else
    {
      for (size_t i = 0; i < length; i++)
        bit_write_RC (dat, (BITCODE_RC)chain[i]);
    }
}

/** Write fixed-length text from variable length string
    (possibly downgraded from shorter string).
 */
void
bit_write_TFv (Bit_Chain *restrict dat, BITCODE_TF restrict chain,
               size_t length)
{
  size_t len;
  if (!chain)
    {
      loglevel = dat->opts & DWG_OPTS_LOGLEVEL;
      if (length > 0)
        LOG_ERROR ("Empty TF with length %" PRIuSIZE, length);
      if (length <= 128) // either chain or length is wrong
        {
          for (size_t i = 0; i < length; i++)
            bit_write_RC (dat, 0);
        }
      return;
    }
  if (dat->byte + length > dat->size)
    bit_chain_alloc_size (dat, (dat->byte + length) - dat->size);
  if (dat->byte + length > dat->size)
    return;
  len = strlen ((char *)chain);
  if (dat->bit == 0)
    {
      if (len >= length) // long enough
        memcpy (&dat->chain[dat->byte], chain, length);
      else // shorter
        memcpy (&dat->chain[dat->byte], chain, len);
      // no need to memclean, calloc'ed
      dat->byte += length;
    }
  else
    {
      for (size_t i = 0; i < length; i++)
        {
          if (i < len)
            bit_write_RC (dat, (BITCODE_RC)chain[i]);
          else
            bit_write_RC (dat, 0);
        }
    }
}

/** Read simple text as plain C string, with the length as BS. After usage,
    the allocated memory must be properly freed.
 */
ATTRIBUTE_MALLOC
char *
bit_read_TV_cstr (Bit_Chain *restrict dat)
{
  unsigned int i;
  unsigned int length;
  unsigned char *chain;

  if (dat->from_version < R_13b1)
    {
      CHK_OVERFLOW_PLUS (2, __FUNCTION__, NULL)
      length = bit_read_RS (dat);
    }
  else
    {
      CHK_OVERFLOW_PLUS (1, __FUNCTION__, NULL)
      length = bit_read_BS (dat);
    }
  CHK_OVERFLOW_PLUS (length, __FUNCTION__, NULL)
  if (!loglevel)
    loglevel = dat->opts & DWG_OPTS_LOGLEVEL;
  chain = (unsigned char *)malloc (length + 1);
  if (!chain)
    {
      LOG_ERROR ("Out of memory");
      return NULL;
    }
  for (i = 0; i < length; i++)
    chain[i] = bit_read_RC (dat);
  if (DWG_LOGLEVEL >= DWG_LOGLEVEL_HANDLE)
    {
      // check if the string is already zero-terminated or not.
      // only observed >=r2004 as writer app
      if (length > 0 && dat->from_version > R_2000
          && chain[length - 1] != '\0')
        {
          LOG_HANDLE ("TV-not-ZERO %u\n ", length);
        }
      // and preR2000 the final \0 is not included in the length (ie == strlen)
      else if (length > 0 && dat->from_version < R_2000
               && chain[length - 1] == '\0')
        {
          LOG_HANDLE ("TV-ZERO %u\n", length);
        }
    }
  // normally not needed, as the DWG since r2004 itself contains the ending \0
  // as last char
  chain[i] = '\0';
  return (char *)chain;
}

/** Allocates an empty string for len chars in the given encoding.
    Free it with a simple free().
 */
ATTRIBUTE_MALLOC
BITCODE_T
bit_new_T (const size_t len, const BITCODE_RS codepage)
{
  const unsigned width = codepage == CP_UTF16 ? 2 : 1;
  BITCODE_T s;
  if (len >= INT32_MAX)
    return NULL;
  s = (BITCODE_T)calloc (1, sizeof (Dwg_String) + ((len + 1) * width));
  if (!s)
    {
      loglevel |= 1;
      LOG_ERROR ("Out of memory");
      return NULL;
    }
  s->len = (BITCODE_RL)len;
  s->codepage = codepage;
  s->width = (BITCODE_RC)width;
  return s;
}

static char *bit_is_U_expand (const char *p);
static char *bit_is_M_expand (const char *p);
static void bit_write_TU_len (Bit_Chain *restrict dat,
                              const BITCODE_TU restrict chain, size_t length);
static void bit_write_TU16_len (Bit_Chain *restrict dat,
                                const BITCODE_TU restrict chain,
                                size_t length);

/** Scans the text once: makes the len exact (up to the first zero, a DWG
    string includes the final \0 since r2004), and sets the content flags:
    non-ASCII chars, and \U+XXXX or \M+nXXXX sequences. So that nothing
    needs to measure or rescan the text again.
    Called at init. Call it again, or reset s->flags to 0, after changing
    the text in-place. */
void
bit_T_scan (BITCODE_T restrict s)
{
  BITCODE_RC flags = DWG_STR_SCANNED;
  BITCODE_RL len = 0;
  if (s->width == 2)
    {
      const BITCODE_TU ws = (BITCODE_TU)s->str;
      for (; len < s->len && ws[len]; len++)
        {
          if (ws[len] > 0x7f)
            flags |= DWG_STR_HIGH;
        }
    }
  else
    {
      const unsigned char *str = (const unsigned char *)s->str;
      bool has_backslash = false;
      for (; len < s->len && str[len]; len++)
        {
          if (str[len] > 0x7f)
            flags |= DWG_STR_HIGH;
          else if (str[len] == '\\')
            has_backslash = true;
        }
      if (has_backslash)
        {
          if (bit_is_U_expand (s->str))
            flags |= DWG_STR_UEXP;
          if (bit_is_M_expand (s->str))
            flags |= DWG_STR_MEXP;
        }
    }
  s->len = len;
  s->flags = flags;
}

/* The content flags, scanned lazily if not yet done at init */
static inline BITCODE_RC
bit_T_flags (const BITCODE_T restrict s)
{
  if (!(s->flags & DWG_STR_SCANNED))
    bit_T_scan ((BITCODE_T)s);
  return s->flags;
}

/* The exact len, scanned lazily if not yet done at init */
static inline BITCODE_RL
bit_T_len (const BITCODE_T restrict s)
{
  if (!(s->flags & DWG_STR_SCANNED))
    bit_T_scan ((BITCODE_T)s);
  return s->len;
}

#define bit_T_strip_zero(s) bit_T_scan (s)

/** Read single-byte text in the DWG codepage, with the length as BS.
 */
ATTRIBUTE_MALLOC
BITCODE_TV
bit_read_TV (Bit_Chain *restrict dat)
{
  unsigned int i;
  unsigned int length;
  BITCODE_TV s;

  if (dat->from_version < R_13b1)
    {
      CHK_OVERFLOW_PLUS (2, __FUNCTION__, NULL)
      length = bit_read_RS (dat);
    }
  else
    {
      CHK_OVERFLOW_PLUS (1, __FUNCTION__, NULL)
      length = bit_read_BS (dat);
    }
  CHK_OVERFLOW_PLUS (length, __FUNCTION__, NULL)
  s = bit_new_T (length, dat->codepage);
  if (!s)
    return NULL;
  for (i = 0; i < length; i++)
    s->str[i] = (char)bit_read_RC (dat);
  bit_T_strip_zero (s);
  return s;
}

/** Read wide text, with the length as BS.
 */
ATTRIBUTE_MALLOC
BITCODE_T
bit_read_T_TU (Bit_Chain *restrict dat)
{
  unsigned int i;
  unsigned int length;
  BITCODE_T s;
  BITCODE_TU ws;

  CHK_OVERFLOW_PLUS (1, __FUNCTION__, NULL)
  length = bit_read_BS (dat);
  CHK_OVERFLOW_PLUS (length * 2, __FUNCTION__, NULL)
  s = bit_new_T (length, CP_UTF16);
  if (!s)
    return NULL;
  ws = (BITCODE_TU)s->str;
  for (i = 0; i < length; i++)
    ws[i] = bit_read_RS (dat);
  bit_T_strip_zero (s);
  return s;
}

/** String16: Read wide text, with the length as RS.
 */
ATTRIBUTE_MALLOC
BITCODE_T
bit_read_T_TU16 (Bit_Chain *restrict dat)
{
  BITCODE_RS i, length;
  BITCODE_T s;
  BITCODE_TU ws;

  CHK_OVERFLOW_PLUS (2, __FUNCTION__, NULL)
  length = bit_read_RS (dat);
  CHK_OVERFLOW_PLUS (length * 2, __FUNCTION__, NULL)
  s = bit_new_T (length, CP_UTF16);
  if (!s)
    return NULL;
  ws = (BITCODE_TU)s->str;
  for (i = 0; i < length; i++)
    ws[i] = bit_read_RS (dat);
  bit_T_strip_zero (s);
  return s;
}

// Usage: hex(c >> 4), hex(c & 0xf)
static int
heX (unsigned char c)
{
  c &= 0xf; // 0-15
  return c >= 10 ? 'A' + c - 10 : '0' + c;
}

/* Converts TU to ASCII with embedded \U+XXXX.
   Max len widechars.
   No codepage support yet, only cp 30.
 */
ATTRIBUTE_MALLOC
char *
bit_embed_TU_size (BITCODE_TU restrict wstr, const int len)
{
  char *str;
  int read, write, size;
  uint16_t c = 0;

  if (!wstr)
    return NULL;
  size = len + 1;
  str = (char *)malloc (size);
  if (!str)
    return NULL;
  read = write = 0;
  while (read < len)
    {
#ifdef HAVE_ALIGNED_ACCESS_REQUIRED
      // for strict alignment CPU's like sparc only. also for UBSAN.
      if ((uintptr_t)wstr % SIZEOF_SIZE_T)
        {
          unsigned char *b = (unsigned char *)wstr;
          c = TU_to_int (b);
          wstr++;
        }
      else
#endif
        c = *wstr++;
      read++;
      if (c < 256)
        {
          if (write + 1 >= size) // TODO should not happen
            {
              char *tmp;
              size += 2;
              tmp = (char *)realloc (str, size);
              if (!tmp)
                {
                  free (str);
                  return NULL;
                }
              else
                str = tmp;
            }
          str[write++] = c & 0xFF;
        }
      else
        {
          if (write + 7 > size)
            {
              char *tmp;
              size += 8;
              tmp = (char *)realloc (str, size);
              if (!tmp)
                {
                  free (str);
                  return NULL;
                }
              else
                str = tmp;
            }
          str[write++] = '\\';
          str[write++] = 'U';
          str[write++] = '+';
          str[write++] = heX (c >> 12);
          str[write++] = heX (c >> 8);
          str[write++] = heX (c >> 4);
          str[write++] = heX (c);
        }
    }
  str[write] = '\0';
  return str;
}

#if !(defined(HAVE_NATIVE_WCHAR2) && defined(HAVE_WCSNLEN))

/* len of wide string (unix-only) */
size_t
bit_wcs2nlen (const BITCODE_TU restrict wstr, const size_t maxlen)
{
  size_t len;

  if (!wstr)
    return 0;
  len = 0;
#  ifdef HAVE_ALIGNED_ACCESS_REQUIRED
  // for strict alignment CPU's like sparc only. also for UBSAN.
  if ((uintptr_t)wstr % SIZEOF_SIZE_T)
    {
      unsigned char *b = (unsigned char *)wstr;
      uint16_t c = TU_to_int (b);
      while (c)
        {
          len++;
          if (len >= maxlen)
            return 0;
          b += 2;
          c = TU_to_int (b);
        }
      return len;
    }
  else
#  endif
    {
      BITCODE_TU c = wstr;
      while (*c)
        {
          len++;
          if (len >= maxlen)
            return 0;
          c++;
        }
      return len;
    }
}

#endif
#ifndef HAVE_NATIVE_WCHAR2

/* len of wide string (unix-only) */
size_t
bit_wcs2len (const BITCODE_TU restrict wstr)
{
  size_t len;

  if (!wstr)
    return 0;
  len = 0;
#  ifdef HAVE_ALIGNED_ACCESS_REQUIRED
  // for strict alignment CPU's like sparc only. also for UBSAN.
  if ((uintptr_t)wstr % SIZEOF_SIZE_T)
    {
      unsigned char *b = (unsigned char *)wstr;
      uint16_t c = TU_to_int (b);
      while (c)
        {
          len++;
          b += 2;
          c = TU_to_int (b);
        }
      // fprintf (stderr, "* %s: %" PRIuSIZE "\n", __FUNCTION__, len);
      return len;
    }
  else
#  endif
    {
      BITCODE_TU c = wstr;
      while (*c++)
        {
          len++;
        }
      // fprintf (stderr, "* %s: %" PRIuSIZE "\n", __FUNCTION__, len);
      return len;
    }
}

/* copy wide string (unix-only) */
BITCODE_TU
bit_wcs2cpy (BITCODE_TU restrict dest, const BITCODE_TU restrict src)
{
  BITCODE_TU d;

  if (!dest)
    return src;
  d = (BITCODE_TU)dest;
#  ifdef HAVE_ALIGNED_ACCESS_REQUIRED
  // for strict alignment CPU's like sparc only. also for UBSAN.
  if ((uintptr_t)src % SIZEOF_SIZE_T)
    {
      unsigned char *b = (unsigned char *)src;
      *d = TU_to_int (b);
      while (*d)
        {
          b += 2;
          *d = TU_to_int (b);
        }
      return dest;
    }
  else
#  endif
    {
      BITCODE_TU s = (BITCODE_TU)src;
      while ((*d++ = *s++))
        ;
      return dest;
    }
}

/* wcsdup wide string (unix-only) */
BITCODE_TU
bit_wcs2dup (const BITCODE_TU restrict src)
{
  BITCODE_TU d;
  size_t len, blen;
  if (!src)
    return NULL;
  len = bit_wcs2len (src);
  blen = (len + 1) * 2; // include the zero
  d = (BITCODE_TU)malloc (blen);
  if (d)
    memcpy (d, src, blen);
  return d;
}

#  if 0
/* compare wide string (unix-only). returns 0 if the same or 1 if not */
// untested, unused
int
bit_wcs2cmp (BITCODE_TU restrict dest, const BITCODE_TU restrict src)
{
  BITCODE_TU d;

  if (!dest)
    return -1;
  d = (BITCODE_TU)dest;
#    ifdef HAVE_ALIGNED_ACCESS_REQUIRED
  // for strict alignment CPU's like sparc only. also for UBSAN.
  if ((uintptr_t)src % SIZEOF_SIZE_T)
    {
      unsigned char *s = (unsigned char *)src;
      uint16_t s1 = TU_to_int(s);
      while (*d++ == s1)
        {
          s += 2;
          s1 = TU_to_int(s);
        }
      return (*d || *s1) ? 1 : 0;
    }
  else
#    endif
  {
    BITCODE_TU s = (BITCODE_TU)src;
    while ((*d++ == *s++))
      ;
    return (*d || *s) ? 1 : 0;
  }
}
#  endif

#endif /* HAVE_NATIVE_WCHAR2 */

#ifndef HAVE_STRNLEN
/* bounds-checked len of string */
size_t
bit_strnlen (const char *restrict str, const size_t maxlen)
{
  size_t len;
  char *c = (char *restrict)str;

  if (!str)
    return 0;
  len = 0;
  while (*c)
    {
      len++;
      if (len >= maxlen)
        return 0;
      c++;
    }
  return len;
}
#endif

/* converts TU to ASCII with embedded \U+XXXX */
char *
bit_embed_TU (BITCODE_TU restrict wstr)
{
  BITCODE_TU tmp = wstr;
  int len = 0;

  if (!wstr)
    return NULL;
  while (*tmp++)
    len++;
  return bit_embed_TU_size (wstr, len);
}

/* Write single-byte text of a known length.
   Starting with r2004 as writer (not target version) acad always
   writes a terminating zero, and includes it in the length. With zero,
   a non-empty r13+ string is written so. The pre-r13 RS length has no
   zero. */
static void
bit_write_TV_len (Bit_Chain *restrict dat, const char *restrict chain,
                  size_t length, const bool zero)
{
  size_t i;
  if (length > UINT16_MAX - 1)
    {
      // silently truncate overlong strings for now
      loglevel = dat->opts & DWG_OPTS_LOGLEVEL;
      LOG_WARN ("Overlong string truncated (len=%" PRIuSIZE ")", length);
      length = UINT16_MAX - 1;
    }
  // the length format follows the target version, not the source
  if (dat->version < R_13b1)
    bit_write_RS (dat, (BITCODE_RS)length);
  // with the trailing NUL in the length, else the length is the strlen
  else if (zero && length)
    bit_write_BS (dat, (BITCODE_BS)(length + 1)); // TV-ZERO
  else
    bit_write_BS (dat, (BITCODE_BS)length);
  for (i = 0; i < length; i++)
    bit_write_RC (dat, (unsigned char)chain[i]);
  if (dat->version >= R_13b1 && zero && length)
    bit_write_RC (dat, 0);
}

/** Write a plain ASCIIZ C string.
 */
void
bit_write_TV_cstr (Bit_Chain *restrict dat, const char *restrict chain)
{
  bit_write_TV_len (dat, chain, chain ? strlen (chain) : 0,
                    dat->version >= R_2004);
}

/** Write single-byte text in the DWG codepage. Converts to it if needed.
    A non-empty text gets a terminating zero, counted in its length, when
    written as r2004 or later, or when it comes from an r2007+ DWG: AutoCAD
    also writes the zero when it saves such a drawing as r2000 or older.
 */
void
bit_write_TV (Bit_Chain *restrict dat, const BITCODE_TV restrict s)
{
  const bool zero
      = dat->version >= R_2004
        || (dat->from_version >= R_2007 && !(dat->opts & DWG_OPTS_IN));
  char *tv = bit_T_to_TV (s, dat->codepage);
  if (s && tv == s->str)
    bit_write_TV_len (dat, tv, s->len, zero);
  else
    {
      bit_write_TV_len (dat, tv, tv ? strlen (tv) : 0, zero);
      free (tv);
    }
}

static int
ishex (int c)
{
  return ((c >= '0' && c <= '9') || (c >= 'a' && c <= 'f')
          || (c >= 'A' && c <= 'F'));
}

/** Write wide text, with the length as BS. Converts to it if needed.
 */
void
bit_write_T_TU (Bit_Chain *restrict dat, const BITCODE_T restrict s)
{
  if (!s)
    bit_write_BS (dat, 0);
  else if (s->width == 2)
    bit_write_TU_len (dat, (BITCODE_TU)s->str, bit_T_len (s));
  else
    {
      // upconverted texts are written with the final zero
      BITCODE_TU ws = bit_T_to_TU (s);
      size_t i, length = ws ? bit_wcs2len (ws) + 1 : 0;
      if (length > UINT16_MAX)
        {
          loglevel = dat->opts & DWG_OPTS_LOGLEVEL;
          LOG_WARN ("Overlong string truncated (len=%" PRIuSIZE ")", length);
          length = UINT16_MAX;
          ws[UINT16_MAX - 1] = 0;
        }
      bit_write_BS (dat, (BITCODE_BS)length);
      for (i = 0; i < length; i++)
        bit_write_RS (dat, ws[i]);
      free (ws);
    }
}

/** String16: Write wide text, with the length as RS. Converts to it if
    needed.
 */
void
bit_write_T_TU16 (Bit_Chain *restrict dat, const BITCODE_T restrict s)
{
  if (!s)
    bit_write_RS (dat, 0);
  else if (s->width == 2)
    bit_write_TU16_len (dat, (BITCODE_TU)s->str, bit_T_len (s));
  else
    {
      BITCODE_TU ws = bit_T_to_TU (s);
      bit_write_TU16 (dat, ws);
      free (ws);
    }
}

/** Write version dependent text. TV until r2004, TU since r2007.
    Converts the string to the target encoding if needed.
 */
void
bit_write_T (Bit_Chain *restrict dat, const BITCODE_T restrict s)
{
  if (dat->version >= R_2007)
    bit_write_T_TU (dat, s);
  else
    bit_write_TV (dat, s);
}

/** Read UCS-2 unicode text. no supplementary planes
 *  See also bfr_read_string()
 */
ATTRIBUTE_MALLOC
BITCODE_TU
bit_read_TU (Bit_Chain *restrict dat)
{
  unsigned int i;
  unsigned int length;
  BITCODE_TU ws;

  CHK_OVERFLOW_PLUS (1, __FUNCTION__, NULL)
  length = bit_read_BS (dat);
  CHK_OVERFLOW_PLUS (length * 2, __FUNCTION__, NULL)
  ws = (BITCODE_TU)malloc ((length + 1) * 2);
  if (!ws)
    {
      loglevel = dat->opts & DWG_OPTS_LOGLEVEL;
      LOG_ERROR ("Out of memory");
      return NULL;
    }
  for (i = 0; i < length; i++)
    ws[i] = bit_read_RS (dat);
  // normally not needed, as the DWG itself contains the ending 0 as last char
  // but we enforce writing it.
  ws[length] = 0;
  return ws;
}

ATTRIBUTE_MALLOC
BITCODE_TU
bit_read_TU_size (Bit_Chain *restrict dat, unsigned int len)
{
  unsigned int i;
  BITCODE_TU chain;

  // size_t: len * 2 must not wrap for len >= 2^31
  CHK_OVERFLOW_PLUS ((size_t)len * 2, __FUNCTION__, NULL)
  chain = (BITCODE_TU)malloc (((size_t)len + 1) * 2);
  if (!chain)
    {
      loglevel = dat->opts & DWG_OPTS_LOGLEVEL;
      LOG_ERROR ("Out of memory");
      return NULL;
    }
  for (i = 0; i < len; i++)
    chain[i] = bit_read_RS (dat);
  // normally not needed, as the DWG itself contains the ending 0 as last char
  // but we enforce writing it.
  chain[len] = 0;
  return chain;
}

ATTRIBUTE_MALLOC
BITCODE_TU
bit_read_TU_len (Bit_Chain *restrict dat, unsigned int *lenp)
{
  unsigned int i;
  unsigned int length;
  BITCODE_TU chain;

  CHK_OVERFLOW_PLUS (1, __FUNCTION__, NULL)
  length = bit_read_BS (dat);
  CHK_OVERFLOW_PLUS (length * 2, __FUNCTION__, NULL)
  chain = (BITCODE_TU)malloc ((length + 1) * 2);
  if (!chain)
    {
      loglevel = dat->opts & DWG_OPTS_LOGLEVEL;
      LOG_ERROR ("Out of memory");
      return NULL;
    }
  for (i = 0; i < length; i++)
    chain[i] = bit_read_RS (dat);
  // normally not needed, as the DWG itself contains the ending 0 as last char
  // but we enforce writing it.
  chain[length] = 0;
  *lenp = length;
  return chain;
}

/** String16: Read text prefixed by a RS length. Wide since r2007.
 */
ATTRIBUTE_MALLOC
BITCODE_T16
bit_read_T16 (Bit_Chain *restrict dat)
{
  BITCODE_RS i, length;
  BITCODE_T16 s;

  if (dat->from_version >= R_2007)
    return bit_read_T_TU16 (dat);
  CHK_OVERFLOW (__FUNCTION__, NULL)
  length = bit_read_RS (dat);
  CHK_OVERFLOW_PLUS (length, __FUNCTION__, NULL)
  s = bit_new_T (length, dat->codepage);
  if (!s)
    return NULL;
  for (i = 0; i < length; i++)
    s->str[i] = (char)bit_read_RC (dat);
  bit_T_strip_zero (s);
  return s;
}

/** String16: Read Unicode prefixed by a RS length
 */
ATTRIBUTE_MALLOC
BITCODE_TU
bit_read_TU16 (Bit_Chain *restrict dat)
{
  BITCODE_RS i, length;
  BITCODE_TU chain;

  CHK_OVERFLOW_PLUS (2, __FUNCTION__, NULL)
  length = bit_read_RS (dat);
  CHK_OVERFLOW_PLUS (length * 2, __FUNCTION__, NULL)
  chain = (BITCODE_TU)malloc ((length + 1) * 2);
  if (!chain)
    {
      loglevel = dat->opts & DWG_OPTS_LOGLEVEL;
      LOG_ERROR ("Out of memory");
      return NULL;
    }
  for (i = 0; i < length; i++)
    chain[i] = bit_read_RS (dat);
  chain[length] = 0;
  return chain;
}

/** String32: Read ASCII/UCS-2 string prefixed by a RL size (not length)
 */
ATTRIBUTE_MALLOC
BITCODE_T32
bit_read_T32 (Bit_Chain *restrict dat)
{
  BITCODE_RL i;
  BITCODE_RLL size;
  BITCODE_T32 s;

  size = (BITCODE_RL)bit_read_RL (dat);
  if (size + dat->byte >= dat->size || size > dat->size)
    {
      loglevel = dat->opts & DWG_OPTS_LOGLEVEL;
      LOG_ERROR ("%s buffer overflow at %" PRIuSIZE ", size " FORMAT_BLL,
                 __FUNCTION__, dat->byte, size);
      return NULL;
    }
  if (dat->from_version >= R_2007)
    {
      BITCODE_TU wstr;
      BITCODE_RL len = size / 2;
      s = bit_new_T (len, CP_UTF16);
      if (!s)
        return NULL;
      wstr = (BITCODE_TU)s->str;
      for (i = 0; i < len; i++)
        wstr[i] = bit_read_RS (dat);
    }
  else
    {
      s = bit_new_T (size, dat->codepage);
      if (!s)
        return NULL;
      for (i = 0; i < size; i++)
        s->str[i] = (char)bit_read_RC (dat);
    }
  bit_T_strip_zero (s);
  return s;
}

/** String32: Read ASCII/UCS-4 or -2 string prefixed by a RL size (not length)
 */
ATTRIBUTE_MALLOC
BITCODE_TU32
bit_read_TU32 (Bit_Chain *restrict dat)
{
  BITCODE_RL i;
  BITCODE_RLL size;
  BITCODE_TU32 s;

  size = (BITCODE_RL)bit_read_RL (dat);
  if (size + dat->byte >= dat->size || size > dat->size)
    {
      loglevel = dat->opts & DWG_OPTS_LOGLEVEL;
      LOG_ERROR ("%s buffer overflow at %" PRIuSIZE ", size " FORMAT_BLL,
                 __FUNCTION__, dat->byte, size);
      return NULL;
    }
  if (dat->from_version >= R_2007)
    {
      BITCODE_TU wstr;
      BITCODE_RL rl1, len = size / 4;
      size_t pos = bit_position (dat);
      // room for the UCS-2 variant
      s = bit_new_T (size / 2, CP_UTF16);
      if (!s)
        return NULL;
      wstr = (BITCODE_TU)s->str;
      // too short for a UCS-4 char: an empty or one-char UCS-2 string
      rl1 = size >= 4 ? bit_read_RL (dat) : 0x00ff0000;
      if (rl1 & 0x00ff0000) /* 00 xx 00 nn */
        {                   // only UCS-2
          bit_set_position (dat, pos);
          len = size / 2;
          loglevel = dat->opts & DWG_OPTS_LOGLEVEL;
          LOG_HANDLE ("TU32 is only UCS-2\n");
          for (i = 0; i < len; i++)
            wstr[i] = bit_read_RS (dat);
        }
      else
        {
          wstr[0] = (BITCODE_RS)rl1;
          for (i = 1; i < len; i++)
            wstr[i] = (BITCODE_RS)bit_read_RL (dat);
        }
      wstr[len] = 0;
      s->len = len;
    }
  else
    {
      s = bit_new_T (size, dat->codepage);
      if (!s)
        return NULL;
      for (i = 0; i < size; i++)
        s->str[i] = (char)bit_read_RC (dat);
    }
  bit_T_strip_zero (s);
  return s;
}

/* Write UCS-2 unicode text of a known length, without the final zero */
static void
bit_write_TU_len (Bit_Chain *restrict dat, const BITCODE_TU restrict chain,
                  size_t length)
{
  size_t i;
  if (length > UINT16_MAX)
    {
      loglevel = dat->opts & DWG_OPTS_LOGLEVEL;
      LOG_WARN ("Overlong string truncated (len=%" PRIuSIZE ")", length);
      length = UINT16_MAX;
    }
  bit_write_BS (dat, (BITCODE_BS)length);
  for (i = 0; i < length; i++)
    bit_write_RS (dat, chain[i]);
}

/** Write UCS-2 unicode text. Must be zero-delimited.
    r2007+ TU strings are stored without a terminating NUL
 */
void
bit_write_TU (Bit_Chain *restrict dat, BITCODE_TU restrict chain)
{
  bit_write_TU_len (dat, chain, chain ? bit_wcs2len (chain) : 0);
}

/* Unicode of a known length, with RS length. Written with the final zero */
static void
bit_write_TU16_len (Bit_Chain *restrict dat, const BITCODE_TU restrict chain,
                    size_t length)
{
  size_t i;
  if (!chain)
    {
      bit_write_RS (dat, 0);
      return;
    }
  if (length > UINT16_MAX - 1)
    {
      loglevel = dat->opts & DWG_OPTS_LOGLEVEL;
      LOG_WARN ("Overlong string truncated (len=%" PRIuSIZE ")", length);
      length = UINT16_MAX - 1;
    }
  bit_write_RS (dat, (BITCODE_RS)(length + 1));
  for (i = 0; i < length; i++)
    bit_write_RS (dat, chain[i]);
  bit_write_RS (dat, 0);
}

// Unicode with RS length
void
bit_write_TU16 (Bit_Chain *restrict dat, BITCODE_TU restrict chain)
{
  bit_write_TU16_len (dat, chain, chain ? bit_wcs2len (chain) : 0);
}

/** Write a zero-padded fixed-size text in the DWG codepage. preR13 */
void
bit_write_T_TFv (Bit_Chain *restrict dat, const BITCODE_T restrict s,
                 size_t length)
{
  char *tv = bit_T_to_TV (s, dat->codepage);
  bit_write_TFv (dat, (BITCODE_TF)tv, length);
  if (s && tv != s->str)
    free (tv);
}

/** String16: Write text prefixed by a RS length, wide since r2007.
    Converts the string to the target encoding if needed.
 */
void
bit_write_T16 (Bit_Chain *restrict dat, const BITCODE_T16 restrict s)
{
  size_t i, length;
  if (dat->version >= R_2007)
    {
      BITCODE_TU wstr;
      if (T_IS_TU (s))
        {
          bit_write_TU16_len (dat, (BITCODE_TU)s->str, bit_T_len (s));
          return;
        }
      if (bit_empty_T (s))
        {
          bit_write_RS (dat, 0);
          return;
        }
      // upconverted: without the final zero
      wstr = bit_T_to_TU (s);
      length = wstr ? bit_wcs2len (wstr) : 0;
      if (length > INT16_MAX)
        {
          loglevel = dat->opts & DWG_OPTS_LOGLEVEL;
          LOG_WARN ("Overlong string truncated (len=%" PRIuSIZE ")", length);
          length = INT16_MAX;
        }
      bit_write_RS (dat, (BITCODE_RS)length);
      for (i = 0; i < length; i++)
        bit_write_RS (dat, wstr[i]);
      free (wstr);
    }
  else
    {
      /* downconverted from r2007+: the RS length counts the NUL, even if
         empty (e.g. the r2004 SummaryInfo) */
      const bool from_tu
          = s ? s->width == 2
              : (dat->from_version >= R_2007 && !(dat->opts & DWG_OPTS_IN));
      char *str = bit_T_to_TV (s, dat->codepage);
      length = !str ? 0 : (s && str == s->str) ? bit_T_len (s) : strlen (str);
      if (length > INT16_MAX - 1)
        {
          loglevel = dat->opts & DWG_OPTS_LOGLEVEL;
          LOG_WARN ("Overlong string truncated (len=%" PRIuSIZE ")", length);
          length = INT16_MAX - 1;
        }
      if (length || from_tu)
        {
          bit_write_RS (dat, (BITCODE_RS)(length + 1));
          for (i = 0; i < length; i++)
            bit_write_RC (dat, (unsigned char)str[i]);
          bit_write_RC (dat, 0);
        }
      else
        bit_write_RS (dat, 0);
      if (s && str != s->str)
        free (str);
    }
}

/* Single-byte string with a RL size, with the final zero */
static void
bit_write_T32_TV (Bit_Chain *restrict dat, const BITCODE_T32 restrict s)
{
  size_t i, length;
  char *str = bit_T_to_TV (s, dat->codepage);
  if (!str)
    {
      bit_write_RL (dat, 0);
      return;
    }
  length = (str == s->str ? bit_T_len (s) : strlen (str)) + 1;
  bit_write_RL (dat, (BITCODE_RL)length);
  for (i = 0; i < length; i++)
    bit_write_RC (dat, (unsigned char)str[i]);
  if (str != s->str)
    free (str);
}

/** String32: Write ASCII/UCS-4 string with a RL size (not length).
    Since r2007 it is read and written as TU32, with 4 bytes per char.
 */
void
bit_write_T32 (Bit_Chain *restrict dat, const BITCODE_T32 restrict s)
{
  if (dat->version < R_2007)
    bit_write_T32_TV (dat, s);
  else
    bit_write_TU32 (dat, s);
}

/** String32: Write ASCII/UCS-4 string with a RL size (not length).
    Converts the string to the target encoding if needed.
 */
void
bit_write_TU32 (Bit_Chain *restrict dat, const BITCODE_TU32 restrict s)
{
  size_t i, length;
  if (dat->version >= R_2007)
    {
      BITCODE_TU wstr = NULL;
      length = 0;
      if (s && s->width == 2)
        {
          wstr = (BITCODE_TU)s->str;
          length = (size_t)bit_T_len (s) + 1;
        }
      else if (s)
        {
          wstr = bit_T_to_TU (s);
          if (wstr)
            length = bit_wcs2len (wstr) + 1;
        }
      if (length > UINT32_MAX / 4)
        {
          loglevel = dat->opts & DWG_OPTS_LOGLEVEL;
          LOG_WARN ("Overlong string truncated (len=%" PRIuSIZE ")", length);
          length = UINT32_MAX / 4;
        }
      bit_write_RL (dat, (BITCODE_RL)(length * 4));
      for (i = 0; i < length; i++)
        bit_write_RL (dat, i == length - 1 ? 0 : wstr[i]);
      if (s && wstr != (BITCODE_TU)s->str)
        free (wstr);
    }
  else
    bit_write_T32_TV (dat, s);
}

/** Read version dependent text. TV until r2004, TU since r2007.
 */
ATTRIBUTE_MALLOC
BITCODE_T
bit_read_T (Bit_Chain *restrict dat)
{
  if (dat->from_version >= R_2007)
    return bit_read_T_TU (dat);
  else
    return bit_read_TV (dat);
}

/* U+D800..U+DFFF are UTF-16 surrogate halves. They stand for a code point only
   in pairs, and RFC 3629 forbids encoding them in UTF-8 at all -- which is why
   bit_utf8_to_TU above already refuses them on the way in ("reject overlong
   encodings and UTF-16 surrogates"). Writing them out regardless, as the
   "windows ucs-2 has no D800-DC00 surrogate pairs, go straight up" comments
   below assumed was safe, produces a DXF that no UTF-8 decoder accepts: iconv
   and Python reject the file, and AutoCAD refuses the whole drawing over a
   single such name (GH #1021, an APPID whose name in the DWG is damaged). One
   surrogate makes 106000 good lines unreadable.

   U+FFFD is the standard substitute and takes the same three bytes, so nothing
   else about these loops changes. Combining a genuine pair into the
   supplementary code point it denotes would recover more, and is the natural
   next step; this only guarantees the output is well-formed. */
#define NO_LONE_SURROGATE(c)                                                  \
  do                                                                          \
    {                                                                         \
      if ((c) >= 0xD800 && (c) <= 0xDFFF)                                     \
        (c) = 0xFFFD;                                                         \
    }                                                                         \
  while (0)

/* converts UCS-2LE to UTF-8.
   first pass to get the dest len. single malloc.
 */
char *
bit_TU_to_utf8 (const BITCODE_TU restrict wstr)
{
  BITCODE_TU tmp = wstr;
  char *str;
  int i, len = 0;
  uint16_t c = 0;

  if (!wstr)
    return NULL;
#ifdef HAVE_ALIGNED_ACCESS_REQUIRED
  /* access bytewise. cannot copy to heap yet, because we have no length */
  if ((uintptr_t)wstr % SIZEOF_SIZE_T)
    {
      unsigned char *b = (unsigned char *)wstr;
      c = TU_to_int (b);
      while (c)
        {
          len++;
          if (c >= 0x80)
            {
              len++;
              if (c >= 0x800)
                len++;
            }
          b += 2;
          c = TU_to_int (b);
        }
    }
  else
#endif
    while ((c = *tmp++))
      {
        len++;
        if (c >= 0x80)
          {
            len++;
            if (c >= 0x800)
              len++;
          }
#if 0
        loglevel = 5;
        LOG_INSANE ("U+%04X ", c);
#endif
      }
  str = (char *)malloc (len + 1);
  if (!str)
    {
      loglevel |= 1;
      LOG_ERROR ("Out of memory");
      return NULL;
    }
  i = 0;
  tmp = wstr;
#ifdef HAVE_ALIGNED_ACCESS_REQUIRED
  if ((uintptr_t)wstr % SIZEOF_SIZE_T)
    {
      unsigned char *b = (unsigned char *)wstr;
      // possible gcc bug
      c = TU_to_int (b);
      while (c && i < len)
        {
          if (c < 0x80)
            {
              str[i++] = c & 0xFF;
            }
          else if (c < 0x800)
            {
              str[i++] = (c >> 6) | 0xC0;
              str[i++] = (c & 0x3F) | 0x80;
            }
          else /* if (c < 0x10000) */
            {
              NO_LONE_SURROGATE (c);
              str[i++] = (c >> 12) | 0xE0;
              str[i++] = ((c >> 6) & 0x3F) | 0x80;
              str[i++] = (c & 0x3F) | 0x80;
            }

          b += 2;
          c = TU_to_int (b);
        }
    }
  else
#endif
    while ((c = *tmp++) && i < len)
      {
        if (c < 0x80)
          {
            str[i++] = c & 0xFF;
          }
        else if (c < 0x800)
          {
            str[i++] = (c >> 6) | 0xC0;
            str[i++] = (c & 0x3F) | 0x80;
          }
        else /* if (c < 0x10000) */
          {  /* windows ucs-2 has no D800-DC00 surrogate pairs. go straight up
              */
            /*if (i+3 > len) {
              str = realloc(str, i+3);
              len = i+2;
            }*/
            NO_LONE_SURROGATE (c);
            str[i++] = (c >> 12) | 0xE0;
            str[i++] = ((c >> 6) & 0x3F) | 0x80;
            str[i++] = (c & 0x3F) | 0x80;
          }
        /*
        else if (c < 0x110000)
          {
            str[i++] = (c >> 18) | 0xF0;
            str[i++] = ((c >> 12) & 0x3F) | 0x80;
            str[i++] = ((c >> 6) & 0x3F) | 0x80;
            str[i++] = (c & 0x3F) | 0x80;
          }
        else
          HANDLER (OUTPUT, "ERROR: overlarge unicode codepoint U+%0X", c);
       */
      }
  if (i <= len + 1)
    str[i] = '\0';
  return str;
}

/* If wstr points into the area, the wide NUL must be inside of it: the
   decoded LTYPE dash texts point into the strings_area of 512 bytes, which is
   only guaranteed to have a NUL in its last 2 bytes. Else the text is owned
   elsewhere and not our concern. GHSA-37w4-c8mv-7m8f */
bool
bit_TU_terminated_in_area (const void *restrict area, const size_t size,
                           const BITCODE_TU restrict wstr)
{
  const unsigned char *a = (const unsigned char *)area;
  const unsigned char *t = (const unsigned char *)wstr;
  if (!t || !a || t < a || t >= a + size)
    return true;
  for (; t + 2 <= a + size; t += 2)
    if (!t[0] && !t[1])
      return true;
  return false;
}

/* Bounded variant: returns NULL if not null-terminated within max_wchars. */
char *
bit_TU_to_utf8_size (const BITCODE_TU restrict wstr, const size_t max_wchars)
{
  BITCODE_TU tmp = wstr;
  char *str;
  size_t wlen = 0;
  int i, len = 0;
  uint16_t c = 0;

  if (!wstr || !max_wchars)
    return NULL;
  wlen = bit_wcs2nlen (wstr, max_wchars);
  if (wlen == 0 && wstr[0] != 0)
    return NULL; /* not null-terminated within max_wchars */
#ifdef HAVE_ALIGNED_ACCESS_REQUIRED
  if ((uintptr_t)wstr % SIZEOF_SIZE_T)
    {
      unsigned char *b = (unsigned char *)wstr;
      c = TU_to_int (b);
      while (c && wlen--)
        {
          len++;
          if (c >= 0x80)
            {
              len++;
              if (c >= 0x800)
                len++;
            }
          b += 2;
          c = TU_to_int (b);
        }
    }
  else
#endif
    {
      while ((c = *tmp++) && wlen--)
        {
          len++;
          if (c >= 0x80)
            {
              len++;
              if (c >= 0x800)
                len++;
            }
        }
    }
  str = (char *)malloc (len + 1);
  if (!str)
    {
      loglevel |= 1;
      LOG_ERROR ("Out of memory");
      return NULL;
    }
  i = 0;
  tmp = wstr;
#ifdef HAVE_ALIGNED_ACCESS_REQUIRED
  if ((uintptr_t)wstr % SIZEOF_SIZE_T)
    {
      unsigned char *b = (unsigned char *)wstr;
      c = TU_to_int (b);
      while (c && i < len)
        {
          if (c < 0x80)
            str[i++] = c & 0xFF;
          else if (c < 0x800)
            {
              str[i++] = (c >> 6) | 0xC0;
              str[i++] = (c & 0x3F) | 0x80;
            }
          else
            {
              NO_LONE_SURROGATE (c);
              str[i++] = (c >> 12) | 0xE0;
              str[i++] = ((c >> 6) & 0x3F) | 0x80;
              str[i++] = (c & 0x3F) | 0x80;
            }
          b += 2;
          c = TU_to_int (b);
        }
    }
  else
#endif
    while ((c = *tmp++) && i < len)
      {
        if (c < 0x80)
          str[i++] = c & 0xFF;
        else if (c < 0x800)
          {
            str[i++] = (c >> 6) | 0xC0;
            str[i++] = (c & 0x3F) | 0x80;
          }
        else
          {
            NO_LONE_SURROGATE (c);
            str[i++] = (c >> 12) | 0xE0;
            str[i++] = ((c >> 6) & 0x3F) | 0x80;
            str[i++] = (c & 0x3F) | 0x80;
          }
      }
  if (i <= len + 1)
    str[i] = '\0';
  return str;
}

#define EXTEND_SIZE(str, i, len)                                              \
  if (i > len)                                                                \
    {                                                                         \
      char *_tmp = (char *)realloc (str, i + 1);                              \
      if (!_tmp)                                                              \
        {                                                                     \
          free (str);                                                         \
          loglevel = 1;                                                       \
          LOG_ERROR ("Out of memory");                                        \
          return NULL;                                                        \
        }                                                                     \
      else                                                                    \
        str = _tmp;                                                           \
    }

/* converts UCS-2LE to UTF-8. len is the wstr length, not the resulting
   utf8-size. single pass with realloc. */
char *
bit_TU_to_utf8_len (const BITCODE_TU restrict wstr, const int len)
{
  BITCODE_TU tmp = wstr;
  char *str;
  int i = 0;
  uint16_t c = 0;

  if (!wstr || !len)
    return NULL;
  str = (char *)malloc (len + 1);
  if (!str)
    {
      loglevel |= 1;
      LOG_ERROR ("Out of memory");
      return NULL;
    }
  i = 0;
  tmp = wstr;
#ifdef HAVE_ALIGNED_ACCESS_REQUIRED
  if ((uintptr_t)wstr % SIZEOF_SIZE_T)
    {
      unsigned char *b = (unsigned char *)wstr;
      // possible gcc bug
      c = TU_to_int (b);
      while (c && i < len)
        {
          if (c < 0x80)
            {
              str[i++] = c & 0xFF;
            }
          else if (c < 0x800)
            {
              EXTEND_SIZE (str, i + 1, len);
              str[i++] = (c >> 6) | 0xC0;
              str[i++] = (c & 0x3F) | 0x80;
            }
          else /* if (c < 0x10000) */
            {
              EXTEND_SIZE (str, i + 2, len);
              NO_LONE_SURROGATE (c);
              str[i++] = (c >> 12) | 0xE0;
              str[i++] = ((c >> 6) & 0x3F) | 0x80;
              str[i++] = (c & 0x3F) | 0x80;
            }

          b += 2;
          c = TU_to_int (b);
        }
    }
  else
#endif
    while ((c = *tmp++) && i < len)
      {
        if (c < 0x80)
          {
            str[i++] = c & 0xFF;
          }
        else if (c < 0x800)
          {
            EXTEND_SIZE (str, i + 1, len);
            str[i++] = (c >> 6) | 0xC0;
            str[i++] = (c & 0x3F) | 0x80;
          }
        else /* if (c < 0x10000) */
          {  /* windows ucs-2 has no D800-DC00 surrogate pairs. go straight up
              */
            /*if (i+3 > len) {
              str = realloc(str, i+3);
              len = i+2;
            }*/
            EXTEND_SIZE (str, i + 2, len);
            NO_LONE_SURROGATE (c);
            str[i++] = (c >> 12) | 0xE0;
            str[i++] = ((c >> 6) & 0x3F) | 0x80;
            str[i++] = (c & 0x3F) | 0x80;
          }
        /*
        else if (c < 0x110000)
          {
            EXTEND_SIZE(str, i + 3, len);
            str[i++] = (c >> 18) | 0xF0;
            str[i++] = ((c >> 12) & 0x3F) | 0x80;
            str[i++] = ((c >> 6) & 0x3F) | 0x80;
            str[i++] = (c & 0x3F) | 0x80;
          }
        else
          HANDLER (OUTPUT, "ERROR: overlarge unicode codepoint U+%0X", c);
       */
      }
  EXTEND_SIZE (str, i + 1, len);
  str[i] = '\0';
  return str;
}

/** converts UTF-8 (dxf,json) to ASCII TV.
    optionally unquotes \" to ", \\ to \, undo json_cquote(),
    \\uxxxx or other unicode => \\U+XXXX.
    codepage conversion, MIF not yet (needs version arg)
    Returns NULL if not enough room in dest.
*/
char *
bit_utf8_to_TV (char *restrict dest, const unsigned char *restrict src,
                const size_t destlen, const size_t srclen,
                const unsigned cquoted, const BITCODE_RS codepage)
{
  unsigned char c;
  unsigned char *s = (unsigned char *)src;
  const char *endp = dest + destlen;
  const unsigned char *ends = src + srclen;
  char *d = dest;
  const bool is_asian_cp = dwg_codepage_isasian ((const Dwg_Codepage)codepage);

  while ((c = *s++))
    {
      if (dest >= endp)
        return NULL;
      else if (cquoted && c == '\\' && dest + 1 < endp && s + 1 <= ends &&
               // skip \" to " and \\ to \.
               (*s == '"' || *s == '\\' || *s == 'r' || *s == 'n'))
        {
          if (*s == 'r')
            {
              *dest++ = '\r';
              s++;
            }
          else if (*s == 'n')
            {
              *dest++ = '\n';
              s++;
            }
          else // an escaped quote or backslash
            *dest++ = *s++;
        }
      // 0 bytes
      else if (c == '\\' && dest + 7 < endp && *s == 'u' && s + 5 <= ends
               && !memcmp (s, "u0000", 5))
        {
          *dest++ = 0;
          s += 5;
        }
      // \uxxxx => \U+XXXX as in bit_embed_TU. Not paths like C:\users
      else if (c == '\\' && dest + 7 < endp && *s == 'u' && s + 5 <= ends
               && ishex (s[1]) && ishex (s[2]) && ishex (s[3]) && ishex (s[4]))
        {
          *dest++ = c;
          *dest++ = 'U';
          *dest++ = '+';
          s++;
          *dest++ = *s++;
          *dest++ = *s++;
          *dest++ = *s++;
          *dest++ = *s++;
        }
      else if (c < 128)
        {
          *dest++ = c;
        }
      else if ((c & 0xe0) == 0xc0 && s + 1 <= ends)
        {
          /* ignore invalid utf8 for now */
          if (dest + 7 < endp)
            {
              unsigned char c1;
              wchar_t wc1;
              BITCODE_RS wc = ((c & 0x1f) << 6) | (*s & 0x3f);
              // is representable as 2-byte
              if (is_asian_cp
                  && (wc1 = dwg_codepage_wc ((Dwg_Codepage)codepage, wc)))
                {
                  // the lead byte first (was >> 4: 0xB8F4 gave 0x8F)
                  if (wc1 > 0xFF)
                    *dest++ = (char)(wc1 >> 8);
                  *dest++ = (char)(wc1 & 0xff);
                }
              // is representable as byte
              else if (!is_asian_cp
                       && (c1 = dwg_codepage_c ((Dwg_Codepage)codepage, wc)))
                *dest++ = c1;
              else
                {
                  *dest++ = '\\';
                  *dest++ = 'U';
                  *dest++ = '+';
                  *dest++ = heX (wc >> 12);
                  *dest++ = heX (wc >> 8);
                  *dest++ = heX (wc >> 4);
                  *dest++ = heX (wc);
                }
              s++;
            }
          else
            return NULL;
        }
      else if ((c & 0xf0) == 0xe0)
        {
          // an incomplete sequence at the end of the input would make all
          // sub-branches below fail and loop callers double the buffer
          // forever; drop the stray lead byte instead
          if (s + 1 > ends)
            break;
          /* warn on invalid utf8 */
          if (dest + 2 < endp
              && (*s < 0x80 || *s > 0xBF || *(s + 1) < 0x80
                  || *(s + 1) > 0xBF))
            {
              loglevel |= 1;
              LOG_WARN ("utf-8: BAD_CONTINUATION_BYTE %s", s);
            }
          else if (dest + 1 < endp && c == 0xe0 && *s < 0xa0)
            {
              loglevel |= 1;
              LOG_WARN ("utf-8: NON_SHORTEST %s", s);
            }
          else if (dest + 7 < endp)
            {
              unsigned char c1;
              wchar_t wc1;
              BITCODE_RS wc = ((c & 0x0f) << 12) | ((*s & 0x3f) << 6)
                              | (*(s + 1) & 0x3f);
              if (is_asian_cp
                  && (wc1 = dwg_codepage_wc ((Dwg_Codepage)codepage, wc)))
                {
                  // two bytes, the lead byte first (was >> 4: 0xB8F4 gave
                  // 0x8F), or one for the single-byte characters of the
                  // codepage (CP932 half-width katakana): a 0x00 lead byte
                  // cut the string.
                  if (wc1 > 0xFF)
                    *dest++ = (char)(wc1 >> 8);
                  *dest++ = (char)(wc1 & 0xff);
                }
              else if (!is_asian_cp
                       && (c1 = dwg_codepage_c ((Dwg_Codepage)codepage, wc)))
                *dest++ = c1;
              else
                {
                  *dest++ = '\\';
                  *dest++ = 'U';
                  *dest++ = '+';
                  *dest++ = heX (wc >> 12);
                  *dest++ = heX (wc >> 8);
                  *dest++ = heX (wc >> 4);
                  *dest++ = heX (wc);
                }
            }
          else
            return NULL;
          if (s + 2 > ends)
            break;
          s++;
          s++;
        }
      if (s >= ends)
        break;
      /* everything above 0xf0 exceeds ucs-2, 4-6 byte seqs */
    }

  if (dest >= endp)
    return NULL;
  else
    *dest = '\0';
  return d;
}

static char *
bit_is_U_expand (const char *p)
{
  char *s;
  if (!p || strlen (p) < 7)
    return NULL;

  s = (char *)strstr (p, "\\U+");
  if (s && ishex (s[3]) && ishex (s[4]) && ishex (s[5]) && ishex (s[6]))
    return s;
  else
    return NULL;
}

static char *
bit_is_M_expand (const char *p)
{
  char *s;
  if (!p || strlen (p) < 8)
    return NULL;

  s = (char *)strstr (p, "\\M+");
  if (s && s[3] >= '1' && s[3] <= '5' && ishex (s[4]) && ishex (s[5])
      && ishex (s[6]) && ishex (s[7]))
    return s;
  else
    return NULL;
}

/* src is expanded (ie really shrinked) internally.
   It must not be a string literal though. */
const char *
bit_u_expand (const char *src)
{
  const char *ret = src;
  char *s;
  // convert all \U+XXXX sequences to UTF-8. always gets shorter, so in-place
  while ((s = bit_is_U_expand (src)) // jumps forward to next \U or \M
         || (s = bit_is_M_expand (src)))
    {
      uint16_t wc;
      int i;
      size_t lp = strlen (s);
      // printf("p: %s %p\n", p, p);
      if (s[1] == 'U' && 1 == sscanf (s, "\\U+%4hx", &wc))
        {
          uint16_t wp[2] = { wc, 0 };
          // the u8 is always shorter than the src sequence of len 7
          char *u8 = bit_TU_to_utf8 (&wp[0]);
          size_t l = strlen (u8);
          // printf("wc: %hu\n", wc);
          // printf("u8: %s, l: %" PRIuSIZE ", lp: %" PRIuSIZE "\n", u8, l,
          // lp); printf("u8: { %hx, %hx }\n", (unsigned char)u8[0], (unsigned
          // char)u8[1]);
          memcpy (s, u8, l + 1);
          if (lp > 7)
            {
              // printf("p[7]: %d, l: %" PRIuSIZE "\n", (int)p[7], lp);
              memmove (&s[l], &s[7], lp - 6);
            }
          if (u8 != (char *)&wp[0])
            free (u8);
        }
      else if (2 == sscanf (s, "\\M+%1d%4hx", &i, &wc))
        {
          const Dwg_Codepage mif_tbl[]
              = { CP_UNDEFINED, CP_ANSI_932,  CP_ANSI_950,
                  CP_ANSI_949,  CP_ANSI_1361, CP_ANSI_936 };
          uint32_t uc;
          sscanf (&s[4], "%4hX", &wc);
          assert (i >= 1 && i <= 5);
          uc = dwg_codepage_uwc (mif_tbl[i], wc);
          if (!uc)
            { // unconvertible: drop the escape, keep the rest
              memmove (s, &s[8], lp - 7);
            }
          else if (uc < 0x80)
            {
              *s++ = uc & 0xFF;
              memmove (s, &s[7], lp - 7);
            }
          else if (uc < 0x800)
            {
              *s++ = (uc >> 6) | 0xC0;
              *s++ = (uc & 0x3F) | 0x80;
              memmove (s, &s[6], lp - 7);
            }
          else
            {
              *s++ = (uc >> 12) | 0xE0;
              *s++ = ((uc >> 6) & 0x3F) | 0x80;
              *s++ = (uc & 0x3F) | 0x80;
              memmove (s, &s[5], lp - 7);
            }
        }
    }
  // printf("ret: %s\n", ret);
  return ret;
}

static ATTRIBUTE_MALLOC char *
bit_TV_to_utf8_codepage (const char *restrict src, const BITCODE_RS codepage)
{
  const bool is_asian_cp = dwg_codepage_isasian ((const Dwg_Codepage)codepage);
  const size_t srclen = strlen (src);
  size_t destlen = is_asian_cp ? srclen * 3 : trunc (srclen * 1.5);
  size_t i = 0;
  char *str = (char *)calloc (destlen + 1, 1);
  unsigned char *tmp = (unsigned char *)src;
  uint16_t c = 0;

  if (!srclen)
    {
      free (str);
      return (char *)calloc (1, 1);
    }
  if (!codepage)
    {
      free (str);
      return (char *)src;
    }
  //  UTF8 encode
  while (i < destlen && (char *)tmp < &src[srclen] && (c = *tmp))
    {
      wchar_t wc;
      tmp++;
      if (is_asian_cp) // has exceptions even below 0x80
        {
          if (dwg_codepage_is_twobyte ((Dwg_Codepage)codepage, c))
            c = c << 8 | *tmp++;
          wc = dwg_codepage_uwc ((Dwg_Codepage)codepage, c);
          c = wc;
          // printf("wc: %u\n", (unsigned)wc);
          if (c < 0x80) // stayed below
            str[i++] = c & 0xFF;
        }
      else if (c < 0x80)
        str[i++] = c & 0xFF;
      else if ((wc = dwg_codepage_uc ((Dwg_Codepage)codepage, c & 0xFF)))
        {
          c = wc;
          // printf("wc: %u\n", (unsigned)wc);
          if (c < 0x80) // stayed below
            str[i++] = c & 0xFF;
        }
      if (c >= 0x80 && c < 0x800)
        {
          EXTEND_SIZE (str, i + 1, destlen);
          str[i++] = (c >> 6) | 0xC0;
          str[i++] = (c & 0x3F) | 0x80;
        }
      else if (c >= 0x800)
        { /* windows ucs-2 has no D800-DC00 surrogate pairs. go straight up
           */
          /*if (i+3 > len) {
            str = realloc(str, i+3);
            len = i+2;
          }*/
          EXTEND_SIZE (str, i + 2, destlen);
          str[i++] = (c >> 12) | 0xE0;
          str[i++] = ((c >> 6) & 0x3F) | 0x80;
          str[i++] = (c & 0x3F) | 0x80;
        }
    }
  EXTEND_SIZE (str, i + 1, destlen);
  str[i] = '\0';
  return (char *)bit_u_expand (str);
}

/** converts old codepage'd strings to UTF-8.
    convert \U+XXXX or \MnXXXX also if representable.
    returns NULL on errors, or the unchanged src string, or a copy.
 */
/* NOTE: not ATTRIBUTE_MALLOC — see bits.h prototype. */
EXPORT char *
bit_TV_to_utf8 (const char *restrict src, const BITCODE_RS codepage)
{
  // r2007+ TV strings are already UTF-8, a NUL-terminated TV cannot be UTF-16
  if (codepage == CP_UTF8 || codepage == CP_UTF16)
    {
      if (bit_is_U_expand (src) || bit_is_M_expand (src))
        {
          // NOTE: src is expanded/shrinked internally.
          const size_t srclen = strlen (src);
          size_t destlen = 1 + trunc (srclen * 2);
          char *dest = (char *)calloc (destlen + 1, 1);
          if (!dest)
            {
              loglevel |= 1;
              LOG_ERROR ("Out of memory");
              return NULL;
            }
          memcpy (dest, src, srclen + 1);
          return (char *)bit_u_expand (dest);
        }
      else
        {
          return (char *)src;
        }
    }
  else if (!src)
    return NULL;
  {
#ifdef HAVE_ICONV
    const bool is_asian_cp
        = dwg_codepage_isasian ((const Dwg_Codepage)codepage);
    const size_t srclen = strlen (src);
    size_t destlen = 1 + (is_asian_cp ? srclen * 3 : trunc (srclen * 2));
    const char *charset = dwg_codepage_iconvstr ((Dwg_Codepage)codepage);
    const char utf8_cs[] = "UTF-8//TRANSLIT//IGNORE";
    iconv_t cd;
    size_t nconv = (size_t)-1;
    char *dest, *odest, *osrc;
    size_t odestlen = destlen;
    if (!charset || !srclen)
      return (char *)src;
    osrc = (char *)src;
    odest = dest = (char *)calloc (odestlen + 1, 1);
    if (!odest || destlen > 0x2FFFE)
      {
        loglevel |= 1;
        LOG_ERROR ("Out of memory");
        if (odest)
          free (odest);
        return NULL;
      }
    cd = iconv_open (utf8_cs, charset);
    if (cd == (iconv_t)-1)
      {
        if (errno != 22)
          LOG_WARN ("iconv_open (\"%s\", \"%s\") failed with errno %d",
                    utf8_cs, charset, errno);
        if (odest)
          free (odest);
        return bit_TV_to_utf8_codepage (src, codepage);
      }
    while (nconv == (size_t)-1)
      {
#  ifdef WINICONV_CONST
        nconv = iconv (cd, (WINICONV_CONST char **restrict)&src,
                       (size_t *)&srclen, (char **)&dest, (size_t *)&destlen);
#  else
        nconv = iconv (cd, (char **restrict)&src, (size_t *)&srclen,
                       (char **)&dest, (size_t *)&destlen);
#  endif
        if (nconv == (size_t)-1)
          {
            if (errno == E2BIG) // dest buffer too small
              {
                char *dest_new;
                size_t offset = (size_t)(dest - odest);
                odestlen *= 2;
                if (odestlen > 0x2FFFE)
                  {
                    loglevel |= 1;
                    LOG_ERROR ("bit_TV_to_utf8: overlarge destlen %" PRIuSIZE
                               " for %s",
                               odestlen, src);
                    iconv_close (cd);
                    if (odest)
                      free (odest);
                    return NULL;
                  }
                dest_new = (char *)realloc (odest, odestlen + 1);
                if (dest_new)
                  {
                    odest = dest_new;
                    dest = dest_new + offset;
                    destlen = odestlen - offset;
                  }
                else
                  {
                    loglevel |= 1;
                    LOG_ERROR ("Out of memory");
                    iconv_close (cd);
                    if (odest)
                      free (odest);
                    return NULL;
                  }
              }
            else
              {
                loglevel |= 1;
                LOG_ERROR ("iconv \"%s\" failed with errno %d", src, errno);
                iconv_close (cd);
                if (odest)
                  free (odest);
                return bit_TV_to_utf8_codepage (osrc, codepage);
              }
          }
      }
    // flush the remains
    errno = 0;
    nconv = iconv (cd, NULL, NULL, (char **)&dest, (size_t *)&destlen);
    if (nconv != (size_t)-1 && destlen <= 0x2FFFE
        && (uintptr_t)dest >= (uintptr_t)odest
        && (uintptr_t)dest <= (uintptr_t)odest + odestlen)
      {
        *dest = '\0';
        iconv_close (cd);
        // always gets shorter, so inplace
        return (char *)bit_u_expand (odest);
      }
    else
      {
        iconv_close (cd);
        if (odest)
          free (odest);
        return bit_TV_to_utf8_codepage (osrc, codepage);
      }
#else
    return bit_TV_to_utf8_codepage (src, codepage);
#endif
  }
}

/** converts UTF-8 to UCS-2. Returns a copy.
    TODO: unquote json_cquote as above.
 */
ATTRIBUTE_MALLOC
BITCODE_TU
bit_utf8_to_TU (char *restrict str, const unsigned cquoted)
{
  BITCODE_TU wstr;
  size_t i = 0;
  size_t len;
  unsigned char c;
  char *tstr = NULL;

  if (!str)
    return NULL;
  // Expand \U+XXXX / \M+xxxxx escape sequences to real UTF-8 characters, the
  // same way AutoCAD decodes them, so the stored UCS-2 text carries the actual
  // glyph instead of the literal escape. bit_u_expand shrinks in place, so run
  // it on a copy (str is the caller's restrict buffer). No-op unless the
  // string really contains a \U+ / \M+ sequence.
  if (bit_is_U_expand (str) || bit_is_M_expand (str))
    {
      tstr = (char *)malloc (strlen (str) + 1);
      if (!tstr)
        {
          loglevel |= 1;
          LOG_ERROR ("Out of memory");
          return NULL;
        }
      strcpy (tstr, str);
      str = (char *)bit_u_expand (tstr);
    }
  len = strlen (str);

  if (len > MAX_SIZE_T)
    {
      loglevel |= 1;
      LOG_WARN ("Overlong string truncated (len=%" PRIuSIZE ")", len);
      len = UINT16_MAX - 1;
    }
  wstr = (BITCODE_TU)calloc (len + 1, 2);
  if (!wstr)
    {
      // loglevel |= 1;
      LOG_ERROR ("Out of memory");
      return NULL;
    }
  while (len > 0 && (c = *str++))
    {
      len--;
      if (c < 128)
        {
          if (cquoted && c == '\\' && len > 1 &&
              // skip \" to " and \\ to \.
              (*str == '"' || *str == '\\' || *str == 'r' || *str == 'n'))
            {
              c = *str++;
              if (c == 'r')
                wstr[i++] = '\r';
              else if (c == 'n')
                wstr[i++] = '\n';
              // else skip \ and " from \\ and \"
              else
                wstr[i++] = c;
            }
          else
            wstr[i++] = c;
        }
      else if ((c & 0xe0) == 0xc0)
        {
          if (len >= 1)
            {
              wstr[i++] = ((uint16_t)(c & 0x1f) << 6) | (*str++ & 0x3f);
              len--;
            }
          else
            {
              loglevel |= 1;
              LOG_WARN ("utf-8: BAD_CONTINUATION_BYTE %s", &str[-1]);
            }
        }
      else if ((c & 0xf0) == 0xe0)
        {
          /* ignore invalid utf8? */
          if (len >= 2
              && ((unsigned char)str[1] < 0x80 || (unsigned char)*str > 0xBF
                  || (unsigned char)str[1] < 0x80
                  || (unsigned char)str[1] > 0xBF))
            {
              loglevel |= 1;
              LOG_WARN ("utf-8: BAD_CONTINUATION_BYTE %s", &str[-1]);
            }
          else if (len >= 1 && c == 0xe0 && (unsigned char)*str < 0xa0)
            {
              loglevel |= 1;
              LOG_WARN ("utf-8: NON_SHORTEST %s", &str[-1]);
            }
          else if (len >= 2)
            {
              wstr[i++] = ((uint16_t)(c & 0x0f) << 12)
                          | ((uint16_t)(*str & 0x3f) << 6) | (str[1] & 0x3f);
              str++;
              str++;
              len--;
              len--;
            }
        }
      else
        {
          loglevel |= 1;
          LOG_WARN ("utf-8: BAD_CONTINUATION_BYTE %s", &str[-1]);
        }
      /* everything above 0xf0 exceeds ucs-2, 4-6 byte seqs */
    }
  if (tstr)
    free (tstr);
  return wstr;
}

/* UTF-8 to the codepage, as copy. Not representable chars as \U+XXXX */
ATTRIBUTE_MALLOC
static char *
bit_utf8_to_TV_copy (const char *restrict u8, const BITCODE_RS codepage)
{
  const size_t len = strlen (u8);
  size_t size = (len * 4) + 8;
  char *dest = (char *)malloc (size);
  if (!dest)
    {
      loglevel |= 1;
      LOG_ERROR ("Out of memory");
      return NULL;
    }
  while (!bit_utf8_to_TV (dest, (const unsigned char *)u8, size, len, 0,
                          codepage))
    {
      char *tmp;
      size *= 2;
      tmp = (char *)realloc (dest, size);
      if (!tmp)
        {
          loglevel |= 1;
          LOG_ERROR ("Out of memory");
          free (dest);
          return NULL;
        }
      dest = tmp;
    }
  return dest;
}

/** Copies a plain C string in the given codepage to a new string. */
ATTRIBUTE_MALLOC
BITCODE_T
bit_TV_to_T (const char *restrict src, const BITCODE_RS codepage)
{
  size_t len;
  BITCODE_T s;
  if (!src)
    return NULL;
  len = strlen (src);
  s = bit_new_T (len, codepage == CP_UTF16 ? CP_UTF8 : codepage);
  if (s)
    {
      memcpy (s->str, src, len);
      bit_T_scan (s);
    }
  return s;
}

/** Copies a zero-padded fixed-size buffer of max. maxlen bytes to a new
    string. */
ATTRIBUTE_MALLOC
BITCODE_T
bit_TF_to_T (const BITCODE_TF restrict src, const size_t maxlen,
             const BITCODE_RS codepage)
{
  size_t len;
  BITCODE_T s;
  if (!src)
    return NULL;
  len = strnlen ((const char *)src, maxlen);
  s = bit_new_T (len, codepage == CP_UTF16 ? CP_UTF8 : codepage);
  if (s)
    {
      memcpy (s->str, src, len);
      bit_T_scan (s);
    }
  return s;
}

/** Copies a wide string to a new string. */
ATTRIBUTE_MALLOC
BITCODE_T
bit_TU_to_T (const BITCODE_TU restrict wstr)
{
  size_t len;
  BITCODE_T s;
  if (!wstr)
    return NULL;
  len = bit_wcs2len (wstr);
  s = bit_new_T (len, CP_UTF16);
  if (s)
    {
      memcpy (s->str, wstr, len * 2);
      bit_T_scan (s);
    }
  return s;
}

/** Copies a UTF-8 string to a new string, unconverted.
    It is converted to the target encoding when being written. */
ATTRIBUTE_MALLOC
BITCODE_T
bit_utf8_to_T (const char *restrict u8) { return bit_TV_to_T (u8, CP_UTF8); }

ATTRIBUTE_MALLOC
BITCODE_T
bit_dup_T (const BITCODE_T restrict s)
{
  size_t size;
  BITCODE_T d;
  if (!s)
    return NULL;
  size = sizeof (Dwg_String) + (((size_t)s->len + 1) * s->width);
  d = (BITCODE_T)malloc (size);
  if (!d)
    {
      loglevel |= 1;
      LOG_ERROR ("Out of memory");
      return NULL;
    }
  memcpy (d, s, size);
  return d;
}

/** Converts a string to UTF-8.
    Returns s->str if it needs no conversion, or a copy, or NULL.
    Free it with bit_free_T_utf8 (). */
char *
bit_T_to_utf8 (const BITCODE_T restrict s)
{
  if (!s)
    return NULL;
  if (s->width == 2)
    return bit_TU_to_utf8 ((BITCODE_TU)s->str);
  // plain ASCII without \U+XXXX or \M+nXXXX needs no conversion
  else if (!(bit_T_flags (s) & (DWG_STR_HIGH | DWG_STR_UEXP | DWG_STR_MEXP)))
    return (char *)s->str;
  else
    return bit_TV_to_utf8 (s->str, s->codepage);
}

/** Converts a string to a wide UTF-16 string. Returns a copy. */
ATTRIBUTE_MALLOC
BITCODE_TU
bit_T_to_TU (const BITCODE_T restrict s)
{
  char *u8;
  BITCODE_TU ws;
  if (!s)
    return NULL;
  if (s->width == 2)
    {
      const size_t size = ((size_t)bit_T_len (s) + 1) * 2;
      ws = (BITCODE_TU)malloc (size);
      if (ws)
        memcpy (ws, s->str, size);
      return ws;
    }
  u8 = bit_TV_to_utf8 (s->str, s->codepage);
  if (!u8)
    return NULL;
  ws = bit_utf8_to_TU (u8, 0);
  if (u8 != s->str)
    free (u8);
  return ws;
}

/** Converts a string to a plain single-byte C string in the codepage.
    Not representable chars are embedded as \U+XXXX.
    Returns s->str if it needs no conversion, or a copy, or NULL.
    Free it if it's not s->str. */
char *
bit_T_to_TV (const BITCODE_T restrict s, const BITCODE_RS codepage)
{
  char *u8, *tv;
  if (!s)
    return NULL;
  if (s->width == 2)
    {
      u8 = bit_TU_to_utf8 ((BITCODE_TU)s->str);
      if (!u8 || codepage == CP_UTF8)
        return u8;
      tv = bit_utf8_to_TV_copy (u8, codepage);
      free (u8);
      return tv;
    }
  // same encoding, unknown encoding or plain ASCII
  if (s->codepage == codepage || s->codepage == CP_UNDEFINED
      || codepage == CP_UNDEFINED || codepage == CP_UTF16
      || !(bit_T_flags (s) & DWG_STR_HIGH))
    return (char *)s->str;
  u8 = bit_TV_to_utf8 (s->str, s->codepage);
  if (!u8 || codepage == CP_UTF8)
    return u8;
  tv = bit_utf8_to_TV_copy (u8, codepage);
  if (u8 != s->str)
    free (u8);
  return tv;
}

/** Converts a string to a new string in another encoding. */
ATTRIBUTE_MALLOC
BITCODE_T
bit_T_to_T (const BITCODE_T restrict s, const BITCODE_RS codepage)
{
  BITCODE_T d;
  if (!s)
    return NULL;
  if (codepage == CP_UTF16)
    {
      BITCODE_TU ws;
      if (s->width == 2)
        return bit_dup_T (s);
      ws = bit_T_to_TU (s);
      d = bit_TU_to_T (ws);
      free (ws);
    }
  else
    {
      char *tv;
      if (s->width == 1 && s->codepage == codepage)
        return bit_dup_T (s);
      tv = bit_T_to_TV (s, codepage);
      d = bit_TV_to_T (tv, codepage);
      if (tv != s->str)
        free (tv);
    }
  return d;
}

/* compare a string to an ASCII or UTF-8 name */
int
bit_eq_T (const BITCODE_T restrict s, const char *restrict str)
{
  if (!s || !str)
    return !s && !str;
  if (s->width == 2)
    return bit_eq_TU (str, (BITCODE_TU)s->str);
  else if (s->codepage == CP_UTF8 || !(bit_T_flags (s) & DWG_STR_HIGH))
    return !strcmp (s->str, str);
  else
    {
      char *u8 = bit_T_to_utf8 (s);
      const int result = u8 && !strcmp (u8, str);
      bit_free_T_utf8 (u8, s);
      return result;
    }
}

/* compare two strings, of any encoding */
int
bit_eq_T_T (const BITCODE_T restrict s1, const BITCODE_T restrict s2)
{
  if (!s1 || !s2)
    return s1 == s2;
  if (s1->width == s2->width
      && (s1->width == 2 || s1->codepage == s2->codepage
          || (!(bit_T_flags (s1) & DWG_STR_HIGH)
              && !(bit_T_flags (s2) & DWG_STR_HIGH))))
    {
      const size_t len = bit_T_len (s1);
      return len == bit_T_len (s2)
             && !memcmp (s1->str, s2->str, len * s1->width);
    }
  else
    {
      char *u1 = bit_T_to_utf8 (s1);
      char *u2 = bit_T_to_utf8 (s2);
      const int result = u1 && u2 && !strcmp (u1, u2);
      bit_free_T_utf8 (u1, s1);
      bit_free_T_utf8 (u2, s2);
      return result;
    }
}

/* compare an ASCII/utf-8 string to a r2007+ name */
int
bit_eq_TU (const char *restrict str, BITCODE_TU restrict wstr)
{
  char *utf8;
  int result;
  if (!str)
    return (wstr && *wstr) ? 0 : 1;
  utf8 = bit_TU_to_utf8 (wstr);
  result = utf8 ? (strcmp (str, utf8) ? 0 : 1) : 0;
  free (utf8);
  return result;
}

/* check if the string is NULL or empty */
int
bit_empty_T (const BITCODE_T restrict s)
{
  if (!s || !s->len)
    return 1;
  if (s->width == 2)
    return !*(BITCODE_TU)s->str;
  else
    return !*s->str;
}

/** Read 2 time BL bitlong (compacted data).
 *  julian days + milliseconds since midnight
 *  used for TDCREATE, TDUPDATE, and all other DATE variables.
 *  pre-R13 read 2xRL
 */
BITCODE_TIMEBLL
bit_read_TIMEBLL (Bit_Chain *dat)
{
  BITCODE_TIMEBLL date;
  if (dat->from_version < R_13b1)
    {
      date.days = bit_read_RL (dat);
      date.ms = bit_read_RL (dat);
    }
  else
    {
      date.days = bit_read_BL (dat);
      date.ms = bit_read_BL (dat);
    }
  // ms are the milliseconds of the day: ms / 86400000 is the day fraction
  date.value = date.days + (date.ms / 86400000.0);
  return date;
}

/** Write 2 time BL bitlong (compacted data).
 *  Ignores the double value.
 */
void
bit_write_TIMEBLL (Bit_Chain *dat, BITCODE_TIMEBLL date)
{
  if (dat->version < R_13b1)
    {
      bit_write_RL (dat, date.days);
      bit_write_RL (dat, date.ms);
    }
  else
    {
      bit_write_BL (dat, date.days);
      bit_write_BL (dat, date.ms);
    }
}

BITCODE_TIMERLL
bit_read_TIMERLL (Bit_Chain *dat)
{
  BITCODE_TIMERLL date;
  date.days = bit_read_RL (dat);
  date.ms = bit_read_RL (dat);
  // just for display, not calculations
  date.value = date.days + (date.ms / 86400000.0);
  return date;
}

/** Write 2x time RL.
 *  Ignores the double value.
 */
void
bit_write_TIMERLL (Bit_Chain *restrict dat, BITCODE_TIMERLL date)
{
  bit_write_RL (dat, date.days);
  bit_write_RL (dat, date.ms);
}

/** Read color
 */
int
bit_read_CMC (Bit_Chain *dat, Bit_Chain *str_dat, Dwg_Color *restrict color)
{
  memset (color, 0, sizeof (Dwg_Color));
  if (dat->from_version < R_13b1)
    color->index = (BITCODE_RSd)bit_read_RS (dat);
  else
    color->index = bit_read_BS (dat);
  if (dat->from_version >= R_2004) // truecolor
    {
      CHK_OVERFLOW_PLUS (1, __FUNCTION__, DWG_ERR_VALUEOUTOFBOUNDS)
      color->rgb = bit_read_BL (dat);
      CHK_OVERFLOW_PLUS (1, __FUNCTION__, DWG_ERR_VALUEOUTOFBOUNDS)
      color->method = color->rgb >> 0x18;
      color->flag = bit_read_RC (dat);
      CHK_OVERFLOW_PLUS (0, __FUNCTION__, DWG_ERR_VALUEOUTOFBOUNDS)
      if (color->flag < 4)
        {
          color->name = (color->flag & 1) ? bit_read_T (str_dat) : NULL;
          color->book_name = (color->flag & 2) ? bit_read_T (str_dat) : NULL;
        }
      else
        {
          loglevel = dat->opts & DWG_OPTS_LOGLEVEL;
          LOG_ERROR ("Invalid CMC flag 0x%x ignored", color->flag);
          color->flag = 0;
        }
      if (color->method < 0xc0 || color->method > 0xc8)
        {
          loglevel = dat->opts & DWG_OPTS_LOGLEVEL;
          LOG_ERROR ("Invalid CMC method 0x%x ignored", color->method);
          color->method = 0xc2;
          color->rgb = 0xc2000000 | (color->rgb & 0xffffff);
        }
      // Keep the index the file supplied when it is usable: for method
      // 0xc3 it IS the colour, and for 0xc2 the lookup can only guess.
      // Same reasoning as 9263d72d in bit_downconvert_CMC.
      if (!(color->index > 0 && color->index < 256))
        {
          // ByLayer, ByBlock: rgb 0 would find black, index 0 ByBlock
          if (color->method == 0xc0)
            color->index = 256;
          else if (color->method == 0xc1)
            color->index = 0;
          // ACI: the low byte is the index, not a blue channel.
          else if (color->method == 0xc3 && !(color->rgb & 0xffff00))
            color->index = color->rgb & 0xff;
          else
            {
              color->index = dwg_find_color_index (color->rgb);
              // An rgb no palette entry equals gets 256, ByLayer, and black
              // matches entry 0, ByBlock: neither is an index of a true
              // color. Take the nearest, as bit_downconvert_CMC does.
              if (color->method == 0xc2
                  && (color->index == 0 || color->index > 255))
                color->index = bit_nearest_aci (color->rgb);
            }
        }
    }
  return 0;
}

// from old palette to r2004+ truecolor (FIXME)
void
bit_upconvert_CMC (Bit_Chain *dat, Dwg_Color *restrict color)
{
  if (dat->version >= R_2004 && dat->from_version < R_2004)
    {
      if (!color->method)
        {
          color->method = 0xc3;
          if (color->index == 256)
            color->method = 0xc0;
          else if (color->index == 0)
            color->method = 0xc1;
        }
      color->rgb = color->method << 0x18;
      if (color->method == 0xc3) // ACI: the index is in the low byte, as ODA
        color->rgb |= (color->index & 0xff);
      else if (color->method == 0xc2)
        color->rgb |= 0x00ffffff;
    }
}

// The nearest ACI palette index 1-255 for a 24bit rgb
BITCODE_BS
bit_nearest_aci (const BITCODE_BL rgb)
{
  const int r = (rgb >> 16) & 0xff, g = (rgb >> 8) & 0xff, b = rgb & 0xff;
  long best = -1;
  BITCODE_BS idx = 7;
  for (BITCODE_BS i = 1; i < 256; i++)
    {
      const BITCODE_BL p = dwg_rgb_palette_index (i);
      const int dr = r - (int)((p >> 16) & 0xff);
      const int dg = g - (int)((p >> 8) & 0xff);
      const int db = b - (int)(p & 0xff);
      const long d = (long)dr * dr + (long)dg * dg + (long)db * db;
      if (best < 0 || d < best)
        {
          best = d;
          idx = i;
        }
    }
  return idx;
}

// from r2004+ truecolor to old palette index
void
bit_downconvert_CMC (Bit_Chain *dat, Dwg_Color *restrict color)
{
  if (dat->version < R_2004 && dat->from_version >= R_2004)
    {
      if (!color->method && color->rgb & 0xFF000000)
        color->method = color->rgb >> 0x18;
      color->rgb &= 0x00FFFFFF;
      switch (color->method)
        {
        case 0x0:
          // The r2004+ entity color (ENC) has no method byte. The index is
          // the color, 0 is ByBlock. Do not make it ByLayer.
          if (color->index > 256)
            color->index = 256;
          break;
        case 0xc0:
          color->index = 256;
          break; // ByLayer
        case 0xc1:
          color->index = 0;
          break;   // ByBlock
        case 0xc3: // ACI: the index is in the low byte
          color->index = color->rgb & 0xff;
          break;
        case 0xc2: // Entity truecolor
          // Keep the ACI index which is stored with a true color, as
          // AutoCAD does. Several palette entries share one rgb (e.g. 1 and
          // 10), and a search returns the first match, silently recoloring
          // the entity. Else take the nearest palette color.
          if (color->index > 0 && color->index < 256)
            break;
          color->index = dwg_find_color_index (color->rgb);
          if (color->index == 256)
            color->index = bit_nearest_aci (color->rgb);
          break;
        case 0xc8:
          color->index = 0;
          break; // none
        default:
          break;
        }
    }
}

/** Write color
 */
void
bit_write_CMC (Bit_Chain *dat, Bit_Chain *str_dat, Dwg_Color *restrict color)
{
  if (dat->version >= R_2004) // truecolor
    {
      if (dat->from_version < R_2004)
        bit_upconvert_CMC (dat, color);
      bit_write_BS (dat, 0); // index override
      if (!color->method && color->rgb & 0xFF000000)
        color->method = color->rgb >> 0x18;
      else if (!color->method)
        {
          // default uninitialized CMC to ByBlock
          color->method = 0xc1;
          color->rgb = 0xc1000000;
        }
      else if (color->method >= 0xc0 && color->method <= 0xc8)
        color->rgb
            = ((BITCODE_BL)color->method << 24) | (color->rgb & 0x00FFFFFF);
      bit_write_BL (dat, color->rgb);
      if (color->method == 0xc2) // for entity
        {
          // 1: has name, 2: has book_name. Other bits are not for a CMC.
          BITCODE_RC flag = color->flag & 3;
          if (!bit_empty_T (color->name))
            flag |= 1;
          if (!bit_empty_T (color->book_name))
            flag |= 2;
          if (!color->name)
            flag &= ~1;
          if (!color->book_name)
            flag &= ~2;
          color->flag = (color->flag & ~3) | flag;
          bit_write_RC (dat, flag);
          if (flag & 1)
            bit_write_T (str_dat, color->name);
          if (flag & 2)
            bit_write_T (str_dat, color->book_name);
        }
      else
        bit_write_RC (dat, 0); // ignore the flag
    }
  else
    {
      if (dat->from_version >= R_2004)
        bit_downconvert_CMC (dat, color);
      if (dat->version < R_13b1)
        bit_write_RS (dat, color->index);
      else
        bit_write_BS (dat, color->index);
    }
}

/** Read entity color (2004+) (truecolor rgb and alpha support)
 *  Does also references, DBCOLOR lookups.
 */
void
bit_read_ENC (Bit_Chain *dat, Bit_Chain *hdl_dat, Bit_Chain *str_dat,
              Dwg_Color *restrict color)
{
  color->index = bit_read_BS (dat);
  if (dat->from_version >= R_2004)
    {
      uint16_t flag = (((uint32_t)color->index) >> 8) & 0xff;
      color->index &= 0x1ff;
      if (flag & 0x80)
        color->rgb = bit_read_BL (dat); // ODA bug, documented as BS
      if (flag & 0x40)
        {
          color->handle = (BITCODE_H)calloc (1, sizeof (Dwg_Object_Ref));
          if (!color->handle)
            {
              loglevel = dat->opts & DWG_OPTS_LOGLEVEL;
              LOG_ERROR ("Out of memory");
              return;
            }
          bit_read_H (hdl_dat, &(color->handle->handleref)); // => DBCOLOR
          // else defer to dwg_decode_common_entity_handle_data ()
        }
      if (flag & 0x20)
        {
          BITCODE_BL alpha = bit_read_BL (dat);
          color->alpha_type = alpha & 0xff; // 0, 1 or 3
          color->alpha = alpha >> 8;
        }
      color->flag = (uint16_t)flag;
    }
}

/** Write entity color (2004+)
 */
void
bit_write_ENC (Bit_Chain *dat, Bit_Chain *hdl_dat, Bit_Chain *str_dat,
               Dwg_Color *restrict color)
{
  uint16_t flag = color->flag;

  bit_write_BS (dat, (color->index & 0x1ff) | (flag << 8));
  if (dat->version >= R_2004)
    {
      if (flag & 0x20)
        bit_write_BL (dat, color->alpha);
      if (!(flag & 0x40) && (flag & 0x80))
        bit_write_BL (dat, color->rgb);
      // ?? wide?
      if ((flag & 0x41) == 0x41)
        bit_write_T (str_dat, color->name);
      if ((flag & 0x42) == 0x42)
        bit_write_T (str_dat, color->book_name);
      if (flag & 0x40)
        bit_write_H (hdl_dat, &(color->handle->handleref)); // => DBCOLOR
    }
}

/** Search for a sentinel; if found, positions "dat->byte" immediately after it
    and returns -1
 */
int
bit_search_sentinel (Bit_Chain *dat, const unsigned char sentinel[16])
{
  size_t i, j;

  if (dat->size < 16) // too short
    return 0;
  for (i = 0; i <= dat->size - 16; i++)
    {
      for (j = 0; j < 16; j++)
        {
          if (dat->chain[i + j] != sentinel[j])
            break;
        }
      if (j == 16)
        {
          dat->byte = i + j;
          dat->bit = 0;
          return -1;
        }
    }
  return 0;
}

void
bit_chain_init (Bit_Chain *dat, const size_t size)
{
#ifdef DWG_HAVE_MMAP
  // A chain that owns a mapping is never re-allocated (that would orphan the
  // mapped file region); we only grow it if it is too small.
  if ((dat->opts & DWG_OPTS_MMAP) && dat->mapped)
    {
      if (size > dat->size)
        bit_chain_alloc_size (dat, size - dat->size);
      return;
    }
#endif
  GCC14_DIAG_IGNORE (-Wanalyzer-malloc-leak)
  if (size > MAX_MEM_ALLOC)
    {
      loglevel = dat->opts & DWG_OPTS_LOGLEVEL;
      LOG_ERROR ("Out of memory");
#ifdef DWG_ABORT
      abort ();
#else
      return;
#endif
    }
  dat->chain = (unsigned char *)calloc (size, 1);
  if (!dat->chain)
    {
      loglevel = dat->opts & DWG_OPTS_LOGLEVEL;
      LOG_ERROR ("Out of memory");
#ifdef DWG_ABORT
      abort ();
#else
      return;
#endif
    }
  GCC14_DIAG_RESTORE
  dat->size = size;
  dat->byte = 0;
  dat->bit = 0;
}

void
bit_chain_init_dat (Bit_Chain *restrict dat, const size_t size,
                    const Bit_Chain *restrict from_dat)
{
  bit_chain_init (dat, size);
  bit_chain_set_version (dat, from_dat);
}

/*
 * Allocates or adds more memory space for bit_chain
 * adds a 1kB page.
 */
void
bit_chain_alloc_size (Bit_Chain *dat, const size_t size)
{
#ifdef DWG_HAVE_MMAP
  if ((dat->opts & DWG_OPTS_MMAP) && dat->mapped)
    {
      unsigned char *chain;
      size_t old_size;
      size_t new_size;
      int fd;

      old_size = dat->size;
      if (!dat->fh || size > MAX_MEM_ALLOC || old_size > MAX_MEM_ALLOC - size)
        {
          loglevel = dat->opts & DWG_OPTS_LOGLEVEL;
          LOG_ERROR ("Out of memory");
#  ifdef DWG_ABORT
          abort ();
#  else
          return;
#  endif
        }
      // callers rely on dat->size being increased by at least size, so never
      // grow less than that (bit_write_* compute the exact shortfall here).
      new_size = old_size + size;
      // additionally double like glibc's realloc(), to keep the number of
      // remaps (and re-faulted pages) O(log n) for big files. but cap it at
      // ~2x the content written so far: reservation-style callers keep
      // calling this with small sizes while the content catches up, and an
      // uncapped doubling would bloat the file to MAX_MEM_ALLOC.
      if (old_size)
        {
          size_t max_headroom = (dat->byte > (MAX_MEM_ALLOC - 4096) / 2)
                                    ? MAX_MEM_ALLOC
                                    : dat->byte * 2 + 4096;
          if (new_size < old_size * 2 && old_size * 2 <= max_headroom
              && old_size * 2 <= MAX_MEM_ALLOC)
            new_size = old_size * 2;
        }
      if (new_size <= dat->mapped)
        {
          // fits the existing mapping (and file), e.g. after the r2000
          // dat->size = dat->byte trim: just extend the visible size, no
          // remap. also keeps ftruncate() from ever shrinking the file.
          dat->size = new_size;
          return;
        }
      // the file content is preserved: the mapping stays on the same fd and
      // ftruncate() only extends it.
      fd = fileno (dat->fh);
      if (fd < 0 || ftruncate (fd, new_size))
        {
          loglevel = dat->opts & DWG_OPTS_LOGLEVEL;
          LOG_ERROR ("ftruncate failed with %s", strerror (errno));
#  ifdef DWG_ABORT
          abort ();
#  else
          return;
#  endif
        }
      if (dat->chain && dat->mapped)
        {
          if (munmap (dat->chain, dat->mapped))
            {
              loglevel = dat->opts & DWG_OPTS_LOGLEVEL;
              LOG_ERROR ("unmap failed with %s", strerror (errno));
#  ifdef DWG_ABORT
              abort ();
#  else
              return;
#  endif
            }
          dat->chain = NULL;
          dat->size = 0;
          dat->mapped = 0;
        }
      chain = (unsigned char *)mmap (NULL, new_size, PROT_READ | PROT_WRITE,
                                     MAP_SHARED, fd, 0L);
      if (!chain || chain == MAP_FAILED)
        {
          loglevel = dat->opts & DWG_OPTS_LOGLEVEL;
          LOG_ERROR ("mmap failed with %s", strerror (errno));
#  ifdef DWG_ABORT
          abort ();
#  else
          return;
#  endif
        }
      dat->chain = chain;
      dat->size = new_size;
      dat->mapped = new_size;
      return;
    }
#endif
  if (dat->size == 0 || !dat->chain)
    {
      bit_chain_init (dat, size);
    }
  else
    {
      unsigned char *tmp;
      if (dat->size + size > MAX_MEM_ALLOC || dat->byte > MAX_MEM_ALLOC
          || size >= MAX_MEM_ALLOC)
        {
          loglevel = dat->opts & DWG_OPTS_LOGLEVEL;
          LOG_ERROR ("Out of memory");
#ifdef DWG_ABORT
          abort ();
#else
          return;
#endif
        }
      tmp = (unsigned char *)realloc (dat->chain, dat->size + size);
      if (tmp)
        dat->chain = tmp;
      else
        {
          loglevel = dat->opts & DWG_OPTS_LOGLEVEL;
          LOG_ERROR ("Out of memory");
#ifdef DWG_ABORT
          abort ();
#else
          return;
#endif
        }
      memset (&dat->chain[dat->size], 0, size);
      dat->size += size;
    }
}

void
bit_chain_alloc (Bit_Chain *dat)
{
  bit_chain_alloc_size (dat, CHAIN_BLOCK);
}

void
bit_chain_free (Bit_Chain *dat)
{
  if (dat->chain)
    {
#ifdef DWG_HAVE_MMAP
      // chain owns a mapping (base pointer): unmap, never free
      if (dat->mapped)
        {
          munmap (dat->chain, dat->mapped);
          dat->mapped = 0;
        }
      else
#endif
        free (dat->chain);
      dat->chain = NULL;
    }
  dat->size = 0;
}

void
bit_print (Bit_Chain *dat, size_t size)
{
  unsigned char sig;
  size_t i, j;

  fprintf (stderr,
           "---------------------------------------------------------");
  if (size > (dat->size - dat->byte))
    size = dat->size - dat->byte;
  for (i = 0; i < size; i++)
    {
      if (i % 16 == 0)
        fprintf (stderr,
                 "\n[0x%04X]: ", (unsigned int)(dat->byte + i) & 0xffffffff);
      fprintf (stderr, "%02X ", (unsigned char)dat->chain[dat->byte + i]);
      if (i % 16 == 15)
        for (j = i - 15; j <= i; j++)
          {
            sig = dat->chain[dat->byte + j];
            fprintf (stderr, "%c", sig >= ' ' && sig < 128 ? sig : '.');
          }
    }
  fprintf (stderr,
           "\n---------------------------------------------------------\n");
}

// The i-th bit of a string.
// 0b1000_0000,0 >> 8 = 1
#define BIT(b, i) (((b)[(i) / 8] & (0x80 >> (i) % 8)) >> (7 - (i) % 8))

void
bit_write_bits (Bit_Chain *restrict dat, const BITCODE_TF bits, size_t numbits)
{
  // BITCODE_TF p = (BITCODE_TF)bits;
  unsigned char *last;
  size_t i = 0;
  if (!bits || !numbits)
    return;
  for (; i < (numbits / 8); i++)
    bit_write_RC (dat, bits[i]);
  last = &bits[numbits / 8];
  for (i = 0; i < (numbits % 8); i++)
    bit_write_B (dat, BIT (last, i));
}

void
bit_write_bits1 (Bit_Chain *restrict dat, const char *restrict bits)
{
  char *p = (char *)bits;
  for (; *p; p++)
    {
      if (*p == '0' || *p == '1')
        bit_write_B (dat, *p != '0');
      else
        {
          HANDLER (OUTPUT, "ERROR: Invalid binary input %s\n", p);
          return;
        }
    }
}

// accept a string of hex bytes with optional whitespace
long
bit_write_hexbits (Bit_Chain *restrict dat, const char *restrict bytes)
{
  char *p = (char *)bytes;
  long len = 0;
  unsigned char b = '\0';

  for (; *p; p++)
    {
      if (*p != ' ' && *p != '\n')
        {
          len++;
          if (*p >= 'a' && *p <= 'f')
            {
              if (len % 2)
                b = (*p + 10 - 'a') << 4;
              else
                bit_write_RC (dat, b + *p + 10 - 'a');
            }
          else if (*p >= 'A' && *p <= 'F')
            {
              if (len % 2)
                b = (*p + 10 - 'A') << 4;
              else
                bit_write_RC (dat, b + *p + 10 - 'A');
            }
          else if (*p >= '0' && *p <= '9')
            {
              if (len % 2)
                b = (*p - '0') << 4;
              else
                bit_write_RC (dat, b + *p - '0');
            }
          else
            {
              HANDLER (OUTPUT, "ERROR: Invalid hex input %s\n", p);
              return 0;
            }
        }
    }
  return len;
}

void
bit_print_bits (unsigned char *bits, size_t bitsize)
{
  for (size_t i = 0; i < bitsize; i++)
    {
      unsigned char bit = i % 8;
      unsigned char result = (bits[i / 8] & (0x80 >> bit)) >> (7 - bit);
      // if (i && (i % 8 == 0)) printf(" ");
      printf ("%d", result ? 1 : 0);
    }
  printf ("\n");
}

void
bit_fprint_bits (FILE *fp, unsigned char *bits, size_t bitsize)
{
  for (size_t i = 0; i < bitsize; i++)
    {
      unsigned char bit = i % 8;
      unsigned char result = (bits[i / 8] & (0x80 >> bit)) >> (7 - bit);
      /*if (i && !bit) HANDLER (fp, " ");*/
      HANDLER (fp, "%d", result ? 1 : 0);
      // fprintf (fp, "%d", BIT (bits, i) ? 1 : 0);
    }
}

void
bit_explore_chain (Bit_Chain *dat, size_t from, size_t size)
{
  unsigned char c;
  size_t i, ob;

  if (from + size > dat->size)
    size = dat->size - from;
  ob = dat->byte;
  dat->byte = from;
  if (from % 16 != 0)
    printf ("\n[0x%04" PRI_SIZE_T_MODIFIER "X]: ", from);
  for (i = from; i < from + size; i++)
    {
      if (i % 16 == 0)
        printf ("\n[0x%04" PRI_SIZE_T_MODIFIER "X]: ", i);
      c = bit_read_RC (dat);
      printf ("%02x", c);
    }
  dat->byte = ob;
  puts ("");
}

uint16_t
bit_calc_CRC (const uint16_t seed, unsigned char *addr, size_t len)
{
  unsigned char al;
  uint16_t dx = seed;

  static const uint16_t crctable[256] = {
    0x0000, 0xC0C1, 0xC181, 0x0140, 0xC301, 0x03C0, 0x0280, 0xC241, 0xC601,
    0x06C0, 0x0780, 0xC741, 0x0500, 0xC5C1, 0xC481, 0x0440, 0xCC01, 0x0CC0,
    0x0D80, 0xCD41, 0x0F00, 0xCFC1, 0xCE81, 0x0E40, 0x0A00, 0xCAC1, 0xCB81,
    0x0B40, 0xC901, 0x09C0, 0x0880, 0xC841, 0xD801, 0x18C0, 0x1980, 0xD941,
    0x1B00, 0xDBC1, 0xDA81, 0x1A40, 0x1E00, 0xDEC1, 0xDF81, 0x1F40, 0xDD01,
    0x1DC0, 0x1C80, 0xDC41, 0x1400, 0xD4C1, 0xD581, 0x1540, 0xD701, 0x17C0,
    0x1680, 0xD641, 0xD201, 0x12C0, 0x1380, 0xD341, 0x1100, 0xD1C1, 0xD081,
    0x1040, 0xF001, 0x30C0, 0x3180, 0xF141, 0x3300, 0xF3C1, 0xF281, 0x3240,
    0x3600, 0xF6C1, 0xF781, 0x3740, 0xF501, 0x35C0, 0x3480, 0xF441, 0x3C00,
    0xFCC1, 0xFD81, 0x3D40, 0xFF01, 0x3FC0, 0x3E80, 0xFE41, 0xFA01, 0x3AC0,
    0x3B80, 0xFB41, 0x3900, 0xF9C1, 0xF881, 0x3840, 0x2800, 0xE8C1, 0xE981,
    0x2940, 0xEB01, 0x2BC0, 0x2A80, 0xEA41, 0xEE01, 0x2EC0, 0x2F80, 0xEF41,
    0x2D00, 0xEDC1, 0xEC81, 0x2C40, 0xE401, 0x24C0, 0x2580, 0xE541, 0x2700,
    0xE7C1, 0xE681, 0x2640, 0x2200, 0xE2C1, 0xE381, 0x2340, 0xE101, 0x21C0,
    0x2080, 0xE041, 0xA001, 0x60C0, 0x6180, 0xA141, 0x6300, 0xA3C1, 0xA281,
    0x6240, 0x6600, 0xA6C1, 0xA781, 0x6740, 0xA501, 0x65C0, 0x6480, 0xA441,
    0x6C00, 0xACC1, 0xAD81, 0x6D40, 0xAF01, 0x6FC0, 0x6E80, 0xAE41, 0xAA01,
    0x6AC0, 0x6B80, 0xAB41, 0x6900, 0xA9C1, 0xA881, 0x6840, 0x7800, 0xB8C1,
    0xB981, 0x7940, 0xBB01, 0x7BC0, 0x7A80, 0xBA41, 0xBE01, 0x7EC0, 0x7F80,
    0xBF41, 0x7D00, 0xBDC1, 0xBC81, 0x7C40, 0xB401, 0x74C0, 0x7580, 0xB541,
    0x7700, 0xB7C1, 0xB681, 0x7640, 0x7200, 0xB2C1, 0xB381, 0x7340, 0xB101,
    0x71C0, 0x7080, 0xB041, 0x5000, 0x90C1, 0x9181, 0x5140, 0x9301, 0x53C0,
    0x5280, 0x9241, 0x9601, 0x56C0, 0x5780, 0x9741, 0x5500, 0x95C1, 0x9481,
    0x5440, 0x9C01, 0x5CC0, 0x5D80, 0x9D41, 0x5F00, 0x9FC1, 0x9E81, 0x5E40,
    0x5A00, 0x9AC1, 0x9B81, 0x5B40, 0x9901, 0x59C0, 0x5880, 0x9841, 0x8801,
    0x48C0, 0x4980, 0x8941, 0x4B00, 0x8BC1, 0x8A81, 0x4A40, 0x4E00, 0x8EC1,
    0x8F81, 0x4F40, 0x8D01, 0x4DC0, 0x4C80, 0x8C41, 0x4400, 0x84C1, 0x8581,
    0x4540, 0x8701, 0x47C0, 0x4680, 0x8641, 0x8201, 0x42C0, 0x4380, 0x8341,
    0x4100, 0x81C1, 0x8081, 0x4040
  };

  for (; len > 0; len--)
    {
      al = (unsigned char)((*addr) ^ ((unsigned char)(dx & 0xFF)));
      dx = ((dx >> 8) & 0xFF) ^ crctable[al];
      addr++;
    }
  return dx;
}

uint32_t
bit_calc_CRC32 (const uint32_t seed, unsigned char *addr, size_t len)
{

  static const uint32_t crctable[256] = {
    0x00000000, 0x77073096, 0xee0e612c, 0x990951ba, 0x076dc419, 0x706af48f,
    0xe963a535, 0x9e6495a3, 0x0edb8832, 0x79dcb8a4, 0xe0d5e91e, 0x97d2d988,
    0x09b64c2b, 0x7eb17cbd, 0xe7b82d07, 0x90bf1d91, 0x1db71064, 0x6ab020f2,
    0xf3b97148, 0x84be41de, 0x1adad47d, 0x6ddde4eb, 0xf4d4b551, 0x83d385c7,
    0x136c9856, 0x646ba8c0, 0xfd62f97a, 0x8a65c9ec, 0x14015c4f, 0x63066cd9,
    0xfa0f3d63, 0x8d080df5, 0x3b6e20c8, 0x4c69105e, 0xd56041e4, 0xa2677172,
    0x3c03e4d1, 0x4b04d447, 0xd20d85fd, 0xa50ab56b, 0x35b5a8fa, 0x42b2986c,
    0xdbbbc9d6, 0xacbcf940, 0x32d86ce3, 0x45df5c75, 0xdcd60dcf, 0xabd13d59,
    0x26d930ac, 0x51de003a, 0xc8d75180, 0xbfd06116, 0x21b4f4b5, 0x56b3c423,
    0xcfba9599, 0xb8bda50f, 0x2802b89e, 0x5f058808, 0xc60cd9b2, 0xb10be924,
    0x2f6f7c87, 0x58684c11, 0xc1611dab, 0xb6662d3d, 0x76dc4190, 0x01db7106,
    0x98d220bc, 0xefd5102a, 0x71b18589, 0x06b6b51f, 0x9fbfe4a5, 0xe8b8d433,
    0x7807c9a2, 0x0f00f934, 0x9609a88e, 0xe10e9818, 0x7f6a0dbb, 0x086d3d2d,
    0x91646c97, 0xe6635c01, 0x6b6b51f4, 0x1c6c6162, 0x856530d8, 0xf262004e,
    0x6c0695ed, 0x1b01a57b, 0x8208f4c1, 0xf50fc457, 0x65b0d9c6, 0x12b7e950,
    0x8bbeb8ea, 0xfcb9887c, 0x62dd1ddf, 0x15da2d49, 0x8cd37cf3, 0xfbd44c65,
    0x4db26158, 0x3ab551ce, 0xa3bc0074, 0xd4bb30e2, 0x4adfa541, 0x3dd895d7,
    0xa4d1c46d, 0xd3d6f4fb, 0x4369e96a, 0x346ed9fc, 0xad678846, 0xda60b8d0,
    0x44042d73, 0x33031de5, 0xaa0a4c5f, 0xdd0d7cc9, 0x5005713c, 0x270241aa,
    0xbe0b1010, 0xc90c2086, 0x5768b525, 0x206f85b3, 0xb966d409, 0xce61e49f,
    0x5edef90e, 0x29d9c998, 0xb0d09822, 0xc7d7a8b4, 0x59b33d17, 0x2eb40d81,
    0xb7bd5c3b, 0xc0ba6cad, 0xedb88320, 0x9abfb3b6, 0x03b6e20c, 0x74b1d29a,
    0xead54739, 0x9dd277af, 0x04db2615, 0x73dc1683, 0xe3630b12, 0x94643b84,
    0x0d6d6a3e, 0x7a6a5aa8, 0xe40ecf0b, 0x9309ff9d, 0x0a00ae27, 0x7d079eb1,
    0xf00f9344, 0x8708a3d2, 0x1e01f268, 0x6906c2fe, 0xf762575d, 0x806567cb,
    0x196c3671, 0x6e6b06e7, 0xfed41b76, 0x89d32be0, 0x10da7a5a, 0x67dd4acc,
    0xf9b9df6f, 0x8ebeeff9, 0x17b7be43, 0x60b08ed5, 0xd6d6a3e8, 0xa1d1937e,
    0x38d8c2c4, 0x4fdff252, 0xd1bb67f1, 0xa6bc5767, 0x3fb506dd, 0x48b2364b,
    0xd80d2bda, 0xaf0a1b4c, 0x36034af6, 0x41047a60, 0xdf60efc3, 0xa867df55,
    0x316e8eef, 0x4669be79, 0xcb61b38c, 0xbc66831a, 0x256fd2a0, 0x5268e236,
    0xcc0c7795, 0xbb0b4703, 0x220216b9, 0x5505262f, 0xc5ba3bbe, 0xb2bd0b28,
    0x2bb45a92, 0x5cb36a04, 0xc2d7ffa7, 0xb5d0cf31, 0x2cd99e8b, 0x5bdeae1d,
    0x9b64c2b0, 0xec63f226, 0x756aa39c, 0x026d930a, 0x9c0906a9, 0xeb0e363f,
    0x72076785, 0x05005713, 0x95bf4a82, 0xe2b87a14, 0x7bb12bae, 0x0cb61b38,
    0x92d28e9b, 0xe5d5be0d, 0x7cdcefb7, 0x0bdbdf21, 0x86d3d2d4, 0xf1d4e242,
    0x68ddb3f8, 0x1fda836e, 0x81be16cd, 0xf6b9265b, 0x6fb077e1, 0x18b74777,
    0x88085ae6, 0xff0f6a70, 0x66063bca, 0x11010b5c, 0x8f659eff, 0xf862ae69,
    0x616bffd3, 0x166ccf45, 0xa00ae278, 0xd70dd2ee, 0x4e048354, 0x3903b3c2,
    0xa7672661, 0xd06016f7, 0x4969474d, 0x3e6e77db, 0xaed16a4a, 0xd9d65adc,
    0x40df0b66, 0x37d83bf0, 0xa9bcae53, 0xdebb9ec5, 0x47b2cf7f, 0x30b5ffe9,
    0xbdbdf21c, 0xcabac28a, 0x53b39330, 0x24b4a3a6, 0xbad03605, 0xcdd70693,
    0x54de5729, 0x23d967bf, 0xb3667a2e, 0xc4614ab8, 0x5d681b02, 0x2a6f2b94,
    0xb40bbe37, 0xc30c8ea1, 0x5a05df1b, 0x2d02ef8d
  };

  uint32_t invertedCrc = ~seed;
  while (len--)
    {
      uint8_t byte = *addr++;
      invertedCrc = (invertedCrc >> 8) ^ crctable[(invertedCrc ^ byte) & 0xff];
    }
  return ~invertedCrc;
}

bool
does_cross_unicode_datversion (Bit_Chain *restrict dat)
{
  if ((dat->version < R_2007 && dat->from_version >= R_2007)
      || (dat->version >= R_2007 && dat->from_version < R_2007))
    return true;
  else
    return false;
}

/* Append the whole content of tmp_data (0-byte) to dat (at datpos),
   and reset tmp_dat pos to 0.
   WARN: This might change dat->chain  */
void
bit_copy_chain (Bit_Chain *restrict dat, Bit_Chain *restrict tmp_dat)
{
  size_t dat_bits = bit_position (tmp_dat);
  size_t size = tmp_dat->byte; // bits should be 0
  // assert (dat->chain != tmp_dat->chain);
  if (dat->chain == tmp_dat->chain)
    {
      LOG_ERROR ("bit_copy_chain: dat->chain == tmp_dat->chain");
      return;
    }
  if (dat->byte + size > dat->size)
    bit_chain_alloc_size (dat, size);
  if (dat->byte + size > dat->size)
    return;
  // check if both dat's are byte aligned (handles are)
  if (!dat->bit && !tmp_dat->bit)
    {
      memcpy (&dat->chain[dat->byte], &tmp_dat->chain[0], size);
      dat->byte += size;
    }
  else
    {
      size_t i;
      bit_set_position (tmp_dat, 0);
      for (i = 0; i < size; i++)
        {
          bit_write_RC (dat, bit_read_RC (tmp_dat));
        }
      // should be dead-code
      for (i = 0; i < dat_bits % 8; i++)
        {
          bit_write_B (dat, bit_read_B (tmp_dat));
        }
    }
  bit_set_position (tmp_dat, 0);
}

/*  destlen = strlen(src) / 2;
    if ((written = in_hex2bin (malloc (destlen), src, destlen)) != destlen)
      error

    TODO: optimize for the typical line len 254 (destlen 127)

    benchmarks:
      checked hex2bin:   0.624826 sec (if < >)...
       sscanf hex2bin:	20.150780 sec
      lookup2 hex2bin:	 0.162167 sec (124x faster)
 */
size_t
in_hex2bin (unsigned char *restrict dest, char *restrict src, size_t destlen)
{
#if 0
  // Reference implementation (the #else lookup path below is what's used).
  // Decodes two hex nibbles per byte by hand, without scanf; assumes src holds
  // at least 2*destlen hex chars per the caller's contract (a non-hex char,
  // incl. NUL, stops early and returns the count decoded so far).
  char *pos = (char *)src;
  for (size_t i = 0; i < destlen; i++)
    {
      unsigned char b = 0;
      for (int n = 0; n < 2; n++)
        {
          const char ch = pos[n];
          int d;
          if (ch >= '0' && ch <= '9')
            d = ch - '0';
          else if (ch >= 'A' && ch <= 'F')
            d = ch - 'A' + 10;
          else if (ch >= 'a' && ch <= 'f')
            d = ch - 'a' + 10;
          else
            return i;
          b = (unsigned char)((b << 4) | d);
        }
      dest[i] = b;
      pos += 2;
    }
  return destlen;
#else
  char *pos = (char *)src;
  // 124x faster, but no error checks.
  // src must consist of valid uppercase hex chars only
  static const unsigned char h2b_lookup[] = {
    0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, // 01234567
    0x08, 0x09, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, // 89:;<=>?
    0x00, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f, 0x00, // @ABCDEFG
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, // ...
  };
  const char *_end = pos + (destlen << 1);
  if (!pos)
    return 0;
  /* slower
  const char *_end4 = pos + ((destlen << 1) & ~0x3);
  const int64_t magic = INT64_C(0x1001001000000000);
  uint32_t *d32 = (uint32_t*)dest;
  while (pos < _end4) {
    uint32_t in;
    uint64_t v, x;
    memcpy (&in, pos, 4);
    v = in;
    x = (((0x00404040 & v) >> 6) * 9) + (v & 0x000F0F0F); // do 3
    x = (((uint64_t)((int64_t)x * magic)) >> 48) & ~15;   // bswap and pack
    v = ((v >> 30) * 9) + ((v >> 24) & 0x0F);             // do the 4th
    *d32++ = (x | v);
    pos += 4;
  }*/
  while (pos < _end)
    {
      unsigned char v1;
      unsigned char v2;
#  ifndef NDEBUG
      unsigned char p0 = (pos[0] & 0x1F) ^ 0x10;
      unsigned char p1 = (pos[1] & 0x1F) ^ 0x10;
      if (p0 > 22 || p1 > 22                             // oob
          || (p0 > 9 && p0 < 17) || (p1 > 9 && p1 < 17)) // or hole
        {
          loglevel = 1;
          LOG_ERROR ("Invalid hex string member %c%c", pos[0], pos[1]);
          return 0;
        }
#  endif
      v1 = h2b_lookup[(pos[0] & 0x1F) ^ 0x10];
      v2 = h2b_lookup[(pos[1] & 0x1F) ^ 0x10];
      *dest++ = (v1 << 4 | v2);
      pos += 2;
    }
  return destlen;
#endif
}

bool
bit_TF_contains_high (const char *s, size_t len)
{
  for (size_t i = 0; i < len; i++)
    if ((unsigned char)s[i] > 0x7f)
      return true;
  return false;
}
