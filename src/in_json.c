/*****************************************************************************/
/*  LibreDWG - free implementation of the DWG file format                    */
/*                                                                           */
/*  Copyright (C) 2020-2025 Free Software Foundation, Inc.                   */
/*                                                                           */
/*  This library is free software, licensed under the terms of the GNU       */
/*  General Public License as published by the Free Software Foundation,     */
/*  either version 3 of the License, or (at your option) any later version.  */
/*  You should have received a copy of the GNU General Public License        */
/*  along with this program.  If not, see <http://www.gnu.org/licenses/>.    */
/*****************************************************************************/

/*
 * in_json.c: parse JSON via jsmn/jsmn.h
 * written by Reini Urban
 */

#include "config.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <math.h>
#include <errno.h>
#include <limits.h>

#define IS_ENCODER
#define IS_JSON
#include "common.h"
#include "importer.h"
#include "bits.h"
#include "dwg.h"
#include "hash.h"
#include "decode.h"
#include "dynapi.h"
#include "classes.h"
#include "in_json.h"
#include "free.h"

#define DWG_LOGLEVEL loglevel
#include "logging.h"

#include "in_dxf.h"

// not exported
#define JSMN_STATIC
// probably not needed in the final version (counting keys)
#undef JSMN_PARENT_LINKS
// our files are bigger than 8000
// In strict mode primitive must be followed by "," or "}" or "]";
// comma/object/array
// In strict mode an object or array can't become a key
// In strict mode primitives are: numbers and booleans
#undef JSMN_STRICT
#if defined(HAVE_JSMN_JSMN_H)
#  include <jsmn/jsmn.h>
#elif defined(HAVE_JSMN_H)
#  include <jsmn.h>
#else
#  include "../jsmn/jsmn.h"
#endif

typedef struct jsmntokens
{
  unsigned int index;
  jsmntok_t *tokens;
  long num_tokens;
} jsmntokens_t;

/* The dynapi setters copy f->size bytes from the value. Give them an integer
   of the size of the field, else a big-endian host copies the wrong bytes of
   a uint32_t. */
typedef union
{
  uint8_t c;
  uint16_t s;
  uint32_t l;
} json_uint_t;

static const void *
json_uint_ptr (json_uint_t *restrict u, const uint32_t num, const size_t size)
{
  if (size == 1)
    {
      u->c = (uint8_t)num;
      return &u->c;
    }
  if (size == 2)
    {
      u->s = (uint16_t)num;
      return &u->s;
    }
  u->l = num;
  return &u->l;
}

/* by name: the jsmntype_t values differ between jsmn versions (1-4 or bits) */
static const char *
json_typename (const jsmntype_t type)
{
  switch (type)
    {
    case JSMN_OBJECT:
      return "OBJECT";
    case JSMN_ARRAY:
      return "ARRAY";
    case JSMN_STRING:
      return "STRING";
    case JSMN_PRIMITIVE:
      return "PRIMITIVE";
    default:
      return "UNDEFINED";
    }
}

/* the current version per spec block */
static unsigned int cur_ver = 0;
static char *created_by;
static Bit_Chain *g_dat;

#define json_expect(tokens, typ)                                              \
  if (tokens->tokens[tokens->index].type != JSMN_##typ)                       \
  return DWG_ERR_INVALIDTYPE

/*--------------------------------------------------------------------------------
 * MACROS
 */

#define ACTION injson

/******************************************************************/
#define _FIELD_FLOAT(nam, type)                                               \
  else if (strEQc (key, #nam))                                                \
  {                                                                           \
    _obj->nam = (BITCODE_##type)json_float (dat, tokens);                     \
    LOG_TRACE (#nam ": " FORMAT_##type "\n", _obj->nam)                       \
  }
#define _FIELD_LONG(nam, type)                                                \
  else if (strEQc (key, #nam))                                                \
  {                                                                           \
    _obj->nam = (BITCODE_##type)json_long (dat, tokens);                      \
    LOG_TRACE (#nam ": " FORMAT_##type "\n", _obj->nam);                      \
  }
#define SUB_FIELD_LONG(o, nam, type)                                          \
  else if (strEQc (key, #nam))                                                \
  {                                                                           \
    _obj->o.nam = (BITCODE_##type)json_long (dat, tokens);                    \
    LOG_TRACE (#nam ": " FORMAT_##type "\n", _obj->o.nam);                    \
  }
#define _FIELD_LONGT(nam, type, fmt)                                          \
  else if (strEQc (key, #nam))                                                \
  {                                                                           \
    _obj->nam = (BITCODE_##type)json_long (dat, tokens);                      \
    LOG_TRACE (#nam ": " FORMAT_##fmt "\n", _obj->nam);                       \
  }
#define _FIELD_LONGLONG(nam, type)                                            \
  else if (strEQc (key, #nam))                                                \
  {                                                                           \
    _obj->nam = (BITCODE_##type)json_longlong (dat, tokens);                  \
    LOG_TRACE (#nam ": " FORMAT_##type "\n", _obj->nam);                      \
  }
#define _FIELD_LONGLONGT(nam, type, fmt)                                      \
  else if (strEQc (key, #nam))                                                \
  {                                                                           \
    _obj->nam = (BITCODE_##type)json_longlong (dat, tokens);                  \
    LOG_TRACE (#nam ": " FORMAT_##fmt "\n", _obj->nam);                       \
  }
#define FIELD_TFF(nam, len, dxf)                                              \
  else if (strEQc (key, #nam))                                                \
  {                                                                           \
    char *s = json_string (dat, tokens);                                      \
    if (s)                                                                    \
      {                                                                       \
        size_t slen = strlen (s);                                             \
        memcpy (&_obj->nam, s, MIN (len, slen));                              \
        LOG_TRACE (#nam ": \"%.*s\"\n", len, _obj->nam);                      \
        free (s);                                                             \
      }                                                                       \
    else                                                                      \
      {                                                                       \
        LOG_TRACE (#nam ": NULL\n");                                          \
      }                                                                       \
  }
#define FIELD_TFFx(nam, len, dxf)                                             \
  else if (strEQc (key, #nam))                                                \
  {                                                                           \
    size_t slen;                                                              \
    unsigned char *s = json_binary (dat, tokens, #nam, &slen);                \
    if (s)                                                                    \
      {                                                                       \
        slen = MIN (len, slen);                                               \
        memcpy (&_obj->nam, s, slen);                                         \
        LOG_TRACE (#nam ": \"%.*s\"\n", (int)slen, _obj->nam);                \
        free (s);                                                             \
      }                                                                       \
  }
#define FIELD_BINARY(nam, lenf, dxf)                                          \
  else if (strEQc (key, #nam))                                                \
  {                                                                           \
    size_t slen;                                                              \
    _obj->nam = json_binary (dat, tokens, #nam, &slen);                       \
    _obj->lenf = slen & 0xFFFFFFFF;                                           \
    JSON_TOKENS_CHECK_OVERFLOW_ERR                                            \
  }
// clang-format off
#define FIELD_T(nam, dxf)                                                     \
  else if (strEQc (key, #nam))                                                \
  {                                                                           \
    LOG_TRACE (#nam ": \"%.*s\"\n", t->end - t->start,                        \
               &dat->chain[t->start]);                                        \
    if (t->type == JSMN_STRING)                                               \
      {                                                                       \
        free (_obj->nam);                                                     \
        _obj->nam = json_T (dat, tokens);                                     \
      }                                                                       \
    else                                                                      \
      {                                                                       \
        free (_obj->nam);                                                     \
        _obj->nam = NULL;                                                     \
        json_advance_unknown (dat, tokens, t->type, 0);                       \
      }                                                                       \
    JSON_TOKENS_CHECK_OVERFLOW_ERR                                            \
  }
// clang-format on
#define FIELD_T32(nam, dxf)                                                   \
  else if (strEQc (key, #nam))                                                \
  {                                                                           \
    LOG_TRACE (#nam ": \"%.*s\"\n", t->end - t->start,                        \
               &dat->chain[t->start]);                                        \
    if (t->type == JSMN_STRING)                                               \
      {                                                                       \
        free (_obj->nam);                                                     \
        _obj->nam = json_T (dat, tokens);                                     \
      }                                                                       \
    else                                                                      \
      {                                                                       \
        free (_obj->nam);                                                     \
        _obj->nam = NULL;                                                     \
        json_advance_unknown (dat, tokens, t->type, 0);                       \
      }                                                                       \
    JSON_TOKENS_CHECK_OVERFLOW_ERR                                            \
  }
#define FIELD_T16(nam, dxf)                                                   \
  else if (strEQc (key, #nam))                                                \
  {                                                                           \
    LOG_TRACE (#nam ": \"%.*s\"\n", t->end - t->start,                        \
               &dat->chain[t->start]);                                        \
    if (t->type == JSMN_STRING)                                               \
      {                                                                       \
        free (_obj->nam);                                                     \
        _obj->nam = json_T (dat, tokens);                                     \
      }                                                                       \
    else                                                                      \
      {                                                                       \
        free (_obj->nam);                                                     \
        _obj->nam = NULL;                                                     \
        json_advance_unknown (dat, tokens, t->type, 0);                       \
      }                                                                       \
    JSON_TOKENS_CHECK_OVERFLOW_ERR                                            \
  }
#define FIELD_TU16(nam, dxf)                                                  \
  else if (strEQc (key, #nam))                                                \
  {                                                                           \
    LOG_TRACE (#nam ": \"%.*s\"\n", t->end - t->start,                        \
               &dat->chain[t->start]);                                        \
    if (t->type == JSMN_STRING)                                               \
      {                                                                       \
        free (_obj->nam);                                                     \
        _obj->nam = json_T (dat, tokens);                                     \
      }                                                                       \
    else                                                                      \
      {                                                                       \
        free (_obj->nam);                                                     \
        _obj->nam = NULL;                                                     \
        json_advance_unknown (dat, tokens, t->type, 0);                       \
      }                                                                       \
    JSON_TOKENS_CHECK_OVERFLOW_ERR                                            \
  }
#define FIELD_TIMERLL(nam, dxf)                                               \
  else if (strEQc (key, #nam))                                                \
  {                                                                           \
    json_TIMERLL (dat, tokens, #nam, "TIMERLL", &_obj->nam);                  \
    JSON_TOKENS_CHECK_OVERFLOW_ERR                                            \
  }

#define FIELD_B(nam, dxf) _FIELD_LONG (nam, B)
#define FIELD_BB(nam, dxf) _FIELD_LONG (nam, BB)
#define FIELD_3B(nam, dxf) _FIELD_LONG (nam, 3B)
#define FIELD_BS(nam, dxf) _FIELD_LONG (nam, BS)
#define FIELD_BL(nam, dxf) _FIELD_LONG (nam, BL)
#define FIELD_BLL(nam, dxf) _FIELD_LONG (nam, BLL)
#define FIELD_RC(nam, dxf) _FIELD_LONG (nam, RC)
#define FIELD_RCd(nam, dxf) _FIELD_LONG (nam, RCd)
#define FIELD_RCx(nam, dxf) _FIELD_LONGT (nam, RC, RCx)
#define FIELD_RS(nam, dxf) _FIELD_LONG (nam, RS)
#define FIELD_RSx(nam, dxf) _FIELD_LONGT (nam, RS, RSx)
#define FIELD_RL(nam, dxf) _FIELD_LONG (nam, RL)
#define FIELD_RLx(nam, dxf) _FIELD_LONGT (nam, RL, RLx)
#define FIELD_RLd(nam, dxf) _FIELD_LONGT (nam, RL, RLd)
#define FIELD_RLL(nam, dxf) _FIELD_LONGLONG (nam, RLL)
#define FIELD_RLLx(nam, dxf) _FIELD_LONGLONGT (nam, RLL, RLLx)
#define FIELD_HV(nam, dxf) _FIELD_LONGLONG (nam, HV)
#define FIELD_MC(nam, dxf) _FIELD_LONG (nam, MC)
#define FIELD_MS(nam, dxf) _FIELD_LONG (nam, MS)
// count key: the count is calculated from the buffer or array it counts
// (see FIELD_BINARY, FIELD_VECTOR), so the key is ignored.
#define FIELD_NUM(nam, dxf)                                                   \
  else if (strEQc (key, #nam))                                                \
  {                                                                           \
    json_long (dat, tokens);                                                  \
    JSON_TOKENS_CHECK_OVERFLOW_ERR                                            \
    LOG_TRACE (#nam ": ignored\n");                                           \
  }

#define FIELD_BD(nam, dxf) _FIELD_FLOAT (nam, BD)
#define FIELD_RD(nam, dxf) _FIELD_FLOAT (nam, RD)

// NOTE: Only for int types for now, no float. There don't exist any inlined
// float vectors
#define FIELD_VECTOR_INL(nam, typ, _size, dxf)                                \
  else if (strEQc (key, #nam) && t->type == JSMN_ARRAY && t->size == _size)   \
  {                                                                           \
    tokens->index++;                                                          \
    JSON_TOKENS_CHECK_OVERFLOW_ERR                                            \
    for (int vcount = 0; vcount < _size; vcount++)                            \
      {                                                                       \
        _obj->nam[vcount] = (BITCODE_##typ)json_long (dat, tokens);           \
        JSON_TOKENS_CHECK_OVERFLOW_ERR                                        \
        LOG_TRACE (#nam "[%d]: " FORMAT_##typ " [" #typ " %d]\n", vcount,     \
                   _obj->nam[vcount], dxf);                                   \
      }                                                                       \
  }
// e.g. FIELD_VECTOR (histories, RL, num_histories, 0)
#define FIELD_VECTOR(nam, typ, _sizef, dxf)                                   \
  else if (strEQc (key, #nam) && t->type == JSMN_ARRAY)                       \
  {                                                                           \
    _obj->nam = (BITCODE_##typ *)calloc (t->size, sizeof (BITCODE_##typ));    \
    _obj->_sizef = t->size;                                                   \
    tokens->index++;                                                          \
    JSON_TOKENS_CHECK_OVERFLOW_ERR                                            \
    for (int vcount = 0; vcount < (int)t->size; vcount++)                     \
      {                                                                       \
        _obj->nam[vcount] = (BITCODE_##typ)json_long (dat, tokens);           \
        JSON_TOKENS_CHECK_OVERFLOW_ERR                                        \
        LOG_TRACE (#nam "[%d]: " FORMAT_##typ " [" #typ " %d]\n", vcount,     \
                   _obj->nam[vcount], dxf);                                   \
      }                                                                       \
  }

#define JSON_TOKENS_CHECK_OVERFLOW(ret)                                       \
  if (tokens->index > (unsigned int)tokens->num_tokens)                       \
    {                                                                         \
      LOG_ERROR ("Unexpected end of JSON at %u of %ld tokens", tokens->index, \
                 tokens->num_tokens);                                         \
      ret;                                                                    \
    }
#define JSON_TOKENS_CHECK_OVERFLOW_LABEL(label)                               \
  JSON_TOKENS_CHECK_OVERFLOW (goto label)
#define JSON_TOKENS_CHECK_OVERFLOW_ERR                                        \
  JSON_TOKENS_CHECK_OVERFLOW (return DWG_ERR_INVALIDDWG)
#define JSON_TOKENS_CHECK_OVERFLOW_NULL                                       \
  JSON_TOKENS_CHECK_OVERFLOW (return NULL)
#define JSON_TOKENS_CHECK_OVERFLOW_VOID JSON_TOKENS_CHECK_OVERFLOW (return)

// advance until next known first-level type
// on OBJECT to end of OBJECT
// on ARRAY to end of ARRAY
// on STRING (key) get next
/* The dxfname of a class may have the ACDB prefix, which our name has not,
   or vice versa. Both are the same class. */
static int
json_same_dxfname (const char *restrict a, const char *restrict b)
{
  // case-insensitive: ODA's class dxfnames as AcDbNavisworksModelDef
  if (!strcasecmp (a, b))
    return 1;
  if (memBEGINc (a, "ACDB") && strEQ (a + 4, b))
    return 1;
  if (memBEGINc (b, "ACDB") && strEQ (b + 4, a))
    return 1;
  return 0;
}

static int
json_advance_unknown (Bit_Chain *restrict dat, jsmntokens_t *restrict tokens,
                      jsmntype_t type, int depth)
{
  const jsmntok_t *t = &tokens->tokens[tokens->index];
  int error = 0;
  JSON_TOKENS_CHECK_OVERFLOW_ERR
  if (depth > 25)
    {
      LOG_ERROR ("JSON recursion limit");
      return DWG_ERR_INVALIDDWG;
    }
  if (!depth || ((dat->opts & DWG_OPTS_LOGLEVEL) >= 3))
    LOG_TRACE ("Skip JSON %s %.*s at %u of %ld tokens\n",
               json_typename (t->type), t->end - t->start,
               &dat->chain[t->start], tokens->index, tokens->num_tokens);
  switch (t->type)
    {
    case JSMN_OBJECT:
    case JSMN_ARRAY:
      tokens->index++;
      JSON_TOKENS_CHECK_OVERFLOW_ERR
      for (int i = 0; i < t->size; i++)
        {
          if (t->type == JSMN_OBJECT)
            tokens->index++; // skip the key also
          error |= json_advance_unknown (dat, tokens, t->type, depth + 1);
        }
      return error;
    case JSMN_STRING:
    case JSMN_PRIMITIVE:
      tokens->index++;
      JSON_TOKENS_CHECK_OVERFLOW_ERR
      return error;
    case JSMN_UNDEFINED:
    default:
      return error;
    }
  return error;
}

static void
json_fixed_key (char *key, Bit_Chain *restrict dat,
                jsmntokens_t *restrict tokens)
{
  const jsmntok_t *t;
  int len;
  JSON_TOKENS_CHECK_OVERFLOW_VOID
  t = &tokens->tokens[tokens->index];
  len = t->end - t->start;
  *key = 0;
  if (t->type != JSMN_STRING)
    {
      LOG_ERROR ("Expected JSON STRING");
      json_advance_unknown (dat, tokens, t->type, 0);
      JSON_TOKENS_CHECK_OVERFLOW_VOID
      return;
    }
  if (len >= 80)
    {
      LOG_ERROR ("Overlong JSON STRING len=%d >= 80", len);
      tokens->index++;
      JSON_TOKENS_CHECK_OVERFLOW_VOID
      return;
    }
  if (len > 0)
    {
      memcpy (key, &dat->chain[t->start], len);
      key[len] = '\0';
      tokens->index++;
      JSON_TOKENS_CHECK_OVERFLOW_VOID
    }
  else
    LOG_ERROR ("Empty JSON key");
  return;
}

/* Unquotes a JSON string of srclen bytes, as written by json_cquote:
   \" to ", \\ to \, \r, \n, and \uXXXX to \U+XXXX as in bit_embed_TU.
   \u0000 ends the string. UTF-8 is kept as is.
   dest needs room for JSON_UNQUOTE_SIZE (srclen) bytes.
   Returns the length of dest. */
#define JSON_UNQUOTE_SIZE(srclen) ((srclen) + ((srclen) / 6) + 1)
static size_t
json_unquote (char *restrict dest, const unsigned char *restrict src,
              const size_t srclen)
{
  const unsigned char *s = src;
  const unsigned char *ends = src + srclen;
  char *d = dest;

  while (s < ends && *s)
    {
      const unsigned char c = *s++;
      if (c != '\\' || s >= ends)
        *d++ = (char)c;
      else if (*s == '"' || *s == '\\')
        *d++ = (char)*s++;
      else if (*s == 'r')
        {
          *d++ = '\r';
          s++;
        }
      else if (*s == 'n')
        {
          *d++ = '\n';
          s++;
        }
      else if (*s == 'u' && s + 5 <= ends)
        {
          if (!memcmp (s, "u0000", 5))
            break;
          *d++ = '\\';
          *d++ = 'U';
          *d++ = '+';
          memcpy (d, s + 1, 4);
          d += 4;
          s += 5;
        }
      else
        *d++ = (char)c;
    }
  *d = '\0';
  return (size_t)(d - dest);
}

/* The unquoted JSON string as UTF-8, unconverted. */
ATTRIBUTE_MALLOC
static char *
json_string (Bit_Chain *restrict dat, jsmntokens_t *restrict tokens)
{
  const jsmntok_t *t = &tokens->tokens[tokens->index];
  char *key = NULL;
  int len;
  JSON_TOKENS_CHECK_OVERFLOW_NULL;
  len = t->end - t->start;
  if (t->type != JSMN_STRING)
    {
      LOG_ERROR ("Expected JSON STRING");
      json_advance_unknown (dat, tokens, t->type, 0);
      JSON_TOKENS_CHECK_OVERFLOW_NULL
      return NULL;
    }
  if (memchr (&dat->chain[t->start], '\\', len))
    {
      key = (char *)malloc (JSON_UNQUOTE_SIZE (len));
      if (!key)
        goto outofmemory;
      json_unquote (key, &dat->chain[t->start], len);
    }
  else
    {
      key = (char *)malloc (len + 1);
      if (!key)
        goto outofmemory;
      memcpy (key, &dat->chain[t->start], len);
      key[len] = '\0';
    }
  tokens->index++;
  return key;
outofmemory:
  LOG_ERROR ("Out of memory");
  return NULL;
}

/* A text field: the unquoted JSON string as UTF-8 tagged string, unconverted.
   The encoder converts it. */
ATTRIBUTE_MALLOC
static BITCODE_T
json_T (Bit_Chain *restrict dat, jsmntokens_t *restrict tokens)
{
  const jsmntok_t *t = &tokens->tokens[tokens->index];
  BITCODE_T s;
  int len;
  JSON_TOKENS_CHECK_OVERFLOW_NULL;
  len = t->end - t->start;
  if (t->type != JSMN_STRING)
    {
      LOG_ERROR ("Expected JSON STRING");
      json_advance_unknown (dat, tokens, t->type, 0);
      JSON_TOKENS_CHECK_OVERFLOW_NULL
      return NULL;
    }
  if (memchr (&dat->chain[t->start], '\\', len))
    {
      s = bit_new_T (JSON_UNQUOTE_SIZE (len) - 1, CP_UTF8);
      if (!s)
        return NULL;
      s->len = (BITCODE_RL)json_unquote (s->str, &dat->chain[t->start], len);
    }
  else
    {
      s = bit_new_T (len, CP_UTF8);
      if (!s)
        return NULL;
      memcpy (s->str, &dat->chain[t->start], len);
    }
  tokens->index++;
  return s;
}

/* Converts an unquoted UTF-8 string to the raw single-byte string in the
   codepage of the dwg, as needed for EED and xdata. Not representable chars
   as \U+XXXX. Returns u8 or frees it. */
static char *
json_u8_to_tv (char *restrict u8, const BITCODE_RS codepage)
{
  BITCODE_T s;
  char *tv;
  if (!u8 || codepage == CP_UTF8 || !bit_TF_contains_high (u8, strlen (u8)))
    return u8;
  s = bit_utf8_to_T (u8);
  if (!s)
    return u8;
  tv = bit_T_to_TV (s, codepage);
  if (tv && tv != s->str)
    {
      free (u8);
      u8 = tv;
    }
  free (s);
  return u8;
}

ATTRIBUTE_MALLOC
static char *
json_fixed_string (Bit_Chain *restrict dat, const int len,
                   jsmntokens_t *restrict tokens)
{
  const jsmntok_t *t = &tokens->tokens[tokens->index];
  char *str;
  int l;
  JSON_TOKENS_CHECK_OVERFLOW_NULL;
  if (t->type != JSMN_STRING)
    {
      LOG_ERROR ("Expected JSON STRING");
      json_advance_unknown (dat, tokens, t->type, 0);
      JSON_TOKENS_CHECK_OVERFLOW_NULL
      return NULL;
    }
  l = t->end - t->start;
  str = (char *)calloc (len + 1, 1);
  if (!str)
    goto outofmemory;
  // Unquote \", \\, \r, \n and \uXXXX to \U+XXXX as in bit_embed_TU
  if (memchr (&dat->chain[t->start], '\\', l))
    {
      size_t ulen;
      char *u8 = (char *)malloc (JSON_UNQUOTE_SIZE (l));
      if (!u8)
        {
          free (str);
          goto outofmemory;
        }
      ulen = json_unquote (u8, &dat->chain[t->start], l);
      memcpy (str, u8, MIN (ulen, (size_t)len));
      free (u8);
    }
  else
    {
      if (l > len)
        {
          memcpy (str, &dat->chain[t->start], len);
          LOG_WARN ("Overlarge JSON TF value \"%.*s\" stripped to \"%s\"", l,
                    &dat->chain[t->start], str);
          str[len] = '\0';
        }
      else
        {
          memcpy (str, &dat->chain[t->start], l);
          str[l] = '\0';
        }
    }
  tokens->index++;
  return str;
outofmemory:
  LOG_ERROR ("Out of memory");
  return NULL;
}

ATTRIBUTE_MALLOC
static unsigned char *
json_binary (Bit_Chain *restrict dat, jsmntokens_t *restrict tokens,
             const char *restrict key, size_t *lenp)
{
  // convert from hex
  const jsmntok_t *t = &tokens->tokens[tokens->index];
  const size_t len = t->end - t->start;
  const char *str = (char *)&dat->chain[t->start];
  const size_t blen = len / 2;
  size_t read;
  // zero-filled: an invalid hex digit stops the decoding (CWE-908)
  unsigned char *buf = len ? (unsigned char *)calloc (blen + 1, 1) : NULL;
  char *pos = (char *)str;
  char *old;

  *lenp = 0;
  if (t->type != JSMN_STRING || !pos)
    {
      LOG_ERROR ("Expected JSON STRING");
      json_advance_unknown (dat, tokens, t->type, 0);
      free (buf);
      JSON_TOKENS_CHECK_OVERFLOW_NULL
      return NULL;
    }
  if (!buf)
    {
      if (len)
        LOG_ERROR ("Out of memory");
      tokens->index++;
      return NULL;
    }
  if ((read = in_hex2bin (buf, pos, blen)) != blen)
    LOG_ERROR ("json_binary in_hex2bin with key %s at pos %" PRIuSIZE
               " of %" PRIuSIZE,
               key, read, blen);
  if (buf)
    {
      buf[blen] = '\0';
      LOG_TRACE ("%s: '%.*s'... [BINARY %" PRIuSIZE "]\n", key,
                 MIN ((int)len, 60), str, len);
      *lenp = blen;
    }
  tokens->index++;
  return buf;
}

static double
json_float (Bit_Chain *restrict dat, jsmntokens_t *restrict tokens)
{
  const jsmntok_t *t = &tokens->tokens[tokens->index];
  // int len = t->end - t->start;
  if (t->type != JSMN_PRIMITIVE)
    {
      LOG_ERROR ("Expected JSON PRIMITIVE");
      json_advance_unknown (dat, tokens, t->type, 0);
      JSON_TOKENS_CHECK_OVERFLOW (return (double)NAN)
      return (double)NAN;
    }
  JSON_TOKENS_CHECK_OVERFLOW (return (double)NAN)
  tokens->index++;
  return strtod ((char *)&dat->chain[t->start], NULL);
}

static uint32_t
json_long (Bit_Chain *restrict dat, jsmntokens_t *restrict tokens)
{
  const jsmntok_t *t = &tokens->tokens[tokens->index];
  // int len = t->end - t->start;
  if (t->type != JSMN_PRIMITIVE)
    {
      LOG_ERROR ("Expected JSON PRIMITIVE");
      json_advance_unknown (dat, tokens, t->type, 0);
      JSON_TOKENS_CHECK_OVERFLOW (return 0)
      return 0;
    }
  JSON_TOKENS_CHECK_OVERFLOW (return 0)
  tokens->index++;
  return (uint32_t)strtol ((char *)&dat->chain[t->start], NULL, 10);
}

static uint64_t
json_longlong (Bit_Chain *restrict dat, jsmntokens_t *restrict tokens)
{
  const jsmntok_t *t = &tokens->tokens[tokens->index];
  // int len = t->end - t->start;
  if (t->type != JSMN_PRIMITIVE)
    {
      LOG_ERROR ("Expected JSON PRIMITIVE");
      json_advance_unknown (dat, tokens, t->type, 0);
      JSON_TOKENS_CHECK_OVERFLOW (return 0)
      return 0;
    }
  JSON_TOKENS_CHECK_OVERFLOW (return 0)
  tokens->index++;
#ifdef HAVE_STRTOULL
  return strtoull ((char *)&dat->chain[t->start], NULL, 10);
#else
  return strtoll ((char *)&dat->chain[t->start], NULL, 10);
#endif
}

// returns 0 when pt is not set
static int
json_3DPOINT (Bit_Chain *restrict dat, jsmntokens_t *restrict tokens,
              const char *restrict name, const char *restrict key,
              const char *restrict type, BITCODE_3DPOINT *restrict pt)
{
  const jsmntok_t *t = &tokens->tokens[tokens->index];
  if (t->type != JSMN_ARRAY || t->size != 3)
    {
      // older DWG's often are only 2D
      if (t->type != JSMN_ARRAY || t->size != 2 || dat->from_version >= R_13b1)
        {
          LOG_ERROR ("JSON 3DPOINT must be ARRAY of size 3");
          json_advance_unknown (dat, tokens, t->type, 0);
          return 0;
        }
    }
  tokens->index++;
  JSON_TOKENS_CHECK_OVERFLOW (return 0)
  pt->x = json_float (dat, tokens);
  pt->y = json_float (dat, tokens);
  if (t->size == 3)
    {
      pt->z = json_float (dat, tokens);
      LOG_TRACE ("%s.%s: (%f, %f, %f) [%s]\n", name, key, pt->x, pt->y, pt->z,
                 type);
    }
  else
    {
      pt->z = 0.0;
      LOG_TRACE ("%s.%s: (%f, %f) [%s]\n", name, key, pt->x, pt->y, type);
    }
  return 1;
}

// returns 0 when pt is not set
static int
json_2DPOINT (Bit_Chain *restrict dat, jsmntokens_t *restrict tokens,
              const char *restrict name, const char *restrict key,
              const char *restrict type, BITCODE_2DPOINT *restrict pt)
{
  const jsmntok_t *t = &tokens->tokens[tokens->index];
  if (t->type != JSMN_ARRAY || t->size != 2)
    {
      LOG_ERROR ("JSON 2DPOINT must be ARRAY of size 2");
      json_advance_unknown (dat, tokens, t->type, 0);
      return 0;
    }
  JSON_TOKENS_CHECK_OVERFLOW (return 0)
  tokens->index++;
  pt->x = json_float (dat, tokens);
  pt->y = json_float (dat, tokens);
  LOG_TRACE ("%s.%s: (%f, %f) [%s]\n", name, key, pt->x, pt->y, type);
  return 1;
}

static void
json_TIMERLL (Bit_Chain *restrict dat, jsmntokens_t *restrict tokens,
              const char *restrict name, const char *restrict type,
              BITCODE_TIMERLL *restrict tl)
{
  const jsmntok_t *t = &tokens->tokens[tokens->index];
  if (t->type != JSMN_ARRAY || t->size != 2)
    {
      LOG_ERROR ("JSON TIMERLL must be ARRAY of size 2");
      return;
    }
  JSON_TOKENS_CHECK_OVERFLOW_VOID
  tokens->index++;
  tl->days = json_long (dat, tokens);
  tl->ms = json_long (dat, tokens);
  LOG_TRACE ("%s (%u, %u) [%s]\n", name, (unsigned)tl->days, (unsigned)tl->ms,
             type);
}

ATTRIBUTE_MALLOC
static BITCODE_H
json_HANDLE (Bit_Chain *restrict dat, Dwg_Data *restrict dwg,
             jsmntokens_t *restrict tokens, const char *name, const char *key,
             const Dwg_Object *restrict obj, const int i)
{
  uint32_t code, size, r11_idx;
  BITCODE_RLL value, absref;
  BITCODE_H ref;
  const jsmntok_t *t = &tokens->tokens[tokens->index];
  if (t->type != JSMN_ARRAY || t->size < 2 || t->size > 5)
    {
      LOG_ERROR ("JSON HANDLE must be ARRAY of [ code, value ] or "
                 "[ code, size, value, absref ] or [ size, r11_idx, absref ]");
      return NULL;
    }
  JSON_TOKENS_CHECK_OVERFLOW_NULL
  tokens->index++;
  code = json_long (dat, tokens);
  if (i < 0)
    {
      LOG_TRACE ("%s.%s: ", name, key);
    }
  else // H*
    {
      LOG_TRACE ("%s.%s[%d]: ", name, key, i);
    }
  if (t->size >= 4)
    {
      size = json_long (dat, tokens);
      value = json_longlong (dat, tokens);
      absref = json_longlong (dat, tokens);
      if (!code && strEQc (key, "sort_ents"))
        ref = dwg_add_handleref (dwg, code, absref, NULL);
      else
        ref = dwg_add_handleref (dwg, code, absref,
                                 (!code || code >= 6) ? obj : NULL);
      if (t->size > 4)
        ref->r11_idx = json_long (dat, tokens); // unused
      if ((BITCODE_RC)size != ref->handleref.size
          || value != ref->handleref.value)
        {
          // Wrong user-input: GH #346 mingw64, oss-fuzz #39755
          // but valid for !HANDLING preR13
          if (strEQ (name, "HEADER") && !dwg->header_vars.HANDLING
              && dat->from_version <= R_11
              && (strEQc (key, "HANDSEED") || strEQc (key, "UCSNAME")))
            ;
          else
            LOG_ERROR ("Invalid handle %.*s => " FORMAT_REF " code=" FORMAT_BL
                       " size=" FORMAT_BL " value=" FORMAT_RLL
                       " absref=" FORMAT_RLL,
                       t->end - t->start, &dat->chain[t->start],
                       ARGS_REF (ref), code, size, value, absref);
          ref->handleref.size = (BITCODE_RC)size;
          ref->handleref.value = value;
          ref->absolute_ref = absref;
        }
      if (t->size > 4)
        LOG_TRACE (FORMAT_REF11 " [H]\n", ARGS_REF11 (ref));
      else
        LOG_TRACE (FORMAT_REF " [H]\n", ARGS_REF (ref));
    }
  else if (dat->from_version >= R_13b1)
    {
      // code as 1st
      if (t->size == 3) // since 0.12.5.5543 [code size value]
        size = json_long (dat, tokens);
      absref = json_longlong (dat, tokens);
      ref = dwg_add_handleref (dwg, code, absref,
                               (!code || code >= 6) ? obj : NULL);
      LOG_TRACE (FORMAT_REF " [H]\n", ARGS_REF (ref));
    }
  else // r11 for HANDLING=1 and/or _CONTROL entries
    {
      // [size idx absref] or [0 size absref]
      size = code;
      code = 0;
      r11_idx = json_long (dat, tokens);
      if (t->size == 3)
        {
          if (size == 0) // since 0.12.5.5543 [0 size value]
            {
              size = r11_idx;
              r11_idx = 0;
            }
          else
            code = 3; // r11 control entries default to 3
          absref = json_longlong (dat, tokens);
        }
      else
        absref = r11_idx; // 2nd item, the value
      ref = dwg_add_handleref (dwg, code, absref, obj);
      if (t->size == 2) // [size absref]
        ref->handleref.value = absref;
      else
        ref->r11_idx = r11_idx;
      ref->handleref.size = size;
      LOG_TRACE (FORMAT_REF11 " [H]\n", ARGS_REF11 (ref));
    }
  return ref;
}

static void
json_CMC (Bit_Chain *restrict dat, Dwg_Data *restrict dwg,
          jsmntokens_t *restrict tokens, const char *name, const char *fname,
          Dwg_Color *restrict color)
{
  char key[80];
  const jsmntok_t *t = &tokens->tokens[tokens->index];
  memset (color, 0, sizeof (Dwg_Color));
  if (t->type == JSMN_OBJECT)
    {                  // 2004+
      tokens->index++; // hash of index, rgb...
      for (int j = 0; j < t->size; j++)
        {
          JSON_TOKENS_CHECK_OVERFLOW_VOID
          json_fixed_key (key, dat, tokens);
          if (strEQc (key, "index"))
            {
              uint32_t num = json_long (dat, tokens);
              JSON_TOKENS_CHECK_OVERFLOW_VOID
              color->index = (BITCODE_BSd)num;
              LOG_TRACE ("%s.%s.index " FORMAT_BSd " [CMC]\n", name, fname,
                         color->index);
            }
          else if (strEQc (key, "rgb"))
            {
              char hex[80];
              json_fixed_key (hex, dat, tokens);
              JSON_TOKENS_CHECK_OVERFLOW_VOID
              sscanf (hex, "%x", &color->rgb);
              color->method = color->rgb >> 0x18;
              LOG_TRACE ("%s.%s.rgb %x (method %x) [CMC]\n", name, fname,
                         color->rgb, color->method);
            }
          else if (strEQc (key, "flag"))
            {
              uint32_t num = json_long (dat, tokens);
              JSON_TOKENS_CHECK_OVERFLOW_VOID
              LOG_TRACE ("%s.%s.flag %lu [CMC]\n", name, fname,
                         (unsigned long)num);
              color->flag = (BITCODE_BS)num;
            }
          else if (strEQc (key, "alpha"))
            {
              uint32_t num = json_long (dat, tokens);
              JSON_TOKENS_CHECK_OVERFLOW_VOID
              LOG_TRACE ("%s.%s.alpha %u [CMC]\n", name, fname, (unsigned)num);
              color->alpha = (BITCODE_RC)num;
              if (!color->alpha_type) // not already set by alpha_raw/_type
                color->alpha_type = 3;
            }
          else if (strEQc (key, "alpha_raw"))
            {
              uint32_t num = json_long (dat, tokens);
              JSON_TOKENS_CHECK_OVERFLOW_VOID
              LOG_TRACE ("%s.%s.alpha_raw %u [CMC]\n", name, fname,
                         (unsigned)num);
              color->alpha_raw = (BITCODE_BL)num;
              color->alpha_type = color->alpha_raw >> 24;
              color->alpha = color->alpha_raw & 0xff;
            }
          else if (strEQc (key, "alpha_type"))
            {
              uint32_t num = json_long (dat, tokens);
              JSON_TOKENS_CHECK_OVERFLOW_VOID
              LOG_TRACE ("%s.%s.alpha_type %u [CMC]\n", name, fname,
                         (unsigned)num);
              color->alpha_type = (BITCODE_BB)num;
              color->alpha_raw = (color->alpha_type << 24) | color->alpha;
            }
          else if (strEQc (key, "handle")) // [4, value] ARRAY
            {
              color->handle
                  = json_HANDLE (dat, dwg, tokens, name, fname, NULL, -1);
              JSON_TOKENS_CHECK_OVERFLOW_VOID
            }
          else if (strEQc (key, "name"))
            {
              BITCODE_T str = json_T (dat, tokens);
              JSON_TOKENS_CHECK_OVERFLOW_VOID
              LOG_TRACE ("%s.%s.name \"%s\" [CMC]\n", name, fname,
                         T_STR (str));
              color->name = str;
              color->flag |= 1;
            }
          else if (strEQc (key, "book_name"))
            {
              BITCODE_T str = json_T (dat, tokens);
              JSON_TOKENS_CHECK_OVERFLOW_VOID
              LOG_TRACE ("%s.%s.book_name \"%s\" [CMC]\n", name, fname,
                         T_STR (str));
              color->book_name = str;
              color->flag |= 2;
            }
          else
            {
              LOG_WARN ("Unknown color key %s.%s.%s", name, fname, key);
              tokens->index++;
              JSON_TOKENS_CHECK_OVERFLOW_VOID
            }
        }
      if ((color->flag & 0x20) && !color->alpha_raw && !color->alpha_type)
        {
          color->alpha_type = 1;
          color->alpha_raw = color->alpha_type << 24;
        }
    }
  else if (t->type == JSMN_PRIMITIVE)
    { // pre 2004
      uint32_t num = json_long (dat, tokens);
      color->index = (BITCODE_BSd)num;
      LOG_TRACE ("%s.%s.index " FORMAT_BSd " [CMC]\n", name, fname,
                 color->index);
      JSON_TOKENS_CHECK_OVERFLOW_VOID
    }
}

static void
json_TIMEBLL (Bit_Chain *restrict dat, jsmntokens_t *restrict tokens,
              const char *name, BITCODE_TIMEBLL *date)
{
  double ms;
  const jsmntok_t *t = &tokens->tokens[tokens->index];
  // the double format looses the last two digits 6-8
  if (t->type == JSMN_ARRAY && t->size == 2)
    {
      tokens->index++;
      JSON_TOKENS_CHECK_OVERFLOW_VOID
      date->days = json_long (dat, tokens);
      JSON_TOKENS_CHECK_OVERFLOW_VOID
      date->ms = json_long (dat, tokens);
      JSON_TOKENS_CHECK_OVERFLOW_VOID
      date->value
          = date->days
            + (date->ms / 86400000.0); // just for display, not calculations
    }
  else
    {
      double num;
      num = json_float (dat, tokens);
      JSON_TOKENS_CHECK_OVERFLOW_VOID
      date->value = num;
      date->days = 0;
      date->ms = 0;
      // not a number which is no date: it does not fit
      if (num >= 0.0 && num < 4294967296.0)
        {
          date->days = (BITCODE_BL)trunc (num);
          date->ms = (BITCODE_BL)((date->value - date->days) * 86400000.0);
        }
    }
  LOG_TRACE ("%s: %.08f (%u, %u) [TIMEBLL]\n", name, date->value, date->days,
             date->ms);
}

// array of subclass objects
static void *
json_records (Bit_Chain *restrict dat, jsmntokens_t *restrict tokens,
              void *_obj, const char *subclass, BITCODE_BL *nump)
{
  const jsmntok_t *t = &tokens->tokens[tokens->index];
  if (t->type != JSMN_ARRAY)
    {
      LOG_ERROR ("Expected %s ARRAY of OBJECTs", subclass);
      json_advance_unknown (dat, tokens, t->type, 0);
      JSON_TOKENS_CHECK_OVERFLOW_NULL
      *nump = 0;
      return NULL;
    }
  // see subclass arrays, _set_struct_field
  json_advance_unknown (dat, tokens, t->type, 0);
  JSON_TOKENS_CHECK_OVERFLOW_NULL
  return NULL;
}

// of primitives only. may return NULL
static void *
json_vector (Bit_Chain *restrict dat, jsmntokens_t *restrict tokens,
             const char *key, const char *type, BITCODE_BL *nump)
{
  const jsmntok_t *t = &tokens->tokens[tokens->index];
  BITCODE_BL *a_bl = NULL;
  BITCODE_RLL *a_rll = NULL;
  BITCODE_BD *a_bd = NULL;
  BITCODE_TV *a_tv = NULL;
  void *arr;
  int len = t->size;
  int size, is_str = 0, is_float = 0;

  if (t->type != JSMN_ARRAY)
    {
      LOG_ERROR ("Expected %s ARRAY", "key");
      json_advance_unknown (dat, tokens, t->type, 0);
      JSON_TOKENS_CHECK_OVERFLOW_NULL
      *nump = 0;
      return NULL;
    }
  if (strEQc (type, "BL"))
    {
      size = sizeof (BITCODE_BL);
      a_bl = len ? (BITCODE_BL *)calloc (len, size) : NULL;
      arr = a_bl;
    }
  else if (strEQc (type, "RLL"))
    {
      size = sizeof (BITCODE_RLL);
      a_rll = len ? (BITCODE_RLL *)calloc (len, size) : NULL;
      arr = a_rll;
    }
  else if (strEQc (type, "BD"))
    {
      is_float = 1;
      size = sizeof (BITCODE_BD);
      a_bd = len ? (BITCODE_BD *)calloc (len, size) : NULL;
      arr = a_bd;
    }
  else if (strEQc (type, "TV"))
    {
      is_str = 1;
      size = sizeof (BITCODE_TV);
      a_tv = len ? (BITCODE_TV *)calloc (len, size) : NULL;
      arr = a_tv;
    }
  else
    {
      LOG_ERROR ("Unhandled json_vector type %s", type);
      return NULL;
    }
  // json_set_numfield (_obj, fields, key, size1);
  *nump = len;
  if (!len)
    LOG_TRACE ("%s: [%s] empty\n", key, type);
  tokens->index++;
  for (int k = 0; k < len; k++)
    {
      JSON_TOKENS_CHECK_OVERFLOW_NULL;
      t = &tokens->tokens[tokens->index];
      if (t->type != JSMN_PRIMITIVE)
        {
          LOG_ERROR ("Expected %s PRIMITIVE", "key");
          json_advance_unknown (dat, tokens, t->type, 0);
          return arr;
        }
      if (is_str && a_tv)
        {
          a_tv[k] = json_T (dat, tokens);
          JSON_TOKENS_CHECK_OVERFLOW_NULL;
          LOG_TRACE ("%s[%d]: %s [%s]\n", key, k, T_STR (a_tv[k]), type);
        }
      else if (is_float && a_bd)
        {
          a_bd[k] = json_float (dat, tokens);
          LOG_TRACE ("%s[%d]: %f [%s]\n", key, k, a_bd[k], type);
        }
      else if (strEQc (type, "RLL") && a_rll)
        {
          a_rll[k] = json_longlong (dat, tokens);
          LOG_TRACE ("%s[%d]: " FORMAT_RLL " [%s]\n", key, k, a_rll[k], type);
        }
      else if (strEQc (type, "BL") && a_bl)
        {
          a_bl[k] = json_long (dat, tokens);
          LOG_TRACE ("%s[%d]: " FORMAT_BL " [%s]\n", key, k, a_bl[k], type);
        }
    }
  // dwg_dynapi_field_set_value (dwg, _obj, f, &nums, 1);
  return (void *)arr;
}

static int
json_created_by (Bit_Chain *restrict dat, Dwg_Data *restrict dwg,
                 jsmntokens_t *restrict tokens)
{
  const jsmntok_t *t = &tokens->tokens[tokens->index];
  (void)dwg;
  if (t->type != JSMN_STRING)
    {
      LOG_ERROR ("Expected %s STRING", "created_by");
      json_advance_unknown (dat, tokens, t->type, 0);
      return DWG_ERR_INVALIDTYPE;
    }
  free (created_by); // a repeated key
  created_by = json_string (dat, tokens);
  JSON_TOKENS_CHECK_OVERFLOW_ERR;
  LOG_TRACE ("created_by %s\n", created_by);
  tokens->index--; // advanced by the loop
  return 0;
}

static int
json_FILEHEADER (Bit_Chain *restrict dat, Dwg_Data *restrict dwg,
                 jsmntokens_t *restrict tokens)
{
  const char *section = "FILEHEADER";
  const jsmntok_t *t = &tokens->tokens[tokens->index];
  Dwg_Header *_obj = &dwg->header;
  Dwg_Object *obj = NULL;
  char version[80] = { 0 };
  int size = t->size;

  if (t->type != JSMN_OBJECT)
    {
      LOG_ERROR ("Unexpected %s at %u of %ld tokens, expected %s OBJECT",
                 json_typename (t->type), tokens->index, tokens->num_tokens,
                 section);
      json_advance_unknown (dat, tokens, t->type, 0);
      return DWG_ERR_INVALIDTYPE;
    }
  LOG_TRACE ("\n%s pos:%d [%d keys]\n--------------------\n", section,
             tokens->index, t->size);
  tokens->index++;
  JSON_TOKENS_CHECK_OVERFLOW_ERR
  // t = &tokens->tokens[tokens->index];
  // json_expect(tokens, STRING);
  // FIELD_TV (version, 0);
  for (int i = 0; i < size; i++)
    {
      char key[80];
      json_fixed_key (key, dat, tokens);
      JSON_TOKENS_CHECK_OVERFLOW_ERR
      t = &tokens->tokens[tokens->index];
      if (strEQc (key, "version"))
        {
          version[0] = '\0';
          json_fixed_key (version, dat, tokens);
          // the objects are imported by the version: their types, sizes
          // and strings
          if (dwg->num_objects
              && dwg_version_hdr_type (version) != dwg->header.from_version)
            {
              LOG_ERROR ("Invalid FILEHEADER.version %s after the OBJECTS",
                         version);
              return DWG_ERR_INVALIDDWG;
            }
          dat->from_version = dwg->header.from_version
              = dwg_version_hdr_type (version);
          // is_tu = dat->from_version >= R_2007;
          LOG_TRACE ("FILEHEADER.from_version = %s (%s)\n", version,
                     dwg_version_type (dat->from_version));
          if (dat->from_version == R_INVALID)
            {
              LOG_ERROR ("Invalid FILEHEADER.version %s", version);
              return DWG_ERR_INVALIDDWG;
            }
        }
      // clang-format off
      FIELD_RC (maint_rel_version, 0)
      FIELD_RC (zero_one_or_three, 0)
      // preR13 only
      FIELD_RS (numentity_sections, 0)
      FIELD_RL (sections, 0)
      FIELD_RS (numheader_vars, 0)
      FIELD_RLx (entities_start, 0)
      FIELD_RLx (entities_end, 0)
      FIELD_RLx (blocks_start, 0)
      FIELD_RLx (blocks_size, 0)
      FIELD_RLx (extras_start, 0)
      FIELD_RLx (extras_size, 0)

      FIELD_RL (thumbnail_address, 0) //@0x0d
      FIELD_RC (dwg_version, 0)
      FIELD_RC (maint_version, 0)
      FIELD_RS (codepage, 0) //@0x13: 29/30 for ANSI_1252, since r2007 UTF-16
      FIELD_RL (sections, 0) // until r2000
      // SINCE (R_2004)
      FIELD_RC (unknown_0, 0)
      FIELD_RC (app_dwg_version, 0)
      FIELD_RC (app_maint_version, 0)
      FIELD_RL (security_type, 0)
      FIELD_RL (rl_1c_address, 0) /* mostly 0 */
      FIELD_RL (summaryinfo_address, 0)
      FIELD_RL (vbaproj_address, 0)
      FIELD_RL (r2004_header_address, 0) /* mostly 128/0x80 */

          // clang-format on
          else if (strEQc (key, "HEADER"))
      {
        LOG_WARN ("Unexpected next section %s", key);
        tokens->index--;
        tokens->index--;
        return 0;
      }
      else
      {
        LOG_ERROR ("Unknown %s.%s ignored", section, key);
        tokens->index++;
      }
    }
  LOG_TRACE ("End of %s\n", section);
  // revised beta version
  {
    Dwg_Version_Type v
        = *version ? dwg_version_hdr_type2 (version, _obj->dwg_version)
                   : R_INVALID;
    if (v != R_INVALID && v != dwg->header.from_version)
      {
        dat->from_version = dwg->header.from_version = v;
        LOG_TRACE ("FILEHEADER.from_version = %s (%s) via dwg_version\n",
                   version, dwg_version_type (v));
      }
  }
  tokens->index--;
  return 0;
}

static int
json_HEADER (Bit_Chain *restrict dat, Dwg_Data *restrict dwg,
             jsmntokens_t *restrict tokens)
{
  const char *section = "HEADER";
  const char *name = section;
  jsmntok_t *t = &tokens->tokens[tokens->index];
  // Dwg_Header_Variables *_obj = &dwg->header_vars;
  Dwg_Object *obj = NULL;
  int size = t->size;

  if (t->type != JSMN_OBJECT)
    {
      LOG_ERROR ("Unexpected %s at %u of %ld tokens, expected %s OBJECT",
                 json_typename (t->type), tokens->index, tokens->num_tokens,
                 section);
      json_advance_unknown (dat, tokens, t->type, 0);
      return DWG_ERR_INVALIDTYPE;
    }
  LOG_TRACE ("\n%s pos:%d [%d keys]\n--------------------\n", section,
             tokens->index, t->size);
  tokens->index++;
  for (int i = 0; i < size; i++)
    {
      char key[80];
      Dwg_DYNAPI_field *f;

      json_fixed_key (key, dat, tokens);
      JSON_TOKENS_CHECK_OVERFLOW_ERR
      t = &tokens->tokens[tokens->index];
      f = (Dwg_DYNAPI_field *)dwg_dynapi_header_field (key);
      if (!f)
        {
          if (t->type == JSMN_ARRAY && strEQc (key, "layer_colors"))
            {
              tokens->index++;
              for (int index = 0; index < MAX (t->size, 128); index++)
                {
                  dwg->header_vars.layer_colors[index]
                      = (BITCODE_RS)json_long (dat, tokens);
                  LOG_TRACE ("%s: " FORMAT_RS " [RS]\n", key,
                             dwg->header_vars.layer_colors[index]);
                }
              JSON_TOKENS_CHECK_OVERFLOW_ERR;
            }
          else
            {
              LOG_WARN ("Unknown key HEADER.%s", key);
              json_advance_unknown (dat, tokens, t->type, 0);
              continue;
            }
        }
      else if (t->type == JSMN_PRIMITIVE
               && (strEQc (f->type, "BD") || strEQc (f->type, "RD")))
        {
          double num = json_float (dat, tokens);
          LOG_TRACE ("%s: " FORMAT_RD " [%s]\n", key, num, f->type);
          dwg_dynapi_header_set_value (dwg, key, &num, 0);
        }
      else if (t->type == JSMN_PRIMITIVE && f->size <= 4 // not a RS[]
               && (strEQc (f->type, "RC") || strEQc (f->type, "B")
                   || strEQc (f->type, "BB") || strEQc (f->type, "RS")
                   || strEQc (f->type, "BS") || strEQc (f->type, "RL")
                   || strEQc (f->type, "BL") || strEQc (f->type, "RSd")
                   || strEQc (f->type, "BLd") || strEQc (f->type, "BSd")
                   || strEQc (f->type, "BLx") || strEQc (f->type, "RLx")))
        {
          uint32_t num = json_long (dat, tokens);
          LOG_TRACE ("%s: " FORMAT_BL " [%s]\n", key, num, f->type);
          {
            json_uint_t u;
            dwg_dynapi_header_set_value (dwg, key,
                                         json_uint_ptr (&u, num, f->size), 0);
          }
        }
      else if (t->type == JSMN_PRIMITIVE && f->size == 8 // not a RLL[]
               && (strEQc (f->type, "RLL") || strEQc (f->type, "BLL")))
        {
          uint64_t num = json_longlong (dat, tokens);
          LOG_TRACE ("%s: " FORMAT_RLL " [%s]\n", key, num, f->type);
          dwg_dynapi_header_set_value (dwg, key, &num, 0);
        }
      else if (t->type == JSMN_STRING
               && (strEQc (f->type, "TV") || strEQc (f->type, "T")))
        {
          size_t len;
          char *str = json_string (dat, tokens);
          LOG_TRACE ("%s: \"%s\" [%s]\n", key, str, f->type);
          if (dwg->header.version < R_13b1 && strEQc (key, "MENU")
              && (len = strlen (str) > 15))
            { // split into MENU + MENUEXT
              strncpy ((char *)dwg->header_vars.MENUEXT, &str[15], 45);
              str[15] = '\0';
              free (dwg->header_vars.MENU); // a repeated key
              dwg->header_vars.MENU = bit_utf8_to_T (str);
              dwg->header_vars.MENUEXT[45] = '\0';
            }
          else
            dwg_dynapi_header_set_value (dwg, key, &str, 1);
          free (str);
        }
      else if (t->type == JSMN_ARRAY
               && (strEQc (f->type, "3BD") || strEQc (f->type, "3RD")
                   || strEQc (f->type, "3DPOINT") || strEQc (f->type, "BE")
                   || strEQc (f->type, "3BD_1")))
        {
          BITCODE_3DPOINT pt = { 0.0, 0.0, 0.0 };
          if (json_3DPOINT (dat, tokens, name, key, f->type, &pt))
            dwg_dynapi_header_set_value (dwg, key, &pt, 1);
        }
      else if (t->type == JSMN_ARRAY
               && (strEQc (f->type, "2BD") || strEQc (f->type, "2RD")
                   || strEQc (f->type, "2DPOINT")
                   || strEQc (f->type, "2BD_1")))
        {
          BITCODE_2DPOINT pt = { 0.0, 0.0 };
          if (json_2DPOINT (dat, tokens, name, key, f->type, &pt))
            dwg_dynapi_header_set_value (dwg, key, &pt, 1);
        }
      else if (t->type == JSMN_ARRAY
               && (strEQc (f->type, "BS") || strEQc (f->type, "RS")))
        {
          int size1 = t->size;
          BITCODE_BS *nums = (BITCODE_BS *)calloc (f->size, 1);
          tokens->index++;
          // fail if not malloced or inlined array (but json has an array)
          if (f->size <= 2 && size1 > 1)
            {
              LOG_ERROR (
                  "Invalid JSON: HEADER.%s array where primitive expected",
                  f->name);
              free (nums);
              tokens->index += size1;
              return 0;
            }
          for (int k = 0; k < size1; k++)
            {
              JSON_TOKENS_CHECK_OVERFLOW_ERR
              if (k < (f->size / 2))
                {
                  nums[k] = (BITCODE_BS)json_long (dat, tokens);
                  LOG_TRACE ("%s.%s[%d]: " FORMAT_BS " [%s]\n", name, key, k,
                             nums[k], f->type);
                }
              else
                {
                  LOG_WARN ("Ignored %s.%s[%d]: " FORMAT_BL " [%s]", name, key,
                            k, json_long (dat, tokens), f->type);
                }
            }
          if (!size1)
            LOG_TRACE ("%s.%s: [%s] empty\n", name, key, f->type);
          if (!f->is_malloc)
            {
              dwg_dynapi_header_set_value (dwg, key, nums, 1);
              free (nums);
            }
          else
            dwg_dynapi_header_set_value (dwg, key, &nums, 1);
        }
      else if (strEQc (f->type, "TIMEBLL") || strEQc (f->type, "TIMERLL"))
        {
          BITCODE_TIMEBLL date = { 0 };
          json_TIMEBLL (dat, tokens, key, &date);
          dwg_dynapi_header_set_value (dwg, key, &date, 0);
        }
      else if (strEQc (f->type, "CMC"))
        {
          BITCODE_CMC color = { 0 };
          json_CMC (dat, dwg, tokens, name, key, &color);
          dwg_dynapi_header_set_value (dwg, key, &color, 0);
        }
      else if (t->type == JSMN_ARRAY && strEQc (f->type, "H"))
        {
          BITCODE_H hdl
              = json_HANDLE (dat, dwg, tokens, section, key, NULL, -1);
          if (hdl)
            dwg_dynapi_header_set_value (dwg, key, &hdl, 0);
        }
      //...
      else if (t->type == JSMN_OBJECT && strEQc (key, "CLASSES"))
        {
          LOG_WARN ("Unexpected next section %s", key);
          tokens->index--;
          tokens->index--;
          return 0;
        }
      else
        {
          LOG_WARN ("Unhandled %s [%s] with %s", key, f->type,
                    json_typename (t->type));
          tokens->index++;
          continue;
        }
    }
  LOG_TRACE ("End of %s\n", section);
  // the key
  tokens->index--;
  return 0;
}

/* A skipped class must not leave its fields to the next one. */
static void
json_clear_class (Dwg_Class *restrict klass)
{
  free (klass->dxfname);
  free (klass->dxfname_u);
  free (klass->cppname);
  free (klass->appname);
  memset (klass, 0, sizeof (Dwg_Class));
}

static int
json_CLASSES (Bit_Chain *restrict dat, Dwg_Data *restrict dwg,
              jsmntokens_t *restrict tokens)
{
  const char *section = "CLASSES";
  const jsmntok_t *t = &tokens->tokens[tokens->index];
  int size;
  if (t->type != JSMN_ARRAY || dwg->num_classes)
    {
      LOG_ERROR ("Unexpected %s at %u of %ld tokens, expected %s ARRAY",
                 json_typename (t->type), tokens->index, tokens->num_tokens,
                 section);
      json_advance_unknown (dat, tokens, t->type, 0);
      return DWG_ERR_INVALIDTYPE;
    }
  size = t->size;
  LOG_TRACE ("\n%s pos:%d [%d members]\n--------------------\n", section,
             tokens->index, size);
  tokens->index++;
  // no classes yet. But a previous empty CLASSES section, or one with only
  // invalid classes left its array
  if (dwg->dwg_class)
    {
      free (dwg->dwg_class);
      dwg->dwg_class = NULL;
    }
  dwg->dwg_class = (Dwg_Class *)calloc (size, sizeof (Dwg_Class));
  if (!dwg->dwg_class)
    {
      LOG_ERROR ("Out of memory");
      return DWG_ERR_OUTOFMEM;
    }
  dwg->num_classes += size;
  for (int i = 0; i < size; i++)
    {
      int keys;
      Dwg_Class *klass = &dwg->dwg_class[i];
      memset (klass, 0, sizeof (Dwg_Class));
      if (i > 0)
        {
          Dwg_Class *oldkl = &dwg->dwg_class[i - 1];
          if (!oldkl->number || !oldkl->dxfname || !oldkl->appname
              || !oldkl->cppname || !oldkl->item_class_id)
            {
              json_clear_class (oldkl);
              klass = oldkl;
              i--;
              size--;
              dwg->num_classes--;
              LOG_ERROR (
                  "Illegal CLASS [%d]. Mandatory field missing, skipped", i);
            }
        }

      JSON_TOKENS_CHECK_OVERFLOW_ERR
      t = &tokens->tokens[tokens->index];
      if (t->type != JSMN_OBJECT)
        {
          LOG_ERROR (
              "Unexpected %s at %u of %ld tokens, expected %s OBJECT. %s:%d",
              json_typename (t->type), tokens->index, tokens->num_tokens,
              section, __FUNCTION__, __LINE__);
          json_advance_unknown (dat, tokens, t->type, 0);
          return DWG_ERR_INVALIDTYPE;
        }
      keys = t->size;
      tokens->index++;
      LOG_HANDLE ("\n-keys: %d\n", keys);
      for (int j = 0; j < keys; j++)
        {
          char key[80];
          JSON_TOKENS_CHECK_OVERFLOW_ERR
          json_fixed_key (key, dat, tokens);
          t = &tokens->tokens[tokens->index];
          if (strEQc (key, "number"))
            {
              klass->number = (BITCODE_BS)json_long (dat, tokens) & 0xFFFF;
              LOG_TRACE ("\nCLASS[%d].number: " FORMAT_BS "\n", i,
                         klass->number);
              if (klass->number != i + 500)
                LOG_WARN ("Possibly illegal class number %d, expected %d",
                          klass->number, i + 500);
              // the class identity is its index, a lying number must not
              // redirect lookups (GHSA-v28x-qfr4-w4vm)
              klass->number = (BITCODE_BS)(i + 500);
            }
          else if (strEQc (key, "dxfname"))
            {
              klass->dxfname = json_string (dat, tokens);
              if (dwg->header.version >= R_2007)
                klass->dxfname_u = bit_utf8_to_TU (klass->dxfname, 0);
              LOG_TRACE ("dxfname: \"%s\"\n", klass->dxfname);
            }
          else if (strEQc (key, "cppname"))
            {
              LOG_TRACE ("cppname: \"%.*s\"\n", t->end - t->start,
                         &dat->chain[t->start]);
              klass->cppname = json_T (dat, tokens);
            }
          else if (strEQc (key, "appname"))
            {
              LOG_TRACE ("appname \"%.*s\"\n", t->end - t->start,
                         &dat->chain[t->start]);
              klass->appname = json_T (dat, tokens);
            }
          else if (strEQc (key, "proxyflag"))
            {
              klass->proxyflag = json_long (dat, tokens);
              LOG_TRACE ("proxyflag %u\n", klass->proxyflag);
            }
          else if (strEQc (key, "num_instances"))
            {
              klass->num_instances = json_long (dat, tokens);
              LOG_TRACE ("num_instances %u\n", klass->num_instances);
            }
          else if (strEQc (key, "is_zombie"))
            {
              klass->is_zombie = json_long (dat, tokens);
              LOG_TRACE ("is_zombie %d\n", klass->is_zombie);
            }
          else if (strEQc (key, "item_class_id"))
            {
              klass->item_class_id = json_long (dat, tokens);
              LOG_TRACE ("item_class_id %u\n", klass->item_class_id);
            }
          else if (strEQc (key, "dwg_version"))
            {
              klass->dwg_version = json_long (dat, tokens);
              LOG_TRACE ("dwg_version %u\n", klass->dwg_version);
            }
          else if (strEQc (key, "maint_version"))
            {
              klass->maint_version = json_long (dat, tokens);
              LOG_TRACE ("maint_version %u\n", klass->maint_version);
            }
          else
            {
              LOG_WARN ("Unknown CLASS key %s %.*s", key, t->end - t->start,
                        &dat->chain[t->start]);
              json_advance_unknown (dat, tokens, t->type, 0);
            }
        }
    }
  // also check the last one
  if (dwg->num_classes > 0)
    {
      Dwg_Class *oldkl = &dwg->dwg_class[dwg->num_classes - 1];
      if (!oldkl->number || !oldkl->dxfname || !oldkl->appname
          || !oldkl->cppname || !oldkl->item_class_id)
        {
          json_clear_class (oldkl);
          dwg->num_classes--;
          LOG_ERROR ("Illegal CLASS [%d]. Mandatory field missing, skipped",
                     dwg->num_classes);
        }
    }
  // objects index their class by type - 500, written as its number
  for (int i = 0; i < (int)dwg->num_classes; i++)
    if (dwg->dwg_class[i].number != i + 500)
      {
        LOG_WARN ("Changed class number %d => %d", dwg->dwg_class[i].number,
                  i + 500);
        dwg->dwg_class[i].number = (BITCODE_BS)(i + 500);
      }
  LOG_TRACE ("End of %s\n", section);
  tokens->index--;
  return 0;
}

static bool
eed_need_size (Bit_Chain *restrict dat, Dwg_Eed *restrict eed,
               const unsigned int i, const int need, int *havep, int *allocp)
{
  if (need > *havep)
    {
      BITCODE_BS size;
      unsigned int isize;
      // 1 more for the initial eed_data.code byte
      int diff = (need + 1) - *havep;
      // find isize
      for (isize = i; !eed[isize].size && isize > 0; isize--)
        ;
      size = eed[isize].size;
      LOG_TRACE (" extend eed[%u].size %u +%d (have: %d, need: %d)\n", isize,
                 size, diff, *havep, need);
      // realloc relative to the real allocation, not to the logical
      // eed[].size, which might have been shrunk (cross-version).
      eed[i].data = (Dwg_Eed_Data *)realloc (eed[i].data, *allocp + diff);
      *allocp += diff;
      eed[isize].size += diff;
      *havep = 1; // the ending NUL
      return true;
    }
  *havep -= need;
  return false;
}

static void
json_eed (Bit_Chain *restrict dat, Dwg_Data *restrict dwg,
          jsmntokens_t *restrict tokens, Dwg_Object_Object *restrict obj)
{
  const jsmntok_t *t = &tokens->tokens[tokens->index];
  const char *name = "";
  int isize = -1;
  uint32_t size = 0;
  obj->eed = (Dwg_Eed *)calloc (t->size, sizeof (Dwg_Eed));
  obj->num_eed = t->size;
  LOG_TRACE ("num_eed: " FORMAT_BL " [BL]\n", obj->num_eed);
  tokens->index++; // array of objects
  JSON_TOKENS_CHECK_OVERFLOW_VOID
  for (unsigned i = 0; i < obj->num_eed; i++)
    {
      char key[80];
      int have = 0;
      int alloc = 0; // the real size of obj->eed[i].data
      int seen_code = 0, seen_value = 0;
      t = &tokens->tokens[tokens->index];
      if (t->type == JSMN_OBJECT)
        {
          const int osize = t->size;
          tokens->index++; // hash of size, handle, code, value
          for (int j = 0; j < osize; j++)
            {
              JSON_TOKENS_CHECK_OVERFLOW_VOID
              json_fixed_key (key, dat, tokens);
              t = &tokens->tokens[tokens->index];
              if (strEQc (key, "size"))
                {
                  size = json_long (dat, tokens);
                  if (size > 0xFFFF) // eed.size is a BS
                    {
                      LOG_ERROR ("Invalid eed[%u].size %u", i, size);
                      size = 0;
                      break;
                    }
                  isize = (int)i;
                  // see below: if does_cross_unicode_datversion (dat) we need
                  // to recalc
                  obj->eed[i].size = (BITCODE_BS)size & 0xFFFF;
                  LOG_TRACE ("eed[%u].size " FORMAT_BS "\n", i,
                             obj->eed[i].size);
                  have = size + 1; // we overallocate by 1 for the ending NUL
                  free (obj->eed[i].data); // a repeated size
                  obj->eed[i].data = (Dwg_Eed_Data *)calloc (have, 1);
                  alloc = have;
                  LOG_INSANE (" alloc eed[%u].data: %d\n", i, have);
                }
              else if (strEQc (key, "handle"))
                {
                  BITCODE_H hdl = json_HANDLE (dat, dwg, tokens, name,
                                               "eed[i].handles", NULL, -1);
                  if (!hdl)
                    {
                      LOG_ERROR ("Invalid eed[%u].handle", i);
                      break;
                    }
                  memcpy (&obj->eed[i].handle, &hdl->handleref,
                          sizeof (Dwg_Handle));
                  if (isize != (int)i || isize > (int)obj->num_eed)
                    {
                      LOG_ERROR (
                          "Missing eed[%u].size field %d or overflow at %s", i,
                          isize, key);
                      break;
                    }
                }
              else if (strEQc (key, "code"))
                {
                  uint32_t code = json_long (dat, tokens);
                  if (seen_code++)
                    {
                      LOG_ERROR ("Repeated eed[%u].code", i);
                      break;
                    }
                  if (isize != (int)i)
                    {
                      // without a size: its own block, as large as the
                      // previous one
                      if (obj->eed[i].data)
                        {
                          LOG_ERROR ("Repeated eed[%u].code", i);
                          break;
                        }
                      have = size - 1;
                      if (have <= 0)
                        {
                          LOG_ERROR ("Invalid eed[%u] size %d", i, have);
                          break;
                        }
                      obj->eed[i].data = (Dwg_Eed_Data *)calloc (have, 1);
                      alloc = have;
                      LOG_INSANE (" alloc eed[%u].data: %d\n", i, have);
                    }
                  have--;
                  obj->eed[i].data->code = (BITCODE_RC)code;
                  LOG_TRACE ("eed[%u].data.code " FORMAT_RC "\n", i, code);
                }
              else if (strEQc (key, "value"))
                {
                  Dwg_Eed_Data *data = obj->eed[i].data;
                  // "size" alone allocates the data, but only "code" counts
                  // its code byte in have: without it, the string of case 0
                  // overflowed the allocation by one byte (the NUL).
                  if (!data || !seen_code)
                    {
                      LOG_ERROR ("Missing eed[%u].code field", i);
                      break;
                    }
                  seen_value = 1;
                  switch (data->code)
                    {
                    case 0:
                      {
                        /*PRE (R_2007)*/
                        {
                          // raw, in the codepage of the dwg
                          char *s = json_u8_to_tv (json_string (dat, tokens),
                                                   dwg->header.codepage);
                          BITCODE_RS len;
                          if (!s)
                            break;
                          len = strlen (s) & 0xFFFF;
                          if (eed_need_size (dat, obj->eed, i, len + 1 + 4,
                                             &have, &alloc))
                            data = obj->eed[i].data;
                          data->u.eed_0.is_tu = 0;
                          data->u.eed_0.length = len & 0xFFFF;
                          data->u.eed_0.codepage = dwg->header.codepage;
                          if (len)
                            memcpy (&data->u.eed_0.string, s,
                                    (len + 1) & 0xFFFF);
                          else
                            *data->u.eed_0.string = '\0';
                          LOG_TRACE ("eed[%u].data.value \"%s\"\n", i, s);
                          have++; // ignore the ending NUL
                          free (s);
                          // with PRE (R_2007), the size gets smaller
                          if (does_cross_unicode_datversion (dat))
                            {
                              int oldsize = (len * 2) + 5;
                              size = len + 5;
                              obj->eed[isize].size -= (oldsize - size);
                            }
                        }
                        /*
                      LATER_VERSIONS
                        {
                          BITCODE_TU s = json_wstring (dat, tokens);
                          int len = bit_wcs2len (s);
                          if (eed_need_size (dat, obj->eed, i, (len * 2) + 1 +
                      2, &have, &alloc)) data = obj->eed[i].data;
                          data->u.eed_0_r2007.length = len;
                          if (len)
                            memcpy (&data->u.eed_0_r2007.string, s, (len + 1) *
                      2); have += 2; // ignore the ending NUL LOG_TRACE
                      ("eed[%u].data.value \"%.*s\"\n", i, t->end - t->start,
                                     &dat->chain[t->start]);
                          free (s);
                        }
                        */
                      }
                      break;
                    case 1:
                      if (eed_need_size (dat, obj->eed, i, 2, &have, &alloc))
                        data = obj->eed[i].data;
                      data->u.eed_1.appid_index
                          = (BITCODE_RS)json_long (dat, tokens);
                      LOG_TRACE ("eed[%u].data.appid_index %d\n", i,
                                 (int)data->u.eed_1.appid_index);
                      break;
                    case 2:
                      if (eed_need_size (dat, obj->eed, i, 1, &have, &alloc))
                        data = obj->eed[i].data;
                      data->u.eed_2.close
                          = (BITCODE_RC)json_long (dat, tokens);
                      LOG_TRACE ("eed[%u].data.close %d\n", i,
                                 data->u.eed_2.close);
                      break;
                    case 3:
                      if (eed_need_size (dat, obj->eed, i, 8, &have, &alloc))
                        data = obj->eed[i].data;
                      data->u.eed_3.layer = json_long (dat, tokens);
                      LOG_TRACE ("eed[%u].data.layer " FORMAT_RLL "\n", i,
                                 data->u.eed_3.layer);
                      break;
                    case 4:
                      {
                        size_t len;
                        unsigned char *s
                            = json_binary (dat, tokens, "eed", &len);
                        if (eed_need_size (dat, obj->eed, i,
                                           (len + 1) & INT_MAX, &have, &alloc))
                          data = obj->eed[i].data;
                        data->u.eed_4.length = len & 0xFF;
                        memcpy (&data->u.eed_4.data, s, len & 0xFF);
                        free (s);
                        break;
                      }
                    case 5:
                      {
                        BITCODE_H hdl
                            = json_HANDLE (dat, dwg, tokens, name,
                                           "eed[i].u.eed_5.entity", NULL, -1);
                        JSON_TOKENS_CHECK_OVERFLOW_VOID
                        if (!hdl)
                          break;
                        if (eed_need_size (dat, obj->eed, i, 8, &have, &alloc))
                          data = obj->eed[i].data;
                        memcpy (&data->u.eed_5.entity, &hdl->handleref.value,
                                sizeof (hdl->handleref.value));
                        break;
                      }
                    case 10:
                    case 11:
                    case 12:
                    case 13:
                    case 14:
                    case 15:
                      {
                        // a zero point when invalid
                        BITCODE_3BD pt = { 0.0, 0.0, 0.0 };
                        json_3DPOINT (dat, tokens, name, "eed", "3RD", &pt);
                        if (eed_need_size (dat, obj->eed, i, 24, &have,
                                           &alloc))
                          data = obj->eed[i].data;
                        memcpy (&data->u.eed_10.point, &pt, 24);
                      }
                      break;
                    case 40:
                    case 41:
                    case 42:
                      if (eed_need_size (dat, obj->eed, i, 8, &have, &alloc))
                        data = obj->eed[i].data;
                      data->u.eed_40.real = json_float (dat, tokens);
                      LOG_TRACE ("eed[%u].data.value %f\n", i,
                                 data->u.eed_40.real);
                      break;
                    case 70:
                      if (eed_need_size (dat, obj->eed, i, 2, &have, &alloc))
                        data = obj->eed[i].data;
                      data->u.eed_70.rs = (BITCODE_RS)json_long (dat, tokens);
                      LOG_TRACE ("eed[%u].data.value %d\n", i,
                                 (int)data->u.eed_70.rs);
                      break;
                    case 71:
                      if (eed_need_size (dat, obj->eed, i, 4, &have, &alloc))
                        data = obj->eed[i].data;
                      data->u.eed_71.rl = json_long (dat, tokens);
                      LOG_TRACE ("eed[%u].data.value %d\n", i,
                                 (int)data->u.eed_71.rl);
                      break;
                    default:
                      break;
                    }
                }
            }
          // the data is sized by its value: without one, the writers would
          // read the code's payload past it (CWE-125)
          if (obj->eed[i].data && !seen_value)
            {
              LOG_ERROR ("Missing eed[%u].value field", i);
              free (obj->eed[i].data);
              obj->eed[i].data = NULL;
            }
        }
    }
  return;
}

static int
json_xdata (Bit_Chain *restrict dat, Dwg_Data *restrict dwg,
            jsmntokens_t *restrict tokens, Dwg_Object_XRECORD *restrict obj)
{
  const jsmntok_t *t = &tokens->tokens[tokens->index];
  Dwg_Resbuf *rbuf;
  BITCODE_BL size = 0;
  const char *name = "XRECORD";
  const unsigned num_pairs = (unsigned)t->size;
  LOG_INSANE ("num_xdata: %u\n", num_pairs);
  tokens->index++; // array of objects
  // a repeated key replaces it
  dwg_free_xdata_resbuf (obj->xdata);
  obj->xdata = NULL;
  obj->num_xdata = 0;
  if (!num_pairs)
    {
      obj->xdata_size = 0;
      return 0;
    }
  for (unsigned i = 0; i < num_pairs; i++)
    {
      char key[80];
      JSON_TOKENS_CHECK_OVERFLOW_ERR
      t = &tokens->tokens[tokens->index];
      if (t->type == JSMN_ARRAY && t->size == 2) // of [ type, value ]
        {
          enum RESBUF_VALUE_TYPE vtype;

          rbuf = dwg_xdata_append (obj);
          if (!rbuf)
            {
              LOG_ERROR ("Out of memory");
              return DWG_ERR_OUTOFMEM;
            }
          tokens->index++;
          JSON_TOKENS_CHECK_OVERFLOW_ERR
          rbuf->type = (BITCODE_RS)json_long (dat, tokens);
          JSON_TOKENS_CHECK_OVERFLOW_ERR
          LOG_INSANE ("xdata[%u]: type %d\n", i, rbuf->type);
          size += 2;
          vtype = dwg_resbuf_value_type (rbuf->type);
          switch (vtype)
            {
            case DWG_VT_STRING:
              {
                char *s = json_string (dat, tokens);
                size_t len;
                if (!s)
                  return DWG_ERR_INVALIDDWG;
                // raw, in the codepage of the dwg. or TU below
                if (dat->from_version < R_2007)
                  s = json_u8_to_tv (s, dwg->header.codepage);
                len = strlen (s);
                JSON_TOKENS_CHECK_OVERFLOW_ERR
                if (len > 0xFFFF)
                  {
                    LOG_ERROR ("xdata string overflow len=%" PRIuSIZE, len);
                    return DWG_ERR_INVALIDDWG;
                  }
                rbuf->value.str.size = len & 0xFFFF;
                // here the xdata_size gets re-calculated from size
                PRE (R_2007) // from version
                {
                  rbuf->value.str.is_tu = 0;
                  rbuf->value.str.u.data = s;
                  rbuf->value.str.codepage = dwg->header.codepage;
                  LOG_TRACE ("xdata[%u]: \"%s\" [TV %d]\n", i, s,
                             (int)rbuf->type);
                  size += (len & 0xFFFF) + 3;
                }
                LATER_VERSIONS
                {
                  rbuf->value.str.is_tu = 1;
                  rbuf->value.str.u.wdata = bit_utf8_to_TU (s, 0);
                  free (s);
                  // the chars, not the UTF-8 bytes
                  len = bit_wcs2len (rbuf->value.str.u.wdata);
                  rbuf->value.str.size = len & 0xFFFF;
                  LOG_TRACE_TU ("xdata", rbuf->value.str.u.wdata, rbuf->type);
                  size += ((len * 2) & 0xFFFF) + 2;
                }
              }
              break;
            case DWG_VT_BOOL:
            case DWG_VT_INT8:
              {
                uint32_t l = json_long (dat, tokens);
                JSON_TOKENS_CHECK_OVERFLOW_ERR
                rbuf->value.i8 = (BITCODE_RC)l;
                LOG_TRACE ("xdata[%u]: " FORMAT_RC " [RC %d]\n", i,
                           rbuf->value.i8, (int)rbuf->type);
                size += 1;
              }
              break;
            case DWG_VT_INT16:
              {
                uint32_t l = json_long (dat, tokens);
                JSON_TOKENS_CHECK_OVERFLOW_ERR
                rbuf->value.i16 = (BITCODE_RS)l;
                LOG_TRACE ("xdata[%u]: " FORMAT_BS " [RS %d]\n", i,
                           rbuf->value.i16, (int)rbuf->type);
                size += 2;
              }
              break;
            case DWG_VT_INT32:
              {
                uint32_t l = json_long (dat, tokens);
                JSON_TOKENS_CHECK_OVERFLOW_ERR
                rbuf->value.i32 = (BITCODE_RL)l;
                LOG_TRACE ("xdata[%u]: " FORMAT_BL " [RL %d]\n", i, l,
                           (int)rbuf->type);
                size += 4;
              }
              break;
            case DWG_VT_INT64:
              {
                uint64_t l = json_longlong (dat, tokens);
                JSON_TOKENS_CHECK_OVERFLOW_ERR
                rbuf->value.i64 = l;
                LOG_TRACE ("xdata[%u]: " FORMAT_RLL " [RLL %d]\n", i, l,
                           (int)rbuf->type);
                size += 8;
              }
              break;
            case DWG_VT_REAL:
              rbuf->value.dbl = json_float (dat, tokens);
              JSON_TOKENS_CHECK_OVERFLOW_ERR
              LOG_TRACE ("xdata[%u]: %f [RD %d]\n", i, rbuf->value.dbl,
                         (int)rbuf->type);
              size += 8;
              break;
            case DWG_VT_POINT3D:
              {
                BITCODE_3BD pt = { 0.0, 0.0, 0.0 };
                json_3DPOINT (dat, tokens, name, "xdata", "3RD", &pt);
                JSON_TOKENS_CHECK_OVERFLOW_ERR
                memcpy (&rbuf->value.pt, &pt, 24);
                size += 24;
              }
              break;
            case DWG_VT_BINARY:
              {
                size_t len;
                unsigned char *s = json_binary (dat, tokens, "xdata", &len);
                JSON_TOKENS_CHECK_OVERFLOW ({
                  free (s);
                  return DWG_ERR_INVALIDDWG;
                })
                rbuf->value.str.u.data = (char *)s;
                rbuf->value.str.size = len & 0xFFFF;
                size += (len + 1) & 0xFFFF;
                break;
              }
            case DWG_VT_HANDLE:
            case DWG_VT_OBJECTID:
              {
                uint32_t l = json_long (dat, tokens);
                JSON_TOKENS_CHECK_OVERFLOW_ERR
                rbuf->value.absref = (BITCODE_RLL)l;
                LOG_TRACE ("xdata[%u]: " FORMAT_HV " [H %d]\n", i,
                           rbuf->value.absref, (int)rbuf->type);
                size += 8;
              }
              break;
            case DWG_VT_INVALID:
            default:
              break;
            }
        }
      else
        {
          json_advance_unknown (dat, tokens, t->type, 0);
          JSON_TOKENS_CHECK_OVERFLOW_ERR
        }
    }
  if (obj->xdata_size != size)
    {
      if (!does_cross_unicode_datversion (dat))
        LOG_WARN ("Changed XRECORD.xdata_size from %u to %u", obj->xdata_size,
                  size);
      else
        LOG_TRACE ("Changed XRECORD.xdata_size from %u to %u\n",
                   obj->xdata_size, size);
    }
  obj->xdata_size = size;
  return 0;
}

static int
json_acis_data (Bit_Chain *restrict dat, Dwg_Data *restrict dwg,
                jsmntokens_t *restrict tokens, const Dwg_Object *restrict obj,
                void *restrict generic)
{
  const jsmntok_t *t = &tokens->tokens[tokens->index];
  int len = 0;
  int alloc = t->end - t->start;
  int size = t->size;
  char *s = (char *)calloc (alloc, 1);
  // entities and objects (ACSH_BREP_CLASS) share the 3DSOLID fields at the
  // start of their structs, as the decoder uses them
  Dwg_Entity_3DSOLID *_obj = (Dwg_Entity_3DSOLID *)generic;
  BITCODE_BS acis_version = _obj->version;
  LOG_INSANE ("acis lines: %d\n", t->size);
  tokens->index++; // array of strings with version 1
  for (int i = 0; i < size; i++)
    {
      JSON_TOKENS_CHECK_OVERFLOW_ERR
      t = &tokens->tokens[tokens->index];
      if (t->type == JSMN_STRING)
        {
          int l = t->end - t->start;
          // could be made faster, but those strings are short, and not that
          // often.
          if (acis_version == 1)
            {
              len += l + 1;
              if (len > alloc) // cannot happen, as we take the length of the
                               // json source array
                {
                  LOG_WARN ("Internal surprise, acis_data overshoot %d > %d",
                            len, alloc);
                  alloc += 60;
                  s = (char *)realloc (s, alloc);
                }
              strncat (s, (char *)&dat->chain[t->start], l);
              strcat (s, "\n");
            }
          else
            {
              len += l;
              if (len > alloc)
                {
                  alloc = len;
                  s = (char *)realloc (s, alloc);
                }
              if (i == 0) // first line is plain, second is binary
                strncat (s, (char *)&dat->chain[t->start], l);
              else
                {
                  // the first line is the SAB magic, as "ACIS BinaryFile"
                  const unsigned blen = l / 2;
                  const int mlen = len - l;
                  unsigned read;
                  char *pos = (char *)&dat->chain[t->start];
                  if (size != 2 || mlen <= 0
                      || dwg_sab_magic_len ((const unsigned char *)s,
                                            (size_t)mlen, NULL)
                             != (size_t)mlen)
                    {
                      LOG_ERROR (
                          "Invalid %s ACIS %u json format. len %d, size %d",
                          obj->name, acis_version, len - l, size);
                      free (s);
                      return DWG_ERR_INVALIDTYPE;
                    }
                  if (!pos)
                    {
                      LOG_ERROR ("Invalid %s ACIS %u json format. NULL string",
                                 obj->name, acis_version);
                      free (s);
                      return DWG_ERR_INVALIDTYPE;
                    }
                  if ((read = (unsigned)in_hex2bin ((unsigned char *)&s[mlen],
                                                    pos, blen))
                      != blen)
                    LOG_ERROR ("in_hex2bin with key %s at pos %u of %u",
                               "acis_data", read, blen);
                  len = mlen + (int)blen;
                }
            }
        }
      tokens->index++;
    }
  LOG_TRACE ("%s.acis_data: %s\n", obj->name, s);
  // acis_data may contain NUL bytes, so not via dynapi, which has no
  // binary type for the TF of the objects
  free (_obj->acis_data);
  _obj->acis_data = (BITCODE_RC *)s;
  // The buffer length, not an independently supplied JSON field, owns
  // sab_size, even if the version key occurs later.
  _obj->sab_size = len;
  if (acis_version > 1)
    {
      BITCODE_BL *block_size = (BITCODE_BL *)calloc (2, sizeof (BITCODE_BL));
      char **encr = (char **)calloc (2, sizeof (char *));
      if (!block_size || !encr)
        {
          free (block_size);
          free (encr);
          return DWG_ERR_OUTOFMEM;
        }
      // encr_sat_data[] and block_size[] have num_blocks + 1 entries
      if (_obj->encr_sat_data)
        {
          for (BITCODE_BL k = 0; k <= _obj->num_blocks; k++)
            free (_obj->encr_sat_data[k]);
          free (_obj->encr_sat_data);
        }
      _obj->encr_sat_data = encr;
      block_size[0] = len;
      block_size[1] = 0;
      LOG_TRACE (" num_blocks: " FORMAT_BL " [BL]\n", 1);
      LOG_TRACE (" sab_size: %d [BL]\n", len);
      LOG_TRACE (" block_size[0]: %d [BL]\n", block_size[0]);
      free (_obj->block_size);
      _obj->block_size = block_size;
      _obj->num_blocks = 1;
    }
  return 0;
}

static const Dwg_DYNAPI_field *
find_field (const Dwg_DYNAPI_field *restrict fields, const char *restrict key)
{
  const Dwg_DYNAPI_field *f;
  for (f = &fields[0]; f->name; f++)
    {
      if (strEQ (f->name, key))
        return f;
    }
  return NULL;
}

static const Dwg_DYNAPI_field *
find_sizefield (const Dwg_DYNAPI_field *restrict fields,
                const char *restrict key)
{
  const Dwg_DYNAPI_field *f;
  char *s = (char *)malloc (strlen (key) + 12);
  strcpy (s, key);
  strcat (s, "_size");
  for (f = &fields[0]; f->name; f++)
    {
      if (strEQ (s, f->name))
        {
          long size = 0;
          free (s);
          return f;
        }
    }
  // tree_data, binary_data: tree_size, binary_size
  {
    const size_t l = strlen (key);
    if (l > 5 && strEQc (&key[l - 5], "_data"))
      {
        memcpy (&s[l - 5], "_size", 6);
        for (f = &fields[0]; f->name; f++)
          {
            if (strEQ (s, f->name))
              {
                free (s);
                return f;
              }
          }
      }
  }
  free (s);
  return NULL;
}

#define FIXUP_NUMFIELD(type)                                                  \
  {                                                                           \
    BITCODE_##type num;                                                       \
    BITCODE_##type _size = (BITCODE_##type)size;                              \
    LOG_TRACE ("%s = " FORMAT_##type "\n", f->name, _size);                   \
    memcpy (&((char *)_obj)[f->offset], &_size, f->size);                     \
  }                                                                           \
  break;

// A fixed BL or BLd array element key as out_edge[2] of a subclass: set it.
// Returns the field, or NULL.
static const Dwg_DYNAPI_field *
json_fixed_array_elem (Bit_Chain *restrict dat, jsmntokens_t *restrict tokens,
                       char *restrict elems, const char *restrict subclass,
                       char *restrict key1)
{
  const Dwg_DYNAPI_field *f1;
  char *p = strchr (key1, '[');
  long idx;
  if (!p)
    return NULL;
  idx = strtol (p + 1, NULL, 10);
  *p = '\0';
  f1 = dwg_dynapi_subclass_field (subclass, key1);
  if (f1 && (strEQc (f1->type, "BLd") || strEQc (f1->type, "BL")) && idx >= 0
      && (size_t)idx < f1->size / sizeof (BITCODE_BL)
      && tokens->tokens[tokens->index].type == JSMN_PRIMITIVE)
    {
      BITCODE_BL v = (BITCODE_BL)json_longlong (dat, tokens);
      memcpy (&elems[f1->offset + idx * sizeof (BITCODE_BL)], &v, sizeof (v));
      LOG_TRACE ("%s.%s[%ld]: " FORMAT_BL " [%s]\n", subclass, key1, idx, v,
                 f1->type);
      return f1;
    }
  return NULL;
}

// The fixed size of the binary fields of the Mechanical classes, which have
// no size field: a guid, the bytes of a variant, the coefficients of a
// plane. They are written as hex. 0 for others.
static size_t
json_am_fixed_binary (const char *restrict name,
                      const Dwg_DYNAPI_field *restrict f,
                      const char *restrict key)
{
  if (strNE (f->type, "TF") || memBEGINc (name, "AEC"))
    return 0;
  if (memBEGINc (key, "guid") || strEQc (key, "bytes_value"))
    return 16;
  if (strEQc (key, "long_value"))
    return 8;
  if (strEQc (key, "coefficients"))
    return 32;
  return 0;
}

// the size field in bits of the hex data of the surface profiles: the sweep
// surfaces and the ACSH_LOFT_CLASS cross sections and guides
static const char *
json_surface_sizename (const char *restrict name, const char *restrict key)
{
  if (strEQc (key, "bindata")
      && (strEQc (name, "EXTRUDEDSURFACE")
          || strEQc (name, "REVOLVEDSURFACE")))
    return "bindata_size";
  if (strEQc (name, "ACSH_EXTRUSION_CLASS")
      || strEQc (name, "ACSH_SWEEP_CLASS"))
    {
      if (strEQc (key, "sweep_entity"))
        return "sweep_entity_size";
      if (strEQc (key, "path_entity"))
        return "path_entity_size";
    }
  if (strEQc (name, "SWEPTSURFACE"))
    {
      if (strEQc (key, "sweepdata"))
        return "sweepdata_size";
      if (strEQc (key, "pathdata"))
        return "pathdata_size";
    }
  if (strEQc (name, "ACSH_LOFT_profile") && strEQc (key, "data"))
    return "size";
  return NULL;
}

// a count or size key follows the buffer or array it counts: once a
// buffer is set, its size wins, and the key is ignored
static int
json_count_key_buffered (const Dwg_DYNAPI_field *restrict fields,
                         const char *restrict key, const void *restrict _obj)
{
  const char *b1 = NULL, *b2 = NULL;
  const Dwg_DYNAPI_field *b;
  if (strEQc (key, "preview_size"))
    b1 = "preview";
  else if (strEQc (key, "tree_size"))
    b1 = "tree_data";
  else if (strEQc (key, "binary_size"))
    b1 = "binary_data";
  else if (strEQc (key, "proxy_graphics_size"))
    b1 = "proxy_graphics";
  else if (strEQc (key, "bindata_size"))
    b1 = "bindata";
  else if (strEQc (key, "sweepdata_size"))
    b1 = "sweepdata";
  else if (strEQc (key, "pathdata_size"))
    b1 = "pathdata";
  else if (strEQc (key, "sweep_entity_size"))
    b1 = "sweep_entity";
  else if (strEQc (key, "path_entity_size"))
    b1 = "path_entity";
  else if (strEQc (key, "data_size"))
    {
      b1 = "data";
      b2 = "data_date";
    }
  else if (strEQc (key, "strings_area_size"))
    b1 = "strings_area";
  else if (strEQc (key, "numdashes"))
    b1 = "dashes";
  else if (strEQc (key, "numitems"))
    {
      b1 = "texts";
      b2 = "itemhandles";
    }
  else if (strEQc (key, "data_numbits"))
    b1 = "data";
  else if (strEQc (key, "num_hdls"))
    {
      b1 = "hdls";
      b2 = "shorts";
    }
  else if (strEQc (key, "numrows") || strEQc (key, "numcols")
           || strEQc (key, "numelems"))
    {
      b1 = "exprs";
      b2 = "lut";
    }
  else
    return 0;
  if (b1)
    {
      b = find_field (fields, b1);
      if (b && *(void **)((const char *)_obj + b->offset))
        return 1;
    }
  if (b2)
    {
      b = find_field (fields, b2);
      if (b && *(void **)((const char *)_obj + b->offset))
        return 1;
    }
  return 0;
}

// fixed-size vectors the specs walk a fixed number of times:
// allocate at least that many elements, zero-filled
static int
json_fixed_vector_size (const char *restrict name, const char *restrict key)
{
  const size_t len = strlen (key);
  if (strEQc (name, "SPATIAL_FILTER")
      && (strEQc (key, "transform") || strEQc (key, "inverse_transform")))
    return 12;
  if (strEQc (key, "prop_states"))
    return 4;
  // 4x4 matrices: trans, *transform, *transmatrix, *coord_system,
  // transformation, transform3d
  if (len >= 9 && !memcmp (key + len - 9, "transform", 9))
    return 16;
  if (strEQc (key, "trans")
      || (len > 6 && !memcmp (key + len - 6, ".trans", 6)))
    return 16;
  if (len >= 12 && !memcmp (key + len - 12, "coord_system", 12))
    return 16;
  if (strEQc (key, "transformation") || strEQc (key, "transform3d"))
    return 16;
  if (strEQc (key, "transform_after_initial_creation"))
    return 16;
  if (len >= 11 && !memcmp (key + len - 11, "transmatrix", 11))
    return 16;
  return 0;
}

// subclass arrays the specs walk a fixed number of times:
// allocate at least that many elements, zero-filled
static int
json_subclass_fixed_elems (const char *restrict name, const char *restrict key)
{
  if (strEQc (name, "DIMASSOC") && strEQc (key, "ref"))
    return 6;
  if (strEQc (name, "TABLESTYLE") && strEQc (key, "rowstyles"))
    return 3;
  if (strEQc (name, "TABLESTYLE_rowstyles") && strEQc (key, "borders"))
    return 6;
  return 0;
}

// number of elements a subclass array is allocated: at least the
// array length (or 1), and at least the fixed number the specs walk
static int
json_subclass_num_alloc (int num_elems, const char *restrict name,
                         const char *restrict key)
{
  const int fixed = json_subclass_fixed_elems (name, key);
  if (num_elems < 1)
    num_elems = 1;
  return num_elems > fixed ? num_elems : fixed;
}

// MLINE.num_lines is the most lines of any vertex (RC, at most 255);
// every vertex's lines are allocated at it. Grow the vertices read
// so far, zero-filled, when a later vertex has more.
static void
json_mline_num_lines (const Dwg_Object *restrict obj, const int num_lines)
{
  Dwg_Entity_MLINE *o = obj->tio.entity->tio.MLINE;
  const int new = num_lines > 255 ? 255 : num_lines;
  int i;
  if (!o || !num_lines || new <= o->num_lines)
    return;
  if (num_lines > 255)
    LOG_WARN ("%s.num_lines %d > 255, truncated", obj->name, num_lines);
  for (i = 0; i < o->num_verts; i++)
    if (o->verts && o->verts[i].lines)
      {
        const int old = o->verts[i].num_lines;
        Dwg_MLINE_line *nl;
        if (old >= new)
          continue;
        nl = (Dwg_MLINE_line *)calloc (new, sizeof (Dwg_MLINE_line));
        if (!nl)
          continue;
        memcpy (nl, o->verts[i].lines, old * sizeof (Dwg_MLINE_line));
        free (o->verts[i].lines);
        o->verts[i].lines = nl;
        o->verts[i].num_lines = new;
      }
  o->num_lines = new;
  LOG_TRACE ("MLINE.num_lines = %d\n", new);
}

// BLOCKLOOKUPACTION: the encoder walks exprs numrows * numcols times, and
// lut numcols times; counts above the array length are reset to 0, with an
// error
static void
json_blocklookupaction_check (const Dwg_DYNAPI_field *restrict fields,
                              void *restrict _obj, const char *restrict name,
                              const char *restrict key, const long size)
{
  const Dwg_DYNAPI_field *frows = find_field (fields, "numrows");
  const Dwg_DYNAPI_field *fcols = find_field (fields, "numcols");
  BITCODE_BL rows, cols;
  if (!frows || !fcols)
    return;
  rows = *(BITCODE_BL *)((char *)_obj + frows->offset);
  cols = *(BITCODE_BL *)((char *)_obj + fcols->offset);
  if (strEQc (key, "lut") ? (long)cols > size : (long)rows * (long)cols > size)
    {
      LOG_ERROR ("%s.%s: numrows " FORMAT_BL ", numcols " FORMAT_BL
                 " above the array length %ld, reset",
                 name, key, rows, cols, size);
      *(BITCODE_BL *)((char *)_obj + frows->offset) = 0;
      *(BITCODE_BL *)((char *)_obj + fcols->offset) = 0;
    }
}

// The columns of a DATATABLE all have the DATATABLE.num_rows rows: the most
// rows of any column. Grow the columns read so far, zero-filled, when a
// later column has more.
static void
json_datatable_num_rows (const Dwg_Object *restrict obj, const int num_rows)
{
  Dwg_Object_DATATABLE *o = obj->tio.object->tio.DATATABLE;
  BITCODE_BL i;
  if (obj->fixedtype != DWG_TYPE_DATATABLE || !o
      || (BITCODE_BL)num_rows <= o->num_rows)
    return;
  for (i = 0; o->cols && i < o->num_cols; i++)
    if (o->cols[i].rows)
      {
        Dwg_DATATABLE_row *nr = (Dwg_DATATABLE_row *)calloc (
            num_rows, sizeof (Dwg_DATATABLE_row));
        if (!nr)
          return; // keep the smaller num_rows
        memcpy (nr, o->cols[i].rows, o->num_rows * sizeof (Dwg_DATATABLE_row));
        free (o->cols[i].rows);
        o->cols[i].rows = nr;
      }
  o->num_rows = (BITCODE_BL)num_rows;
  LOG_TRACE ("DATATABLE.num_rows = %d\n", num_rows);
}

static void
json_set_numfield (void *restrict _obj,
                   const Dwg_DYNAPI_field *restrict fields,
                   const char *restrict key, long size)
{
  const Dwg_DYNAPI_field *f = find_numfield (fields, key);
  if (f)
    {
      // two arrays sharing one count never raise it above the shorter
      // array; a count given before the buffer is lowered by it
      long old = 0;
      char *p = (char *)_obj + f->offset;
      if (strEQc (f->name, "numdashes") || strEQc (f->name, "numitems")
          || strEQc (f->name, "data_numbits") || strEQc (f->name, "num_hdls")
          || strEQc (f->name, "numelems") || strEQc (f->name, "num_ents")
          || strEQc (f->name, "num_segs_or_paths")
          || strEQc (f->name, "num_segments"))
        {
          switch (f->size)
            {
            case 1:
              old = *(BITCODE_B *)p;
              break;
            case 2:
              old = *(BITCODE_BS *)p;
              break;
            case 4:
              old = *(BITCODE_BL *)p;
              break;
            case 8:
              old = *(BITCODE_BLL *)p;
              break;
            default:
              LOG_ERROR ("Unknown %s dynapi size %d", key, f->size);
              return;
            }
          if (old && old < size)
            size = old;
        }
      switch (f->size)
        {
        case 1:
          FIXUP_NUMFIELD (B)
        case 2:
          FIXUP_NUMFIELD (BS)
        case 4:
          FIXUP_NUMFIELD (BL)
        case 8:
          FIXUP_NUMFIELD (BLL)
        default:
          LOG_ERROR ("Unknown %s dynapi size %d", key, f->size);
        }
    }
  else if (strEQc (key, "transmatrix") || strEQc (key, "transform")
           || strEQc (key, "trans") || strEQc (key, "inverse_transform")
           || strEQc (key, "prop_states"))
    ; // fixed-size vectors, no count field
  else if (strEQc (key, "ref"))
    {
      if (size != 4) // fixed size
        LOG_WARN ("Need 4 ref array elements, have %ld", size);
      else
        LOG_TRACE ("Check ref[] 4 ok\n");
    }
  else
    LOG_ERROR ("Unknown num_%s field", key);
}
#undef FIXUP_NUMFIELD

#define FIXUP_SIZEFIELD(type)                                                 \
  {                                                                           \
    const BITCODE_##type _size = (BITCODE_##type)len;                         \
    LOG_TRACE ("%s = " FORMAT_##type "\n", f->name, _size);                   \
    memcpy (&((char *)_obj)[f->offset], &_size, f->size);                     \
  }                                                                           \
  break;

static void
json_fixup_JUMP (Dwg_Entity_JUMP *_obj)
{
  if (_obj->jump_address_raw > 0xffffff)
    {
      _obj->jump_address &= 0xffffff;
      LOG_TRACE ("jump_address => " FORMAT_BLx "\n", _obj->jump_address);
      switch ((_obj->jump_address_raw & 0xff000000) >> 24)
        {
        case 0:
          LOG_TRACE ("jump_entity_section => DWG_ENTITIES_SECTION\n");
          break;
        case 0x40:
          _obj->jump_entity_section = DWG_BLOCKS_SECTION;
          LOG_TRACE ("jump_entity_section => DWG_BLOCKS_SECTION\n");
          break;
        case 0x80:
          _obj->jump_entity_section = DWG_EXTRA_SECTION;
          LOG_TRACE ("jump_entity_section => DWG_EXTRA_SECTION\n");
          break;
        default:
          LOG_ERROR ("Invalid jump_entity_section %x ignored",
                     (_obj->jump_address_raw & 0xff000000) >> 24);
        }
    }
  else
    LOG_TRACE ("jump_entity_section => DWG_ENTITIES_SECTION\n");
}

// e.g. for TF strings: preview + preview_size.
static void
json_set_sizefield (void *restrict _obj,
                    const Dwg_DYNAPI_field *restrict fields,
                    const char *restrict key, const size_t len)
{
  const Dwg_DYNAPI_field *f = find_sizefield (fields, key);
  if (f)
    {
      switch (f->size)
        {
        case 1:
          FIXUP_SIZEFIELD (B)
        case 2:
          FIXUP_SIZEFIELD (BS)
        case 4:
          FIXUP_SIZEFIELD (BL)
        case 8:
          FIXUP_SIZEFIELD (BLL)
        default:
          LOG_ERROR ("Unknown %s dynapi size %d", key, f->size);
        }
    }
  else
    {
      LOG_ERROR ("Unknown %s size field", key);
    }
}
#undef FIXUP_SIZE

/* The unions are selected by a field of their struct, as the spec reads,
   writes and frees them: MULTILEADER.ctx.content by has_content_txt or
   has_content_blk, EvalExpr.value by value_code, EvalVariant.u by code.
   Accept a member key only when its selector picks it, and a selector key
   only while it picks no member yet, so a member already set never changes
   its meaning. */
static bool
json_mleader_ctx_key_ok (const Dwg_MLEADER_AnnotContext *restrict ctx,
                         const char *restrict key)
{
  if (strEQc (key, "has_content_txt") || strEQc (key, "has_content_blk"))
    return !ctx->has_content_txt && !ctx->has_content_blk;
  return true;
}

// MLEADER_Content_MText or _Block, only embedded in MULTILEADER.ctx.content
static bool
json_mleader_content_ok (const Dwg_Object *restrict obj,
                         const char *restrict name)
{
  const Dwg_MLEADER_AnnotContext *ctx;
  if (!obj->name || strNE (obj->name, "MULTILEADER"))
    return false;
  ctx = &obj->tio.entity->tio.MULTILEADER->ctx;
  if (strEQc (name, "MLEADER_Content_MText"))
    return ctx->has_content_txt && !ctx->has_content_blk;
  return ctx->has_content_blk && !ctx->has_content_txt;
}

static bool
json_evalexpr_key_ok (const Dwg_EvalExpr *restrict ee,
                      const char *restrict key)
{
  static const struct
  {
    const char *key;
    BITCODE_BSd value_code;
  } members[] = {
    { "value.num40", 40 },   { "value.pt2d", 10 },   { "value.pt3d", 11 },
    { "value.text1", 1 },    { "value.long90", 90 }, { "value.handle91", 91 },
    { "value.short70", 70 },
  };
  if (strEQc (key, "value_code"))
    return !ee->value_code;
  for (int i = 0; i < ARRAY_SIZE (members); i++)
    if (strEQ (key, members[i].key))
      return ee->value_code == members[i].value_code;
  return true;
}

static bool
json_evalvariant_key_ok (const Dwg_EvalVariant *restrict ev,
                         const char *restrict key)
{
  static const struct
  {
    const char *key;
    enum RESBUF_VALUE_TYPE type;
  } members[] = {
    { "u.bd", DWG_VT_REAL },     { "u.bl", DWG_VT_INT32 },
    { "u.bs", DWG_VT_INT16 },    { "u.rc", DWG_VT_INT8 },
    { "u.text", DWG_VT_STRING }, { "u.handle", DWG_VT_HANDLE },
  };
  enum RESBUF_VALUE_TYPE type;
  if (strEQc (key, "code"))
    return !ev->code;
  type = dwg_resbuf_value_type (ev->code);
  if (type == DWG_VT_OBJECTID) // in u.handle also
    type = DWG_VT_HANDLE;
  for (int i = 0; i < ARRAY_SIZE (members); i++)
    if (strEQ (key, members[i].key))
      return ev->code && type == members[i].type;
  return true;
}

static bool
json_union_key_ok (const Dwg_Object *restrict obj, const void *restrict _obj,
                   const char *restrict name, const char *restrict key)
{
  if (strEQc (name, "MLEADER_AnnotContext"))
    return json_mleader_ctx_key_ok ((const Dwg_MLEADER_AnnotContext *)_obj,
                                    key);
  if (strEQc (name, "MLEADER_Content_MText")
      || strEQc (name, "MLEADER_Content_Block"))
    return json_mleader_content_ok (obj, name);
  if (strEQc (name, "EvalExpr"))
    return json_evalexpr_key_ok ((const Dwg_EvalExpr *)_obj, key);
  if (strEQc (name, "EvalVariant"))
    return json_evalvariant_key_ok ((const Dwg_EvalVariant *)_obj, key);
  return true;
}

// an inline fixed array of structs, as conn_pts[6]: the size of more than
// one element
static bool
json_is_inline_struct_array (const Dwg_DYNAPI_field *restrict f)
{
  char *subclass;
  int size_elem;
  if (f->type[strlen (f->type) - 1] == '*')
    return false;
  subclass = dwg_dynapi_subclass_name (f->type);
  if (!subclass)
    return false;
  size_elem = dwg_dynapi_fields_size (subclass);
  free (subclass);
  return size_elem > 0 && f->size > (unsigned)size_elem;
}

// The array of a class which has the class again, declared before its
// element as "struct _dwg_<class>_<field>*". E.g. GeVariant.dict,
// AcmCLeaderNode.nodes. An owned array, not a back-pointer.
static bool
json_is_self_array (const char *restrict name,
                    const Dwg_DYNAPI_field *restrict f)
{
  const size_t nlen = strlen (name);
  const size_t klen = strlen (f->name);
  const char *s = f->type;
  if (!memBEGINc (s, "struct _dwg_"))
    return false;
  s += strlen ("struct _dwg_");
  if (strncmp (s, name, nlen) || s[nlen] != '_')
    return false;
  s += nlen + 1;
  return !strncmp (s, f->name, klen) && s[klen] == '*' && !s[klen + 1];
}
// as AEC_MAX_DEPTH, the decoder limit
#define JSON_MAX_SELF_DEPTH 64
static int json_self_depth = 0;

// needs to be recursive, for search in subclasses
static int
_set_struct_field (Bit_Chain *restrict dat, const Dwg_Object *restrict obj,
                   jsmntokens_t *restrict tokens, void *restrict _obj,
                   const char *restrict name, const char *restrict key,
                   const Dwg_DYNAPI_field *restrict fields)
{
  Dwg_Data *restrict dwg = obj->parent;
  const Dwg_DYNAPI_field *f = (Dwg_DYNAPI_field *)fields;
  const jsmntok_t *t = &tokens->tokens[tokens->index];
  int error = 0;
  bool is_self_array = false;
  LOG_INSANE ("-search %s key %s: %s %.*s\n", name, key,
              json_typename (t->type), t->end - t->start,
              &dat->chain[t->start]);
  JSON_TOKENS_CHECK_OVERFLOW_ERR;
  // internal bookkeeping fields, as __iterator, are never imported
  if (key[0] == '_' && key[1] == '_')
    {
      LOG_ERROR ("%s.%s: internal field, ignored", name, key);
      json_advance_unknown (dat, tokens, t->type, 0);
      JSON_TOKENS_CHECK_OVERFLOW_ERR;
      return 1; // found
    }
  if (!json_union_key_ok (obj, _obj, name, key))
    {
      LOG_ERROR ("%s.%s not selected by its union selector, ignored", name,
                 key);
      json_advance_unknown (dat, tokens, t->type, 0);
      JSON_TOKENS_CHECK_OVERFLOW_ERR;
      return 1; // found
    }
  for (; f->name; f++)
    {
      if (strEQ (f->name, key))
        break;
    }
  // Found common, subclass or entity key, check types
  if (f && f->name)
    {
      LOG_INSANE ("-found %s [%s] %s\n", f->name, f->type,
                  json_typename (t->type));
      // A repeated key of an allocated string, vector or array replaces it:
      // free the previous so it does not leak. The field is set again below.
      // Back-pointers (parent, dwg, *_parent: struct _dwg_*), the handleref
      // and the eed are not owned by this field, or have their own count:
      // never set from JSON (CWE-416, CWE-763).
      is_self_array = t->type == JSMN_ARRAY && json_is_self_array (name, f);
      if (f->size == sizeof (void *) && !is_self_array
          && (memBEGINc (f->type, "struct ") || strEQc (f->type, "Dwg_Eed*")
              || strEQc (f->type, "Dwg_Handle*")))
        {
          LOG_ERROR ("%s.%s: [%s] cannot be set, ignored", name, key, f->type);
          json_advance_unknown (dat, tokens, t->type, 0);
          JSON_TOKENS_CHECK_OVERFLOW_ERR;
          return 1; // found
        }
      // block_size[] is derived from encr_sat_data[] (and acis_data), which
      // the writers read block_size[i] bytes of (CWE-126).
      if (strEQc (key, "block_size") && find_field (fields, "encr_sat_data"))
        {
          LOG_TRACE ("%s.%s: (ignored)\n", name, key);
          json_advance_unknown (dat, tokens, t->type, 0);
          JSON_TOKENS_CHECK_OVERFLOW_ERR;
          return 1; // found
        }
      if (f->is_malloc && f->size == sizeof (void *) && strNE (f->type, "H")
          && *(void **)((char *)_obj + f->offset) != NULL)
        {
          free (*(void **)((char *)_obj + f->offset));
          *(void **)((char *)_obj + f->offset) = NULL;
        }
      if (t->type == JSMN_PRIMITIVE
          && (strEQc (f->type, "BD") || strEQc (f->type, "RD")
              || strEQc (f->type, "BT")))
        {
          if (f->size > sizeof (double))
            {
              json_float (dat, tokens);
              LOG_ERROR ("%s.%s: Invalid type, array expected for [%s]\n",
                         name, key, f->type);
              error |= DWG_ERR_INVALIDTYPE;
            }
          else
            {
              double num = json_float (dat, tokens);
              JSON_TOKENS_CHECK_OVERFLOW_ERR;
              LOG_TRACE ("%s.%s: %f [%s]\n", name, key, num, f->type);
              dwg_dynapi_field_set_value (dwg, _obj, f, &num, 0);
            }
        }
      // all numfields are calculated from actual array sizes
      // for easier adding or deleting entries.
      // Also the flattened subclass fields with a prefix, as
      // TABLESTYLE_cellstyle "cellstyle.num_borders": set after its array,
      // it left more borders counted than allocated.
      else if (t->type == JSMN_PRIMITIVE
               && (memBEGINc (key, "num_") || strEQc (key, "cfb_size")
                   || (strrchr (key, '.')
                       && memBEGINc (strrchr (key, '.') + 1, "num_"))
                   || strEQc (key, "shsw_num_blocks")
                   // DbRefAcMeValArray: the count of its refs
                   || (strEQc (key, "count") && find_field (fields, "refs"))
                   || (strEQc (key, "sab_size")
                       && find_field (fields, "acis_data"))))
        {
          tokens->index++;
          JSON_TOKENS_CHECK_OVERFLOW_ERR;
          LOG_TRACE ("%s.%s: %.*s (ignored)\n", name, key, t->end - t->start,
                     &dat->chain[t->start]);
        }
      else if (t->type == JSMN_PRIMITIVE
               && (strEQc (f->type, "RC") || strEQc (f->type, "B")
                   || strEQc (f->type, "BB") || strEQc (f->type, "RS")
                   || strEQc (f->type, "BS") || strEQc (f->type, "RL")
                   || strEQc (f->type, "BL") || strEQc (f->type, "BLd")
                   || strEQc (f->type, "BSd") || strEQc (f->type, "RCd")
                   || strEQc (f->type, "RSd") || strEQc (f->type, "4BITS")
                   || strEQc (f->type, "BLx") || strEQc (f->type, "RLx")))
        {
          if (f->size > sizeof (uint32_t))
            {
              json_long (dat, tokens);
              LOG_ERROR ("%s.%s: Invalid type, array expected for [%s]\n",
                         name, key, f->type);
              error |= DWG_ERR_INVALIDTYPE;
            }
          else
            {
              uint32_t num = json_long (dat, tokens);
              JSON_TOKENS_CHECK_OVERFLOW_ERR
              // once the buffer is set, its size wins: ignore the key
              if (json_count_key_buffered (fields, key, _obj))
                {
                  LOG_WARN ("%s.%s ignored, buffer already set", name, key);
                }
              else
                {
                  LOG_TRACE ("%s.%s: " FORMAT_BL " [%s]\n", name, key, num,
                             f->type);
                  // The OLE payload is stored in the document, so it can
                  // never be larger than the document itself. An overlarge
                  // data_size (a crafted 3851730860) is a decode error
                  // (GHSA-37mv-q3xr-pjjc). It applies to a data_size key
                  // given before the data.
                  if (strEQc (key, "data_size")
                      && (obj->fixedtype == DWG_TYPE_OLE2FRAME
                          || obj->fixedtype == DWG_TYPE_OLEFRAME)
                      && num > dat->size)
                    {
                      LOG_ERROR ("%s.data_size " FORMAT_BL " > size "
                                 "%" PRIuSIZE ", invalid",
                                 name, num, dat->size);
                      num = 0;
                    }
                  {
                    json_uint_t u;
                    dwg_dynapi_field_set_value (
                        dwg, _obj, f, json_uint_ptr (&u, num, f->size), 0);
                  }
                  if (strEQc (name, "JUMP")
                      && strEQc (key, "jump_address_raw"))
                    {
                      json_fixup_JUMP ((Dwg_Entity_JUMP *)_obj);
                      LOG_TRACE ("%s.%s: " FORMAT_BLx "\n", name, key, num);
                    }
                }
            }
        }
      else if (t->type == JSMN_PRIMITIVE
               && (strEQc (f->type, "RLL") || strEQc (f->type, "BLL")))
        {
          if (f->size > sizeof (uint64_t))
            {
              json_longlong (dat, tokens);
              LOG_ERROR ("%s.%s: Invalid type, array expected for [%s]\n",
                         name, key, f->type);
              error |= DWG_ERR_INVALIDTYPE;
            }
          else
            {
              uint64_t num = json_longlong (dat, tokens);
              JSON_TOKENS_CHECK_OVERFLOW_ERR
              LOG_TRACE ("%s.%s: " FORMAT_RLL " [%s]\n", name, key, num,
                         f->type);
              dwg_dynapi_field_set_value (dwg, _obj, f, &num, 0);
            }
        }
      // TFF not yet in dynapi.c
      else if (t->type == JSMN_STRING
               && (strEQc (f->type, "TV") || strEQc (f->type, "T")
                   || strEQc (f->type, "TF") || strEQc (f->type, "TU")
                   || strEQc (f->type, "D2T")))
        {
          char *str = json_string (dat, tokens);
          size_t len = strlen (str);
          const char *sizename = NULL;
          JSON_TOKENS_CHECK_OVERFLOW_ERR
          // the dynapi has no DXF 310 for the data in the profile arrays and
          // the surface profiles, with the size in bits
          if (f->dxf == 310 || strEQc (key, "data_date")
              || (strEQc (key, "data")
                  && strEQc (name, "LOFTEDSURFACE_Profile"))
              || (strEQc (key, "binary_data")
                  && strEQc (name, "SPATIAL_INDEX"))
              // AmgBhBgEntityImpl, AmgBhHardwareImpl
              || (strEQc (key, "chunk") && find_field (fields, "chunk_size"))
              || json_am_fixed_binary (name, f, key)
              || json_surface_sizename (name, key)) // is BINARY
            {
              // convert from hex
              size_t blen = len / 2;
              size_t read;
              // the encoder writes all bytes of a fixed size
              const size_t fixed = json_am_fixed_binary (name, f, key);
              unsigned char *buf
                  = len || fixed
                        ? (unsigned char *)calloc (MAX (blen, fixed) + 1, 1)
                        : NULL;
              char *pos = str;
              char *old;
              const Dwg_DYNAPI_field *sf;
              if (buf && pos)
                {
                  if ((read = in_hex2bin (buf, pos, blen)) != blen)
                    LOG_ERROR ("in_hex2bin with key %s at pos %" PRIuSIZE
                               " of %" PRIuSIZE,
                               key, read, blen);
                  buf[blen] = '\0';
                  LOG_TRACE ("%s.%s: '%.*s'... [BINARY %" PRIuSIZE "]\n", name,
                             key, MIN ((int)len, 60), str, len);
                }
              free (str);
              // the buffer sets the size field; the value.data_date of a
              // TABLE or FIELD is written as hex binary, counted by
              // data_size, and the PROXY data by data_numbits in bits.
              // The LOFTEDSURFACE profile data_size is in bits also.
              if (strEQc (key, "data_date"))
                json_set_sizefield (_obj, fields, "data", blen);
              else if ((strEQc (key, "data")
                        && ((sf = find_field (fields, "data_numbits"))
                            || (strEQc (name, "LOFTEDSURFACE_Profile")
                                && (sf = find_field (fields, "data_size")))))
                       || ((sizename = json_surface_sizename (name, key))
                           && (sf = find_field (fields, sizename))))
                {
                  BITCODE_BL bits = (BITCODE_BL)(blen * 8);
                  BITCODE_BL given = 0;
                  // keep the exact bit count of a preceding data_numbits,
                  // if it fits into the last byte
                  if (sf->size == sizeof (given))
                    memcpy (&given, &((char *)_obj)[sf->offset],
                            sizeof (given));
                  if (given && given <= bits && given + 8 > bits)
                    bits = given;
                  memcpy (&((char *)_obj)[sf->offset], &bits, sf->size);
                  LOG_TRACE ("%s = " FORMAT_BL "\n", sf->name, bits);
                  // the PROXY data_size are the imported bytes, checked
                  // against a later data_numbits
                  if (strEQc (sf->name, "data_numbits")
                      && (sf = find_field (fields, "data_size"))
                      && sf->size == sizeof (BITCODE_BL))
                    {
                      BITCODE_BL size = (BITCODE_BL)blen;
                      memcpy (&((char *)_obj)[sf->offset], &size, sf->size);
                    }
                }
              // the OLE2FRAME data is written by cfb_size
              else if (strEQc (key, "data")
                       && (sf = find_field (fields, "cfb_size")))
                {
                  BITCODE_RL size = (BITCODE_RL)blen;
                  memcpy (&((char *)_obj)[sf->offset], &size, sf->size);
                  LOG_TRACE ("%s = " FORMAT_RL "\n", sf->name, size);
                }
              else if (!fixed)
                json_set_sizefield (_obj, fields, key, blen);
              // set the ptr directly, no alloc, no conversion.
              old = &((char *)_obj)[f->offset];
              memcpy (old, &buf, f->size);
            }
          // is r11 fixed size string? (tables and controls,
          // marked as TV, not TF)
          else if (dwg->header.from_version <= R_12
                   && strNE (key, "strings_area") // the 256 byte hex below
                   && (dwg_obj_is_table (obj) || dwg_obj_is_control (obj)))
            {
              // sizes:
              // 16: DIMSTYLE.DIM*
              // 32: *.name
              // 48: LTYPE.description
              // 64: STYLE.font_file, bigfont_file
              // 66: DIMSTYLE.DIMBLK2_T
              const int k = strEQc (key, "name")               ? 32
                            : obj->fixedtype == DWG_TYPE_LTYPE ? 48
                            : obj->fixedtype == DWG_TYPE_DIMSTYLE
                                    && strEQc (key, "DIMBLK2_T")
                                ? 66
                            : obj->fixedtype == DWG_TYPE_DIMSTYLE ? 16
                                                                  : 64;
              if (strEQc (f->type, "TF")) // a raw buffer
                {
                  char *old;
                  tokens->index--;
                  free (str);
                  str = json_fixed_string (dat, k, tokens);
                  LOG_TRACE ("%s.%s: \"%s\" [TF %d %d]\n", name, key, str, k,
                             f->dxf);
                  old = &((char *)_obj)[f->offset];
                  memcpy (old, &str, sizeof (char *));
                }
              else // the encoder pads it
                {
                  size_t l, n = 0;
                  // max k chars, not UTF-8 bytes
                  for (l = 0; str[l]; l++)
                    if (((unsigned char)str[l] & 0xC0) != 0x80
                        && n++ == (size_t)k)
                      break;
                  if (str[l])
                    {
                      LOG_WARN ("Overlarge JSON TF value \"%s\" stripped to "
                                "\"%.*s\"",
                                str, (int)l, str);
                      str[l] = '\0';
                    }
                  LOG_TRACE ("%s.%s: \"%s\" [TF %d %d]\n", name, key, str, k,
                             f->dxf);
                  dwg_dynapi_field_set_value (dwg, _obj, f, &str, 1);
                  free (str);
                }
            }
          else if (strEQc (f->type, "TF")) // oleclient, strings_area, ...
                                           // fixup size field
            {
              char *old;
              if (strEQc (key, "strings_area"))
                {
                  const size_t k
                      = dwg->header.from_version > R_2004 ? 512 : 256;
                  const size_t blen = len / 2;
                  // binary hexstring
                  BITCODE_TF buf = (BITCODE_TF)malloc (blen);
                  len = in_hex2bin (buf, str, blen);
                  if (len != blen)
                    LOG_ERROR ("in_hex2bin with key %s at pos %" PRIuSIZE
                               " of %" PRIuSIZE,
                               key, len, blen);
                  memcpy (str, buf, len);
                  free (buf);
                  if (len > k)
                    {
                      LOG_ERROR ("Illegal %s.%s length %" PRIuSIZE
                                 " > %" PRIuSIZE ", stripped",
                                 name, key, len, k);
                      len = k;
                    }
                  else if (len != k)
                    {
                      str = (char *)realloc (str, k);
                      memset (&str[len], 0, k - len);
                    }
                  // the size of the buffer, not a JSON strings_area_size
                  len = k;
                }
              else if (f->size > sizeof (char *))
                {
                  str = (char *)realloc (str, f->size);
                  memset (&str[len + 1], 0, f->size - len - 1);
                }
              LOG_TRACE ("%s.%s: \"%s\" [%s %d]\n", name, key, str, f->type,
                         f->size);
              json_set_sizefield (_obj, fields, key, len);
              old = &((char *)_obj)[f->offset];
              memcpy (old, &str, sizeof (char *));
              // dwg_dynapi_field_set_value (dwg, _obj, f, &str, 1);
            }
          else
            {
              LOG_TRACE ("%s.%s: \"%s\" [%s] len=%d\n", name, key, str,
                         f->type, (int)len);
              dwg_dynapi_field_set_value (dwg, _obj, f, &str, 1);
              free (str);
            }
        }
      // arrays
      else if (t->type == JSMN_ARRAY
               && (strEQc (f->type, "3BD") || strEQc (f->type, "3RD")
                   || strEQc (f->type, "3DPOINT") || strEQc (f->type, "BE")
                   || strEQc (f->type, "3BD_1")))
        {
          BITCODE_3DPOINT pt;
          // GHSA-735q-q2r6-q243: e.g. workplane[3] is wider than one point
          if (f->size != sizeof (pt))
            {
              LOG_ERROR ("%s.%s: invalid point for a [%s] field of size %d",
                         name, key, f->type, (int)f->size);
              json_advance_unknown (dat, tokens, t->type, 0);
              error |= DWG_ERR_INVALIDTYPE;
            }
          else
            {
              int isset = json_3DPOINT (dat, tokens, name, key, f->type, &pt);
              JSON_TOKENS_CHECK_OVERFLOW_ERR
              if (isset)
                dwg_dynapi_field_set_value (dwg, _obj, f, &pt, 1);
            }
        }
      else if (t->type == JSMN_ARRAY
               && (strEQc (f->type, "2BD") || strEQc (f->type, "2RD")
                   || strEQc (f->type, "2DPOINT")
                   || strEQc (f->type, "2BD_1")))
        {
          BITCODE_2DPOINT pt;
          if (f->size != sizeof (pt))
            {
              LOG_ERROR ("%s.%s: invalid point for a [%s] field of size %d",
                         name, key, f->type, (int)f->size);
              json_advance_unknown (dat, tokens, t->type, 0);
              error |= DWG_ERR_INVALIDTYPE;
            }
          else
            {
              int isset = json_2DPOINT (dat, tokens, name, key, f->type, &pt);
              JSON_TOKENS_CHECK_OVERFLOW_ERR
              if (isset)
                dwg_dynapi_field_set_value (dwg, _obj, f, &pt, 1);
            }
        }
      else if (strEQc (f->type, "TIMEBLL") || strEQc (f->type, "TIMERLL"))
        {
          static BITCODE_TIMEBLL date = { 0, 0, 0 };
          json_TIMEBLL (dat, tokens, key, &date);
          JSON_TOKENS_CHECK_OVERFLOW_ERR
          dwg_dynapi_field_set_value (dwg, _obj, f, &date, 1);
        }
      else if (strEQc (f->type, "CMC"))
        {
          BITCODE_CMC color = { 0, 0, 0, 0, 0, NULL, NULL, NULL, 0, 0, 0 };
          json_CMC (dat, dwg, tokens, name, key, &color);
          JSON_TOKENS_CHECK_OVERFLOW_ERR
          dwg_dynapi_field_set_value (dwg, _obj, f, &color, 1);
        }
      else if (t->type == JSMN_ARRAY && strEQc (f->type, "H"))
        {
          BITCODE_H hdl;
          hdl = json_HANDLE (dat, dwg, tokens, name, key, obj, -1);
          JSON_TOKENS_CHECK_OVERFLOW_ERR
          if (hdl)
            dwg_dynapi_field_set_value (dwg, _obj, f, &hdl, 1);
        }
      else if (t->type == JSMN_ARRAY && strEQc (f->type, "H*"))
        {
          BITCODE_BL size1 = t->size;
          BITCODE_H *hdls;
          if (memBEGINc (name, "DICTIONARY") && strEQc (key, "itemhandles"))
            {
              LOG_ERROR ("Illegal old json format");
              return DWG_ERR_INVALIDDWG;
            }
          hdls
              = size1 ? (BITCODE_H *)calloc (size1, sizeof (BITCODE_H)) : NULL;
          json_set_numfield (_obj, fields, key, (long)size1);
          tokens->index++;
          for (int k = 0; k < t->size; k++)
            {
              BITCODE_H hdl;
              JSON_TOKENS_CHECK_OVERFLOW_ERR
              hdl = json_HANDLE (dat, dwg, tokens, name, key, obj, k);
              if (k < (int)size1)
                {
                  if (hdl)
                    hdls[k] = hdl;
                  else
                    hdls[k] = dwg_add_handleref (dwg, 0, 0, NULL);
                }
              else
                LOG_WARN ("ignored");
            }
          if (!size1)
            LOG_TRACE ("%s.%s: [%s] empty\n", name, key, f->type);
          // memcpy (&((char *)_obj)[f->offset], &hdls, sizeof (hdls));
          dwg_dynapi_field_set_value (dwg, _obj, f, &hdls, 1);
        }
      else if (t->type == JSMN_ARRAY
               && (strEQc (f->type, "T*") || strEQc (f->type, "TV*")))
        {
          int skip = 0;
          BITCODE_BL size1 = t->size;
          BITCODE_T *elems;
          if (memBEGINc (name, "DICTIONARY") && strEQc (key, "texts"))
            {
              LOG_ERROR ("Illegal old json format");
              return DWG_ERR_INVALIDDWG;
            }
          elems
              = size1 ? (BITCODE_T *)calloc (size1, sizeof (BITCODE_T)) : NULL;
          json_set_numfield (_obj, fields, key, (long)size1);
          if (strEQc (key, "exprs"))
            json_blocklookupaction_check (fields, _obj, name, key, size1);
          tokens->index++;
          for (int k = 0; k < t->size; k++)
            {
              JSON_TOKENS_CHECK_OVERFLOW_ERR
              if (k < (int)size1)
                {
                  elems[k] = json_T (dat, tokens);
                  LOG_TRACE ("%s.%s[%d]: \"%s\" [%s]\n", name, key, k,
                             T_STR (elems[k]), f->type);
                }
              else
                {
                  tokens->index++;
                  t = &tokens->tokens[tokens->index];
                  LOG_WARN ("%s.%s[%d]: \"%.*s\" [%s] ignored", name, key, k,
                            t->end - t->start, &dat->chain[t->start], f->type);
                }
            }
          if (!t->size)
            LOG_TRACE ("%s.%s: [%s] empty\n", name, key, f->type);
          dwg_dynapi_field_set_value (dwg, _obj, f, &elems, 1);
        }
      else if (t->type == JSMN_ARRAY
               && (strEQc (f->type, "3DPOINT*") || strEQc (f->type, "3BD*")))
        {
          int size1 = t->size;
          BITCODE_3DPOINT *pts
              = size1 ? (BITCODE_3BD *)calloc (size1, sizeof (BITCODE_3BD))
                      : NULL;
          json_set_numfield (_obj, fields, key, size1);
          tokens->index++;
          for (int k = 0; k < size1; k++)
            {
              JSON_TOKENS_CHECK_OVERFLOW_ERR;
              json_3DPOINT (dat, tokens, name, key, f->type, &pts[k]);
            }
          if (!size1)
            LOG_TRACE ("%s.%s: [%s] empty\n", name, key, f->type);
          dwg_dynapi_field_set_value (dwg, _obj, f, &pts, 1);
        }
      else if (t->type == JSMN_ARRAY && strEQc (f->type, "2RD*"))
        {
          const int size1 = t->size;
          BITCODE_2DPOINT *pts = size1 ? (BITCODE_2DPOINT *)calloc (
                                             size1, sizeof (BITCODE_2DPOINT))
                                       : NULL;
          json_set_numfield (_obj, fields, key, size1);
          tokens->index++;
          for (int k = 0; k < size1; k++)
            {
              JSON_TOKENS_CHECK_OVERFLOW_ERR;
              json_2DPOINT (dat, tokens, name, key, f->type, &pts[k]);
            }
          if (!size1)
            LOG_TRACE ("%s.%s: [%s] empty\n", name, key, f->type);
          dwg_dynapi_field_set_value (dwg, _obj, f, &pts, 1);
        }
      else if (t->type == JSMN_ARRAY
               && (strEQc (f->type, "BD*") || strEQc (f->type, "RD")))
        {
          const int size1 = t->size;
          const int max_k
              = !f->is_malloc ? (int)(f->size / sizeof (BITCODE_BD)) : size1;
          BITCODE_BD *nums;
          // fail if not malloced or inlined array (but json has an array)
          if (f->size <= 8 && size1 > 1 && !f->is_malloc)
            {
              LOG_ERROR ("Invalid JSON: %s.%s array where primitive expected",
                         name, f->name);
              tokens->index += size1;
              return 0;
            }
          if (f->is_malloc)
            {
              // fixed vectors are walked a fixed number of times by the
              // spec: allocate at least that many elements, zero-filled
              int alloc1 = size1;
              const int fixed = json_fixed_vector_size (name, key);
              if (fixed > alloc1)
                alloc1 = fixed;
              nums = alloc1
                         ? (BITCODE_BD *)calloc (alloc1, sizeof (BITCODE_BD))
                         : NULL;
              if (!fixed)
                json_set_numfield (_obj, fields, key, size1);
            }
          else
            {
              nums = (BITCODE_BD *)calloc (f->size, 1);
            }
          tokens->index++;
          for (int k = 0; k < size1; k++)
            {
              JSON_TOKENS_CHECK_OVERFLOW_ERR
              if (k < max_k)
                {
                  nums[k] = json_float (dat, tokens);
                  LOG_TRACE ("%s.%s[%d]: %f [%s]\n", name, key, k, nums[k],
                             f->type);
                }
              else
                {
                  LOG_WARN ("Ignored %s.%s[%d]: %f [%s]", name, key, k,
                            json_float (dat, tokens), f->type);
                }
            }
          if (!size1)
            {
              LOG_TRACE ("%s.%s: [%s] empty\n", name, key, f->type);
              if (f->is_malloc && nums) // a fixed vector, still zero-filled
                dwg_dynapi_field_set_value (dwg, _obj, f, &nums, 1);
            }
          else
            {
              if (f->is_malloc) // BD*, just copy the pointer
                dwg_dynapi_field_set_value (dwg, _obj, f, &nums, 1);
              else
                { // copy all values
                  dwg_dynapi_field_set_value (dwg, _obj, f, nums, 1);
                  free (nums);
                }
            }
        }
      else if (t->type == JSMN_ARRAY
               && (strEQc (f->type, "BL*") || strEQc (f->type, "BLd")
                   || (strEQc (f->type, "BL")
                       && f->size > sizeof (BITCODE_BL))))
        {
          const int size1 = t->size;
          const int max_k
              = !f->is_malloc ? (int)(f->size / sizeof (BITCODE_BL)) : size1;
          BITCODE_BL *nums;
          // fail if not malloced or inlined array (but json has an array)
          if (f->size <= 4 && size1 > 1)
            {
              LOG_ERROR ("Invalid JSON: %s.%s array where primitive expected",
                         name, f->name);
              tokens->index += size1;
              return 0;
            }
          if (f->is_malloc)
            {
              // fixed vectors are walked a fixed number of times by the
              // spec: allocate at least that many elements, zero-filled
              int alloc1 = size1;
              const int fixed = json_fixed_vector_size (name, key);
              if (fixed > alloc1)
                alloc1 = fixed;
              nums = alloc1
                         ? (BITCODE_BL *)calloc (alloc1, sizeof (BITCODE_BL))
                         : NULL;
              json_set_numfield (_obj, fields, key, size1);
            }
          else
            nums = (BITCODE_BL *)calloc (f->size, 1);
          tokens->index++;
          for (int k = 0; k < size1; k++)
            {
              JSON_TOKENS_CHECK_OVERFLOW_ERR
              if (k < max_k)
                {
                  nums[k] = json_long (dat, tokens);
                  if (strEQc (f->type, "BL*"))
                    {
                      LOG_TRACE ("%s.%s[%d]: " FORMAT_BL " [%s]\n", name, key,
                                 k, nums[k], f->type);
                    }
                  else
                    {
                      LOG_TRACE ("%s.%s[%d]: " FORMAT_BLd " [%s]\n", name, key,
                                 k, nums[k], f->type);
                    }
                }
              else
                {
                  tokens->index++;
                  LOG_TRACE ("%s.%s[%d]: [%s] ignored\n", name, key, k,
                             f->type);
                }
            }
          if (!size1)
            {
              LOG_TRACE ("%s.%s: [%s] empty\n", name, key, f->type);
              if (f->is_malloc && nums) // a fixed vector, still zero-filled
                dwg_dynapi_field_set_value (dwg, _obj, f, &nums, 1);
            }
          else
            {
              if (f->is_malloc) // BL*
                dwg_dynapi_field_set_value (dwg, _obj, f, &nums, 1);
              else
                {
                  dwg_dynapi_field_set_value (dwg, _obj, f, nums, 1);
                  free (nums);
                }
            }
        }
      else if (t->type == JSMN_ARRAY
               && (strEQc (f->type, "BS") || strEQc (f->type, "BS*")
                   || strEQc (f->type, "BSd") || strEQc (f->type, "RS")))
        {
          const int size1 = t->size;
          const int max_k
              = !f->is_malloc ? (int)(f->size / sizeof (BITCODE_BS)) : size1;
          BITCODE_BS *nums;
          // fail if not malloced or inlined array (but json has an array)
          if (f->size <= 2 && size1 > 1)
            {
              LOG_ERROR ("Invalid JSON: %s.%s array where primitive expected",
                         name, f->name);
              tokens->index += size1;
              return 0;
            }
          if (f->is_malloc)
            {
              nums = size1 ? (BITCODE_BS *)calloc (size1, sizeof (BITCODE_BS))
                           : NULL;
              json_set_numfield (_obj, fields, key, size1);
            }
          else
            nums = (BITCODE_BS *)calloc (f->size, 1);
          tokens->index++;
          for (int k = 0; k < size1; k++)
            {
              JSON_TOKENS_CHECK_OVERFLOW_ERR
              if (k < max_k)
                {
                  nums[k] = (BITCODE_BS)json_long (dat, tokens);
                  LOG_TRACE ("%s.%s[%d]: " FORMAT_BS " [%s]\n", name, key, k,
                             nums[k], f->type);
                }
              else
                {
                  tokens->index++;
                  LOG_TRACE ("%s.%s[%d]: [%s] ignored\n", name, key, k,
                             f->type);
                }
            }
          if (!size1)
            {
              LOG_TRACE ("%s.%s: [%s] empty\n", name, key, f->type);
            }
          else
            {
              if (f->is_malloc) // BS*
                dwg_dynapi_field_set_value (dwg, _obj, f, &nums, 1);
              else
                {
                  dwg_dynapi_field_set_value (dwg, _obj, f, nums, 1);
                  free (nums);
                }
            }
        }
      else if (t->type == JSMN_ARRAY && strEQc (key, "xdata")
               && strEQc (name, "XRECORD"))
        {
          error |= json_xdata (dat, dwg, tokens, (Dwg_Object_XRECORD *)_obj);
          JSON_TOKENS_CHECK_OVERFLOW_ERR
        }
      else if (t->type == JSMN_ARRAY && strEQc (key, "acis_data")
               && (strEQc (f->type, "RC*") || strEQc (f->type, "TF")))
        {
          error |= json_acis_data (dat, dwg, tokens, obj, _obj);
          JSON_TOKENS_CHECK_OVERFLOW_ERR;
        }
      else if (t->type == JSMN_ARRAY && strEQc (key, "encr_sat_data")
               && strEQc (f->type, "char **"))
        {
          BITCODE_BL num_blocks = t->size;
          BITCODE_BL *block_size
              = (BITCODE_BL *)calloc (num_blocks + 1, sizeof (BITCODE_BL));
          unsigned char **data = (unsigned char **)calloc (
              num_blocks + 1, sizeof (unsigned char *));
          tokens->index++;
          LOG_TRACE ("num_blocks: " FORMAT_BL " [BL]\n", num_blocks);
          for (BITCODE_BL k = 0; k < num_blocks; k++)
            {
              size_t len;
              JSON_TOKENS_CHECK_OVERFLOW_ERR
              data[k] = json_binary (dat, tokens, "encr_sat_data", &len);
              block_size[k] = (BITCODE_BL)len;
              LOG_TRACE ("block_size[%d]: %" PRIuSIZE " [BL]\n", k, len);
            }
          block_size[num_blocks] = 0;
          LOG_TRACE ("block_size[%d]: 0 [BL]\n", num_blocks);
          dwg_dynapi_entity_set_value (_obj, obj->name, "num_blocks",
                                       &num_blocks, true);
          dwg_dynapi_entity_set_value (_obj, obj->name, "block_size",
                                       &block_size, true);
          dwg_dynapi_field_set_value (dwg, _obj, f, &data, true);
        }
      // TFFx (binary)
      else if (t->type == JSMN_STRING && strEQc (key, "revision_bytes"))
        {
          size_t len;
          unsigned char *s = json_binary (dat, tokens, "revision_bytes", &len);
          JSON_TOKENS_CHECK_OVERFLOW ({
            free (s);
            return DWG_ERR_INVALIDDWG;
          })
          f = dwg_dynapi_entity_field (name, "revision_bytes");
          if (f && len == 8)
            {
              LOG_TRACE ("%s.%s: [%s]\n", name, key, s);
              dwg_dynapi_field_set_value (dwg, _obj, f, s, true);
            }
          free (s);
        }
      // the field decides, not the json: only a malloced field or an inline
      // fixed array (conn_pts[6]) takes an array of structs, an embedded
      // struct would get its pointer
      else if (t->type == JSMN_ARRAY && memBEGINc (f->type, "Dwg_")
               && !f->is_malloc && !json_is_inline_struct_array (f))
        {
          LOG_ERROR ("%s.%s: Invalid %s for [%s], ignored", name, key,
                     json_typename (t->type), f->type);
          json_advance_unknown (dat, tokens, t->type, 0);
          JSON_TOKENS_CHECK_OVERFLOW_ERR
        }
      // subclass arrays:
      else if (t->type == JSMN_ARRAY
               && (memBEGINc (f->type, "Dwg_") || is_self_array))
        {
          int num_elems = t->size;
          int size_elem;
          char *elems;
          const Dwg_DYNAPI_field *sfields;
          int max_elems = 0;
          // strip off Dwg_ and final *
          // e.g. 'Dwg_MLINESTYLE_line*' => 'MLINESTYLE_line'
          char *subclass;
          if (is_self_array && json_self_depth >= JSON_MAX_SELF_DEPTH)
            {
              LOG_ERROR ("%s.%s nested too deep, ignored", name, key);
              json_advance_unknown (dat, tokens, t->type, 0);
              JSON_TOKENS_CHECK_OVERFLOW_ERR
              return error | 1; // found
            }
          subclass = dwg_dynapi_subclass_name (f->type);
          if (!subclass)
            {
              LOG_ERROR ("Unknown subclass type %s", f->type);
              goto unknown_ent;
            }
          size_elem = dwg_dynapi_fields_size (subclass);
          sfields = dwg_dynapi_subclass_fields (subclass);
          if (!size_elem || !sfields)
            {
              LOG_ERROR ("Unknown subclass name %s", subclass);
              free (subclass);
              goto unknown_ent;
            }
          // an inline fixed array of structs, as conn_pts[6]: in place
          if (f->type[strlen (f->type) - 1] != '*')
            max_elems = (int)(f->size / size_elem);
          LOG_TRACE ("new subclass %s %s [%d elems with size %d]\n", name,
                     subclass, num_elems, size_elem);
          if (max_elems)
            elems = &((char *)_obj)[f->offset];
          else
            {
              if (strEQc (key, "lut"))
                json_blocklookupaction_check (fields, _obj, name, key,
                                              num_elems);
              // the rows of a DATATABLE column share the object's num_rows
              if (strEQc (name, "DATATABLE_column") && strEQc (key, "rows"))
                json_datatable_num_rows (obj, num_elems);
              // the values of a BLOCKPROPERTIESTABLE row are the object's
              // num_cols
              else if (strEQc (name, "BLOCKPROPERTIESTABLE_row")
                       && strEQc (key, "values"))
                ;
              else
                json_set_numfield (_obj, fields, key, num_elems);
              if (strEQc (subclass, "MLINE_line") && num_elems)
                json_mline_num_lines (obj, num_elems);
              // subclass arrays the specs walk a fixed number of times get
              // at least that many elements, zero-filled; empty stays NULL.
              // Also the lines and rows walked by the shared count.
              {
                int num_alloc = json_subclass_num_alloc (num_elems, name, key);
                if (strEQc (subclass, "MLINE_line")
                    && obj->fixedtype == DWG_TYPE_MLINE
                    && num_alloc < obj->tio.entity->tio.MLINE->num_lines)
                  num_alloc = obj->tio.entity->tio.MLINE->num_lines;
                else if (strEQc (name, "DATATABLE_column")
                         && strEQc (key, "rows")
                         && obj->fixedtype == DWG_TYPE_DATATABLE
                         && (BITCODE_BL)num_alloc
                                < obj->tio.object->tio.DATATABLE->num_rows)
                  num_alloc = (int)obj->tio.object->tio.DATATABLE->num_rows;
                else if (strEQc (name, "BLOCKPROPERTIESTABLE_row")
                         && strEQc (key, "values")
                         && obj->fixedtype == DWG_TYPE_BLOCKPROPERTIESTABLE
                         && (BITCODE_BL)num_alloc
                                < obj->tio.object->tio.BLOCKPROPERTIESTABLE
                                      ->num_cols)
                  num_alloc = (int)obj->tio.object->tio.BLOCKPROPERTIESTABLE
                                  ->num_cols;
                elems
                    = num_elems ? (char *)calloc (num_alloc, size_elem) : NULL;
              }
              dwg_dynapi_field_set_value (dwg, _obj, f, &elems, 1);
            }
          tokens->index++;
          // array of structs
          if (!num_elems)
            LOG_TRACE ("%s: [%s] empty\n", key, f->type);
          for (int k = 0; k < num_elems; k++)
            {
              int keys;
              JSON_TOKENS_CHECK_OVERFLOW_ERR
              t = &tokens->tokens[tokens->index];
              if (max_elems && k >= max_elems)
                {
                  LOG_ERROR ("%s.%s[%d] above the fixed size %d, ignored",
                             name, key, k, max_elems);
                  json_advance_unknown (dat, tokens, t->type, 0);
                  JSON_TOKENS_CHECK_OVERFLOW_ERR
                  continue;
                }
              if (t->type != JSMN_OBJECT)
                {
                  LOG_ERROR ("Unexpected %s at %u of %ld tokens, expected "
                             "%s OBJECT. %s:%d",
                             json_typename (t->type), tokens->index,
                             tokens->num_tokens, subclass, __FUNCTION__,
                             __LINE__);
                  free (subclass);
                  json_advance_unknown (dat, tokens, t->type, 0);
                  JSON_TOKENS_CHECK_OVERFLOW_ERR
                  return DWG_ERR_INVALIDTYPE;
                }
              LOG_TRACE ("%s.%s[%d]:\n", name, key, k);
              keys = t->size;
              tokens->index++;
              for (int ki = 0; ki < keys; ki++)
                {
                  // separate subclass type loop
                  const Dwg_DYNAPI_field *f1;
                  char key1[80];
                  char *rest;
                  JSON_TOKENS_CHECK_OVERFLOW_ERR
                  json_fixed_key (key1, dat, tokens);
                  LOG_INSANE ("-search %s key: %s\n", subclass, key1);
                  // ignore the subclass markers of the nested classes
                  if (strEQc (key1, "_subclass"))
                    {
                      JSON_TOKENS_CHECK_OVERFLOW_ERR
                      json_advance_unknown (
                          dat, tokens, tokens->tokens[tokens->index].type, 0);
                      continue;
                    }
                  f1 = dwg_dynapi_subclass_field (subclass, key1);
                  if (f1)
                    {
                      // subclass offset for _obj
                      void *off = &elems[k * size_elem];
                      int found;
                      LOG_INSANE ("subclass offset %u, %u of %u\n", f->offset,
                                  f1->offset,
                                  dwg_dynapi_fields_size (subclass));
                      json_self_depth += is_self_array;
                      found = _set_struct_field (dat, obj, tokens, off,
                                                 subclass, key1, sfields);
                      json_self_depth -= is_self_array;
                      if (!found)
                        ++tokens->index;
                    }
                  // the embedded value is written without its own object:
                  // code, u.bd, u.bl, ...
                  else if (strEQc (subclass, "VALUEPARAM_vars")
                           && (strEQc (key1, "code")
                               || memBEGINc (key1, "u.")))
                    {
                      const Dwg_DYNAPI_field *vf
                          = dwg_dynapi_subclass_field (subclass, "value");
                      const Dwg_DYNAPI_field *vsf
                          = dwg_dynapi_subclass_fields ("EvalVariant");
                      f1 = vf;
                      if (!vf || !vsf
                          || !_set_struct_field (
                              dat, obj, tokens,
                              &elems[k * size_elem + vf->offset],
                              "EvalVariant", key1, vsf))
                        ++tokens->index;
                    }
                  else if ((rest = strchr (key1, '.'))) // embedded struct
                    {
                      *rest = '\0';
                      rest++;
                      f1 = dwg_dynapi_subclass_field (subclass, key1);
                      // not an inline struct either, as in an embedded one
                      if (f1 && f1->type[strlen (f1->type) - 1] == '*')
                        {
                          LOG_ERROR ("Cannot set pointer field %s.%s %s",
                                     subclass, key1, f1->type);
                          json_advance_unknown (
                              dat, tokens, tokens->tokens[tokens->index].type,
                              0);
                          JSON_TOKENS_CHECK_OVERFLOW_ERR
                        }
                      else if (f1 && *rest)
                        {
                          void *off
                              = &((char *)_obj)[/* f->offset + */ f1->offset];
                          char *subclass1
                              = dwg_dynapi_subclass_name (f1->type);
                          const Dwg_DYNAPI_field *sfields1
                              = subclass1
                                    ? dwg_dynapi_subclass_fields (subclass1)
                                    : NULL;
                          if (!sfields1
                              || !_set_struct_field (
                                  dat, obj, tokens,
                                  &elems[(k * size_elem) + f1->offset],
                                  subclass1, rest, sfields1))
                            ++tokens->index;
                          free (subclass1);
                        }
                    }
                  // a fixed array element, as out_edge[2]
                  if (!f1)
                    f1 = json_fixed_array_elem (
                        dat, tokens, &elems[k * size_elem], subclass, key1);
                  if (!f1 || !f1->name) // not found
                    {
                      LOG_ERROR ("Unknown subclass field %s.%s", subclass,
                                 key1);
                      ++tokens->index;
                    }
                }
            }
          // an inline array is filled in place
          if (max_elems
              || dwg_dynapi_field_set_value (dwg, _obj, f, &elems, 1))
            LOG_TRACE ("subclass %s.%s done\n", name, key);
          free (subclass);
        }
      // A pointer field holds the address of a separately allocated struct.
      // Its slot in _obj is not an inline struct, so recursing with
      // &_obj[f->offset] writes the sub-fields past the parent.
      else if (t->type == JSMN_OBJECT && memBEGINc (f->type, "Dwg_")
               && f->type[strlen (f->type) - 1] == '*')
        {
          LOG_ERROR ("Cannot set pointer field %s.%s %s from a JSON object",
                     name, key, f->type);
          json_advance_unknown (dat, tokens, t->type, 0);
          return error | 1; // found, skipped
        }
      // subclass structs (embedded):
      else if (t->type == JSMN_OBJECT && memBEGINc (f->type, "Dwg_"))
        {
          int num_keys = t->size; // div by 2 really
          // int size_struct;
          const Dwg_DYNAPI_field *sfields;
          char *subclass = dwg_dynapi_subclass_name (f->type);
          if (!subclass)
            {
              LOG_ERROR ("Unknown subclass type %s", f->type);
              goto unknown_ent;
            }
          // size_struct = dwg_dynapi_fields_size (subclass);
          sfields = dwg_dynapi_subclass_fields (subclass);
          // or an embedded object, as the context of the
          // MTEXTATTRIBUTEOBJECTCONTEXTDATA
          if (!sfields)
            sfields = dwg_dynapi_entity_fields (subclass);
          if (!sfields)
            {
              LOG_ERROR ("Unknown subclass name %s", subclass);
              free (subclass);
              goto unknown_ent;
            }
          LOG_TRACE ("embedded struct %s %s [%d keys]\n", subclass, key,
                     num_keys / 2);
          tokens->index++;
          // a single struct
          if (!num_keys)
            LOG_TRACE ("%s: [%s] empty\n", key, f->type);
          for (int k = 0; k < num_keys; k++)
            {
              const Dwg_DYNAPI_field *f1;
              char key1[80];
              char *rest;
              JSON_TOKENS_CHECK_OVERFLOW_ERR
              json_fixed_key (key1, dat, tokens);
              LOG_INSANE ("-search %s key %s\n", subclass, key1);
              // ignore the subclass markers of the nested classes
              if (strEQc (key1, "_subclass"))
                {
                  JSON_TOKENS_CHECK_OVERFLOW_ERR
                  json_advance_unknown (dat, tokens,
                                        tokens->tokens[tokens->index].type, 0);
                  continue;
                }
              for (f1 = sfields; f1->name; f1++)
                if (strEQ (f1->name, key1))
                  break;
              if (!f1->name)
                f1 = NULL;
              if (f1)
                {
                  // subclass offset for _obj
                  void *off = &((char *)_obj)[f->offset];
                  if (!_set_struct_field (dat, obj, tokens, off, subclass,
                                          key1, sfields))
                    ++tokens->index;
                }
              else if ((rest = strchr (key1, '.'))) // embedded struct
                {
                  *rest = '\0';
                  rest++;
                  f1 = dwg_dynapi_subclass_field (subclass, key1);
                  if (f1 && f1->type[strlen (f1->type) - 1] == '*')
                    {
                      // not an inline struct, see above. Skip all of the
                      // value, an array or object has more tokens
                      LOG_ERROR ("Cannot set pointer field %s.%s %s", subclass,
                                 key1, f1->type);
                      json_advance_unknown (
                          dat, tokens, tokens->tokens[tokens->index].type, 0);
                      JSON_TOKENS_CHECK_OVERFLOW_ERR
                    }
                  else if (f1 && *rest)
                    {
                      void *off = &((char *)_obj)[f->offset + f1->offset];
                      char *subclass1 = dwg_dynapi_subclass_name (f1->type);
                      const Dwg_DYNAPI_field *sfields1
                          = subclass1 ? dwg_dynapi_subclass_fields (subclass1)
                                      : NULL;
                      if (!sfields1
                          || !_set_struct_field (dat, obj, tokens, off,
                                                 subclass1, rest, sfields1))
                        ++tokens->index;
                      free (subclass1);
                    }
                }
              if (!f1 || !f1->name) // not found
                {
                  LOG_ERROR ("Unknown subclass field %s.%s", subclass, key1);
                  ++tokens->index;
                }
            }
          free (subclass);
        }
      else
        {
        unknown_ent:
          LOG_ERROR ("Unknown type for %s.%s %s with %s", name, key, f->type,
                     json_typename (t->type));
          ++tokens->index;
          JSON_TOKENS_CHECK_OVERFLOW_ERR
        }
      return error | (f->name ? 1 : 0); // found or not
    }
  else // not found
    {  // maybe it's an embedded subclass. look for the dot(s)
      int found = 0;
      char *rest = strchr ((char *)key, '.');
      while (rest)
        {
          // Currently we have 3 known static arrays, and a few embedded
          // subclasses. Color e.g.
          const Dwg_DYNAPI_field *f1;
          const char *subclass = NULL;
          JSON_TOKENS_CHECK_OVERFLOW_ERR;
          *rest = '\0';
          rest++;
          f1 = dwg_dynapi_entity_field (name, key);
          if (f1 && *rest)
            {
              void *off;
              const char *subclass1 = dwg_dynapi_subclass_name (f1->type);
              const Dwg_DYNAPI_field *sfields1
                  = subclass1 ? dwg_dynapi_subclass_fields (subclass1) : NULL;
              int is_ptr = f1->type[strlen (f1->type) - 1] == '*';
              if (is_ptr)
                {
                  off = *(void **)((char *)_obj + f1->offset);
                  if (!off && subclass1)
                    {
                      int subsize = dwg_dynapi_subclass_size (subclass1);
                      if (subsize > 0)
                        {
                          // a dotted key into an unset array is an
                          // array of one element: allocate the
                          // elements the specs walk, zero-filled,
                          // and set the count to 1
                          off = (void *)calloc (
                              json_subclass_num_alloc (1, name, key), subsize);
                          *(void **)((char *)_obj + f1->offset) = off;
                          if (find_numfield (fields, key))
                            json_set_numfield (_obj, fields, key, 1);
                        }
                    }
                }
              else
                off = &((char *)_obj)[f1->offset];
              if (!sfields1 && subclass1)
                sfields1 = dwg_dynapi_entity_fields (subclass1);
              if (!off || !sfields1
                  || !_set_struct_field (dat, obj, tokens, off, subclass1,
                                         rest, sfields1))
                ++tokens->index;
              free ((char *)subclass1);
              return error | (f1->name ? 1 : 0); // found or not
            }
          f1 = dwg_dynapi_subclass_field (name, key);
          if (f1 && *rest)
            {
              void *off;
              const char *subclass1 = dwg_dynapi_subclass_name (f1->type);
              const Dwg_DYNAPI_field *sfields1
                  = subclass1 ? dwg_dynapi_subclass_fields (subclass1) : NULL;
              int is_ptr = f1->type[strlen (f1->type) - 1] == '*';
              if (is_ptr)
                {
                  off = *(void **)((char *)_obj + f1->offset);
                  if (!off && subclass1)
                    {
                      int subsize = dwg_dynapi_subclass_size (subclass1);
                      if (subsize > 0)
                        {
                          // a dotted key into an unset array is an
                          // array of one element: allocate the
                          // elements the specs walk, zero-filled,
                          // and set the count to 1
                          off = (void *)calloc (
                              json_subclass_num_alloc (1, name, key), subsize);
                          *(void **)((char *)_obj + f1->offset) = off;
                          if (find_numfield (fields, key))
                            json_set_numfield (_obj, fields, key, 1);
                        }
                    }
                }
              else
                off = &((char *)_obj)[f1->offset];
              if (!sfields1 && subclass1)
                sfields1 = dwg_dynapi_entity_fields (subclass1);
              if (!off || !sfields1
                  || !_set_struct_field (dat, obj, tokens, off, subclass1,
                                         rest, sfields1))
                ++tokens->index;
              free ((char *)subclass1);
              return error | (f1->name ? 1 : 0); // found or not
            }
          else
            {
              // failed_key.rest.nextfieldatteept
              *(rest - 1) = '.'; // unsuccessful search, set the dot back
              rest = strchr (rest, '.');
              if (rest)
                {
                  LOG_HANDLE ("Try next embedded struct with %s.%s\n", key,
                              rest);
                }
              else
                {
                  LOG_HANDLE ("No embedded struct with %s\n", key);
                }
            }
        }
    }
  return error;
}

// Free an object which is still missing its type or handle. The destructor is
// selected by fixedtype, which is only set by the type key, so derive it from
// the object name. Else its payload, eed and strings leak.
static void
json_free_partial_object (Dwg_Object *restrict obj)
{
  if (obj->fixedtype == DWG_TYPE_UNUSED && obj->name)
    {
      const char *dxfname;
      int isent;
      Dwg_Object_Type fixedtype = DWG_TYPE_UNUSED;
      if (dwg_object_name (obj->name, &dxfname, &fixedtype, &isent, NULL))
        obj->fixedtype = fixedtype;
    }
  dwg_free_object (obj);
}

// A repeated "object" or "entity" key: free the first, partial one.
static void
json_free_repeated_object (Dwg_Data *restrict dwg, Dwg_Object *restrict obj)
{
  if (!obj->tio.object)
    return;
  LOG_ERROR ("Repeated object key for %s [%u]", obj->name ? obj->name : "",
             obj->index);
  if (!obj->parent)
    obj->parent = dwg;
  json_free_partial_object (obj);
  obj->tio.object = NULL;
  obj->type = DWG_TYPE_UNUSED;
  obj->fixedtype = DWG_TYPE_UNUSED;
}

static int
json_OBJECTS (Bit_Chain *restrict dat, Dwg_Data *restrict dwg,
              jsmntokens_t *restrict tokens)
{
  const char *section = "OBJECTS";
  const jsmntok_t *t = &tokens->tokens[tokens->index];
  int i, size;
  bool saw_index = false;
  if (t->type != JSMN_ARRAY || dwg->num_objects)
    {
      LOG_ERROR ("Unexpected %s at %u of %ld tokens, expected %s ARRAY",
                 json_typename (t->type), tokens->index, tokens->num_tokens,
                 section);
      json_advance_unknown (dat, tokens, t->type, 0);
      return DWG_ERR_INVALIDTYPE;
    }
  size = t->size;
  LOG_TRACE ("\n%s pos:%d [%d members]\n--------------------\n", section,
             tokens->index, size);
  tokens->index++;
  JSON_TOKENS_CHECK_OVERFLOW_ERR
  if (dwg->num_objects == 0)
    {
      // faster version of dwg_add_object()
      // round up to next REFS_PER_REALLOC
      int rounded = size;
      if (rounded % REFS_PER_REALLOC)
        rounded += REFS_PER_REALLOC - (rounded % REFS_PER_REALLOC);
      dwg->object = (Dwg_Object *)calloc (rounded, sizeof (Dwg_Object));
    }
  else
    dwg_add_object (dwg);
  if (!dwg->object)
    {
      LOG_ERROR ("Out of memory");
      return DWG_ERR_OUTOFMEM;
    }
  if (dwg->header.from_version < R_13b1)
    {
      dwg->header.section
          = (Dwg_Section *)calloc (SECTION_VX + 1, sizeof (Dwg_Section));
    }
  dwg->num_objects += size;
  for (i = 0; i < size; i++)
    {
      char name[80];
      int keys;
      int is_entity = 0;
      Dwg_Object *obj = &dwg->object[i];
      Dwg_Object_APPID *_obj = NULL;
      const Dwg_DYNAPI_field *fields = NULL, *cfields;
      const Dwg_DYNAPI_field *f;
      uint32_t sab_min = 0, sab_max = 0;
      int saw_sab_size = 0;
      char subclass_ctx[48] = "";

      memset (name, 0, sizeof (name));
      JSON_TOKENS_CHECK_OVERFLOW (goto harderr)
      if (i > 0)
        {
          Dwg_Object *oldobj = &dwg->object[i - 1];
          if (dwg->header.from_version >= R_13b1 && !oldobj->handle.value)
            {
              LOG_ERROR ("Required %s.handle missing, skipped", oldobj->name);
              json_free_partial_object (oldobj);
              obj = oldobj;
              i--;
            }
          else if (!oldobj->type)
            {
              if (dwg->header.from_version >= R_13b1
                  || (oldobj->fixedtype != DWG_TYPE_BLOCK
                      && oldobj->fixedtype != DWG_TYPE_ENDBLK))
                LOG_ERROR ("Required %s.type missing, skipped", oldobj->name);
              if (!oldobj->parent)
                oldobj->parent = dwg;
              json_free_partial_object (oldobj);
              obj = oldobj;
              i--;
              size--;
            }
          else if (oldobj->fixedtype == DWG_TYPE_UNUSED)
            {
              LOG_ERROR ("Required %s.fixedtype missing, skipped",
                         oldobj->name);
              if (!oldobj->parent)
                oldobj->parent = dwg;
              json_free_partial_object (oldobj);
              obj = oldobj;
              i--;
            }
          if (oldobj->fixedtype == DWG_TYPE_SEQEND)
            {
              in_postprocess_SEQEND (oldobj, 0, NULL);
            }
        }

      memset (obj, 0, sizeof (Dwg_Object));
      t = &tokens->tokens[tokens->index];
      if (t->type != JSMN_OBJECT)
        {
          LOG_ERROR (
              "Unexpected %s at %u of %ld tokens, expected %s OBJECT. %s:%d",
              json_typename (t->type), tokens->index, tokens->num_tokens,
              section, __FUNCTION__, __LINE__);
          json_advance_unknown (dat, tokens, t->type, 0);
          JSON_TOKENS_CHECK_OVERFLOW (goto typeerr)
        }
      keys = t->size;
      LOG_HANDLE ("\n-keys: %d, object %d of %d\n", keys, i, size);

      tokens->index++;
      saw_index = false;
      for (int j = 0; j < keys; j++)
        {
          bool saw_dxfname = false;
          char key[80];
          memset (key, 0, sizeof (key));
          LOG_INSANE ("[%d] ", j);
          JSON_TOKENS_CHECK_OVERFLOW (goto harderr)
          json_fixed_key (key, dat, tokens);
          JSON_TOKENS_CHECK_OVERFLOW (goto harderr)
          t = &tokens->tokens[tokens->index];
          // not repeated: the preR13 type stays 0
          if (strEQc (key, "object") && t->type == JSMN_STRING
              && i < (int)dwg->num_objects && !dwg->object[i].type
              && !dwg->object[i].tio.object)
            {
              int len = t->end - t->start;
              int objsize = 16;
              obj->supertype = DWG_SUPERTYPE_OBJECT;
              obj->parent = dwg;
              obj->index = i;

              if (len >= 80)
                {
                  LOG_ERROR ("Illegal %s name %.*s", key, len,
                             &dat->chain[t->start]);
                  /* Illegal object name: consume remaining key/value pairs,
                     then discard this partial object so later dwg_free() does
                     not try to interpret it. */
                  for (; j < keys; j++)
                    {
                      json_advance_unknown (dat, tokens, t->type, 0); // value
                      tokens->index++; // next key
                      JSON_TOKENS_CHECK_OVERFLOW (goto harderr)
                    }
                  if (obj->tio.object)
                    {
                      free (obj->tio.object->tio.APPID);
                      free (obj->tio.object);
                      obj->tio.object = NULL;
                    }
                  if (obj->tio.entity)
                    {
                      free (obj->tio.entity->tio.POINT);
                      free (obj->tio.entity);
                      obj->tio.entity = NULL;
                    }
                  free (obj->name);
                  obj->name = NULL;
                  free (obj->dxfname);
                  obj->dxfname = NULL;
                  obj->type = DWG_TYPE_FREED;
                  tokens->index--;
                  break;
                }
              memcpy (name, &dat->chain[t->start], len);
              name[len] = '\0';
              is_entity = 0;
              fields = dwg_dynapi_entity_fields (name);
              objsize = dwg_dynapi_fields_size (name);
              if (!fields || !objsize || !is_dwg_object (name))
                {
                  LOG_ERROR ("Unknown object %s (no fields)", name);
                  // skip_object:
                  /* Unknown object: consume remaining key/value pairs, then
                     discard this partial object so later dwg_free() does not
                     try to interpret it. */
                  for (; j < keys; j++)
                    {
                      json_advance_unknown (dat, tokens, t->type, 0); // value
                      tokens->index++; // next key
                      JSON_TOKENS_CHECK_OVERFLOW (goto harderr)
                    }
                  if (obj->tio.object)
                    {
                      free (obj->tio.object->tio.APPID);
                      free (obj->tio.object);
                      obj->tio.object = NULL;
                    }
                  if (obj->tio.entity)
                    {
                      free (obj->tio.entity->tio.POINT);
                      free (obj->tio.entity);
                      obj->tio.entity = NULL;
                    }
                  free (obj->name);
                  obj->name = NULL;
                  free (obj->dxfname);
                  obj->dxfname = NULL;
                  obj->type = DWG_TYPE_FREED;
                  tokens->index--;
                  break;
                }
              // crashing acad import, but dxfin might be okay
              /*
              if (is_class_unstable (name) &&
                  (strEQc (name, "TABLEGEOMETRY") ||
                   strEQc (name, "WIPEOUT")))
                {
                  LOG_ERROR ("Unhandled object %s", name);
                  goto skip_object;
                }
              */
              LOG_TRACE ("\nnew object %s [%d] (size: %d)\n", name, i,
                         objsize);
              json_free_repeated_object (dwg, obj);
              obj->tio.object = (Dwg_Object_Object *)calloc (
                  1, sizeof (Dwg_Object_Object));
              obj->tio.object->dwg = dwg;
              obj->tio.object->objid = i;
              // NEW_OBJECT (dwg, obj)
              // ADD_OBJECT loop?
              _obj = (Dwg_Object_APPID *)calloc (1, objsize);
              obj->tio.object->tio.APPID = _obj;
              obj->tio.object->tio.APPID->parent = obj->tio.object;
              /* Do not set obj->type/fixedtype here: valid JSON will provide a
                 proper type later. For fuzzed/invalid JSON, we handle cleanup
                 on the error path. */
              free (obj->name);
              obj->name = strdup (name);
              // TODO alias
              free (obj->dxfname);
              obj->dxfname = strdup (name);
              tokens->index++;
              JSON_TOKENS_CHECK_OVERFLOW (goto harderr)
            }
          else if (strEQc (key, "entity") && t->type == JSMN_STRING
                   && i < (int)dwg->num_objects && !dwg->object[i].type
                   && !dwg->object[i].tio.object)
            {
              int len = t->end - t->start;
              int objsize;
              obj->supertype = DWG_SUPERTYPE_ENTITY;
              obj->parent = dwg;
              obj->index = i;

              if (len >= 80)
                {
                  LOG_ERROR ("Illegal %s name %.*s", key, len,
                             &dat->chain[t->start]);
                  /* Illegal entity name: consume remaining key/value pairs,
                     then discard this partial object so later dwg_free() does
                     not try to interpret it. */
                  for (; j < keys; j++)
                    {
                      json_advance_unknown (dat, tokens, t->type, 0); // value
                      tokens->index++; // next key
                      JSON_TOKENS_CHECK_OVERFLOW (goto harderr)
                    }
                  if (obj->tio.object)
                    {
                      free (obj->tio.object->tio.APPID);
                      free (obj->tio.object);
                      obj->tio.object = NULL;
                    }
                  if (obj->tio.entity)
                    {
                      free (obj->tio.entity->tio.POINT);
                      free (obj->tio.entity);
                      obj->tio.entity = NULL;
                    }
                  free (obj->name);
                  obj->name = NULL;
                  free (obj->dxfname);
                  obj->dxfname = NULL;
                  obj->type = DWG_TYPE_FREED;
                  tokens->index--;
                  break;
                }
              memcpy (name, &dat->chain[t->start], len);
              name[len] = '\0';
              is_entity = 1;
              fields = dwg_dynapi_entity_fields (name);
              objsize = dwg_dynapi_fields_size (name);
              if (!fields || !objsize || !is_dwg_entity (name))
                {
                  LOG_ERROR ("Unknown entity %s (no fields)", name);
                  /* Unknown entity: consume remaining key/value pairs, then
                     discard this partial object so later dwg_free() does not
                     try to interpret it. */
                  for (; j < keys; j++)
                    {
                      json_advance_unknown (dat, tokens, t->type, 0); // value
                      tokens->index++; // next key
                      JSON_TOKENS_CHECK_OVERFLOW (goto harderr)
                    }
                  if (obj->tio.object)
                    {
                      free (obj->tio.object->tio.APPID);
                      free (obj->tio.object);
                      obj->tio.object = NULL;
                    }
                  if (obj->tio.entity)
                    {
                      free (obj->tio.entity->tio.POINT);
                      free (obj->tio.entity);
                      obj->tio.entity = NULL;
                    }
                  free (obj->name);
                  obj->name = NULL;
                  free (obj->dxfname);
                  obj->dxfname = NULL;
                  obj->type = DWG_TYPE_FREED;
                  tokens->index--;
                  break;
                }
              LOG_TRACE ("\nnew entity %s [%d] (size: %d)\n", name, i,
                         objsize);
              json_free_repeated_object (dwg, obj);
              obj->tio.entity = (Dwg_Object_Entity *)calloc (
                  1, sizeof (Dwg_Object_Entity));
              obj->tio.entity->dwg = dwg;
              obj->tio.entity->objid = i;
              // NEW_ENTITY (dwg, obj)
              // ADD_ENTITY loop?
              _obj = (Dwg_Object_APPID *)calloc (1, objsize);
              obj->tio.entity->tio.POINT = (Dwg_Entity_POINT *)_obj;
              obj->tio.entity->tio.POINT->parent = obj->tio.entity;
              /* Do not set obj->type/fixedtype here: valid JSON will provide a
                 proper type later. For fuzzed/invalid JSON, we handle cleanup
                 on the error path. */
              free (obj->name);
              obj->name = strdup (name);
              // if different, the alias is done via extra dxfname key (below)
              free (obj->dxfname);
              obj->dxfname = strdup (name);
              tokens->index++;
              JSON_TOKENS_CHECK_OVERFLOW (goto harderr)
            }
          else if (!obj || !fields)
            {
              LOG_ERROR ("Required object or entity key missing");
              json_advance_unknown (dat, tokens, t->type, 0);
              JSON_TOKENS_CHECK_OVERFLOW (goto harderr)
            }
          else if (strEQc (key, "dxfname"))
            {
              char *dxfname = json_string (dat, tokens);
              saw_dxfname = true;
              LOG_TRACE ("dxfname: %s\n", dxfname);
              // after the type keep the dxfname of the name: the class of
              // another dxfname would be another struct. UNKNOWN_* hold
              // the dxfname of any class.
              if (obj->fixedtype && dxfname && obj->dxfname
                  && strNE (dxfname, obj->dxfname)
                  && !memBEGINc (name, "UNKNOWN_"))
                {
                  LOG_WARN ("Ignore %s.dxfname %s, keep %s", name, dxfname,
                            obj->dxfname);
                  free (dxfname);
                }
              else
                {
                  free (obj->dxfname);
                  obj->dxfname = dxfname ? dxfname : strdup (name);
                }

              // Some objects have various subtypes under one name.
              // TODO OBJECTCONTEXTDATA, ...
            }
          // the 2nd index is the field of BLOCKLOOKUPPARAMETER or
          // ASSOCFACEACTIONPARAM, written after the object index
          else if (strEQc (key, "index")
                   && strNE (name, "TableCellContent_Attr")
                   && !(saw_index && fields && find_field (fields, "index")))
            {
              BITCODE_RL index = json_long (dat, tokens);
              if (dat->from_version < R_13b1)
                {
                  if (index > 5)
                    index = obj->index; // we added 2 mspace blocks (type 0)
                                        // in-between
                }
              if (obj->index != index)
                LOG_WARN ("Ignore wrong %s.index %d, expected %d", name, index,
                          obj->index);
              LOG_TRACE ("index: %d\n", obj->index);
              saw_index = true;
            }
          else if (strEQc (key, "type") && !obj->type)
            {
              int isent;
              const char *dxfname;
              // json_long returns uint32_t; the type is signed (RSd) and
              // negative for deleted pre-R13 entities.
              const long _ty = (int32_t)json_long (dat, tokens);
              JSON_TOKENS_CHECK_OVERFLOW (goto harderr)
              // GHSA-v28x-qfr4-w4vm: bound the value before the BS cast and
              // check the class it selects against the allocated object.
              // pre-R13 JSON has no object types and writes 0, or the
              // signed RS entity type as written by out_json (e.g. -1 for
              // deleted). R13+ types must be non-negative. Types >= 500
              // with no such class (hand-written JSON without CLASSES) are
              // fine: free and the writers dispatch by fixedtype and guard
              // the class index. A type only selects another class'
              // destructor when the class exists and its dxfname differs
              // (checked below).
              if ((_ty < 0
                   && (dwg->header.from_version >= R_13b1 || _ty < -32768))
                  || _ty > 65535)
                {
                  LOG_ERROR ("Invalid %s.type %ld", name, (long)(int32_t)_ty);
                  // exhaust the rest
                  for (; j < keys; j++)
                    {
                      json_advance_unknown (dat, tokens, t->type, 0); // value
                      tokens->index++; // next key
                      JSON_TOKENS_CHECK_OVERFLOW (goto harderr)
                    }
                  tokens->index--;
                  break;
                }
              obj->type = _ty ? (BITCODE_BS)_ty : obj->type;

              if (!dwg_object_name (name, &dxfname, &obj->fixedtype, &isent,
                                    NULL))
                {
                  LOG_ERROR ("Unknown object %s failed dwg_object_name()",
                             name);
                  // exhaust the rest
                  for (; j < keys; j++)
                    {
                      json_advance_unknown (dat, tokens, t->type, 0); // value
                      tokens->index++; // next key
                      JSON_TOKENS_CHECK_OVERFLOW (goto harderr)
                    }
                  tokens->index--;
                  break;
                }
              else
                {
                  // The class may carry our name as dxfname: ODA/BricsCAD
                  // write MAPIAMMODULE, AutoCAD MAPIAMMOUDLE
                  if (obj->type >= 500 && obj->type - 500 < dwg->num_classes
                      && dwg->dwg_class[obj->type - 500].dxfname
                      && json_same_dxfname (
                          dwg->dwg_class[obj->type - 500].dxfname, name))
                    dxfname = dwg->dwg_class[obj->type - 500].dxfname;
                  if (obj->dxfname && strNE (obj->dxfname, dxfname))
                    {
                      if (memBEGINc (dxfname, "UNKNOWN_") || !saw_dxfname)
                        LOG_TRACE ("Changed dxfname %s => %s\n", obj->dxfname,
                                   dxfname);
                      else
                        LOG_WARN ("Changed wrong dxfname %s => %s",
                                  obj->dxfname, dxfname);
                    }
                  free (obj->dxfname);
                  // keep the name of the class, with or without ACDB prefix
                  if (obj->type >= 500 && obj->type - 500 < dwg->num_classes
                      && dwg->dwg_class[obj->type - 500].dxfname
                      && json_same_dxfname (
                          dwg->dwg_class[obj->type - 500].dxfname, dxfname))
                    obj->dxfname
                        = strdup (dwg->dwg_class[obj->type - 500].dxfname);
                  else
                    obj->dxfname = strdup (dxfname);
                  // GHSA-v28x-qfr4-w4vm: the class selected by a type >= 500
                  // must match the token allocated for the object name,
                  // else the destructor of another class is applied to it.
                  // UNKNOWN_* tokens hold the dxfname of any class.
                  if (obj->type >= 500 && obj->type - 500 < dwg->num_classes
                      && dwg->dwg_class[obj->type - 500].dxfname
                      && !json_same_dxfname (
                          dwg->dwg_class[obj->type - 500].dxfname, dxfname)
                      && !memBEGINc (name, "UNKNOWN_"))
                    {
                      LOG_ERROR ("Invalid %s.type %d, class %d is %s", name,
                                 (int)obj->type, obj->type - 500,
                                 dwg->dwg_class[obj->type - 500].dxfname);
                      // exhaust the rest
                      for (; j < keys; j++)
                        {
                          json_advance_unknown (dat, tokens, t->type, 0);
                          tokens->index++;
                          JSON_TOKENS_CHECK_OVERFLOW (goto harderr);
                        }
                      tokens->index--;
                      break;
                    }
                  // a fixed type number below 500, as PROXY_OBJECT,
                  // selects that type's struct, also 498/499 in
                  // dwg_free_object (GHSA-v9c2-69pf-gwr5)
                  // without a FILEHEADER the version is unknown (0), and
                  // freed as r2018
                  if (obj->type < 500 && obj->fixedtype != obj->type
                      && (dwg->header.from_version >= R_13b1
                          || !dwg->header.from_version))
                    {
                      LOG_WARN ("Changed wrong type %d => %d", obj->type,
                                obj->fixedtype);
                      obj->type = obj->fixedtype;
                    }
                  if ((obj->supertype == DWG_SUPERTYPE_ENTITY && !isent)
                      || (obj->supertype == DWG_SUPERTYPE_OBJECT && isent))
                    {
                      LOG_ERROR ("Illegal object supertype for %s", name);
                      // exhaust the rest
                      for (; j < keys; j++)
                        {
                          json_advance_unknown (dat, tokens, t->type,
                                                0); // value
                          tokens->index++;          // next key
                          JSON_TOKENS_CHECK_OVERFLOW (goto harderr);
                        }
                      tokens->index--;
                      break;
                    }
                }
              LOG_TRACE ("type: %d,\tfixedtype: %d\n", obj->type,
                         obj->fixedtype);
              if (dwg->header.from_version < R_13b1 && dwg_obj_is_table (obj))
                {
                  Dwg_Section_Type_r11 id = SECTION_HEADER_R11;
                  switch (obj->fixedtype)
                    {
                    case DWG_TYPE_BLOCK_HEADER:
                      id = SECTION_BLOCK;
                      break;
                    case DWG_TYPE_LAYER:
                      id = SECTION_LAYER;
                      break;
                    case DWG_TYPE_STYLE:
                      id = SECTION_STYLE;
                      break;
                    case DWG_TYPE_LTYPE:
                      id = SECTION_LTYPE;
                      break;
                    case DWG_TYPE_VIEW:
                      id = SECTION_VIEW;
                      break;
                    case DWG_TYPE_VPORT:
                      id = SECTION_VPORT;
                      break;
                    case DWG_TYPE_APPID:
                      id = SECTION_APPID;
                      break;
                    case DWG_TYPE_DIMSTYLE:
                      id = SECTION_DIMSTYLE;
                      break;
                    case DWG_TYPE_VX_TABLE_RECORD:
                      id = SECTION_VX;
                      break;
                    default:
                      LOG_ERROR ("Invalid table type %s %u", obj->name,
                                 obj->fixedtype);
                      // assert (!obj->fixedtype);
                    }
                  if (id != SECTION_HEADER_R11)
                    {
                      // TODO: maybe add a missing CONTROL object here. GH #453
                      dwg->header.section[id].number++;
                    }
                }
            }
          // Note: also _obj->size
          else if (strEQc (key, "size") && !obj->size
                   && t->type == JSMN_PRIMITIVE)
            {
              obj->size = json_long (dat, tokens);
              JSON_TOKENS_CHECK_OVERFLOW (goto harderr)
              if (dwg->header.from_version >= R_13b1 && !obj->handle.value)
                {
                  LOG_ERROR ("Required %s.handle missing", name);
                  goto harderr;
                }
              LOG_TRACE ("%s.size: %d\n", obj->name, obj->size);
            }
          else if (strEQc (key, "bitsize") && !obj->bitsize)
            {
              obj->bitsize = json_long (dat, tokens);
              LOG_TRACE ("%s.bitsize: %d\n", obj->name, obj->bitsize);
              JSON_TOKENS_CHECK_OVERFLOW (goto harderr)
            }
          else if (strEQc (key, "address") && !obj->address)
            {
              obj->address = json_long (dat, tokens);
              LOG_TRACE ("%s.address: 0x%zx\n", obj->name, obj->address);
              JSON_TOKENS_CHECK_OVERFLOW (goto harderr)
            }
          else if (strEQc (key, "handle") && !obj->handle.value)
            {
              BITCODE_H hdl
                  = json_HANDLE (dat, dwg, tokens, name, key, obj, -1);
              JSON_TOKENS_CHECK_OVERFLOW (goto harderr)
              if (hdl)
                {
                  obj->handle.code = hdl->handleref.code;
                  obj->handle.size = hdl->handleref.size;
                  obj->handle.value = hdl->handleref.value;
                  if (!hdl->handleref.code)
                    {
                      hdl->obj = obj;
                      dwg_add_handle (&hdl->handleref, 0, hdl->handleref.value,
                                      obj);
                    }
                }
              if (!obj->type) // TODO: We could eventually relax this
                {
                  LOG_ERROR ("Required %s.type missing", name);
                  goto harderr;
                }
            }
          // ignore subclass markers
          else if (t->type == JSMN_STRING && strEQc (key, "_subclass"))
            {
              LOG_TRACE ("_subclass: %.*s\n", t->end - t->start,
                         &dat->chain[t->start]);
              snprintf (subclass_ctx, sizeof (subclass_ctx), "%.*s",
                        t->end - t->start, &dat->chain[t->start]);
              tokens->index++;
              JSON_TOKENS_CHECK_OVERFLOW (goto harderr)
            }
          else if (strEQc (key, "num_unknown_bits"))
            {
              BITCODE_RL num = json_long (dat, tokens);
              // if the buffer is already there, its size wins
              if (!obj->unknown_bits)
                obj->num_unknown_bits = num;
              JSON_TOKENS_CHECK_OVERFLOW (goto harderr)
              LOG_TRACE ("num_unknown_bits: %d\n", (int)obj->num_unknown_bits);
            }
          else if (strEQc (key, "unknown_bits"))
            {
              const int len = t->end - t->start;
              char *hex = json_string (dat, tokens);
              const size_t blen = len / 2;
              size_t read;
              BITCODE_TF buf;
              if (!hex)
                goto harderr;
              buf = (BITCODE_TF)calloc (blen + 1, 1);
              if (!buf)
                {
                  free (hex);
                  goto harderr;
                }
              if ((read = in_hex2bin (buf, hex, blen)) != blen)
                LOG_ERROR ("in_hex2bin with key %s at pos %" PRIuSIZE
                           " of %" PRIuSIZE,
                           key, read, blen);
              buf[blen] = '\0';
              free (hex);
              // the count must never exceed the buffer
              if (!obj->num_unknown_bits
                  || obj->num_unknown_bits > (BITCODE_RL)(blen * 8))
                obj->num_unknown_bits
                    = (BITCODE_RL)(blen * 8); // minus some padding bits
              if (obj->unknown_bits)
                free (obj->unknown_bits);
              obj->unknown_bits = buf;
              // LOG_TRACE ("%s: '%.*s' [%s] (binary)\n", key, blen, buf,
              //            f->type);
              LOG_TRACE ("unknown_bits: %.*s\n", t->end - t->start,
                         &dat->chain[t->start]);
            }
          else if (strEQc (key, "num_unknown_rest"))
            {
              BITCODE_RL num = json_long (dat, tokens);
              // if the buffer is already there, its size wins
              if (!obj->unknown_rest)
                obj->num_unknown_rest = num;
              JSON_TOKENS_CHECK_OVERFLOW (goto harderr)
              LOG_TRACE ("num_unknown_rest: %d\n", (int)obj->num_unknown_rest);
            }
          else if (strEQc (key, "unknown_rest"))
            {
              const int len = t->end - t->start;
              char *hex = json_string (dat, tokens);
              const size_t blen = len / 2;
              size_t read;
              BITCODE_TF buf = (BITCODE_TF)calloc (blen + 1, 1);
              if (hex)
                {
                  if ((read = in_hex2bin (buf, hex, blen)) != blen)
                    LOG_ERROR ("in_hex2bin with key %s at pos %" PRIuSIZE
                               " of %" PRIuSIZE,
                               key, read, blen);
                  buf[blen] = '\0';
                  free (hex);
                }
              else
                {
                  memset (buf, 0, blen);
                }
              // the count must never exceed the buffer
              if (!obj->num_unknown_rest
                  || obj->num_unknown_rest > (BITCODE_RL)(blen * 8))
                obj->num_unknown_rest
                    = (BITCODE_RL)(blen * 8); // minus some padding bits
              if (obj->unknown_rest)
                free (obj->unknown_rest);
              obj->unknown_rest = buf;
              // LOG_TRACE ("%s: '%.*s' [%s] (binary)\n", key, blen, buf,
              //            f->type);
              LOG_TRACE ("unknown_rest: %.*s\n", t->end - t->start,
                         &dat->chain[t->start]);
            }
          else if (strEQc (key, "eed") && t->type == JSMN_ARRAY)
            {
              // a repeated key replaces the first, with its count
              if (obj->tio.object->num_eed)
                dwg_free_eed (obj);
              // obj->tio.object shares a common prefix with entity until
              // eed
              json_eed (dat, dwg, tokens, obj->tio.object);
              JSON_TOKENS_CHECK_OVERFLOW (goto harderr)
            }
          else if (is_entity && strEQc (key, "sab_size")
                   && t->type == JSMN_PRIMITIVE
                   && find_field (fields, "acis_data")
                   && find_field (fields, "sab_size"))
            {
              uint32_t declared = json_long (dat, tokens);
              JSON_TOKENS_CHECK_OVERFLOW (goto harderr)
              if (!saw_sab_size)
                sab_min = sab_max = declared;
              else
                {
                  if (declared < sab_min)
                    sab_min = declared;
                  if (declared > sab_max)
                    sab_max = declared;
                }
              saw_sab_size = 1;
            }
          else
            // search_field:
            {
              if (t->type == JSMN_STRING && is_entity && strEQc (key, "tag"))
                {
                  int sz = t->end - t->start;
                  if (sz <= 0)
                    {
                      LOG_WARN ("Invalid tag size %d\n", sz);
                    }
                  else
                    {
                      char *tag = (char *)malloc (sz + 1);
                      if (tag)
                        {
                          memcpy (tag, &dat->chain[t->start], sz);
                          tag[sz] = '\0';
                          if (!dwg_is_valid_tag (tag))
                            LOG_WARN ("Invalid %s.tag: %s\n", obj->name, tag);
                          free (tag);
                        }
                    }
                }
              if (_set_struct_field (dat, obj, tokens, _obj, name, key,
                                     fields))
                continue;
              if (is_entity)
                {
                  if (_set_struct_field (dat, obj, tokens, obj->tio.entity,
                                         name, key,
                                         dwg_dynapi_common_entity_fields ()))
                    continue;
                }
              else
                {
                  if (_set_struct_field (dat, obj, tokens, obj->tio.object,
                                         name, key,
                                         dwg_dynapi_common_object_fields ()))
                    continue;
                }
              // The AM, AEC and AECC objects have their data in the embedded
              // struct of their implementation class, which is written
              // without its name.
              if (_obj && fields)
                {
                  const Dwg_DYNAPI_field *mf = find_field (fields, "am");
                  if (!mf)
                    mf = find_field (fields, "aec");
                  if (mf && memBEGINc (mf->type, "Dwg_"))
                    {
                      char *sub = dwg_dynapi_subclass_name (mf->type);
                      const Dwg_DYNAPI_field *sf
                          = sub ? dwg_dynapi_subclass_fields (sub) : NULL;
                      int found = sf
                                  && _set_struct_field (
                                      dat, obj, tokens,
                                      (char *)_obj + mf->offset, sub, key, sf);
                      free (sub);
                      if (found)
                        continue;
                    }
                }

              // This should now be handled in _set_struct_field, recursively.
              // esp for TABLE's
              // first the MLEADER_AnnotContext union:
              if (strEQc (name, "MULTILEADER"))
                {
                  // assert (0);
                  // embedded structs
                  if (memBEGINc (key, "ctx.content.txt."))
                    {
                      Dwg_Entity_MULTILEADER *_o
                          = (Dwg_Entity_MULTILEADER *)_obj;
                      Dwg_MLEADER_Content *cnt = &_o->ctx.content;
                      const Dwg_DYNAPI_field *sf = dwg_dynapi_subclass_fields (
                          "MLEADER_Content_MText");
                      if (sf
                          && _set_struct_field (
                              dat, obj, tokens, cnt, "MLEADER_Content",
                              &key[strlen ("ctx.content.")], sf))
                        continue;
                    }
                  // the rest
                  else if (memBEGINc (key, "ctx."))
                    {
                      Dwg_Entity_MULTILEADER *_o
                          = (Dwg_Entity_MULTILEADER *)_obj;
                      Dwg_MLEADER_AnnotContext *ctx = &_o->ctx;
                      const Dwg_DYNAPI_field *sf = dwg_dynapi_subclass_fields (
                          "MLEADER_AnnotContext");
                      if (sf
                          && _set_struct_field (dat, obj, tokens, ctx,
                                                "MLEADER_AnnotContext",
                                                &key[4], sf))
                        continue;
                    }
                }
              // The AcDbAssocParamBasedActionBody and
              // AcDbAssocSurfaceActionBody structs are inlined with the
              // subclass markers, and share the key names. Also in the
              // AcDbSmartCenter action bodies.
              if (_obj && strstr (name, "ACTIONBODY"))
                {
                  const char *sub = NULL;
                  const Dwg_DYNAPI_field *mf = NULL;
                  if (strEQc (subclass_ctx, "AcDbAssocSurfaceActionBody"))
                    {
                      sub = "ASSOCSURFACEACTIONBODY";
                      mf = find_field (fields, "sab");
                    }
                  else if (strEQc (subclass_ctx,
                                   "AcDbAssocParamBasedActionBody"))
                    {
                      sub = "ASSOCPARAMBASEDACTIONBODY";
                      mf = find_field (fields, "pab");
                    }
                  if (sub && mf)
                    {
                      const Dwg_DYNAPI_field *sf
                          = dwg_dynapi_subclass_fields (sub);
                      if (sf
                          && _set_struct_field (dat, obj, tokens,
                                                (char *)_obj + mf->offset, sub,
                                                key, sf))
                        continue;
                    }
                }
              // DICTIONARY or DICTIONARYWDFLT, but not DICTIONARYVAR
              else if (t->type == JSMN_OBJECT
                       && (strEQc (name, "DICTIONARY")
                           || strEQc (name, "DICTIONARYWDFLT"))
                       && strEQc (key, "items"))
                {
                  Dwg_Object_DICTIONARY *o = obj->tio.object->tio.DICTIONARY;
                  o->numitems = t->size;
                  o->texts = o->numitems ? (BITCODE_T *)calloc (
                                               o->numitems, sizeof (BITCODE_T))
                                         : NULL;
                  o->itemhandles
                      = o->numitems ? (BITCODE_H *)calloc (o->numitems,
                                                           sizeof (BITCODE_H))
                                    : NULL;
                  tokens->index++;
                  for (int k = 0; k < (int)o->numitems; k++)
                    {
                      JSON_TOKENS_CHECK_OVERFLOW (goto harderr);
                      t = &tokens->tokens[tokens->index];
                      o->texts[k] = json_T (dat, tokens);
                      LOG_TRACE ("texts[%d]: %.*s\t => ", k, t->end - t->start,
                                 &dat->chain[t->start]);
                      JSON_TOKENS_CHECK_OVERFLOW (goto harderr);
                      o->itemhandles[k] = json_HANDLE (dat, dwg, tokens, name,
                                                       "itemhandles", obj, k);
                    }
                  if (!o->numitems)
                    LOG_TRACE ("%s.%s empty\n", name, key);
                  continue;
                }
              LOG_ERROR ("Unknown %s.%s %.*s ignored", name, key,
                         t->end - t->start, &dat->chain[t->start]);
              json_advance_unknown (dat, tokens, t->type, 0);
              JSON_TOKENS_CHECK_OVERFLOW (goto harderr)
            }
        }
      if (saw_sab_size && _obj && fields && find_field (fields, "acis_data"))
        {
          BITCODE_BL actual = 0;
          dwg_dynapi_entity_value (_obj, name, "sab_size", &actual, NULL);
          if (sab_min != actual || sab_max != actual)
            LOG_WARN ("%s.sab_size declared %u..%u differs from acis_data "
                      "length %u; using actual length",
                      name, sab_min, sab_max, (unsigned)actual);
        }
      /* GHSA-h2j8-cqc6-2g7v: the writers read data_numbits bits of data,
         which must not exceed the imported data_size bytes. */
      if (dwg->object[i].fixedtype == DWG_TYPE_PROXY_ENTITY
          || dwg->object[i].fixedtype == DWG_TYPE_PROXY_OBJECT)
        {
          Dwg_Object *pobj = &dwg->object[i];
          BITCODE_BL *numbits, *dsize;
          BITCODE_RC *data;
          if (pobj->fixedtype == DWG_TYPE_PROXY_ENTITY)
            {
              Dwg_Entity_PROXY_ENTITY *p
                  = pobj->tio.entity ? pobj->tio.entity->tio.PROXY_ENTITY
                                     : NULL;
              numbits = p ? &p->data_numbits : NULL;
              dsize = p ? &p->data_size : NULL;
              data = p ? p->data : NULL;
            }
          else
            {
              Dwg_Object_PROXY_OBJECT *p
                  = pobj->tio.object ? pobj->tio.object->tio.PROXY_OBJECT
                                     : NULL;
              numbits = p ? &p->data_numbits : NULL;
              dsize = p ? &p->data_size : NULL;
              data = p ? p->data : NULL;
            }
          if (numbits && !data)
            *dsize = 0;
          if (numbits && ((uint64_t)*numbits + 7) / 8 > (uint64_t)*dsize)
            {
              LOG_ERROR ("Invalid %s.data_numbits %u for %u bytes", name,
                         (unsigned)*numbits, (unsigned)*dsize);
              *numbits = *dsize * 8;
            }
        }
      /* The pre-R2010 TABLE has num_rows * num_cols cells, but the counts
         come from three independent JSON arrays. num_cells is the number of
         imported cells; clamp the rows to them (CWE-125, CWE-590). */
      if (dwg->object[i].fixedtype == DWG_TYPE_TABLE
          && dwg->object[i].tio.entity && dwg->object[i].tio.entity->tio.TABLE)
        {
          Dwg_Entity_TABLE *tbl = dwg->object[i].tio.entity->tio.TABLE;
          if (!tbl->cells)
            tbl->num_cells = 0;
          if ((uint64_t)tbl->num_rows * tbl->num_cols > tbl->num_cells)
            {
              LOG_ERROR ("Invalid %s.num_rows %u * num_cols %u for %lu cells",
                         name, (unsigned)tbl->num_rows,
                         (unsigned)tbl->num_cols, tbl->num_cells);
              tbl->num_rows
                  = tbl->num_cols
                        ? (BITCODE_BL)(tbl->num_cells / tbl->num_cols)
                        : 0;
            }
        }
    }
  // an object left by an early exit of the loop: its type or handle is not
  // read yet, or it was cut off
  if (dwg->object && i >= 0 && i < size)
    {
      Dwg_Object *cur = &dwg->object[i];
      if (cur->tio.object)
        {
          LOG_ERROR ("Incomplete %s, skipped",
                     cur->name ? cur->name : "object");
          if (!cur->parent)
            cur->parent = dwg;
          json_free_partial_object (cur);
          free (cur->name);
          free (cur->dxfname);
          memset (cur, 0, sizeof (Dwg_Object));
        }
    }
  // the loop checks the previous object only at the start of the next one
  if (i > 0 && dwg->object)
    {
      Dwg_Object *last = &dwg->object[i - 1];
      if (last->tio.object
          && ((dwg->header.from_version >= R_13b1 && !last->handle.value)
              || !last->type || last->fixedtype == DWG_TYPE_UNUSED))
        {
          LOG_ERROR ("Required %s.handle, type or fixedtype missing, skipped",
                     last->name ? last->name : "object");
          if (!last->parent)
            last->parent = dwg;
          json_free_partial_object (last);
          free (last->name);
          free (last->dxfname);
          memset (last, 0, sizeof (Dwg_Object));
          dwg->num_objects--;
        }
    }
  LOG_TRACE ("End of %s\n", section);
  tokens->index--;
  return 0;
harderr:
  dwg->num_objects
      = i
        + ((dwg->object
            && (dwg->object[i].tio.object || dwg->object[i].tio.entity
                || dwg->object[i].name || dwg->object[i].dxfname))
               ? 1
               : 0);
  LOG_TRACE ("End of %s (hard error)\n", section);
  /* Ensure the last partially allocated object/entity is released on error
     (LSan). `obj` is loop-scoped, so use the current index. */
  if (dwg->object && i >= 0)
    {
      Dwg_Object *err_obj = &dwg->object[i];
      if (err_obj->supertype == DWG_SUPERTYPE_ENTITY)
        {
          if (err_obj->tio.entity)
            {
              /* Payload is stored in the union. Free the allocated block we
                 created (objsize) via the POINT alias used during parsing. */
              free (err_obj->tio.entity->tio.POINT);
              free (err_obj->tio.entity);
            }
          err_obj->tio.entity = NULL;
        }
      else
        {
          if (err_obj->tio.object)
            {
              free (err_obj->tio.object->tio.APPID);
              free (err_obj->tio.object);
            }
          err_obj->tio.object = NULL;
        }
      free (err_obj->name);
      err_obj->name = NULL;
      free (err_obj->dxfname);
      err_obj->dxfname = NULL;
      err_obj->type = DWG_TYPE_FREED;
    }
  if (tokens->index)
    tokens->index--;
  return DWG_ERR_INVALIDDWG;
typeerr:
  dwg->num_objects
      = i
        + ((dwg->object
            && (dwg->object[i].tio.object || dwg->object[i].tio.entity
                || dwg->object[i].name || dwg->object[i].dxfname))
               ? 1
               : 0);
  LOG_TRACE ("End of %s (type error)\n", section);
  if (dwg->object && i >= 0)
    {
      Dwg_Object *err_obj = &dwg->object[i];
      if (err_obj->supertype == DWG_SUPERTYPE_ENTITY)
        {
          if (err_obj->tio.entity)
            {
              free (err_obj->tio.entity->tio.POINT);
              free (err_obj->tio.entity);
            }
          err_obj->tio.entity = NULL;
        }
      else
        {
          if (err_obj->tio.object)
            {
              free (err_obj->tio.object->tio.APPID);
              free (err_obj->tio.object);
            }
          err_obj->tio.object = NULL;
        }
      free (err_obj->name);
      err_obj->name = NULL;
      free (err_obj->dxfname);
      err_obj->dxfname = NULL;
      err_obj->type = DWG_TYPE_FREED;
    }
  if (tokens->index)
    tokens->index--;
  return DWG_ERR_INVALIDTYPE;
}

static int
json_HANDLES (Bit_Chain *restrict dat, Dwg_Data *restrict dwg,
              jsmntokens_t *restrict tokens)
{
  const char *section = "HANDLES";
  const jsmntok_t *t = &tokens->tokens[tokens->index];
  int size;
  if (t->type != JSMN_ARRAY)
    {
      LOG_ERROR ("Unexpected %s at %u of %ld tokens, expected %s OBJECT",
                 json_typename (t->type), tokens->index, tokens->num_tokens,
                 section);
      json_advance_unknown (dat, tokens, t->type, 0);
      return DWG_ERR_INVALIDTYPE;
    }
  size = t->size;
  LOG_TRACE ("\n%s pos:%d [%d members]\n--------------------\n", section,
             tokens->index, size);
  // Maybe create dwg->header.section[SECTION_HANDLES_R13] omap here.
  // struct { uint32_t hdloff; int32_t offset } *omap = calloc (size, 8);
  for (int i = 0; i < size; i++)
    {
      tokens->index++;
      JSON_TOKENS_CHECK_OVERFLOW_ERR
      for (int k = 0; k < 2; k++)
        {
          uint32_t hdloff = json_long (dat, tokens);
          uint32_t offset = json_long (dat, tokens);
          tokens->index++;
          JSON_TOKENS_CHECK_OVERFLOW_ERR
        }
    }
  return 0;
}

static int
json_THUMBNAILIMAGE (Bit_Chain *restrict dat, Dwg_Data *restrict dwg,
                     jsmntokens_t *restrict tokens)
{
  const char *section = "THUMBNAILIMAGE";
  const jsmntok_t *restrict t = &tokens->tokens[tokens->index];
  Dwg_Chain *restrict _obj = &dwg->thumbnail;
  int size;
  uint32_t size1 = 0;
  if (t->type != JSMN_OBJECT)
    {
      LOG_ERROR ("Unexpected %s at %u of %ld tokens, expected %s OBJECT",
                 json_typename (t->type), tokens->index, tokens->num_tokens,
                 section);
      json_advance_unknown (dat, tokens, t->type, 0);
      return DWG_ERR_INVALIDTYPE;
    }
  size = t->size;
  LOG_TRACE ("\n%s pos:%d [%d keys]\n--------------------\n", section,
             tokens->index, size);
  tokens->index++;
  for (int i = 0; i < size; i++)
    {
      char key[80];
      JSON_TOKENS_CHECK_OVERFLOW_ERR
      json_fixed_key (key, dat, tokens);
      t = &tokens->tokens[tokens->index];
      if (strEQc (key, "size"))
        size1 = json_long (dat, tokens);
      else if (strEQc (key, "chain"))
        {
          size_t len;
          free (dwg->thumbnail.chain); // a repeated key
          dwg->thumbnail.chain = json_binary (dat, tokens, key, &len);
          JSON_TOKENS_CHECK_OVERFLOW_ERR
          dwg->thumbnail.size = len;
          if (size1 > 0 && size1 != (uint32_t)len)
            LOG_WARN ("thumbnail size mismatch: binary len %" PRIuSIZE
                      " != size " FORMAT_BL,
                      len, size1);
          LOG_TRACE ("size: %" PRIuSIZE "\n", len);
        }
      else
        {
          LOG_TRACE ("%s\n", key);
          json_advance_unknown (dat, tokens, t->type, 0);
          JSON_TOKENS_CHECK_OVERFLOW_ERR
        }
    }

  LOG_TRACE ("End of %s\n", section);
  tokens->index--;
  return 0;
}

static int
json_R2007_Header (Bit_Chain *restrict dat, Dwg_Data *restrict dwg,
                   jsmntokens_t *restrict tokens)
{
  const char *section = "R2007_Header";
  const jsmntok_t *t = &tokens->tokens[tokens->index];
  Dwg_R2007_Header *_obj = &dwg->fhdr.r2007_file_header;
  int size;
  if (t->type != JSMN_OBJECT)
    {
      LOG_ERROR ("Unexpected %s at %u of %ld tokens, expected %s OBJECT",
                 json_typename (t->type), tokens->index, tokens->num_tokens,
                 section);
      json_advance_unknown (dat, tokens, t->type, 0);
      return DWG_ERR_INVALIDTYPE;
    }
  size = t->size;
  LOG_TRACE ("\n%s pos:%d [%d keys]\n--------------------\n", section,
             tokens->index, size);
  tokens->index++;
  for (int i = 0; i < size; i++)
    {
      char key[80];
      JSON_TOKENS_CHECK_OVERFLOW_ERR
      json_fixed_key (key, dat, tokens);
      t = &tokens->tokens[tokens->index];

      // clang-format off
      if (0) ;
      FIELD_RLL (header_size, 0)
      FIELD_RLL (file_size, 0)
      FIELD_RLL (pages_map_crc_compressed, 0)
      FIELD_RLL (pages_map_correction, 0)
      FIELD_RLL (pages_map_crc_seed, 0)
      FIELD_RLL (pages_map2_offset, 0)
      FIELD_RLL (pages_map2_id, 0)
      FIELD_RLL (pages_map_offset, 0)
      FIELD_RLL (pages_map_id, 0)
      FIELD_RLL (header2_offset, 0)
      FIELD_RLL (pages_map_size_comp, 0)
      FIELD_RLL (pages_map_size_uncomp, 0)
      FIELD_RLL (pages_amount, 0)
      FIELD_RLL (pages_maxid, 0)
      FIELD_RLL (unknown1, 0)
      FIELD_RLL (unknown2, 0)
      FIELD_RLL (pages_map_crc_uncomp, 0)
      FIELD_RLL (unknown3, 0)
      FIELD_RLL (unknown4, 0)
      FIELD_RLL (unknown5, 0)
      FIELD_RLL (num_sections, 0)
      FIELD_RLL (sections_map_crc_uncomp, 0)
      FIELD_RLL (sections_map_size_comp, 0)
      FIELD_RLL (sections_map2_id, 0)
      FIELD_RLL (sections_map_id, 0)
      FIELD_RLL (sections_map_size_uncomp, 0)
      FIELD_RLL (sections_map_crc_comp, 0)
      FIELD_RLL (sections_map_correction, 0)
      FIELD_RLL (sections_map_crc_seed, 0)
      FIELD_RLL (stream_version, 0)
      FIELD_RLL (crc_seed, 0)
      FIELD_RLL (crc_seed_encoded, 0)
      FIELD_RLL (random_seed, 0)
      FIELD_RLL (header_crc, 0)
      // clang-format on
      // end of encrypted header
      else
      {
        LOG_ERROR ("Unknown %s.%s ignored", section, key);
        tokens->index++;
      }
    }

  LOG_TRACE ("End of %s\n", section);
  tokens->index--;
  return 0;
}

static int
json_R2004_Header (Bit_Chain *restrict dat, Dwg_Data *restrict dwg,
                   jsmntokens_t *restrict tokens)
{
  const char *section = "R2004_Header";
  const jsmntok_t *t = &tokens->tokens[tokens->index];
  Dwg_R2004_Header *_obj = &dwg->fhdr.r2004_header;
  int size;
  if (t->type != JSMN_OBJECT)
    {
      LOG_ERROR ("Unexpected %s at %u of %ld tokens, expected %s OBJECT",
                 json_typename (t->type), tokens->index, tokens->num_tokens,
                 section);
      json_advance_unknown (dat, tokens, t->type, 0);
      return DWG_ERR_INVALIDTYPE;
    }
  size = t->size;
  LOG_TRACE ("\n%s pos:%d [%d keys]\n--------------------\n", section,
             tokens->index, size);
  tokens->index++;
  for (int i = 0; i < size; i++)
    {
      char key[80];
      JSON_TOKENS_CHECK_OVERFLOW_ERR
      json_fixed_key (key, dat, tokens);
      t = &tokens->tokens[tokens->index];

      // FIELD_TFFx (file_ID_string, 12, 0) //pre-allocated
      if (strEQc (key, "file_ID_string"))
        {
          char *s = json_fixed_string (dat, 11, tokens);
          JSON_TOKENS_CHECK_OVERFLOW ({
            free (s);
            return DWG_ERR_INVALIDDWG;
          })
          if (s)
            memcpy (&_obj->file_ID_string, s, 12);
          else
            {
              LOG_ERROR ("Invalid R2004_Header.file_ID_string");
              memcpy (&_obj->file_ID_string, "AcFssFcAJMB\0", 12);
            }
          LOG_TRACE ("file_ID_string: \"%.*s\"\n", 12, _obj->file_ID_string);
          free (s);
          s = NULL;
        }
      else if (strEQc (key, "padding"))
        {
          // just zeros encrypted */
          LOG_TRACE ("padding: \"%.*s\" (ignored)\n", t->end - t->start,
                     &dat->chain[t->start]);
          tokens->index++;
        }
      // clang-format off
      FIELD_RLx (header_address, 0)
      FIELD_RL (header_size, 0)
      FIELD_RL (x04, 0)
      FIELD_RLd (root_tree_node_gap, 0)
      FIELD_RLd (lowermost_left_tree_node_gap, 0)
      FIELD_RLd (lowermost_right_tree_node_gap, 0)
      FIELD_RL (unknown_long, 0)
      FIELD_RL (last_section_id, 0)
      FIELD_RLL (last_section_address, 0)
      FIELD_RLL (secondheader_address, 0)
      FIELD_RL (numgaps, 0)
      FIELD_RL (numsections, 0)
      FIELD_RL (x20, 0)
      FIELD_RL (x80, 0)
      FIELD_RL (x40, 0)
      FIELD_RL (section_map_id, 0)
      FIELD_RLL (section_map_address, 0)
      FIELD_RL (section_info_id, 0)
      FIELD_RL (section_array_size, 0)
      FIELD_RL (gap_array_size, 0)
      FIELD_RLx (crc32, 0)
          // clang-format on
          // end of encrypted 0x6c header
          else
      {
        LOG_ERROR ("Unknown %s.%s ignored", section, key);
        tokens->index++;
      }
    }

  LOG_TRACE ("End of %s\n", section);
  tokens->index--;
  return 0;
}

static int
json_AuxHeader (Bit_Chain *restrict dat, Dwg_Data *restrict dwg,
                jsmntokens_t *restrict tokens)
{
  const char *section = "AuxHeader";
  const jsmntok_t *t = &tokens->tokens[tokens->index];
  Dwg_AuxHeader *_obj = &dwg->auxheader;
  int size;
  if (t->type != JSMN_OBJECT)
    {
      LOG_ERROR ("Unexpected %s at %u of %ld tokens, expected %s OBJECT",
                 json_typename (t->type), tokens->index, tokens->num_tokens,
                 section);
      json_advance_unknown (dat, tokens, t->type, 0);
      return DWG_ERR_INVALIDTYPE;
    }
  size = t->size;
  LOG_TRACE ("\n%s pos:%d [%d keys]\n--------------------\n", section,
             tokens->index, size);
  tokens->index++;
  for (int i = 0; i < size; i++)
    {
      char key[80];
      JSON_TOKENS_CHECK_OVERFLOW_ERR
      json_fixed_key (key, dat, tokens);
      t = &tokens->tokens[tokens->index];

      // clang-format off
      if (0) ; // else
      FIELD_VECTOR_INL (aux_intro, RC, 3, 0)
      FIELD_RSx (dwg_version, 0)
      FIELD_RL (maint_version, 0)
      FIELD_RL (numsaves, 0)
      FIELD_RL (minus_1, 0)
      FIELD_RS (numsaves_1, 0)
      FIELD_RS (numsaves_2, 0)
      FIELD_RL (zero, 0)
      FIELD_RSx (dwg_version_1, 0)
      FIELD_RL (maint_version_1, 0)
      FIELD_RSx (dwg_version_2, 0)
      FIELD_RL (maint_version_2, 0)
      FIELD_VECTOR_INL (unknown_6rs, RS, 6, 0)
      FIELD_VECTOR_INL (unknown_5rl, RL, 5, 0)
      FIELD_TIMERLL (TDCREATE, 0)
      FIELD_TIMERLL (TDUPDATE, 0)
      FIELD_RLLx (HANDSEED, 0)
      FIELD_RS (zero_1, 0)
      FIELD_RS (numsaves_3, 0)
      FIELD_RL (zero_2, 0)
      FIELD_RL (zero_3, 0)
      FIELD_RL (zero_4, 0)
      FIELD_RL (numsaves_4, 0)
      FIELD_RL (zero_5, 0)
      FIELD_RL (zero_6, 0)
      FIELD_RL (zero_7, 0)
      FIELD_RL (zero_8, 0)
      FIELD_VECTOR_INL (zero_18, RS, 3, 0)
          // clang-format on
          else
      {
        LOG_ERROR ("Unknown %s.%s ignored", section, key);
        tokens->index++;
      }
    }

  LOG_TRACE ("End of %s\n", section);
  tokens->index--;
  return 0;
}

static int
json_SecondHeader_Sections (Bit_Chain *restrict dat, Dwg_Data *restrict dwg,
                            jsmntokens_t *restrict tokens,
                            Dwg_SecondHeader *_obj, int size)
{
  const char *section = "SecondHeader_Sections";
  const jsmntok_t *t = &tokens->tokens[tokens->index];
  if (t->type != JSMN_ARRAY)
    {
      LOG_ERROR ("Unexpected %s at %u of %ld tokens, expected %s ARRAY",
                 json_typename (t->type), tokens->index, tokens->num_tokens,
                 section);
      json_advance_unknown (dat, tokens, t->type, 0);
      return DWG_ERR_INVALIDTYPE;
    }
  _obj->num_sections = MIN (size, 6);
  LOG_TRACE ("%s: %d\n", section, _obj->num_sections);
  for (int j = 0; j < _obj->num_sections; j++)
    {
      int keys;
      tokens->index++;
      JSON_TOKENS_CHECK_OVERFLOW_ERR
      t = &tokens->tokens[tokens->index];
      keys = t->size;
      if (t->type != JSMN_OBJECT)
        {
          LOG_ERROR ("Unexpected %s at %u of %ld tokens, expected %s OBJECT",
                     json_typename (t->type), tokens->index,
                     tokens->num_tokens, section);
          json_advance_unknown (dat, tokens, t->type, 0);
          return DWG_ERR_INVALIDTYPE;
        }
      assert (t->type == JSMN_OBJECT);
      tokens->index++;
      for (int k = 0; k < MIN (keys, 3); k++)
        {
          char key[80];
          JSON_TOKENS_CHECK_OVERFLOW_ERR
          json_fixed_key (key, dat, tokens);
          t = &tokens->tokens[tokens->index];
          // clang-format off
          if (0) ; // else
          SUB_FIELD_LONG (sections[j], nr, RCd)
          SUB_FIELD_LONG (sections[j], address, BLx)
          SUB_FIELD_LONG (sections[j], size, BL)
          else
            {
              LOG_ERROR ("Unknown %s.%s ignored", section, key);
              json_advance_unknown (dat, tokens, t->type, 0);
            }
          // clang-format on
        }
      tokens->index--;
    }
  tokens->index++;
  return 0;
}

static int
json_SecondHeader_Handles (Bit_Chain *restrict dat, Dwg_Data *restrict dwg,
                           jsmntokens_t *restrict tokens,
                           Dwg_SecondHeader *_obj, int size)
{
  const char *section = "SecondHeader_Handles";
  const jsmntok_t *t = &tokens->tokens[tokens->index];
  if (t->type != JSMN_ARRAY)
    {
      LOG_ERROR ("Unexpected %s at %u of %ld tokens, expected %s ARRAY",
                 json_typename (t->type), tokens->index, tokens->num_tokens,
                 section);
      json_advance_unknown (dat, tokens, t->type, 0);
      return DWG_ERR_INVALIDTYPE;
    }
  _obj->num_handles = MIN (size, 14);
  LOG_TRACE ("%s: %d\n", section, _obj->num_handles);
  for (int j = 0; j < _obj->num_handles; j++)
    {
      int keys;
      tokens->index++;
      JSON_TOKENS_CHECK_OVERFLOW_ERR
      t = &tokens->tokens[tokens->index];
      keys = t->size;
      if (t->type != JSMN_OBJECT)
        {
          LOG_ERROR ("Unexpected %s at %u of %ld tokens, expected %s OBJECT",
                     json_typename (t->type), tokens->index,
                     tokens->num_tokens, section);
          json_advance_unknown (dat, tokens, t->type, 0);
          return DWG_ERR_INVALIDTYPE;
        }
      assert (t->type == JSMN_OBJECT);
      tokens->index++;
      for (int k = 0; k < MIN (keys, 3); k++)
        {
          char key[80];
          JSON_TOKENS_CHECK_OVERFLOW_ERR
          json_fixed_key (key, dat, tokens);
          t = &tokens->tokens[tokens->index];
          // clang-format off
          if (0) ; // else
          SUB_FIELD_LONG (handles[j], num_hdl, RCd) // disabled
          SUB_FIELD_LONG (handles[j], nr, RCd)
          // SUB_FIELD_VECTOR_INL (handles[j], hdl, RC, num_hdl, 0)
          else if (strEQc (key, "hdl") && t->type == JSMN_ARRAY)
            {
              tokens->index++;
              JSON_TOKENS_CHECK_OVERFLOW_ERR
              if (t->size < 8)
                _obj->handles[j].num_hdl = t->size;
              for (int vcount = 0; vcount < t->size; vcount++)
                {
                  if (vcount >= 8)
                    {
                      tokens->index++;
                      continue;
                    }
                  _obj->handles[j].hdl[vcount] =
                    (BITCODE_RC)json_long (dat, tokens) & 0xFF;
                  JSON_TOKENS_CHECK_OVERFLOW_ERR
                  LOG_TRACE ("hdl[%d]: " FORMAT_RC " [RC %d]\n", vcount,
                               _obj->handles[j].hdl[vcount], 0);
                }
            }
          else
            {
              LOG_ERROR ("Unknown %s.%s ignored", section, key);
              json_advance_unknown (dat, tokens, t->type, 0);
            }
          // clang-format on
        }
      tokens->index--;
    }
  tokens->index++;
  return 0;
}

static int
json_SecondHeader (Bit_Chain *restrict dat, Dwg_Data *restrict dwg,
                   jsmntokens_t *restrict tokens)
{
  const char *section = "SecondHeader";
  const jsmntok_t *t = &tokens->tokens[tokens->index];
  Dwg_SecondHeader *_obj = &dwg->secondheader;
  int size, size1, error = 0;
  if (t->type != JSMN_OBJECT)
    {
      LOG_ERROR ("Unexpected %s at %u of %ld tokens, expected %s OBJECT",
                 json_typename (t->type), tokens->index, tokens->num_tokens,
                 section);
      json_advance_unknown (dat, tokens, t->type, 0);
      return DWG_ERR_INVALIDTYPE;
    }
  size = t->size;
  LOG_TRACE ("\n%s pos:%d [%d keys]\n--------------------\n", section,
             tokens->index, size);
  tokens->index++;
  for (int i = 0; i < size; i++)
    {
      char key[80];
      JSON_TOKENS_CHECK_OVERFLOW_ERR
      json_fixed_key (key, dat, tokens);
      t = &tokens->tokens[tokens->index];

      if (strEQc (key, "handles"))
        {
          if (t->type != JSMN_ARRAY) // of OBJECTs
            json_advance_unknown (dat, tokens, t->type, 0);
          else if (t->size)
            error
                |= json_SecondHeader_Handles (dat, dwg, tokens, _obj, t->size);
          else
            tokens->index++; // empty array
          if (error >= DWG_ERR_CRITICAL)
            return error;
        }
      else if (strEQc (key, "sections"))
        {
          if (t->type != JSMN_ARRAY) // of OBJECTs
            json_advance_unknown (dat, tokens, t->type, 0);
          else if (t->size)
            error |= json_SecondHeader_Sections (dat, dwg, tokens, _obj,
                                                 t->size);
          else
            tokens->index++; // empty array
          if (error >= DWG_ERR_CRITICAL)
            return error;
        }
      // clang-format off
      FIELD_RL (size, 0)
      FIELD_RL (address, 0)
      FIELD_TFF (version, 11, 0)
      FIELD_RC (maint_rel_version, 0)
      FIELD_RC (zero_one_or_three, 0)
      FIELD_BS (dwg_versions, 0)
      FIELD_RS (codepage, 0)
      FIELD_BS (num_sections, 0)
      FIELD_BS (num_handles, 0)
      FIELD_RLL (junk_r14, 0)
      FIELD_RS (crc, 0)
      // clang-format on
      else
      {
        LOG_ERROR ("Unknown %s.%s ignored", section, key);
        tokens->index++;
      }
    }

  LOG_TRACE ("End of %s\n", section);
  tokens->index--;
  return error;
}

static int
json_SummaryInfo (Bit_Chain *restrict dat, Dwg_Data *restrict dwg,
                  jsmntokens_t *restrict tokens)
{
  const char *section = "SummaryInfo";
  const jsmntok_t *t = &tokens->tokens[tokens->index];
  Dwg_SummaryInfo *_obj = &dwg->summaryinfo;
  int size;
  if (t->type != JSMN_OBJECT)
    {
      LOG_ERROR ("Unexpected %s at %u of %ld tokens, expected %s OBJECT",
                 json_typename (t->type), tokens->index, tokens->num_tokens,
                 section);
      json_advance_unknown (dat, tokens, t->type, 0);
      return DWG_ERR_INVALIDTYPE;
    }
  size = t->size;
  LOG_TRACE ("\n%s pos:%d [%d keys]\n--------------------\n", section,
             tokens->index, size);
  tokens->index++;
  for (int i = 0; i < size; i++)
    {
      int size1;
      char key[80];
      JSON_TOKENS_CHECK_OVERFLOW_ERR
      json_fixed_key (key, dat, tokens);
      t = &tokens->tokens[tokens->index];

      if (strEQc (key, "num_props"))
        {
          if (t->type == JSMN_PRIMITIVE)
            tokens->index++;
          else
            json_advance_unknown (dat, tokens, t->type, 0);
        }
      else if (strEQc (key, "props"))
        {
          if (t->type != JSMN_ARRAY)
            {
              LOG_ERROR (
                  "Unexpected %s at %u of %ld tokens, expected %s.%s ARRAY",
                  json_typename (t->type), tokens->index, tokens->num_tokens,
                  section, key);
              json_advance_unknown (dat, tokens, t->type, 0);
              return DWG_ERR_INVALIDTYPE;
            }
          size1 = t->size;
          LOG_TRACE ("\n%s pos:%d [%d members]\n--------------------\n",
                     "SummaryInfo_Property", tokens->index, size);
          _obj->props = (Dwg_SummaryInfo_Property *)calloc (
              size1, sizeof (Dwg_SummaryInfo_Property));
          _obj->num_props = size1;
          tokens->index++;
          for (int j = 0; j < size1; j++)
            {
              JSON_TOKENS_CHECK_OVERFLOW_ERR
              t = &tokens->tokens[tokens->index];
              if (t->type != JSMN_OBJECT)
                {
                  LOG_ERROR ("Unexpected %s at %u of %ld tokens, expected "
                             "%s.%s OBJECT",
                             json_typename (t->type), tokens->index,
                             tokens->num_tokens, section, key);
                  json_advance_unknown (dat, tokens, t->type, 0);
                  return DWG_ERR_INVALIDTYPE;
                }
              tokens->index++; // OBJECT of 2: tag, value. TODO: array of 2
              json_fixed_key (key, dat, tokens);
              JSON_TOKENS_CHECK_OVERFLOW_ERR
              t = &tokens->tokens[tokens->index];
              if (t->type == JSMN_STRING) // CUSTOMPROPERTYTAG
                {
                  _obj->props[j].tag = json_T (dat, tokens);
                  LOG_TRACE ("props[%d] = (%.*s", j, t->end - t->start,
                             &dat->chain[t->start]);
                }
              else if (t->type == JSMN_PRIMITIVE)
                tokens->index++;
              else
                json_advance_unknown (dat, tokens, t->type, 0);

              json_fixed_key (key, dat, tokens);
              JSON_TOKENS_CHECK_OVERFLOW_ERR
              t = &tokens->tokens[tokens->index];
              if (t->type == JSMN_STRING) // CUSTOMPROPERTY
                {
                  _obj->props[j].value = json_T (dat, tokens);
                  LOG_TRACE (",%.*s)", t->end - t->start,
                             &dat->chain[t->start]);
                }
              else if (t->type == JSMN_PRIMITIVE)
                tokens->index++;
              else
                json_advance_unknown (dat, tokens, t->type, 0);
              LOG_TRACE ("\n");
            }
        }
      // clang-format off
      FIELD_T16 (TITLE, 1)
      FIELD_T16 (SUBJECT, 1)
      FIELD_T16 (AUTHOR, 1)
      FIELD_T16 (KEYWORDS, 1)
      FIELD_T16 (COMMENTS, 1)
      FIELD_T16 (LASTSAVEDBY, 1)
      FIELD_T16 (REVISIONNUMBER, 1)
      FIELD_T16 (HYPERLINKBASE, 1)
      FIELD_TIMERLL (TDINDWG, 0)
      FIELD_TIMERLL (TDCREATE, 0)
      FIELD_TIMERLL (TDUPDATE, 0)
      FIELD_RL (unknown1, 0)
      FIELD_RL (unknown2, 0)
      else
        {
          LOG_ERROR ("Unknown %s.%s ignored", section, key);
          json_advance_unknown (dat, tokens, t->type, 0);
        }
      // clang-format on
    }

  LOG_TRACE ("End of %s\n", section);
  tokens->index--;
  return 0;
}

static int
json_VBAProject (Bit_Chain *restrict dat, Dwg_Data *restrict dwg,
                 jsmntokens_t *restrict tokens)
{
  const jsmntok_t *t = &tokens->tokens[tokens->index];
  memset (&dwg->vbaproject, 0, sizeof (Dwg_VBAProject));
  LOG_WARN ("Ignore VBAProject");
  json_advance_unknown (dat, tokens, t->type, 0);
  // the caller advances to the next key
  tokens->index--;
  return DWG_ERR_INVALIDTYPE;
}

static int
json_AppInfo (Bit_Chain *restrict dat, Dwg_Data *restrict dwg,
              jsmntokens_t *restrict tokens)
{
  const char *section = "AppInfo";
  const jsmntok_t *t = &tokens->tokens[tokens->index];
  Dwg_AppInfo *_obj = &dwg->appinfo;
  int size;
  if (t->type != JSMN_OBJECT)
    {
      LOG_ERROR ("Unexpected %s at %u of %ld tokens, expected %s OBJECT",
                 json_typename (t->type), tokens->index, tokens->num_tokens,
                 section);
      json_advance_unknown (dat, tokens, t->type, 0);
      return DWG_ERR_INVALIDTYPE;
    }
  size = t->size;
  LOG_TRACE ("\n%s pos:%d [%d keys]\n--------------------\n", section,
             tokens->index, size);
  tokens->index++;
  for (int i = 0; i < size; i++)
    {
      char key[80];
      JSON_TOKENS_CHECK_OVERFLOW_ERR
      json_fixed_key (key, dat, tokens);
      // LOG_TRACE ("%s\n", key);
      t = &tokens->tokens[tokens->index];

      // clang-format off
      if (0) ;
      FIELD_NUM (size, 0)
      FIELD_BINARY (unknown_bits, size, 0)
      FIELD_RL (class_version, 0)
      FIELD_T16 (appinfo_name, 0)
      FIELD_TFFx (version_checksum, 16, 0)
      FIELD_T16 (version, 0)
      FIELD_TFFx (comment_checksum, 16, 0)
      FIELD_T16 (comment, 0)
      FIELD_TFFx (product_checksum, 16, 0)
      FIELD_T16 (product_info, 0)
      else
        {
          LOG_ERROR ("Unknown %s.%s ignored", section, key);
          json_advance_unknown (dat, tokens, t->type, 0);
        }
      // clang-format on
    }

  if (!_obj->unknown_bits || !_obj->size)
    {
      _obj->num_strings = 3;
      LOG_TRACE ("num_strings => 3\n");
    }
  LOG_TRACE ("End of %s\n", section);
  tokens->index--;
  return 0;
}

static int
json_AppInfoHistory (Bit_Chain *restrict dat, Dwg_Data *restrict dwg,
                     jsmntokens_t *restrict tokens)
{
  const char *section = "AppInfoHistory";
  const jsmntok_t *t = &tokens->tokens[tokens->index];
  Dwg_AppInfoHistory *_obj = &dwg->appinfohistory;
  int size;
  if (t->type != JSMN_OBJECT)
    {
      LOG_ERROR ("Unexpected %s at %u of %ld tokens, expected %s OBJECT",
                 json_typename (t->type), tokens->index, tokens->num_tokens,
                 section);
      json_advance_unknown (dat, tokens, t->type, 0);
      return DWG_ERR_INVALIDTYPE;
    }
  size = t->size;
  LOG_TRACE ("\n%s pos:%d [%d keys]\n--------------------\n", section,
             tokens->index, size);
  tokens->index++;
  for (int i = 0; i < size; i++)
    {
      char key[80];
      JSON_TOKENS_CHECK_OVERFLOW_ERR
      json_fixed_key (key, dat, tokens);
      // LOG_TRACE ("%s\n", key);
      t = &tokens->tokens[tokens->index];
      // clang-format off
      if (0) ;
      FIELD_NUM (size, 0)
      FIELD_BINARY (unknown_bits, size, 0)
      else
        {
          LOG_ERROR ("Unknown %s.%s ignored", section, key);
          json_advance_unknown (dat, tokens, t->type, 0);
        }
      // clang-format on
    }

  LOG_TRACE ("End of %s\n", section);
  tokens->index--;
  return 0;
}

static int
json_FileDepList_Files (Bit_Chain *restrict dat, Dwg_Data *restrict dwg,
                        jsmntokens_t *restrict tokens, Dwg_FileDepList *o,
                        int size)
{
  const char *section = "FileDepList_Files";
  const jsmntok_t *t = &tokens->tokens[tokens->index];
  if (t->type != JSMN_ARRAY)
    {
      LOG_ERROR ("Unexpected %s at %u of %ld tokens, expected %s ARRAY",
                 json_typename (t->type), tokens->index, tokens->num_tokens,
                 section);
      json_advance_unknown (dat, tokens, t->type, 0);
      return DWG_ERR_INVALIDTYPE;
    }
  o->files
      = (Dwg_FileDepList_Files *)calloc (size, sizeof (Dwg_FileDepList_Files));
  o->num_files = size;
  for (int j = 0; j < size; j++)
    {
      int keys;
      Dwg_FileDepList_Files *_obj = &o->files[j];
      tokens->index++;
      JSON_TOKENS_CHECK_OVERFLOW_ERR
      t = &tokens->tokens[tokens->index];
      keys = t->size;
      if (t->type != JSMN_OBJECT)
        {
          LOG_ERROR ("Unexpected %s at %u of %ld tokens, expected %s OBJECT",
                     json_typename (t->type), tokens->index,
                     tokens->num_tokens, section);
          json_advance_unknown (dat, tokens, t->type, 0);
          return DWG_ERR_INVALIDTYPE;
        }
      assert (t->type == JSMN_OBJECT);
      tokens->index++;
      for (int k = 0; k < keys; k++)
        {
          char key[80];
          JSON_TOKENS_CHECK_OVERFLOW_ERR
          json_fixed_key (key, dat, tokens);
          t = &tokens->tokens[tokens->index];
          // clang-format off
          if (0) ; // else
          FIELD_T32 (filename, 0)
          FIELD_T32 (filepath, 0)
          FIELD_T32 (fingerprint, 0)
          FIELD_T32 (version, 0)
          FIELD_RL (feature_index, 0)
          FIELD_RL(timestamp, 0)
          FIELD_RL (filesize, 0)
          FIELD_RL (affects_graphics, 0)
          FIELD_RL (refcount, 0)
          else
            {
              LOG_ERROR ("Unknown %s.%s ignored", section, key);
              json_advance_unknown (dat, tokens, t->type, 0);
            }
          // clang-format on
        }
      tokens->index--;
    }
  tokens->index++;
  return 0;
}

static int
json_FileDepList (Bit_Chain *restrict dat, Dwg_Data *restrict dwg,
                  jsmntokens_t *restrict tokens)
{
  int error = 0;
  const char *section = "FileDepList";
  Dwg_FileDepList *_obj = &dwg->filedeplist;
  const jsmntok_t *t = &tokens->tokens[tokens->index];
  int size;

  if (t->type != JSMN_OBJECT)
    {
      LOG_ERROR ("Unexpected %s at %u of %ld tokens, expected %s OBJECT",
                 json_typename (t->type), tokens->index, tokens->num_tokens,
                 section);
      json_advance_unknown (dat, tokens, t->type, 0);
      return DWG_ERR_INVALIDTYPE;
    }
  size = t->size;
  LOG_TRACE ("\n%s pos:%d [%d keys]\n--------------------\n", section,
             tokens->index, size);
  tokens->index++;
  for (int i = 0; i < size; i++)
    {
      char key[80];
      JSON_TOKENS_CHECK_OVERFLOW_ERR
      json_fixed_key (key, dat, tokens);
      LOG_TRACE ("%s\n", key);
      t = &tokens->tokens[tokens->index];
      if (strEQc (key, "features")) // TV[]
        {
          if (t->type != JSMN_ARRAY)
            json_advance_unknown (dat, tokens, t->type, 0);
          else
            {
              int size1 = t->size;
              _obj->features
                  = (BITCODE_TV *)calloc (size1, sizeof (BITCODE_TV));
              _obj->num_features = size1;
              tokens->index++;
              for (int j = 0; j < size1; j++)
                {
                  JSON_TOKENS_CHECK_OVERFLOW_ERR
                  t = &tokens->tokens[tokens->index];
                  if (t->type == JSMN_STRING)
                    {
                      _obj->features[j] = json_T (dat, tokens);
                      LOG_TRACE ("  %s\n", T_STR (_obj->features[j]));
                    }
                  else if (t->type == JSMN_PRIMITIVE)
                    tokens->index++;
                  else
                    json_advance_unknown (dat, tokens, t->type, 0);
                }
            }
        }
      else if (strEQc (key, "files"))
        {
          if (t->type != JSMN_ARRAY) // of OBJECTs
            json_advance_unknown (dat, tokens, t->type, 0);
          else if (t->size)
            error |= json_FileDepList_Files (dat, dwg, tokens, _obj, t->size);
          else
            tokens->index++; // empty array
          if (error >= DWG_ERR_CRITICAL)
            return error;
        }
      else
        {
          LOG_ERROR ("Unknown %s.%s ignored", section, key);
          json_advance_unknown (dat, tokens, t->type, 0);
        }
    }

  LOG_TRACE ("End of %s\n", section);
  tokens->index--;
  return 0;
}

static int
json_Security (Bit_Chain *restrict dat, Dwg_Data *restrict dwg,
               jsmntokens_t *restrict tokens)
{
  const char *section = "Security";
  Dwg_Security *_obj = &dwg->security;
  const jsmntok_t *t = &tokens->tokens[tokens->index];
  int size;
  if (t->type != JSMN_OBJECT)
    {
      LOG_ERROR ("Unexpected %s at %u of %ld tokens, expected %s OBJECT",
                 json_typename (t->type), tokens->index, tokens->num_tokens,
                 section);
      json_advance_unknown (dat, tokens, t->type, 0);
      return DWG_ERR_INVALIDTYPE;
    }
  size = t->size;
  LOG_TRACE ("\n%s pos:%d [%d keys]\n--------------------\n", section,
             tokens->index, size);
  tokens->index++;
  for (int i = 0; i < size; i++)
    {
      char key[80];
      JSON_TOKENS_CHECK_OVERFLOW_ERR
      json_fixed_key (key, dat, tokens);
      t = &tokens->tokens[tokens->index];
      // clang-format off
      if (0) ;
      FIELD_RLx (unknown_1, 0)
      FIELD_RLx (unknown_2, 0)
      FIELD_RLx (unknown_3, 0)
      FIELD_RL (crypto_id, 0)
      FIELD_T32 (crypto_name, 0)
      FIELD_RL (algo_id, 0)
      FIELD_RL (key_len, 0)
      FIELD_NUM (encr_size, 0)
      FIELD_BINARY (encr_buffer, encr_size, 0)
      else
        {
          LOG_ERROR ("Unknown %s.%s ignored", section, key);
          json_advance_unknown (dat, tokens, t->type, 0);
        }
      // clang-format on
    }

  LOG_TRACE ("End of %s\n", section);
  tokens->index--;
  return 0;
}

static int
json_RevHistory (Bit_Chain *restrict dat, Dwg_Data *restrict dwg,
                 jsmntokens_t *restrict tokens)
{
  const char *section = "RevHistory";
  Dwg_RevHistory *_obj = &dwg->revhistory;
  const jsmntok_t *t = &tokens->tokens[tokens->index];
  int size;
  if (t->type != JSMN_OBJECT)
    {
      LOG_ERROR ("Unexpected %s at %u of %ld tokens, expected %s OBJECT",
                 json_typename (t->type), tokens->index, tokens->num_tokens,
                 section);
      json_advance_unknown (dat, tokens, t->type, 0);
      return DWG_ERR_INVALIDTYPE;
    }
  size = t->size;
  LOG_TRACE ("\n%s pos:%d [%d keys]\n--------------------\n", section,
             tokens->index, size);
  tokens->index++;
  for (int i = 0; i < size; i++)
    {
      char key[80];
      JSON_TOKENS_CHECK_OVERFLOW_ERR
      json_fixed_key (key, dat, tokens);
      t = &tokens->tokens[tokens->index];
      // clang-format off
      if (0) ;
      FIELD_RL (class_version, 0)
      FIELD_RL (class_minor, 0)
      FIELD_NUM (num_histories, 0)
      FIELD_VECTOR (histories, RL, num_histories, 0)
      else
        {
          LOG_ERROR ("Unknown %s.%s ignored", section, key);
          json_advance_unknown (dat, tokens, t->type, 0);
        }
      // clang-format on
    }

  LOG_TRACE ("End of %s\n", section);
  tokens->index--;
  return 0;
}

static int
json_ObjFreeSpace (Bit_Chain *restrict dat, Dwg_Data *restrict dwg,
                   jsmntokens_t *restrict tokens)
{
  const char *section = "ObjFreeSpace";
  Dwg_ObjFreeSpace *_obj = &dwg->objfreespace;
  const jsmntok_t *t = &tokens->tokens[tokens->index];
  int size;
  if (t->type != JSMN_OBJECT)
    {
      LOG_ERROR ("Unexpected %s at %u of %ld tokens, expected %s OBJECT",
                 json_typename (t->type), tokens->index, tokens->num_tokens,
                 section);
      json_advance_unknown (dat, tokens, t->type, 0);
      return DWG_ERR_INVALIDTYPE;
    }
  size = t->size;
  LOG_TRACE ("\n%s pos:%d [%d keys]\n--------------------\n", section,
             tokens->index, size);
  tokens->index++;
  for (int i = 0; i < size; i++)
    {
      char key[80];
      JSON_TOKENS_CHECK_OVERFLOW_ERR
      json_fixed_key (key, dat, tokens);
      // t = &tokens->tokens[tokens->index];
      // clang-format off
      if (0) ;
      FIELD_RLL (zero, 0)
      FIELD_RLL (numhandles, 0)
      FIELD_TIMERLL (TDUPDATE, 0)
      FIELD_RC (numnums, 0)
      FIELD_RLL (max32, 0)
      FIELD_RLL (max32_hi, 0)
      FIELD_RLL (max64, 0)
      FIELD_RLL (max64_hi, 0)
      FIELD_RLL (maxtbl, 0)
      FIELD_RLL (maxtbl_hi, 0)
      FIELD_RLL (maxrl, 0)
      FIELD_RLL (maxrl_hi, 0)
      FIELD_RL (objects_address, 0)
      else
        {
          LOG_ERROR ("Unknown %s.%s ignored", section, key);
          json_advance_unknown (dat, tokens, t->type, 0);
        }
      // clang-format on
    }

  LOG_TRACE ("End of %s\n", section);
  tokens->index--;
  return 0;
}

static int
json_AcDs_SegmentIndex (Bit_Chain *restrict dat, Dwg_Data *restrict dwg,
                        jsmntokens_t *restrict tokens, Dwg_AcDs *o, int size)
{
  const char *section = "AcDs_SegmentIndex";
  const jsmntok_t *t = &tokens->tokens[tokens->index];
  if (t->type != JSMN_ARRAY)
    {
      LOG_ERROR ("Unexpected %s at %u of %ld tokens, expected %s ARRAY",
                 json_typename (t->type), tokens->index, tokens->num_tokens,
                 section);
      json_advance_unknown (dat, tokens, t->type, 0);
      return DWG_ERR_INVALIDTYPE;
    }
  o->segidx
      = (Dwg_AcDs_SegmentIndex *)calloc (size, sizeof (Dwg_AcDs_SegmentIndex));
  o->num_segidx = size;
  for (int j = 0; j < size; j++)
    {
      int keys;
      Dwg_AcDs_SegmentIndex *_obj = &o->segidx[j];
      tokens->index++;
      JSON_TOKENS_CHECK_OVERFLOW_ERR
      t = &tokens->tokens[tokens->index];
      keys = t->size;
      if (t->type != JSMN_OBJECT)
        {
          LOG_ERROR ("Unexpected %s at %u of %ld tokens, expected %s OBJECT",
                     json_typename (t->type), tokens->index,
                     tokens->num_tokens, section);
          json_advance_unknown (dat, tokens, t->type, 0);
          return DWG_ERR_INVALIDTYPE;
        }
      assert (t->type == JSMN_OBJECT);
      tokens->index++;
      LOG_TRACE ("segidx[%d]:\n", j);
      for (int k = 0; k < keys; k++)
        {
          char key[80];
          JSON_TOKENS_CHECK_OVERFLOW_ERR
          json_fixed_key (key, dat, tokens);
          t = &tokens->tokens[tokens->index];
          // clang-format off
          if (strEQc (key, "index"))
            tokens->index++; // ignore
          FIELD_RLL (offset, 0)
          FIELD_RL (size, 0)
          else
            {
              LOG_ERROR ("Unknown %s.%s ignored", section, key);
              json_advance_unknown (dat, tokens, t->type, 0);
            }
          // clang-format on
        }
      tokens->index--;
    }
  tokens->index++;
  return 0;
}

static int
json_AcDs_Segments (Bit_Chain *restrict dat, Dwg_Data *restrict dwg,
                    jsmntokens_t *restrict tokens, Dwg_AcDs *o, int size)
{
  const char *section = "AcDs_Segment";
  const jsmntok_t *t = &tokens->tokens[tokens->index];
  if (t->type != JSMN_ARRAY)
    {
      LOG_ERROR ("Unexpected %s at %u of %ld tokens, expected %s ARRAY",
                 json_typename (t->type), tokens->index, tokens->num_tokens,
                 section);
      json_advance_unknown (dat, tokens, t->type, 0);
      return DWG_ERR_INVALIDTYPE;
    }
  o->segments = (Dwg_AcDs_Segment *)calloc (size, sizeof (Dwg_AcDs_Segment));
  // o->num_segidx = size;
  for (int j = 0; j < size; j++)
    {
      int keys;
      Dwg_AcDs_Segment *_obj = &o->segments[j];
      tokens->index++;
      JSON_TOKENS_CHECK_OVERFLOW_ERR
      t = &tokens->tokens[tokens->index];
      keys = t->size;
      if (t->type != JSMN_OBJECT)
        {
          LOG_ERROR ("Unexpected %s at %u of %ld tokens, expected %s OBJECT",
                     json_typename (t->type), tokens->index,
                     tokens->num_tokens, section);
          json_advance_unknown (dat, tokens, t->type, 0);
          return DWG_ERR_INVALIDTYPE;
        }
      assert (t->type == JSMN_OBJECT);
      tokens->index++;
      LOG_TRACE ("segments[%d]:\n", j);
      for (int k = 0; k < keys; k++)
        {
          char key[80];
          JSON_TOKENS_CHECK_OVERFLOW_ERR
          json_fixed_key (key, dat, tokens);
          t = &tokens->tokens[tokens->index];
          // clang-format off
          if (strEQc (key, "index"))
            tokens->index++; // ignore
          FIELD_RLx (signature, 0)
          FIELD_TFF (name, 6, 0)
          FIELD_RL (type, 0)
          FIELD_RL (segment_idx, 0)
          FIELD_RL (is_blob01, 0)
          FIELD_RL (segsize, 0)
          FIELD_RL (unknown_2, 0)
          FIELD_RL (ds_version, 0)
          FIELD_RL (unknown_3, 0)
          FIELD_RL (data_algn_offset, 0)
          FIELD_RL (objdata_algn_offset, 0)
          FIELD_TFF (padding, 8, 0)
          else if (strEQc (key, "datidx.entries"))
            {
              o->datidx.entries = (Dwg_AcDs_DataIndex_Entry*)json_records (dat, tokens,
                  o, "AcDs_DataIndex_Entry", &o->datidx.num_entries);
            }
          else if (strEQc (key, "di_unknown"))
            {
              o->datidx.di_unknown = json_long (dat, tokens);
              LOG_TRACE ("datidx.di_unknown_1: " FORMAT_RL "\n", o->datidx.di_unknown);
            }
          else if (strEQc (key, "si_unknown_1"))
            {
              o->schidx.si_unknown_1 = json_long (dat, tokens);
              LOG_TRACE ("schidx.unknown_1: " FORMAT_RL "\n", o->schidx.si_unknown_1);
            }
          else if (strEQc (key, "si_unknown_2"))
            {
              o->schidx.si_unknown_2 = json_long (dat, tokens);
              LOG_TRACE ("schidx.unknown_2: " FORMAT_RL "\n", o->schidx.si_unknown_2);
            }
          else if (strEQc (key, "si_tag"))
            {
              o->schidx.si_tag = (BITCODE_RLL)json_longlong (dat, tokens);
              LOG_TRACE ("schidx.si_tag: " FORMAT_RLL "\n", o->schidx.si_tag);
            }
          else if (strEQc (key, "schidx.props"))
            {
              o->schidx.props = (Dwg_AcDs_SchemaIndex_Prop*)json_records (dat, tokens,
                                    o, "AcDs_SchemaIndex_Prop", &o->schidx.num_props);
            }
          else if (strEQc (key, "schidx.prop_entries"))
            {
              o->schidx.prop_entries = (Dwg_AcDs_SchemaIndex_Prop*)json_records (dat, tokens,
                                           o, "AcDs_SchemaIndex_Prop", &o->schidx.num_prop_entries);
            }
          else if (strEQc (key, "schdat.uprops"))
            {
              o->schdat.uprops = (Dwg_AcDs_SchemaData_UProp*)json_records (dat, tokens,
                                     o, "AcDs_SchemaData_UProp", &o->schdat.num_uprops);
            }
          else if (strEQc (key, "schdat.schemas"))
            {
              o->schdat.schemas = (Dwg_AcDs_Schema*)json_records (dat, tokens,
                                      o, "AcDs_Schema", &o->schdat.num_schemas);
            }
          else if (strEQc (key, "schdat.propnames"))
            {
              o->schdat.propnames = (BITCODE_TV*)json_vector (dat, tokens,
                                      key, "TV", &o->schdat.num_propnames);
            }
          else if (strEQc (key, "search.search"))
            {
              o->search.search = (Dwg_AcDs_Search_Data*)json_records (dat, tokens,
                                     o, "AcDs_Search_Data", &o->search.num_search);
            }
          /*
          else if (strEQc (key, "schema.index"))
            {
              o->schdat.schema.index = (BITCODE_RLL*)json_vector (dat, tokens,
                                    o, key, "RLL", &o->schdat.schemas[i].num_index);
            }
          else if (strEQc (key, "schema.props"))
            {
              o->schdat.schemas[i].props = (Dwg_AcDs_SchemaIndex_Prop*)json_records (dat, tokens,
                                      o, "AcDs_SchemaIndex_Prop", &o->schdat.schemas[i].num_props);
            }
          */
          // todo: support more types
          else
            {
              LOG_ERROR ("Unknown %s.%s ignored", section, key);
              json_advance_unknown (dat, tokens, t->type, 0);
            }
          // clang-format on
        }
      tokens->index--;
    }
  tokens->index++;
  return 0;
}

// the data records which do not belong to an ACIS entity, i.e. the thumbnail
static int
json_AcDs_Records (Bit_Chain *restrict dat, Dwg_Data *restrict dwg,
                   jsmntokens_t *restrict tokens, Dwg_AcDs *o, int size)
{
  const char *section = "AcDs_Record";
  const jsmntok_t *t = &tokens->tokens[tokens->index];
  if (t->type != JSMN_ARRAY)
    {
      LOG_ERROR ("Unexpected %s at %u of %ld tokens, expected %s ARRAY",
                 json_typename (t->type), tokens->index, tokens->num_tokens,
                 section);
      json_advance_unknown (dat, tokens, t->type, 0);
      return DWG_ERR_INVALIDTYPE;
    }
  o->records = (Dwg_AcDs_Record *)calloc (size, sizeof (Dwg_AcDs_Record));
  if (!o->records)
    {
      LOG_ERROR ("Out of memory");
      return DWG_ERR_OUTOFMEM;
    }
  o->num_records = size;
  for (int j = 0; j < size; j++)
    {
      int keys;
      size_t dlen = 0; // the decoded data length
      Dwg_AcDs_Record *_obj = &o->records[j];
      tokens->index++;
      JSON_TOKENS_CHECK_OVERFLOW_ERR
      t = &tokens->tokens[tokens->index];
      keys = t->size;
      if (t->type != JSMN_OBJECT)
        {
          LOG_ERROR ("Unexpected %s at %u of %ld tokens, expected %s OBJECT",
                     json_typename (t->type), tokens->index,
                     tokens->num_tokens, section);
          json_advance_unknown (dat, tokens, t->type, 0);
          return DWG_ERR_INVALIDTYPE;
        }
      tokens->index++;
      LOG_TRACE ("records[%d]:\n", j);
      for (int k = 0; k < keys; k++)
        {
          char key[80];
          JSON_TOKENS_CHECK_OVERFLOW_ERR
          json_fixed_key (key, dat, tokens);
          t = &tokens->tokens[tokens->index];
          // clang-format off
          if (strEQc (key, "index"))
            tokens->index++; // ignore
          FIELD_RLL (handle, 0)
          FIELD_RL (schidx, 0)
          FIELD_RL (size, 0)
          else if (strEQc (key, "data"))
            {
              size_t len;
              free (_obj->data); // a repeated key
              _obj->data = json_binary (dat, tokens, key, &len);
              JSON_TOKENS_CHECK_OVERFLOW_ERR
              if (len > 0xffffffffUL)
                len = 0xffffffffUL;
              if (_obj->size != len)
                {
                  if (_obj->size)
                    LOG_WARN ("%s.size %u != data length %" PRIuSIZE, section,
                              _obj->size, len);
                  _obj->size = len & 0xffffffff;
                }
              LOG_TRACE ("data: %" PRIuSIZE " bytes\n", len);
              dlen = _obj->data ? len : 0;
            }
          else
            {
              LOG_ERROR ("Unknown %s.%s ignored", section, key);
              json_advance_unknown (dat, tokens, t->type, 0);
            }
          // clang-format on
        }
      // a size key after the data: never more than the data (CWE-130)
      if (_obj->size > dlen)
        {
          LOG_ERROR ("%s.size %u > data length %" PRIuSIZE, section,
                     _obj->size, dlen);
          _obj->size = (BITCODE_RL)dlen;
        }
      tokens->index--;
    }
  tokens->index++;
  return 0;
}

static int
json_AcDs (Bit_Chain *restrict dat, Dwg_Data *restrict dwg,
           jsmntokens_t *restrict tokens)
{
  const char *section = "AcDs";
  Dwg_AcDs *_obj = &dwg->acds;
  const jsmntok_t *t = &tokens->tokens[tokens->index];
  int error = 0;
  int size;
  BITCODE_RL seglen = 0;
  // num_segidx counts the segidx and segments of one section only
  if (_obj->segidx || _obj->segments || _obj->records)
    {
      LOG_ERROR ("Repeated %s section ignored", section);
      json_advance_unknown (dat, tokens, t->type, 0);
      return DWG_ERR_INVALIDTYPE;
    }
  if (t->type != JSMN_OBJECT)
    {
      LOG_ERROR ("Unexpected %s at %u of %ld tokens, expected %s OBJECT",
                 json_typename (t->type), tokens->index, tokens->num_tokens,
                 section);
      json_advance_unknown (dat, tokens, t->type, 0);
      return DWG_ERR_INVALIDTYPE;
    }
  size = t->size;
  LOG_TRACE ("\n%s pos:%d [%d keys]\n--------------------\n", section,
             tokens->index, size);
  tokens->index++;
  for (int i = 0; i < size; i++)
    {
      char key[80];
      JSON_TOKENS_CHECK_OVERFLOW_ERR
      json_fixed_key (key, dat, tokens);
      t = &tokens->tokens[tokens->index];
      // clang-format off
      if (0) ;
      FIELD_RLx (file_signature, 0)
      FIELD_RLd (file_header_size, 0)
      FIELD_RLd (unknown_1, 0)
      FIELD_RLd (version, 0)
      FIELD_RLd (unknown_2, 0)
      FIELD_RLd (ds_version, 0)
      FIELD_RLd (segidx_offset, 0)
      FIELD_RLd (segidx_unknown, 0)
      FIELD_NUM (num_segidx, 0)
      FIELD_RLd (schidx_segidx, 0)
      FIELD_RLd (datidx_segidx, 0)
      FIELD_RLd (search_segidx, 0)
      FIELD_RLd (prvsav_segidx, 0)
      FIELD_RL (file_size, 0)
          // clang-format on
          else if (strEQc (key, "segidx"))
      {
        if (t->type != JSMN_ARRAY || _obj->segidx) // of OBJECTs, once
          json_advance_unknown (dat, tokens, t->type, 0);
        else if (t->size)
          error |= json_AcDs_SegmentIndex (dat, dwg, tokens, _obj, t->size);
        else
          tokens->index++; // empty array
        // if (error >= DWG_ERR_CRITICAL)
        //   return error;
      }
      else if (strEQc (key, "segments"))
      {
        if (t->type != JSMN_ARRAY || _obj->segments) // of OBJECTs, once
          json_advance_unknown (dat, tokens, t->type, 0);
        else if (t->size)
          {
            seglen = t->size;
            error |= json_AcDs_Segments (dat, dwg, tokens, _obj, t->size);
          }
        else
          tokens->index++; // empty array
        // if (error >= DWG_ERR_CRITICAL)
        //   return error;
      }
      else if (strEQc (key, "records"))
      {
        if (t->type != JSMN_ARRAY || _obj->records) // of OBJECTs, once
          json_advance_unknown (dat, tokens, t->type, 0);
        else if (t->size)
          error |= json_AcDs_Records (dat, dwg, tokens, _obj, t->size);
        else
          tokens->index++; // empty array
      }
      else
      {
        LOG_ERROR ("Unknown %s.%s ignored", section, key);
        json_advance_unknown (dat, tokens, t->type, 0);
      }
    }

  // num_segidx counts both segidx and segments: never exceed the
  // shorter array
  if (seglen && _obj->num_segidx > seglen)
    _obj->num_segidx = seglen;

  LOG_TRACE ("End of %s\n", section);
  tokens->index--;
  return 0;
}

static int
json_Template (Bit_Chain *restrict dat, Dwg_Data *restrict dwg,
               jsmntokens_t *restrict tokens)
{
  const char *section = "Template";
  Dwg_Template *_obj = &dwg->Template;
  const jsmntok_t *t = &tokens->tokens[tokens->index];
  int size;
  if (t->type != JSMN_OBJECT)
    {
      LOG_ERROR ("Unexpected %s OBJECT at %u of %ld tokens, got %s", section,
                 tokens->index, tokens->num_tokens, json_typename (t->type));
      json_advance_unknown (dat, tokens, t->type, 0);
      return DWG_ERR_INVALIDTYPE;
    }
  size = t->size;
  LOG_TRACE ("\n%s pos:%d [%d keys]\n--------------------\n", section,
             tokens->index, size);
  tokens->index++;
  for (int i = 0; i < size; i++)
    {
      char key[80];
      JSON_TOKENS_CHECK_OVERFLOW_ERR
      json_fixed_key (key, dat, tokens);
      t = &tokens->tokens[tokens->index];
      if (strEQc (key, "MEASUREMENT"))
        {
          _obj->MEASUREMENT = (BITCODE_BS)json_long (dat, tokens);
          dwg->header_vars.MEASUREMENT = _obj->MEASUREMENT;
          LOG_TRACE ("%s: %d\n", key, (int)_obj->MEASUREMENT);
        }
      FIELD_T (description, 0)
      else
      {
        LOG_TRACE ("%s\n", key);
        json_advance_unknown (dat, tokens, t->type, 0);
      }
    }

  LOG_TRACE ("End of %s\n", section);
  tokens->index--;
  return 0;
}

static void
json_free_globals (jsmntokens_t *tokens)
{
  if (tokens)
    free (tokens->tokens);
  free (created_by);
}

/* Variable types, and fixed ones stored with a class (LWPOLYLINE, LAYOUT,
   ...) */
static int
json_is_class_object (const Dwg_Object *obj)
{
  if (obj->fixedtype < DWG_TYPE_ACDSRECORD && obj->type < 500)
    return 0;
  return obj->fixedtype < DWG_TYPE_FREED && obj->type != DWG_TYPE_FREED
         && obj->dxfname;
}

/* The class of the object's name (dwg_encode_get_class, which also types
   the object by it), else the class of its type when that class is named
   as the object, as classes.inc takes it (ASSOCDIMDEPENDENCYBODY). */
static Dwg_Class *
json_object_class (Dwg_Data *restrict dwg, Dwg_Object *restrict obj)
{
  Dwg_Class *klass = dwg_encode_get_class (dwg, obj);
  if (klass && klass->dxfname)
    return klass;
  if (obj->type < 500 || !obj->name
      || (BITCODE_BL)(obj->type - 500) >= dwg->num_classes)
    return NULL;
  klass = &dwg->dwg_class[obj->type - 500];
  if (klass->dxfname && strEQ (klass->dxfname, obj->name))
    return klass;
  return NULL;
}

/* The writers read a variable-type object by the struct of its class,
   dwg_class[type - 500], but json_OBJECTS allocated it by the object's
   name, and the CLASSES may come after the OBJECTS, in another order or
   with an entry skipped. Type each object stored with a class by the
   class of its name, as dwg_encode_get_class does for in_dxf, and give
   that class the object's supertype.
 */
static void
json_class_types (Dwg_Data *restrict dwg)
{
  if (dwg->header.from_version < R_13b1 || !dwg->num_classes)
    return;
  for (BITCODE_BL i = 0; i < dwg->num_objects; i++)
    {
      Dwg_Object *obj = &dwg->object[i];
      const BITCODE_BS type = obj->type;
      const int is_entity = obj->supertype == DWG_SUPERTYPE_ENTITY;
      Dwg_Class *klass;

      if (!json_is_class_object (obj))
        continue;
      klass = json_object_class (dwg, obj);
      if (!klass)
        {
          LOG_WARN ("No class %s for %s [%u]", obj->dxfname, obj->name, i);
          continue;
        }
      if (obj->type != type)
        LOG_WARN ("Changed %s.type %u => %u", obj->name, type, obj->type);
      if (dwg_class_is_entity (klass) != is_entity)
        {
          LOG_WARN ("Changed class %s item_class_id to %s for %s",
                    klass->dxfname, is_entity ? "ENTITY" : "OBJECT",
                    obj->name);
          klass->item_class_id = is_entity ? 0x1f2 : 0x1f3;
        }
    }
}

EXPORT int
dwg_read_json (Bit_Chain *restrict dat, Dwg_Data *restrict dwg)
{
  Dwg_Header *obj = &dwg->header;
  jsmn_parser parser;
  jsmntokens_t tokens;
  unsigned int i;
  int error = -1;
  created_by = NULL;

  dwg->opts |= (loglevel | DWG_OPTS_INJSON);
  dat->opts |= (loglevel | DWG_OPTS_INJSON);
  loglevel = dwg->opts & 0xf;
  if (dat->fh && (!dat->chain || !*dat->chain))
    {
      error = dat_read_stream (dat, dat->fh);
      if (error >= DWG_ERR_CRITICAL)
        return error;
      LOG_TRACE ("  json file size: %" PRIuSIZE "\n", dat->size);
    }
  g_dat = dat;

  jsmn_init (&parser);
  // How big will it be? This is the max. memory variant.
  // we could also use less, see jsmn/examples/jsondump.c for small devices.
  tokens.num_tokens
      = jsmn_parse (&parser, (char *)dat->chain, dat->size, NULL, 0);
  if (tokens.num_tokens <= 0)
    {
      const long remaining = (long)(dat->size - parser.pos);
      if (parser.pos > 10 && remaining > 10)
        {
          char err[21];
          memcpy (&err, &dat->chain[parser.pos - 10], 20);
          err[20] = 0;
          LOG_ERROR ("Invalid json. jsmn error at pos: %u (... %s ...)",
                     parser.pos, err);
        }
      else
        {
          LOG_ERROR ("Invalid json. jsmn error at pos: %u (%.*s ...)",
                     parser.pos, (int)remaining, &dat->chain[parser.pos]);
        }
      return DWG_ERR_INVALIDDWG;
    }
  LOG_TRACE ("  num_tokens: %ld\n", tokens.num_tokens);
  tokens.tokens
      = (jsmntok_t *)calloc (tokens.num_tokens + 1024, sizeof (jsmntok_t));
  if (!tokens.tokens)
    return DWG_ERR_OUTOFMEM;

  dwg->object_map = hash_new (tokens.num_tokens / 50);
  if (!dwg->object_map) // we are obviously on a tiny system
    {
      dwg->object_map = hash_new (1024);
      if (!dwg->object_map)
        {
          LOG_ERROR ("Out of memory");
          json_free_globals (&tokens);
          return DWG_ERR_OUTOFMEM;
        }
    }
  dwg->dirty_refs = 1;
  // set the target version earlier (than e.g. in DXF)
  // we cannot write DWG >= R_2004 yet. avoid widestrings for now
  /* if (!dwg->header.version)
    dwg->header.version = dat->version = R_2000;
  */
  dat->version = R_2000;

  jsmn_init (&parser); // reset pos to 0
  error = jsmn_parse (&parser, (char *)dat->chain, dat->size, tokens.tokens,
                      (unsigned int)tokens.num_tokens);
  if (error < 0)
    {
      const long remaining = (long)(dat->size - parser.pos);
      if (parser.pos > 10 && remaining > 10)
        {
          char err[21];
          memcpy (&err, &dat->chain[parser.pos - 10], 20);
          err[20] = 0;
          LOG_ERROR ("Invalid json. jsmn error %d at the %u-th token, pos: %u "
                     "(... %s ...)",
                     error, parser.toknext, parser.pos, err);
        }
      else
        {
          LOG_ERROR ("Invalid json. jsmn error %d at the %u-th token, pos: %u "
                     "(%.*s ...)",
                     error, parser.toknext, parser.pos, (int)remaining,
                     &dat->chain[parser.pos]);
        }
      json_free_globals (&tokens);
      return DWG_ERR_INVALIDDWG;
    }

  if (tokens.tokens[0].type != JSMN_OBJECT)
    {
      fprintf (stderr, "First JSON element is not an object/hash\n");
      json_free_globals (&tokens);
      return DWG_ERR_INVALIDDWG;
    }

  // valid first level tokens:
  // created_by: string
  // section objects: FILEHEADER, HEADER, THUMBNAILIMAGE, R2004_Header,
  //                  SummaryInfo, AppInfo,
  //                  AppInfoHistory, FileDepList, Security, RevHistory,
  //                  ObjFreeSpace, Template,
  //                  AuxHeader, SecondHeader
  // section arrays: CLASSES, OBJECTS, HANDLES
  error = 0;
  for (tokens.index = 1; tokens.index < (unsigned int)tokens.num_tokens;
       tokens.index++)
    {
      char key[80];
      const jsmntok_t *t = &tokens.tokens[tokens.index];
      const int len = t->end - t->start;

      if (t->type == JSMN_UNDEFINED)
        break;
      if (t->type != JSMN_STRING)
        {
          LOG_ERROR ("Unexpected JSON key at %u of %ld tokens, got %s",
                     tokens.index, tokens.num_tokens, json_typename (t->type));
          json_free_globals (&tokens);
          /* On parse errors the caller will typically abort and free the DWG.
             When used from tools/fuzzing, free here to avoid LSan leaks from
             partially built OBJECTS. The caller frees it again (GHSA-p4hw),
             so zero it: the freed pointers must not stay. */
          dwg_free (dwg);
          memset (dwg, 0, sizeof (Dwg_Data));
          return DWG_ERR_INVALIDDWG;
        }
      if (len >= 80)
        {
          LOG_ERROR ("Unknown JSON key at %u of %ld tokens, len %d > 80",
                     tokens.index, tokens.num_tokens, len);
          json_free_globals (&tokens);
          return DWG_ERR_INVALIDDWG;
        }
      memcpy (key, &dat->chain[t->start], len);
      key[len] = '\0';
      tokens.index++;
      if (tokens.index > (unsigned int)tokens.num_tokens)
        {
          LOG_ERROR ("Unexpected end of JSON at %u of %ld tokens %s:%d",
                     tokens.index, tokens.num_tokens, __FILE__, __LINE__);
          json_free_globals (&tokens);
          return DWG_ERR_INVALIDDWG;
        }
      if (strEQc (key, "created_by"))
        error |= json_created_by (dat, dwg, &tokens);
      else if (strEQc (key, "FILEHEADER"))
        error |= json_FILEHEADER (dat, dwg, &tokens);
      else if (strEQc (key, "HEADER"))
        error |= json_HEADER (dat, dwg, &tokens);
      else if (strEQc (key, "CLASSES"))
        error |= json_CLASSES (dat, dwg, &tokens);
      else if (strEQc (key, "OBJECTS"))
        error |= json_OBJECTS (dat, dwg, &tokens);
      else if (strEQc (key, "THUMBNAILIMAGE"))
        error |= json_THUMBNAILIMAGE (dat, dwg, &tokens);
      else if (strEQc (key, "AuxHeader"))
        error |= json_AuxHeader (dat, dwg, &tokens);
      else if (strEQc (key, "SecondHeader"))
        error |= json_SecondHeader (dat, dwg, &tokens);
      else if (strEQc (key, "R2004_Header"))
        error |= json_R2004_Header (dat, dwg, &tokens);
      else if (strEQc (key, "R2007_Header"))
        error |= json_R2007_Header (dat, dwg, &tokens);
      else if (strEQc (key, "SummaryInfo"))
        error |= json_SummaryInfo (dat, dwg, &tokens);
      else if (strEQc (key, "VBAProject"))
        error |= json_VBAProject (dat, dwg, &tokens);
      else if (strEQc (key, "AppInfo"))
        error |= json_AppInfo (dat, dwg, &tokens);
      else if (strEQc (key, "AppInfoHistory"))
        error |= json_AppInfoHistory (dat, dwg, &tokens);
      else if (strEQc (key, "FileDepList"))
        error |= json_FileDepList (dat, dwg, &tokens);
      else if (strEQc (key, "Security"))
        error |= json_Security (dat, dwg, &tokens);
      else if (strEQc (key, "RevHistory"))
        error |= json_RevHistory (dat, dwg, &tokens);
      else if (strEQc (key, "ObjFreeSpace"))
        error |= json_ObjFreeSpace (dat, dwg, &tokens);
      else if (strEQc (key, "AcDs"))
        error |= json_AcDs (dat, dwg, &tokens);
      else if (strEQc (key, "Template"))
        error |= json_Template (dat, dwg, &tokens);
      /* Only in json early versions <0.11 */
      else if (strEQc (key, "HANDLES"))
        error |= json_HANDLES (dat, dwg, &tokens);
      else
        {
          LOG_ERROR ("Unexpected JSON key %s at %u of %ld tokens. %s:%d", key,
                     tokens.index, tokens.num_tokens, __FUNCTION__, __LINE__);
          LOG_TRACE ("\n");
          json_free_globals (&tokens);
          json_class_types (dwg);
          return error | DWG_ERR_INVALIDTYPE;
        }
      if (error >= DWG_ERR_CRITICAL)
        {
          LOG_TRACE ("\n");
          json_free_globals (&tokens);
          return error;
        }
    }

  LOG_TRACE ("\n");
  json_class_types (dwg);
  if (dat->version <= R_2000 && dwg->header.from_version > R_2000)
    dwg_fixup_BLOCKS_entities (dwg);

  json_free_globals (&tokens);
  created_by = NULL;
  return error;
}

/* Generic subclass dispatcher. Not yet used */
#if 0
/* Dispatch to the impl on the type dynamically */
int dwg_injson_subent (Bit_Chain *dat, Bit_Chain *hdl_dat, Bit_Chain *str_dat,
                      Dwg_Object *restrict obj)
{

#  undef DWG_ENTITY
#  undef DWG_OBJECT
#  define DISPATCH_TYPE(ENT, TOKEN)                                           \
  case DWG_TYPE_##TOKEN:                                                      \
    return dwg_injson_##TOKEN##_impl (dat, hdl_dat, str_dat,                  \
                                      obj->tio.ENT->tio.TOKEN);
#  define DWG_ENTITY(name) DISPATCH_TYPE (entity, name)
#  define DWG_OBJECT(name) DISPATCH_TYPE (object, name)

  switch (obj->fixedtype)
    {
    // clang-format off
    #include "objects.inc"
    // clang-format on
    case DWG_TYPE_FREED: break;
    case DWG_TYPE_UNUSED:
    case DWG_TYPE_ACDSRECORD:
    case DWG_TYPE_ACDSSCHEMA:
    case DWG_TYPE_NPOCOLLECTION:
    case DWG_TYPE_POINTCLOUD:
    case DWG_TYPE_RAPIDRTRENDERENVIRONMENT:
    case DWG_TYPE_XREFPANELOBJECT:
    default: LOG_ERROR ("Unhandled subent %s, fixedtype %d in objects.inc",
                        dwg_type_name (obj->fixedtype), (int)obj->fixedtype);
    }

#  undef DWG_ENTITY
#  undef DWG_OBJECT

  return DWG_ERR_UNHANDLEDCLASS;
}
#endif

#undef IS_ENCODER
#undef IS_JSON
