#define BITS_TEST_C
#include "config.h"
#include "bits.h"
#include "common.h"
#include "codepages.h"
#include "decode_r11.h"
#include "reedsolomon.h"
#include <string.h>
#include <stdlib.h>
#include "tests_common.h"
#include <assert.h>

static void
bit_advance_position_tests (void)
{
  Bit_Chain bitchain = strtobt ("10101010");
  if (bitchain.bit == 0 && bitchain.byte == 0)
    ok ("bit_advance_position");
  else
    fail ("bit_advance_position");
  bitfree (&bitchain);
}

static void
bit_read_B_tests (void)
{
  Bit_Chain bitchain = strtobt ("101010");
  unsigned char result = bit_read_B (&bitchain);
  if (result == 0x01)
    pass ();
  else
    fail ("bit_read_B %c", result);
  bitfree (&bitchain);
}

static void
bit_write_B_tests (void)
{
  Bit_Chain bitchain = strtobt ("0000000");
  bit_write_B (&bitchain, 1);

  if (bitchain.chain[0] == 0x80)
    pass ();
  else
    fail ("bit_write_B");
  bitfree (&bitchain);
}

static void
bit_read_BB_tests (void)
{
  Bit_Chain bitchain = strtobt ("10101010");
  unsigned char result = bit_read_BB (&bitchain);
  if (result == 2)
    pass ();
  else
    fail ("bit_read_BB %d", result);
  bitfree (&bitchain);
}

static void
bit_write_BB_tests (void)
{
  Bit_Chain bitchain = strtobt ("01000000");
  bit_advance_position (&bitchain, 2);
  bit_write_BB (&bitchain, 0x2);

  if (bitchain.chain[0] == 0x60)
    pass ();
  else
    fail ("bit_write_BB %d", bitchain.chain[0]);
  bitfree (&bitchain);
}

#if 0
static void
bit_read_3B_tests (void)
{
  Bit_Chain bitchain = strtobt ("100111");
  unsigned char result = bit_read_3B (&bitchain);
  if (result == 2)
    pass ();
  else
    fail ("bit_read_3B %d", result);
  result = bit_read_3B (&bitchain);
  if (result == 0)
    pass ();
  else
    fail ("bit_read_3B %d", result);
  result = bit_read_3B (&bitchain);
  if (result == 7)
    pass ();
  else
    fail ("bit_read_3B %d", result);
  bitfree (&bitchain);
}

static void
bit_write_3B_tests (void)
{
  Bit_Chain bitchain = strtobt ("01000000");
  bit_advance_position (&bitchain, 2);
  bit_write_3B (&bitchain, 0x2);

  if (bitchain.chain[0] == 80)
    pass ();
  else
    fail ("bit_write_3B %d", bitchain.chain[0]);
  bitfree (&bitchain);
}
#endif

/* This function calls tests for bit_write_4BITS_tests()
   Used in VIEW view_mode, type 71
 */
static void
bit_write_4BITS_tests (void)
{
  Bit_Chain bitchain = strtobt ("00000000");
  bit_write_4BITS (&bitchain, 0x0F);
  // printf ("%x\n", bitchain.chain[0]);

  if (bitchain.chain[0] == 0xF0)
    pass ();
  else
    fail ("bit_write_4BITS %x", bitchain.chain[0]);
  bitfree (&bitchain);
}

static void
bit_read_4BITS_tests (void)
{
  Bit_Chain bitchain = strtobt ("11111111");
  unsigned char result = bit_read_4BITS (&bitchain);
  if (result == 0xF)
    pass ();
  else
    fail ("bit_read_4BITS 0x%X != 0xF dat:%x", (unsigned)result,
          bitchain.chain[0]);
  bitfree (&bitchain);

  // FIXME chibicc
#define test_4bits(s, x)                                                      \
  bitchain = strtobt (s);                                                     \
  result = bit_read_4BITS (&bitchain);                                        \
  if (result == x)                                                            \
    pass ();                                                                  \
  else                                                                        \
    fail ("bit_read_4BITS 0x%X != 0x%X dat:%x", (unsigned)result, x,          \
          bitchain.chain[0]);                                                 \
  bitfree (&bitchain)

  test_4bits ("0000", 0x0);
#ifdef __chibicc__
  printf ("chibicc bugs:\n");
#endif
  test_4bits ("0001", 0x1);
  test_4bits ("0010", 0x2);
  test_4bits ("0011", 0x3);
  test_4bits ("0100", 0x4);
  test_4bits ("0101", 0x5);
  test_4bits ("0111", 0x7);
  test_4bits ("1000", 0x8);
  test_4bits ("1001", 0x9);
  test_4bits ("1010", 0xA);
  test_4bits ("1011", 0xB);
  test_4bits ("1100", 0xC);
  test_4bits ("1101", 0xD);
  test_4bits ("1110", 0xE);
  test_4bits ("1111", 0xF);
}

static void
bit_BLL_tests (void)
{
  /* 3: 001 => 1, 00000011 */
  Bit_Chain bitchain = strtobt ("00100000011");
  BITCODE_BLL result = bit_read_BLL (&bitchain);
  if (result == 3)
    pass ();
  else
    fail ("bit_read_BLL 3 => " FORMAT_BLL, result);
  bit_set_position (&bitchain, 0);

  bit_write_BLL (&bitchain, 0xF); // => 00100001 11100000
  if (bitchain.chain[0] == 0x21 && bitchain.chain[1] == 0xe0)
    pass ();
  else
    fail ("bit_write_BLL 0xF => %02X %02X", bitchain.chain[0],
          bitchain.chain[1]);
  bit_set_position (&bitchain, 0);

  bit_write_BLL (&bitchain, 0x6C4E);
  // 0b010 + 0b110110001001110. p/x 0b010 rev(00110100 01001110) => 0x49 0xcd
  // 0x80
  if (bitchain.chain[0] == 0x49 && bitchain.chain[1] == 0xcd
      && bitchain.chain[2] == 0x80)
    pass ();
  else
    fail ("bit_write_BLL 0x6C4E => %02X %02X %02X", bitchain.chain[0],
          bitchain.chain[1], bitchain.chain[2]);
  bit_set_position (&bitchain, 0);

  bit_write_BLL (&bitchain, 0x100000);
  // 0b011 1000000000000000000000
  if (bitchain.chain[0] == 0x60 && bitchain.chain[1] == 0x00
      && bitchain.chain[2] == 0x02)
    pass ();
  else
    fail ("bit_write_BLL 0x100000 => %02X %02X %02X", bitchain.chain[0],
          bitchain.chain[1], bitchain.chain[2]);
  bit_set_position (&bitchain, 0);

  for (int j = 0; j < 5; j++)
    {
      for (int len = 0; len <= 7; len++)
        {
          // generate random number with len bytes
          BITCODE_BLL r = 0;
          for (int i = 0; i < len; i++)
            {
              r <<= 8;
              r |= (uint8_t)(rand () & 0xFF);
            }

          // 0xc669 => 010 + 0xc669
          bit_write_BLL (&bitchain, r);
          bit_set_position (&bitchain, 0);
          result = bit_read_BLL (&bitchain);
          if (result == r)
            pass ();
          else
            fail ("bit_read_BLL len=%d " FORMAT_RLL " => " FORMAT_RLL, len, r,
                  result);
          bit_set_position (&bitchain, 0);
        }
    }
  bitfree (&bitchain);
}

static void
bit_read_RC_tests (void)
{
  Bit_Chain bitchain = strtobt ("11111111");
  unsigned char result = bit_read_RC (&bitchain);
  if (result == 0xFF)
    pass ();
  else
    fail ("bit_read_RC");
  bitfree (&bitchain);
}

static void
bit_write_RC_tests (void)
{
  Bit_Chain bitchain = strtobt ("00000000");
  bit_write_RC (&bitchain, 0xFF);
  if (bitchain.chain[0] == 0xFF)
    pass ();
  else
    fail ("bit_write_RC");
  bitfree (&bitchain);
}

static void
bit_RS_tests (void)
{
  Bit_Chain bitchain = strtobt ("11111111"
                                "00000001");
  BITCODE_RS result = bit_read_RS (&bitchain);

  if (result == 511)
    pass ();
  else
    fail ("bit_write_RS");
  bitfree (&bitchain);

  bitchain = strtobt ("1111111111111111");
  bit_write_RS (&bitchain, 511);

  if (bitchain.byte == 2 && bitchain.chain[0] == 255 && bitchain.chain[1] == 1)
    pass ();
  else
    fail ("bit_write_RS %x %x", bitchain.chain[0], bitchain.chain[1]);

  bit_set_position (&bitchain, 0);
  result = bit_read_RS (&bitchain);
  if (result == 511)
    pass ();
  else
    fail ("bit_read_RS %u", result);
  bitfree (&bitchain);
}

static void
bit_RS_BE_tests (void)
{
  Bit_Chain bitchain = strtobt ("00000001"
                                "11111111");
  BITCODE_RS result = bit_read_RS_BE (&bitchain);

  if (result == 511)
    pass ();
  else
    fail ("bit_read_RS_BE %u", result);
  bitfree (&bitchain);

  bitchain = strtobt ("1111111111111111");
  bit_write_RS_BE (&bitchain, 511);
  if (bitchain.byte == 2 && bitchain.chain[0] == 1 && bitchain.chain[1] == 255)
    pass ();
  else
    fail ("bit_write_RS_LE %x %x", bitchain.chain[0], bitchain.chain[1]);

  bit_set_position (&bitchain, 0);
  result = bit_read_RS_BE (&bitchain);
  if (result == 511)
    pass ();
  else
    fail ("bit_write_RS_BE %u", result);
  bitfree (&bitchain);
}

static void
bit_BS_tests (void)
{
  Bit_Chain bitchain;
  // special cases >256, 0, 256, 1-255
  const BITCODE_BS values[] = { 1024, 0, 256, 2, 1 };
  const size_t sizes[] = { 2 + 16, 2, 2, 2 + 8, 2 + 8 };
  BITCODE_BS bs;

  assert (ARRAY_SIZE (values) == ARRAY_SIZE (sizes));
  bitprepare (&bitchain, 6);
  for (int i = 0; i <= 1; i++)
    {
      for (int j = 0; j < ARRAY_SIZE (values); j++)
        {
          size_t pos;
          bs = values[j];
          bit_set_position (&bitchain, i);
          bit_write_BS (&bitchain, bs); // 00 + RS
          pos = bit_position (&bitchain);
          if (pos == sizes[j] + i)
            pass ();
          else
            {
              bit_set_position (&bitchain, i);
              bit_print (&bitchain, 3);
              fail ("bit_write_BS (%u) @%" PRIuSIZE ".%u", (unsigned)bs,
                    bitchain.byte, bitchain.bit);
            }

          bit_set_position (&bitchain, i);
          if ((bs = bit_read_BS (&bitchain)) == values[j])
            pass ();
          else
            {
              bit_set_position (&bitchain, i);
              bit_print (&bitchain, 4);
              fail ("bit_read_BS %d", bs);
            }
        }
    }
  bitfree (&bitchain);
}

static void
bit_BOT_tests (void)
{
  const BITCODE_BS values[]
      = { 0, 255, 256, 495, 496, 751, 752, 32767, 32768, 65535 };
  Bit_Chain dat;
  unsigned i;

  bitprepare (&dat, 8);
  for (i = 0; i < ARRAY_SIZE (values); i++)
    {
      bit_set_position (&dat, 1);
      bit_write_BOT (&dat, values[i]);
      bit_set_position (&dat, 1);
      if (bit_read_BOT (&dat) != values[i])
        fail ("BOT roundtrip for %u", (unsigned)values[i]);
      else
        pass ();
    }
  bitfree (&dat);
}

static void
bit_RL_tests (void)
{ /* 7f         f7         bf        7d */
  Bit_Chain bitchain = strtobt ("01111111"
                                "11110111"
                                "10111111"
                                "01111101");
  BITCODE_RL result = bit_read_RL (&bitchain);
  if (result == (BITCODE_RL)0x7DBFF77F)
    pass ();
  else
    fail ("bit_read_RL 0x%x", (unsigned)result);

  bit_set_position (&bitchain, 0);
  bit_write_RL (&bitchain, 0x8000ffff);
  if (bitchain.chain[0] == 0xff && bitchain.chain[1] == 0xff
      && bitchain.chain[2] == 0 && bitchain.chain[3] == 0x80)
    pass ();
  else
    fail ("bit_write_RL %x %x %x %x", bitchain.chain[0], bitchain.chain[1],
          bitchain.chain[2], bitchain.chain[3]);

  bit_set_position (&bitchain, 0);
  result = bit_read_RL (&bitchain);
  if (result == UINT64_C (0x8000ffff))
    pass ();
  else
    fail ("bit_read_RL 0x%08" PRIX32, result);

  bitfree (&bitchain);
}

#if 0
// MEASUREMENT section
static void
bit_RL_LE_tests (void)
{                               /* bf 7d 7f f7 */
  Bit_Chain bitchain = strtobt ("10111111" "01111101" "01111111" "11110111");
  BITCODE_RL result = bit_read_RL_LE (&bitchain);
  if (result == (BITCODE_RL)0x7DBFF77F)
    pass ();
  else
    fail ("bit_read_RL_LE 0x%x", (unsigned)result);

  bit_set_position (&bitchain, 0);
  bit_write_RL_LE (&bitchain, 0x8000ffff);
  if (bitchain.chain[3] == 255 && bitchain.chain[2] == 255
      && bitchain.chain[0] == 0 && bitchain.chain[1] == 128)
    pass ();
  else
    fail ("bit_write_RL_LE %u %u %u %u", bitchain.chain[0], bitchain.chain[1],
          bitchain.chain[2], bitchain.chain[3]);
  bitfree (&bitchain);
}
#endif

static void
bit_BL_tests (void)
{
  Bit_Chain bitchain;
  // special cases >255, 0, 1-255
  const BITCODE_BL values[] = { 1024, 0, 2, 1 };
  const size_t sizes[] = { 2 + 32, 2, 2 + 8, 2 + 8 };
  BITCODE_BL bl;

  assert (ARRAY_SIZE (values) == ARRAY_SIZE (sizes));
  bitprepare (&bitchain, 6);
  for (int i = 0; i <= 1; i++)
    {
      for (int j = 0; j < ARRAY_SIZE (values); j++)
        {
          size_t pos;
          bl = values[j];
          bit_set_position (&bitchain, i);
          bit_write_BL (&bitchain, bl);
          pos = bit_position (&bitchain);
          if (pos == sizes[j] + i)
            pass ();
          else
            {
              bit_set_position (&bitchain, i);
              bit_print (&bitchain, 5);
              fail ("bit_write_BL (%u) @%" PRIuSIZE ".%u", (unsigned)bl,
                    bitchain.byte, bitchain.bit);
            }

          bit_set_position (&bitchain, i);
          if ((bl = bit_read_BL (&bitchain)) == values[j])
            pass ();
          else
            {
              bit_set_position (&bitchain, i);
              bit_print (&bitchain, 5);
              fail ("bit_read_BL %d", bl);
            }
        }
    }
  bitfree (&bitchain);
}

// separate branches for bit=0 and bit=1
static void
bit_RD_tests (void)
{
  Bit_Chain bitchain;
  const double values[] = { 0.0, 1.0, 25.21241 };
  double result;
  union
  {
    double d;
    uint64_t u;
  } u;

  bitprepare (&bitchain, 9);
  for (int i = 0; i <= 1; i++)
    {
      for (int j = 0; j < 3; j++)
        {
          size_t p1, p2;
          u.d = values[j];
          bit_set_position (&bitchain, i);
          bit_write_RD (&bitchain, u.d);
          if ((size_t)i + 64L == bit_position (&bitchain))
            pass ();
          else
            fail ("bit_write_RD bit=%d @%" PRIuSIZE ".%u", i, bitchain.byte,
                  bitchain.bit);
          bit_set_position (&bitchain, i);
          result = bit_read_RD (&bitchain);
          if (result == u.d)
            pass (); // ok ("bit_read_RD bit=%d %g", i, result);
          else
            fail ("bit_read_RD bit=%d %g != %g", i, result, u.d);
        }
    }
  bitfree (&bitchain);
}

// separate branches for bit=0 and bit=1
static void
bit_BD_tests (void)
{
  Bit_Chain bitchain;
  const double values[] = { 0.0, 1.0, 25.21241 };
  double result;
  union
  {
    double d;
    uint64_t u;
  } u;

  bitprepare (&bitchain, 9);
  for (int i = 0; i <= 1; i++)
    {
      for (int j = 0; j < 3; j++)
        {
          u.d = values[j];
          bit_set_position (&bitchain, i);
          bit_write_BD (&bitchain, u.d);
          if (j < 2 || (size_t)i + 66L == bit_position (&bitchain))
            pass ();
          else
            fail ("bit_write_RD bit=%d @%" PRIuSIZE ".%u", i, bitchain.byte,
                  bitchain.bit);
          bit_set_position (&bitchain, i);
          result = bit_read_BD (&bitchain);
          if (result == u.d)
            pass (); // ok ("bit_read_BD bit=%d %g", i, result);
          else
            fail ("bit_read_BD bit=%d %g != %g", i, result, u.d);
        }
    }
  bitfree (&bitchain);

  bitchain = strtobt ("10");
  result = bit_read_BD (&bitchain);
  if (result == 0.0)
    pass (); // ok ("bit_read_BD (0.0)");
  else
    fail ("bit_read_BD %f (0.0)", result);
  bitfree (&bitchain);

  bitchain = strtobt ("01");
  result = bit_read_BD (&bitchain);
  if (result == 1.0)
    pass (); // ok ("bit_read_BD (1.0)");
  else
    fail ("bit_read_BD %f (1.0)", result);

  bit_set_position (&bitchain, 0);
  bit_write_BB (&bitchain, 0);
  bit_write_RD (&bitchain, 1.2345);
#ifdef WORDS_BIGENDIAN
  bit_set_position (&bitchain, 0);
  bit_print (&bitchain, 9);
#endif
  bit_set_position (&bitchain, 0);
  result = bit_read_BD (&bitchain);
  if (result == 1.2345)
    pass (); // ok ("bit_read_BD (1.2345)");
  else
    {
      fail ("bit_read_BD %f (1.2345)", result);
      bit_set_position (&bitchain, 0);
      bit_print (&bitchain, 9);
    }

  bit_set_position (&bitchain, 0);
  bit_write_BD (&bitchain, 0.0);
  if (bitchain.byte == 0 && bitchain.bit == 2)
    pass (); // ok ("bit_write_BD (0.0)");
  else
    fail ("bit_write_BD (0.0)");

  bit_set_position (&bitchain, 0);
  bit_write_BD (&bitchain, 1.0);
  if (bitchain.byte == 0 && bitchain.bit == 2)
    pass (); // ok ("bit_write_BD (1.0)");
  else
    fail ("bit_write_BD (1.0)");

  bit_set_position (&bitchain, 0);
  bit_write_BD (&bitchain, 1.2345);
  if (bitchain.byte == 8 && bitchain.bit == 2)
    pass (); // ok ("bit_write_BD (1.2345)");
  else
    fail ("bit_write_BD (1.2345)");
#ifdef WORDS_BIGENDIAN
  bit_set_position (&bitchain, 0);
  bit_print (&bitchain, 9);
#endif

  bitfree (&bitchain);
}

static void
bit_RLL_tests (void)
{
  Bit_Chain bitchain = strtobt ("01111111"
                                "11110111"
                                "10111111"
                                "01111101"
                                "00000000"
                                "00000000"
                                "00000000"
                                "00000001");
  BITCODE_RLL result = bit_read_RLL (&bitchain);
  if (result == UINT64_C (0x010000007DBFF77F))
    pass ();
  else
    fail ("bit_read_RLL 0x%016" PRIX64, result);

  bit_set_position (&bitchain, 0);
  bit_write_RLL (&bitchain, UINT64_C (0x8000ffff00000001));
  if (memcmp (bitchain.chain, "\x01\x00\x00\x00\xff\xff\x00\x80", 8) == 0)
    pass ();
  else
    fail ("bit_write_RLL %x %x %x %x %x %x %x %x", bitchain.chain[0],
          bitchain.chain[1], bitchain.chain[2], bitchain.chain[3],
          bitchain.chain[4], bitchain.chain[5], bitchain.chain[6],
          bitchain.chain[7]);

  bit_set_position (&bitchain, 0);
  result = bit_read_RLL (&bitchain);
  if (result == UINT64_C (0x8000ffff00000001))
    pass ();
  else
    fail ("bit_read_RLL 0x%016" PRIX64, result);
  bitfree (&bitchain);
  // ----------------------------------------------------------------
  bitchain = strtobt ("0"
                      "01111111"
                      "11110111"
                      "10111111"
                      "01111101"
                      "00000000"
                      "00000000"
                      "00000000"
                      "00000001");
  bit_set_position (&bitchain, 1);
  result = bit_read_RLL (&bitchain);
  if (result == UINT64_C (0x010000007DBFF77F))
    pass ();
  else
    fail ("bit_read_RLL bit=1 0x%016" PRIX64, result);

  bit_set_position (&bitchain, 1);
  bit_write_RLL (&bitchain, UINT64_C (0x8000ffff00000001));
  if (memcmp (bitchain.chain, "\x00\x80\x00\x00\x7f\xff\x80\x40", 8) == 0)
    pass ();
  else
    fail ("bit_write_RLL bit=1 %x %x %x %x %x %x %x %x", bitchain.chain[0],
          bitchain.chain[1], bitchain.chain[2], bitchain.chain[3],
          bitchain.chain[4], bitchain.chain[5], bitchain.chain[6],
          bitchain.chain[7]);

  bit_set_position (&bitchain, 1);
  result = bit_read_RLL (&bitchain);
  if (result == UINT64_C (0x8000ffff00000001))
    pass ();
  else
    fail ("bit_read_RLL bit=1 0x%016" PRIX64, result);
  bitfree (&bitchain);
}

static void
bit_RLL_BE_tests (void)
{ /*                             0x7f 0xf7 0xbf 0x7d 0x00 0x00 0x00 0x01 */
  Bit_Chain bitchain = strtobt ("01111111"
                                "11110111"
                                "10111111"
                                "01111101"
                                "00000000"
                                "00000000"
                                "00000000"
                                "00000001");
  BITCODE_RLL result = bit_read_RLL_BE (&bitchain);
  if (result == UINT64_C (0x7FF7BF7D00000001))
    pass ();
  else
    fail ("bit_read_RLL_BE 0x%016" PRIX64, result);

  bit_set_position (&bitchain, 0);
  bit_write_RLL_BE (&bitchain, UINT64_C (0x8000ffff00000001));
  if (memcmp (bitchain.chain, "\x80\x00\xff\xff\x00\x00\x00\x01", 8) == 0)
    pass ();
  else
    fail ("bit_write_RLL_BE %x %x %x %x %x %x %x %x", bitchain.chain[0],
          bitchain.chain[1], bitchain.chain[2], bitchain.chain[3],
          bitchain.chain[4], bitchain.chain[5], bitchain.chain[6],
          bitchain.chain[7]);

  bit_set_position (&bitchain, 0);
  result = bit_read_RLL_BE (&bitchain);
  if (result == UINT64_C (0x8000ffff00000001))
    pass ();
  else
    fail ("bit_read_RLL_BE 0x%016" PRIX64, result);
  bitfree (&bitchain);

  // ----------------------------------------------------------------
  bitchain = strtobt ("0"
                      "01111111"
                      "11110111"
                      "10111111"
                      "01111101"
                      "00000000"
                      "00000000"
                      "00000000"
                      "00000001");
  bit_set_position (&bitchain, 1);
  result = bit_read_RLL_BE (&bitchain);
  if (result == UINT64_C (0x7FF7BF7D00000001))
    pass ();
  else
    fail ("bit_read_RLL_BE bit=1 0x%016" PRIX64, result);

  bit_set_position (&bitchain, 1);
  bit_write_RLL_BE (&bitchain, UINT64_C (0x8000ffff00000001));
  if (memcmp (bitchain.chain, "\x40\x00\x7F\xFF\x80\x00\x00\x00", 8) == 0)
    pass ();
  else
    fail ("bit_write_RLL_BE bit=1 %x %x %x %x %x %x %x %x", bitchain.chain[0],
          bitchain.chain[1], bitchain.chain[2], bitchain.chain[3],
          bitchain.chain[4], bitchain.chain[5], bitchain.chain[6],
          bitchain.chain[7]);

  bit_set_position (&bitchain, 1);
  result = bit_read_RLL_BE (&bitchain);
  if (result == UINT64_C (0x8000ffff00000001))
    pass ();
  else
    fail ("bit_read_RLL_BE bit=1 0x%016" PRIX64, result);
  bitfree (&bitchain);
}

static void
bit_read_H_tests (void)
{
  // #if defined(__MINGW64_VERSION_MAJOR) && defined(__GNUC__) && __GNUC__ >= 9
  //   return;
  // #endif
  Bit_Chain bitchain;
  Dwg_Handle result;
  int ret;

#define test_H_r_case(s, dwg_ver, r, c, si, v)                                \
  bitchain = strtobt (s);                                                     \
  bitchain.version = dwg_ver;                                                 \
  ret = bit_read_H (&bitchain, &result);                                      \
  if (ret == r && result.code == c && result.size == si && result.value == v) \
    pass ();                                                                  \
  else                                                                        \
    {                                                                         \
      fail ("bit_read_H: %s (result " FORMAT_H ")", s, ARGS_H (result)); /*bit_print (&bitchain, sizeof (Dwg_Handle)); */                        \
    }                                                                         \
  bitfree (&bitchain)

  //              code   size   value
  test_H_r_case ("0100"
                 "0001"
                 "00000101",
                 R_14, 0, 4, 1, 5);
  test_H_r_case ("1100"
                 "0001"
                 "00001011",
                 R_14, 0, 12, 1, 11);
  test_H_r_case ("0100"
                 "0001"
                 "00001100",
                 R_14, 0, 4, 1, 12);
  test_H_r_case ("0011"
                 "0000",
                 R_14, 0, 3, 0, 0);
  test_H_r_case ("0101"
                 "0000",
                 R_14, 0, 5, 0, 0);
  test_H_r_case ("0010"
                 "0001"
                 "00011000",
                 R_14, 0, 2, 1, 24);
  test_H_r_case ("0000"
                 "0001"
                 "00000001",
                 R_14, 0, 0, 1, 1);
  test_H_r_case ("0010"
                 "0010"
                 "00000010"
                 "00001010",
                 R_14, 0, 2, 2, 522);
  test_H_r_case ("0101"
                 "0001"
                 "01011110",
                 R_14, 0, 5, 1, 94);
  test_H_r_case ("0010"
                 "0001"
                 "01100100",
                 R_14, 0, 2, 1, 100);
  // preR13
  //              size       value
  test_H_r_case ("00000001"
                 "00000010",
                 R_11, 0, 0, 1, 2);
  test_H_r_case ("00000010"
                 "00000010"
                 "00001010",
                 R_11, 0, 0, 2, 522);
}

static void
bit_write_H_tests (void)
{
  Bit_Chain bitchain;
  size_t byte;
  Dwg_Handle handle;

#define test_H_w_case(c, si, v, dwg_ver)                                      \
  handle.code = c;                                                            \
  handle.size = si;                                                           \
  handle.value = v;                                                           \
  byte = 1 + handle.size;                                                     \
  bitprepare (&bitchain, sizeof (Dwg_Handle));                                \
  bitchain.version = dwg_ver;                                                 \
  bit_write_H (&bitchain, &handle);                                           \
  if (bitchain.byte == byte && bitchain.bit == 0)                             \
    pass ();                                                                  \
  else                                                                        \
    {                                                                         \
      bit_print (&bitchain, sizeof (Dwg_Handle));                             \
      fail ("bit_write_H (" FORMAT_H ") @%" PRIuSIZE ".%u", ARGS_H (handle),  \
            bitchain.byte, bitchain.bit);                                     \
    }                                                                         \
  bitfree (&bitchain)

  test_H_w_case (4, 1, 5, R_14);
  test_H_w_case (12, 1, 11, R_14);
  test_H_w_case (4, 1, 12, R_14);
  test_H_w_case (3, 0, 0, R_14);
  test_H_w_case (5, 0, 0, R_14);
  test_H_w_case (2, 1, 24, R_14);
  test_H_w_case (0, 1, 1, R_14);
  test_H_w_case (2, 2, 522, R_14);
  test_H_w_case (5, 1, 94, R_14);
  test_H_w_case (2, 1, 100, R_14);
  // preR13
  test_H_w_case (0, 1, 2, R_11);
  test_H_w_case (0, 2, 522, R_11);
}

static void
bit_UMC_bug_tests (void)
{
  BITCODE_UMC umc;
  BITCODE_MC mc;
  Bit_Chain bitchain;
  bitprepare (&bitchain, 6);

  bit_write_TF (&bitchain, (BITCODE_TF) "\x01\xc6\x00", 3);
  bitchain.byte = 0;
  if ((umc = bit_read_UMC (&bitchain)) == 1UL)
    {
      ok ("bit_read_UMC 1");
      if ((mc = bit_read_MC (&bitchain)) == 70)
        ok ("bit_read_MC 70");
      else
        {
          fail ("bit_read_MC " FORMAT_MC " != 70", mc);
          bitchain.byte = 0;
          bit_print (&bitchain, 3);
        }
    }
  else
    {
      fail ("bit_read_UMC " FORMAT_UMC " != 1", umc);
      bitchain.byte = 0;
      bit_print (&bitchain, 6);
    }

  bitchain.byte = 0;
  // UMC bug GH #662 (also #386, #126)
  bit_write_TF (&bitchain, (BITCODE_TF) "\xd2\xec\xa9\xf2\x92\xa2\x01", 7);
  bitchain.byte = 0;
  if ((umc = bit_read_UMC (&bitchain)) == 5571349214802UL) // 0x5112E4A7652
    {
      ok ("bit_read_UMC 0x5112E4A7652");
    }
  else
    {
      fail ("bit_read_UMC " FORMAT_UMC " != 0x5112E4A7652", umc);
      bitchain.byte = 0;
      bit_print (&bitchain, 6);
    }

  bitfree (&bitchain);
}

// A TF length which wraps dat->byte + length must write nothing.
static void
bit_TF_wrap_tests (void)
{
  Bit_Chain bitchain;
  bitprepare (&bitchain, 16);
  bitchain.byte = 8;
  bit_write_TF (&bitchain, (BITCODE_TF) "abc", SIZE_MAX - 4);
  if (bitchain.byte == 8 && bitchain.bit == 0)
    ok ("bit_write_TF wrapping length");
  else
    fail ("bit_write_TF wrapping length: byte %" PRIuSIZE, bitchain.byte);
  bit_write_TFv (&bitchain, (BITCODE_TF) "abc", SIZE_MAX - 4);
  if (bitchain.byte == 8 && bitchain.bit == 0)
    ok ("bit_write_TFv wrapping length");
  else
    fail ("bit_write_TFv wrapping length: byte %" PRIuSIZE, bitchain.byte);
  bitfree (&bitchain);
}

// A DBCOLOR flag without a color handle writes a NULL handle.
static void
bit_ENC_null_handle_tests (void)
{
  Bit_Chain dat, hdl_dat, str_dat;
  Dwg_Color color;
  memset (&color, 0, sizeof (color));
  color.index = 7;
  color.flag = 0x40;
  bitprepare (&dat, 16);
  bitprepare (&hdl_dat, 16);
  bitprepare (&str_dat, 16);
  dat.version = hdl_dat.version = str_dat.version = R_2004;
  bit_write_ENC (&dat, &hdl_dat, &str_dat, &color);
  if (hdl_dat.byte == 1 && hdl_dat.bit == 0 && hdl_dat.chain[0] == 0)
    ok ("bit_write_ENC NULL color handle");
  else
    fail ("bit_write_ENC NULL color handle: hdl byte %" PRIuSIZE,
          hdl_dat.byte);
  bitfree (&dat);
  bitfree (&hdl_dat);
  bitfree (&str_dat);
}

static void
bit_utf8_to_TV_tests (void)
{
  char dest[128];
  char *p;
  const char *src1 = "TestË\\\"END"; // \xc3\x8b
  const char *src2 =
#ifndef _MSC_VER
      "Test\u0234\"END"; // Latin Small Letter L with Curl, not in any codepage
#else
      "Test\xc8\xb4\"END";
#endif

  p = bit_utf8_to_TV (dest, (const unsigned char *)src1, sizeof (dest),
                      strlen (src1), 0, CP_ISO_8859_1);
  // Ë can really be represented in ISO_8859_1,
  // so no conversion to \U+XXXX needed. just convert from utf-8 to latin-1
  if (strEQc (p, "Test\xcb\\\"END"))
    pass ();
  else
    fail ("bit_utf8_to_TV %s as ISO_8859_1", p);
  // cquoted
  p = bit_utf8_to_TV (dest, (const unsigned char *)src1, sizeof (dest),
                      strlen (src1), 1, CP_ISO_8859_1);
  if (strEQc (p, "Test\xcb\"END"))
    pass ();
  else
    fail ("bit_utf8_to_TV %s cquoted", p);

  p = bit_utf8_to_TV (dest, (const unsigned char *)src1, sizeof (dest),
                      strlen (src1), 0, CP_ISO_8859_7);
  // But Ë (U+00CB) can not be represented in ISO_8859_7
  if (strEQc (p, "Test\\U+00CB\\\"END"))
    pass ();
  else
    fail ("bit_utf8_to_TV %s as ISO_8859_7", p);

  // \u0234 must be converted to \U+0234 in any codepage
  p = bit_utf8_to_TV (dest, (const unsigned char *)src2, sizeof (dest),
                      strlen (src1), 0, CP_ISO_8859_1);
  if (strEQc (p, "Test\\U+0234\"END"))
    pass ();
  else
    fail ("bit_utf8_to_TV %s => %s ISO_8859_1", src2, p);

  // asian double-byte codepages
  p = bit_utf8_to_TV (dest, (const unsigned char *)src1, sizeof (dest),
                      strlen (src1), 0, CP_CP949);
  // And Ë (U+00CB) can not be represented in CP949
  if (strEQc (p, "Test\\U+00CB\\\"END"))
    pass ();
  else
    fail ("bit_utf8_to_TV %s as CP949", p);
  p = bit_utf8_to_TV (dest, (const unsigned char *)"시험", sizeof (dest),
                      strlen ("시험"), 0, CP_CP949);
  // BD C3 C7 E8 (Python, Windows). DC C3 7E E8 was the >> 4 lead byte bug.
  if (strEQc (p, "\xbd\xc3\xc7\xe8"))
    pass ();
  else
    fail ("bit_utf8_to_TV %s as CP949", p);
  p = bit_utf8_to_TV (dest, (const unsigned char *)"試験", sizeof (dest),
                      strlen ("試験"), 0, CP_ANSI_932);
  if (strEQc (p, "\x8e\x8e\x8c\xb1"))
    pass ();
  else
    fail ("bit_utf8_to_TV %s as ANSI_932", p);
  // half-width katakana are single bytes in ANSI_932 (windows-31j)
  p = bit_utf8_to_TV (dest, (const unsigned char *)"ｱ試", sizeof (dest),
                      strlen ("ｱ試"), 0, CP_ANSI_932);
  if (strEQc (p, "\xb1\x8e\x8e"))
    pass ();
  else
    fail ("bit_utf8_to_TV %s as ANSI_932", p);
  p = bit_utf8_to_TV (dest, (const unsigned char *)"█", sizeof (dest),
                      strlen ("█"), 0, CP_CP869);
  if (strEQc (p, "\xdb"))
    pass ();
  else
    fail ("bit_utf8_to_TV %s as CP869 (DB %2X)", p, (unsigned)*p);
  p = bit_utf8_to_TV (dest, (const unsigned char *)"δ", sizeof (dest),
                      strlen ("δ"), 0, CP_CP869);
  if (strEQc (p, "\xdd"))
    pass ();
  else
    fail ("bit_utf8_to_TV %s as CP869 (DD %2X)", p, (unsigned)*p);
  p = bit_utf8_to_TV (dest, (const unsigned char *)"😀", sizeof (dest),
                      strlen ("😀"), 0, CP_ISO_8859_1);
  if (strEQc (p, "\\U+D83D\\U+DE00"))
    pass ();
  else
    fail ("bit_utf8_to_TV %s as surrogate pair", p);
}

static void
bit_utf8_to_TU_tests (void)
{
  BITCODE_TU p;
  char *s;

  p = bit_utf8_to_TU ((char *)"Ë", 0); // "\xc3\x8b"
  if (*p == 0xCB && !p[1])
    pass ();
  else
    fail ("bit_utf8_to_TU U+00CB => %2X%2X", p[0], p[1]);
  free (p);

  p = bit_utf8_to_TU ((char *)"█", 0); // \xe2\x96\x88
  if (*p == 0x2588 && !p[1])
    pass ();
  else
    fail ("bit_utf8_to_TU U+2588 => %2X%2X", p[0], p[1]);
  free (p);

  p = bit_utf8_to_TU ((char *)"δ", 0); // "\xce\xb4"
  if (*p == 0x03B4 && !p[1])
    pass ();
  else
    fail ("bit_utf8_to_TU U+03B4 => %2X%2X", p[0], p[1]);
  free (p);

  p = bit_utf8_to_TU ((char *)"😀", 0); // U+1F600, a surrogate pair
  s = bit_TU_to_utf8 (p);
  if (p[0] == 0xD83D && p[1] == 0xDE00 && !p[2] && strEQc (s, "😀"))
    pass ();
  else
    fail ("bit_utf8_to_TU U+1F600 => %2X%2X => %s", p[0], p[1], s);
  free (s);
  free (p);
}

static void
bit_TV_to_utf8_tests (void)
{
  char *p;
  char *srcu = strdup ("Test\\U+0234\\U+D83D\\U+DE00");
  const char *src1 = "Test\xc4";        // Ä
  const char *src2 = "Test\xc6";        // Ć \U+0106
  const char *src7 = "Test\xd3";        // Σ
  // echo -n "시험" | iconv -f utf8 -t cp949 | od -t x1
  char *src_kor = strdup ("\xbd\xc3\xc7\xe8");

  ok ("bit_TV_to_utf8_tests init");
  p = bit_TV_to_utf8 ((char *)srcu, CP_ISO_8859_1);
  if (strEQc (p, "Test\xc8\xb4\xf0\x9f\x98\x80"))
    ok ("bit_TV_to_utf8_tests 8859-1");
  else
    {
      // on ppc64 it was U+3402	㐂 instead of U+0234
      fail ("bit_TV_to_utf8 %s ISO_8859_1, not Testȴ😀", p);
      for (size_t i = 0; i < strlen (p); i++)
        printf ("\\x%02x", (unsigned char)p[i]);
      printf ("\n");
    }
  if (p != srcu)
    free (p);
  free (srcu);

  p = bit_TV_to_utf8 ((char *)src1, CP_ISO_8859_1);
  if (strEQc (p, "TestÄ")) // \xc3\x84 as utf-8
    ok ("bit_TV_to_utf8_tests 8859-1");
  else
    fail ("bit_TV_to_utf8 %s ISO_8859_1", p);
  if (p != src1)
    free (p);

  p = bit_TV_to_utf8 ((char *)src2, CP_ISO_8859_2);
  if (strEQc (p, "TestĆ"))
    ok ("bit_TV_to_utf8_tests 8859-2");
  else
    fail ("bit_TV_to_utf8 %s ISO_8859_2", p);
  if (p != src2)
    free (p);

  p = bit_TV_to_utf8 ((char *)src7, CP_ISO_8859_7);
  if (strEQc (p, "TestΣ"))
    ok ("bit_TV_to_utf8_tests 8859-7");
  else
    fail ("bit_TV_to_utf8 %s ISO_8859_7", p);
  if (p != src7)
    free (p);

  p = bit_TV_to_utf8 (src_kor, CP_CP949);
  // echo "시험" | od -t x1
  // U+feff U+c2dc U+d5d8
  if (strEQc (p, "\xec\x8b\x9c\xed\x97\x98")
      || strEQc (p, "\xc2\xbd\xc3\x83\xc3\x87\xc3\xa8")) // macOS
    ok ("bit_TV_to_utf8_tests CP949");
  else
    {
      fail ("bit_TV_to_utf8 %s CP_CP949 (len=%" PRIuSIZE ")", p, strlen (p));
      for (size_t i = 0; i < strlen (p); i++)
        printf ("\\x%02x", (unsigned char)p[i]);
      printf ("\n");
    }
  if (p != src_kor)
    free (p);
  free (src_kor);

  // \x8e is undefined in CP1255: iconv fails, the table fallback keeps it
  // as U+008E. \x85 is U+2026, 3 bytes in UTF-8: the result must not be
  // truncated at the 1.5x estimate.
  p = bit_TV_to_utf8 ("\x8e\x85\x85\x85\x85", CP_ANSI_1255);
  if (strEQc (p, "\xc2\x8e\xe2\x80\xa6\xe2\x80\xa6\xe2\x80\xa6\xe2\x80\xa6"))
    ok ("bit_TV_to_utf8_tests CP_ANSI_1255");
  else
    fail ("bit_TV_to_utf8 %s CP_ANSI_1255 (len=%" PRIuSIZE ")", p, strlen (p));
  free (p);

  // neither an undefined pair, an undefined lead byte before a space, nor a
  // lone lead byte at the end truncate the text
  p = bit_TV_to_utf8 ("a\x81\xadz\x85 z\x82", CP_ANSI_932);
  if (strEQc (p, "a\xef\xbf\xbdz\xef\xbf\xbd z\xc2\x82"))
    ok ("bit_TV_to_utf8_tests CP_ANSI_932 undefined");
  else
    fail ("bit_TV_to_utf8 %s CP_ANSI_932 (len=%" PRIuSIZE ")", p, strlen (p));
  free (p);

  p = bit_TV_to_utf8 ("\x83\x82\x83\x6d", CP_ANSI_932);
  // echo "モノ" | od -t x1
  if (strEQc (p, "モノ") || strEQc (p, "\xe3\x83\xa2\xe3\x83\x8e"))
    ok ("bit_TV_to_utf8_tests 932");
  else
    {
      fail ("bit_TV_to_utf8 %s 932 (len=%" PRIuSIZE ")", p, strlen (p));
      for (size_t i = 0; i < strlen (p); i++)
        printf ("\\x%02x", (unsigned char)p[i]);
      printf ("\n");
    }
  free (p);

  p = bit_TV_to_utf8 ("0\\M+18382", CP_ANSI_932); // MO
  if (strEQc (p, "0モ") || strEQc (p, "0\xe3\x83\xa2"))
    ok ("bit_TV_to_utf8_tests MIF-1 932");
  else
    {
      fail ("bit_TV_to_utf8 %s MIF-1 932 (len=%" PRIuSIZE ")", p, strlen (p));
      for (size_t i = 0; i < strlen (p); i++)
        printf ("\\x%02x", (unsigned char)p[i]);
      printf ("\n");
    }
  free (p);

  // the first \U+ and \M+ are no escapes
  p = bit_TV_to_utf8 ("\\U+ \\U+0041 \\M+9 \\M+18382", CP_ANSI_932);
  if (strEQc (p, "\\U+ A \\M+9 \xe3\x83\xa2"))
    ok ("bit_TV_to_utf8_tests CP_ANSI_932 later escapes");
  else
    fail ("bit_TV_to_utf8 %s CP_ANSI_932 (len=%" PRIuSIZE ")", p, strlen (p));
  free (p);

  /* --- Aliasing-return contract regression (PR #1250) ---
     bit_TV_to_utf8 documents (and the dxf_CMC / VALUE_TV call sites
     rely on) returning the input `src` pointer unchanged on several
     fast paths. If the function is ever (re-)annotated with
     __attribute__((malloc)) the optimizer will exploit that and elide
     the `u8 != value` aliasing guard in VALUE_TV at -O2/-O3, freeing
     a caller stack buffer. These pointer-equality assertions lock the
     contract in so a future "tightening" cannot silently break it.

     The assertions deliberately use plain pointer-equality (not
     value-equality) — that is the property the optimizer cares about. */
  /* Path 1: CP_UTF8 with pure-ASCII input and no \U+/\M+ markers.
     This is the path actually triggered in dxf_CMC for the Panchvati
     R2018 DWG that surfaced the bug. */
  {
    const char *ascii_src = "Layer1$RAL 9010";
    char *aliased = bit_TV_to_utf8 (ascii_src, CP_UTF8);
    if (aliased == ascii_src)
      ok ("bit_TV_to_utf8_tests aliasing CP_UTF8 ASCII no-marker returns src");
    else
      {
        fail ("bit_TV_to_utf8 CP_UTF8 ASCII: expected pointer-equal "
              "to src %p, got %p",
              (const void *)ascii_src, (const void *)aliased);
        if (aliased && aliased != ascii_src)
          free (aliased);
      }
  }

  /* Path 2: CP_UTF8 with empty input. Hits the same line-3372
     branch as path 1 (no \U+/\M+ markers in empty string) and
     returns the input pointer. Unlike the iconv `!srclen` branch
     (bits.c:3389), this path aliases on every build regardless of
     HAVE_ICONV — that's the property that makes it a useful
     guarantee for VALUE_TV's caller. */
  {
    const char *empty_src = "";
    char *aliased_empty = bit_TV_to_utf8 (empty_src, CP_UTF8);
    if (aliased_empty == empty_src)
      ok ("bit_TV_to_utf8_tests aliasing CP_UTF8 empty-string returns src");
    else
      {
        fail ("bit_TV_to_utf8 CP_UTF8 empty: expected pointer-equal "
              "to src %p, got %p",
              (const void *)empty_src, (const void *)aliased_empty);
        if (aliased_empty && aliased_empty != empty_src)
          free (aliased_empty);
      }
  }

  /* Path 3: codepage with no iconv charset mapping (CP_UNDEFINED, used
     by R11 drawings). Reaches the `!charset` short-circuit at
     bits.c:3390 and returns the input pointer. Some builds (e.g.
     without HAVE_ICONV) route through bit_TV_to_utf8_codepage and may
     return a fresh allocation via bit_u_expand — also legal. The
     contract is "either alias src OR a fresh malloc"; what's NOT
     legal is an attribute-malloc claim that optimizes the alias
     check away. */
  {
    const char *r11_src = "Test";
    char *aliased_r11 = bit_TV_to_utf8 (r11_src, CP_UNDEFINED);
    if (aliased_r11 == r11_src)
      ok ("bit_TV_to_utf8_tests aliasing CP_UNDEFINED returns src");
    else
      {
        ok ("bit_TV_to_utf8_tests CP_UNDEFINED returned a copy "
            "(also valid; aliasing is opportunistic on this build)");
        if (aliased_r11)
          free (aliased_r11);
      }
  }
  /* --- iconv NUL-termination regression (commit dc8e3509) ---
     bit_TV_to_utf8 iconv path must always NUL-terminate.  When iconv
     fills the destination buffer exactly, dest points past the
     allocation and *dest='\0' would OOB-write without the +1 in the
     calloc/realloc sizing.  Verify strlen returns sane results on
     the iconv path for a multi-byte codepage. */
  {
    // CP_ANSI_932 (Shift-JIS): multi-byte input triggers iconv
    const char *sjis_input = "\x83\x82\x83\x6d"; // モノ
    p = bit_TV_to_utf8 (sjis_input, CP_ANSI_932);
    if (!p)
      fail ("bit_TV_to_utf8 iconv NUL-term: returned NULL");
    else
      {
        size_t len = strlen (p);
        if (len == 0 || len > 32)
          fail ("bit_TV_to_utf8 iconv NUL-term: strlen=%zu (expected "
                "3..15)",
                len);
        else
          ok ("bit_TV_to_utf8 iconv NUL-term");
      }
    if (p != sjis_input)
      free (p);
  }

  /* --- GHSA-5p98-8245-6hxq: const-input write / crash on iconv error ---
     bit_TV_to_utf8 must not write to the caller-provided const src buffer
     on the iconv error path.  Passing a string literal with \U+XXXX
     markers and CP_UTF16 (which triggers an iconv conversion failure)
     must not SIGSEGV and must leave the input unmodified.
     Fixed by using bit_TV_to_utf8_codepage fallback instead of
     bit_u_expand in-place expansion. */
  {
    const char *literal = "\\U+0234";
    p = bit_TV_to_utf8 (literal, CP_UTF16);
    // Reaching here without SIGSEGV is the primary pass condition.
    if (strEQc (literal, "\\U+0234"))
      ok ("bit_TV_to_utf8 GHSA-5p98-8245-6hxq const input not modified");
    else
      fail ("bit_TV_to_utf8 GHSA-5p98-8245-6hxq modified const input: got %s",
            literal);
    if (p && p != literal)
      free (p);
  }
}

static void
bit_read_TV_tests (void)
{
  BITCODE_TV result;
  Bit_Chain bitchain = strtobt ("00000011"   // 03 (3)
                                "00000000"   // 00
                                "01000111"   // 47 (G)
                                "01001110"   // 4E (N)
                                "01010101"); // 55 (U)
  bitchain.from_version = R_11;
  result = bit_read_TV (&bitchain);
  if (result && result->len == 3 && result->width == 1
      && result->codepage == bitchain.codepage && bit_eq_T (result, "GNU"))
    ok ("bit_read_TV (<R_13)");
  else
    fail ("bit_read_TV (<R_13): %s", T_STR (result));
  free (result);
  bitfree (&bitchain);

  bitchain = strtobt ("01"         // BB (1)
                      "00000100"   // RC (3)
                      "01000111"   // 47 (G)
                      "01001110"   // 4E (N)
                      "01010101"   // 55 (U)
                      "00000000"); // 00 (\0)
  bitchain.from_version = R_13;
  result = bit_read_TV (&bitchain);
  // the final \0 is stripped from the len
  if (result && result->len == 3 && bit_eq_T (result, "GNU"))
    ok ("bit_read_TV (>R_13)");
  else
    fail ("bit_read_TV (>R_13): %s", T_STR (result));
  free (result);
  bitfree (&bitchain);
}

static void
bit_write_TV_tests (void)
{
  Bit_Chain bitchain;
  BITCODE_TU wstr = (BITCODE_TU)calloc (1100, 2);
  BITCODE_T gnu = bit_utf8_to_T ("GNU");
  BITCODE_T s;
  char *cstr;
  bitprepare (&bitchain, 6);
  bitchain.from_version = R_11;
  bitchain.version = R_11;
  bit_write_TV (&bitchain, gnu);
  if (bitchain.byte == 5 && bitchain.bit == 0)
    ok ("bit_write_TV (<R_13)");
  else
    fail ("bit_write_TV @%" PRIuSIZE ".%u", bitchain.byte, bitchain.bit);

  bit_set_position (&bitchain, 0);
  bitchain.from_version = R_13;
  bitchain.version = R_2000;
  bit_write_TV (&bitchain, gnu);
  // bitprepare sets version to R_2000; pre-R_2004 lengths equal
  // strlen (no trailing NUL counted)
  if (bitchain.byte == 4 && bitchain.bit == 2)
    ok ("bit_write_TV (>R_13)");
  else
    fail ("bit_write_TV @%" PRIuSIZE ".%u", bitchain.byte, bitchain.bit);

  // the length format follows the target, not the source version
  bit_set_position (&bitchain, 0);
  bitchain.from_version = R_11;
  bitchain.version = R_2000;
  bit_write_TV (&bitchain, gnu);
  if (bitchain.byte == 4 && bitchain.bit == 2)
    ok ("bit_write_TV (R_11 source, R_2000 target)");
  else
    fail ("bit_write_TV R_11 -> R_2000 @%" PRIuSIZE ".%u", bitchain.byte,
          bitchain.bit);

  // the plain C string variants
  bit_set_position (&bitchain, 0);
  bitchain.from_version = R_2000;
  bit_write_TV_cstr (&bitchain, (char *)"GNU");
  bit_set_position (&bitchain, 0);
  cstr = bit_read_TV_cstr (&bitchain);
  if (cstr && !strcmp (cstr, "GNU") && bitchain.byte == 4 && bitchain.bit == 2)
    ok ("bit_write_TV_cstr, bit_read_TV_cstr");
  else
    fail ("bit_read_TV_cstr: %s", cstr ? cstr : "");
  free (cstr);

  // TU source, pre-r2007 target: converted to the codepage, not cut. The RS
  // length counts the NUL
  for (int i = 0; i < 1099; i++)
    wstr[i] = 'x';
  s = bit_TU_to_T (wstr);
  bit_set_position (&bitchain, 0);
  bitchain.from_version = R_2018;
  bit_write_T16 (&bitchain, s);
  bit_set_position (&bitchain, 0);
  if (bit_read_RS (&bitchain) == 1100)
    ok ("bit_write_T16 (TU to <R_2007)");
  else
    fail ("bit_write_T16 (TU to <R_2007)");
  free (s);

  // TV source, r2007+ target: \U+ expands to fewer chars
  bit_set_position (&bitchain, 0);
  bitchain.from_version = R_2000;
  bitchain.version = R_2007;
  s = bit_TV_to_T ("\\U+0041\\U+0042", bitchain.codepage);
  bit_write_T16 (&bitchain, s);
  bit_set_position (&bitchain, 0);
  if (bit_read_RS (&bitchain) == 2 && bit_read_RS (&bitchain) == 'A')
    ok ("bit_write_T16 (\\U+ TV to R_2007)");
  else
    fail ("bit_write_T16 (\\U+ TV to R_2007)");
  free (s);
  free (gnu);
  free (wstr);
  bitfree (&bitchain);
}

/* The Dwg_String API. The same text "a U+00E4 U+0416" in three encodings:
   U+00E4 is 0xE4 in ANSI_1252, U+0416 is not representable there and
   embedded as \U+0416. */
static void
bit_T_tests (void)
{
  const char *u8 = "a\xc3\xa4\xd0\x96";
  const char *cp1252 = "a\xe4\\U+0416";
  dwg_wchar_t w[] = { 'a', 0xe4, 0x416, 0 };
  dwg_wchar_t w0[] = { 0 };
  BITCODE_T ascii, tv, tu, tu8, s, null = NULL;
  BITCODE_TU ws;
  char *p;
  Bit_Chain dat;

  s = bit_new_T (3, CP_ANSI_1252);
  if (s && s->len == 3 && s->codepage == CP_ANSI_1252 && s->width == 1
      && !T_IS_TU (s) && T_STR (s) == s->str && !s->str[0] && !s->str[3])
    ok ("bit_new_T");
  else
    fail ("bit_new_T");
  free (s);
  s = bit_new_T (3, CP_UTF16);
  if (s && s->len == 3 && s->codepage == CP_UTF16 && s->width == 2
      && T_IS_TU (s) && !T_TU (s)[0] && !T_TU (s)[3])
    ok ("bit_new_T (UTF16)");
  else
    fail ("bit_new_T (UTF16)");
  free (s);
  p = T_STR (null);
  ws = T_TU (null);
  if (!p && !ws && !T_IS_TU (null))
    ok ("T_STR (NULL)");
  else
    fail ("T_STR (NULL)");

  ascii = bit_TV_to_T ("abc", CP_ANSI_1252);
  if (ascii && ascii->len == 3 && ascii->codepage == CP_ANSI_1252
      && ascii->width == 1 && !strcmp (ascii->str, "abc"))
    ok ("bit_TV_to_T");
  else
    fail ("bit_TV_to_T");
  tv = bit_TV_to_T (cp1252, CP_ANSI_1252);
  if (tv && tv->len == 9 && tv->codepage == CP_ANSI_1252 && tv->width == 1
      && !strcmp (tv->str, cp1252))
    ok ("bit_TV_to_T (ANSI_1252)");
  else
    fail ("bit_TV_to_T (ANSI_1252)");
  s = bit_TV_to_T (NULL, CP_ANSI_1252);
  if (!s)
    ok ("bit_TV_to_T (NULL)");
  else
    fail ("bit_TV_to_T (NULL)");
  free (s);

  // zero-padded
  s = bit_TF_to_T ((BITCODE_TF) "abc\0\0", 5, CP_ANSI_1252);
  if (s && s->len == 3 && s->codepage == CP_ANSI_1252 && s->width == 1
      && !strcmp (s->str, "abc"))
    ok ("bit_TF_to_T");
  else
    fail ("bit_TF_to_T");
  free (s);
  // not zero-terminated
  s = bit_TF_to_T ((BITCODE_TF) "abcdef", 3, CP_ANSI_1252);
  if (s && s->len == 3 && !strcmp (s->str, "abc"))
    ok ("bit_TF_to_T (maxlen)");
  else
    fail ("bit_TF_to_T (maxlen)");
  free (s);

  tu = bit_TU_to_T (w);
  if (tu && tu->len == 3 && tu->codepage == CP_UTF16 && tu->width == 2
      && T_IS_TU (tu) && !memcmp (tu->str, w, sizeof (w)))
    ok ("bit_TU_to_T");
  else
    fail ("bit_TU_to_T");

  tu8 = bit_utf8_to_T (u8);
  if (tu8 && tu8->len == 5 && tu8->codepage == CP_UTF8 && tu8->width == 1
      && !strcmp (tu8->str, u8))
    ok ("bit_utf8_to_T");
  else
    fail ("bit_utf8_to_T");
  if (!ascii || !tv || !tu || !tu8)
    {
      free (ascii);
      free (tv);
      free (tu);
      free (tu8);
      return;
    }

  s = bit_dup_T (tu);
  if (s && s != tu && s->len == 3 && s->codepage == CP_UTF16 && s->width == 2
      && !memcmp (s->str, w, sizeof (w)))
    ok ("bit_dup_T (UTF16)");
  else
    fail ("bit_dup_T (UTF16)");
  free (s);
  s = bit_dup_T (tv);
  if (s && s != tv && s->len == 9 && s->codepage == CP_ANSI_1252
      && s->width == 1 && !strcmp (s->str, cp1252))
    ok ("bit_dup_T");
  else
    fail ("bit_dup_T");
  free (s);
  s = bit_dup_T (null);
  if (!s)
    ok ("bit_dup_T (NULL)");
  else
    fail ("bit_dup_T (NULL)");
  free (s);

  p = bit_T_to_utf8 (ascii);
  if (p && !strcmp (p, "abc"))
    ok ("bit_T_to_utf8 (ASCII)");
  else
    fail ("bit_T_to_utf8 (ASCII)");
  bit_free_T_utf8 (p, ascii);
  p = bit_T_to_utf8 (tv);
  if (p && !strcmp (p, u8))
    ok ("bit_T_to_utf8 (ANSI_1252)");
  else
    fail ("bit_T_to_utf8 (ANSI_1252): %s", p ? p : "");
  bit_free_T_utf8 (p, tv);
  p = bit_T_to_utf8 (tu);
  if (p && !strcmp (p, u8))
    ok ("bit_T_to_utf8 (UTF16)");
  else
    fail ("bit_T_to_utf8 (UTF16): %s", p ? p : "");
  bit_free_T_utf8 (p, tu);
  // already UTF-8: not converted
  p = bit_T_to_utf8 (tu8);
  if (p == tu8->str)
    ok ("bit_T_to_utf8 (UTF8)");
  else
    fail ("bit_T_to_utf8 (UTF8): %s", p ? p : "");
  bit_free_T_utf8 (p, tu8);
  if (!bit_T_to_utf8 (null))
    ok ("bit_T_to_utf8 (NULL)");
  else
    fail ("bit_T_to_utf8 (NULL)");

  ws = bit_T_to_TU (tv);
  if (ws && !memcmp (ws, w, sizeof (w)))
    ok ("bit_T_to_TU (ANSI_1252)");
  else
    fail ("bit_T_to_TU (ANSI_1252)");
  free (ws);
  ws = bit_T_to_TU (tu8);
  if (ws && !memcmp (ws, w, sizeof (w)))
    ok ("bit_T_to_TU (UTF8)");
  else
    fail ("bit_T_to_TU (UTF8)");
  free (ws);
  // always a copy
  ws = bit_T_to_TU (tu);
  if (ws && ws != T_TU (tu) && !memcmp (ws, w, sizeof (w)))
    ok ("bit_T_to_TU (UTF16)");
  else
    fail ("bit_T_to_TU (UTF16)");
  free (ws);
  ws = bit_T_to_TU (null);
  if (!ws)
    ok ("bit_T_to_TU (NULL)");
  else
    fail ("bit_T_to_TU (NULL)");
  free (ws);

  p = bit_T_to_TV (tu8, CP_ANSI_1252);
  if (p && p != tu8->str && !strcmp (p, cp1252))
    ok ("bit_T_to_TV (UTF8 to ANSI_1252)");
  else
    fail ("bit_T_to_TV (UTF8 to ANSI_1252): %s", p ? p : "");
  bit_free_T_utf8 (p, tu8);
  p = bit_T_to_TV (tu, CP_ANSI_1252);
  if (p && !strcmp (p, cp1252))
    ok ("bit_T_to_TV (UTF16 to ANSI_1252)");
  else
    fail ("bit_T_to_TV (UTF16 to ANSI_1252): %s", p ? p : "");
  bit_free_T_utf8 (p, tu);
  // the same codepage, and plain ASCII: not converted
  p = bit_T_to_TV (tv, CP_ANSI_1252);
  if (p == tv->str)
    ok ("bit_T_to_TV (same codepage)");
  else
    fail ("bit_T_to_TV (same codepage)");
  bit_free_T_utf8 (p, tv);
  p = bit_T_to_TV (ascii, CP_UTF8);
  if (p == ascii->str)
    ok ("bit_T_to_TV (ASCII)");
  else
    fail ("bit_T_to_TV (ASCII)");
  bit_free_T_utf8 (p, ascii);
  p = bit_T_to_TV (tv, CP_UTF8);
  if (p && !strcmp (p, u8))
    ok ("bit_T_to_TV (ANSI_1252 to UTF8)");
  else
    fail ("bit_T_to_TV (ANSI_1252 to UTF8): %s", p ? p : "");
  bit_free_T_utf8 (p, tv);
  if (!bit_T_to_TV (null, CP_ANSI_1252))
    ok ("bit_T_to_TV (NULL)");
  else
    fail ("bit_T_to_TV (NULL)");

  s = bit_T_to_T (tu8, CP_ANSI_1252);
  if (s && s->len == 9 && s->codepage == CP_ANSI_1252 && s->width == 1
      && !strcmp (s->str, cp1252))
    ok ("bit_T_to_T (UTF8 to ANSI_1252)");
  else
    fail ("bit_T_to_T (UTF8 to ANSI_1252)");
  free (s);
  s = bit_T_to_T (tu8, CP_UTF16);
  if (s && s->len == 3 && s->codepage == CP_UTF16 && s->width == 2
      && !memcmp (s->str, w, sizeof (w)))
    ok ("bit_T_to_T (UTF8 to UTF16)");
  else
    fail ("bit_T_to_T (UTF8 to UTF16)");
  free (s);
  s = bit_T_to_T (tu, CP_UTF8);
  if (s && s->len == 5 && s->codepage == CP_UTF8 && s->width == 1
      && !strcmp (s->str, u8))
    ok ("bit_T_to_T (UTF16 to UTF8)");
  else
    fail ("bit_T_to_T (UTF16 to UTF8)");
  free (s);
  s = bit_T_to_T (tv, CP_UTF8);
  if (s && s->len == 5 && s->codepage == CP_UTF8 && s->width == 1
      && !strcmp (s->str, u8))
    ok ("bit_T_to_T (ANSI_1252 to UTF8)");
  else
    fail ("bit_T_to_T (ANSI_1252 to UTF8)");
  free (s);
  s = bit_T_to_T (tv, CP_UTF16);
  if (s && s->len == 3 && s->codepage == CP_UTF16 && s->width == 2
      && !memcmp (s->str, w, sizeof (w)))
    ok ("bit_T_to_T (ANSI_1252 to UTF16)");
  else
    fail ("bit_T_to_T (ANSI_1252 to UTF16)");
  free (s);
  // the same encoding: a copy
  s = bit_T_to_T (tv, CP_ANSI_1252);
  if (s && s != tv && s->len == 9 && s->codepage == CP_ANSI_1252
      && !strcmp (s->str, cp1252))
    ok ("bit_T_to_T (same codepage)");
  else
    fail ("bit_T_to_T (same codepage)");
  free (s);
  s = bit_T_to_T (null, CP_UTF8);
  if (!s)
    ok ("bit_T_to_T (NULL)");
  else
    fail ("bit_T_to_T (NULL)");
  free (s);

  if (bit_eq_T (ascii, "abc") && !bit_eq_T (ascii, "abd")
      && !bit_eq_T (ascii, "ab") && !bit_eq_T (ascii, NULL))
    ok ("bit_eq_T (ASCII)");
  else
    fail ("bit_eq_T (ASCII)");
  if (bit_eq_T (tu8, u8) && !bit_eq_T (tu8, "abc"))
    ok ("bit_eq_T (UTF8)");
  else
    fail ("bit_eq_T (UTF8)");
  if (bit_eq_T (tu, u8) && !bit_eq_T (tu, "abc"))
    ok ("bit_eq_T (UTF16)");
  else
    fail ("bit_eq_T (UTF16)");
  if (bit_eq_T (null, NULL) && !bit_eq_T (null, "abc"))
    ok ("bit_eq_T (NULL)");
  else
    fail ("bit_eq_T (NULL)");

  if (bit_eq_T_T (tv, tu8) && bit_eq_T_T (tu8, tv) && bit_eq_T_T (tv, tu)
      && bit_eq_T_T (tu, tv) && bit_eq_T_T (tu, tu8) && bit_eq_T_T (tu8, tu))
    ok ("bit_eq_T_T (mixed encodings)");
  else
    fail ("bit_eq_T_T (mixed encodings)");
  if (!bit_eq_T_T (ascii, tv) && !bit_eq_T_T (ascii, tu)
      && !bit_eq_T_T (ascii, tu8) && !bit_eq_T_T (tu, ascii))
    ok ("bit_eq_T_T (different)");
  else
    fail ("bit_eq_T_T (different)");
  s = bit_dup_T (tu);
  if (bit_eq_T_T (s, tu))
    ok ("bit_eq_T_T (UTF16)");
  else
    fail ("bit_eq_T_T (UTF16)");
  free (s);
  // plain ASCII in different codepages
  s = bit_utf8_to_T ("abc");
  if (bit_eq_T_T (s, ascii) && bit_eq_T_T (ascii, s))
    ok ("bit_eq_T_T (ASCII)");
  else
    fail ("bit_eq_T_T (ASCII)");
  free (s);
  s = NULL;
  if (bit_eq_T_T (null, s) && !bit_eq_T_T (tv, null) && !bit_eq_T_T (null, tv))
    ok ("bit_eq_T_T (NULL)");
  else
    fail ("bit_eq_T_T (NULL)");

  if (bit_empty_T (null) && !bit_empty_T (ascii) && !bit_empty_T (tv)
      && !bit_empty_T (tu) && !bit_empty_T (tu8))
    ok ("bit_empty_T");
  else
    fail ("bit_empty_T");
  s = bit_TV_to_T ("", CP_ANSI_1252);
  if (s && !s->len && bit_empty_T (s))
    ok ("bit_empty_T (\"\")");
  else
    fail ("bit_empty_T (\"\")");
  free (s);
  s = bit_TU_to_T (w0);
  if (s && !s->len && T_IS_TU (s) && bit_empty_T (s))
    ok ("bit_empty_T (UTF16 \"\")");
  else
    fail ("bit_empty_T (UTF16 \"\")");
  free (s);

  // UTF-8 to r2000: converted to the codepage of the dat. BS 9, 9 RC
  bitprepare (&dat, 64);
  bit_write_T (&dat, tu8);
  if (dat.byte == 10 && dat.bit == 2)
    ok ("bit_write_T (UTF8 to R_2000)");
  else
    fail ("bit_write_T (UTF8 to R_2000) @%" PRIuSIZE ".%u", dat.byte, dat.bit);
  bit_set_position (&dat, 0);
  s = bit_read_T (&dat);
  if (s && s->len == 9 && s->codepage == CP_ANSI_1252 && s->width == 1
      && !strcmp (s->str, cp1252) && bit_eq_T_T (s, tu8) && dat.byte == 10
      && dat.bit == 2)
    ok ("bit_read_T (R_2000)");
  else
    fail ("bit_read_T (R_2000): %s @%" PRIuSIZE ".%u", T_STR (s), dat.byte,
          dat.bit);
  free (s);

  // UTF-8 to r2007: converted to UTF-16. BS 4 with the final zero, 4 RS
  bit_set_position (&dat, 0);
  dat.from_version = dat.version = R_2007;
  bit_write_T (&dat, tu8);
  if (dat.byte == 9 && dat.bit == 2)
    ok ("bit_write_T (UTF8 to R_2007)");
  else
    fail ("bit_write_T (UTF8 to R_2007) @%" PRIuSIZE ".%u", dat.byte, dat.bit);
  bit_set_position (&dat, 0);
  s = bit_read_T (&dat);
  if (s && s->len == 3 && s->codepage == CP_UTF16 && T_IS_TU (s)
      && !memcmp (s->str, w, sizeof (w)) && bit_eq_T_T (s, tu8)
      && bit_eq_T (s, u8) && dat.byte == 9 && dat.bit == 2)
    ok ("bit_read_T (R_2007)");
  else
    fail ("bit_read_T (R_2007) @%" PRIuSIZE ".%u", dat.byte, dat.bit);
  free (s);

  // UTF-16 down to r2000, from r2007: with the final zero. BS 10, 10 RC
  bit_set_position (&dat, 0);
  dat.version = R_2000;
  bit_write_T (&dat, tu);
  if (dat.byte == 11 && dat.bit == 2)
    ok ("bit_write_T (UTF16 to R_2000) with the final zero");
  else
    fail ("bit_write_T (UTF16 to R_2000) with the final zero @%" PRIuSIZE
          ".%u",
          dat.byte, dat.bit);
  bit_set_position (&dat, 0);
  dat.from_version = R_2000;
  s = bit_read_T (&dat);
  if (s && s->codepage == CP_ANSI_1252 && s->width == 1
      && !strcmp (s->str, cp1252) && bit_eq_T_T (s, tu))
    ok ("bit_write_T (UTF16 to R_2000)");
  else
    fail ("bit_write_T (UTF16 to R_2000): %s", T_STR (s));
  free (s);

  // ANSI_1252 up to r2007
  bit_set_position (&dat, 0);
  dat.version = R_2007;
  bit_write_T (&dat, tv);
  bit_set_position (&dat, 0);
  dat.from_version = R_2007;
  s = bit_read_T (&dat);
  if (s && s->len == 3 && T_IS_TU (s) && !memcmp (s->str, w, sizeof (w))
      && bit_eq_T_T (s, tv))
    ok ("bit_write_T (ANSI_1252 to R_2007)");
  else
    fail ("bit_write_T (ANSI_1252 to R_2007)");
  free (s);

  // no string: BS 0, read as empty string
  bit_set_position (&dat, 0);
  dat.from_version = dat.version = R_2000;
  bit_write_T (&dat, null);
  if (dat.byte == 0 && dat.bit == 2)
    ok ("bit_write_T (NULL)");
  else
    fail ("bit_write_T (NULL) @%" PRIuSIZE ".%u", dat.byte, dat.bit);
  bit_set_position (&dat, 0);
  s = bit_read_T (&dat);
  if (s && bit_empty_T (s))
    ok ("bit_read_T (empty)");
  else
    fail ("bit_read_T (empty)");
  free (s);

  bitfree (&dat);
  free (ascii);
  free (tv);
  free (tu);
  free (tu8);
}

static void
bit_read_TF_tests (void)
{
  Bit_Chain bitchain = strtobt ("01000111"   // 47 (G)
                                "01001110"   // 4E (N)
                                "01010101"); // 55 (U)
  char *result = (char *)bit_read_TF (&bitchain, 3);
  if (!strcmp (result, "GNU"))
    ok ("bit_read_TF");
  else
    fail ("bit_read_TF");

  free (result);
  bitfree (&bitchain);
}

// GHSA-9jqx-gmcr-wq26: one terminator inside the allocation, no wrap
static void
bit_read_TU_size_tests (void)
{
  Bit_Chain bitchain = strtobt ("01000111"
                                "00000000" // G
                                "01001110"
                                "00000000"); // N
  BITCODE_TU result = bit_read_TU_size (&bitchain, 2);
  if (result && result[0] == 'G' && result[1] == 'N' && result[2] == 0)
    ok ("bit_read_TU_size");
  else
    fail ("bit_read_TU_size");
  free (result);

  bit_set_position (&bitchain, 0);
  result = bit_read_TU_size (&bitchain, 0x80000000U);
  if (!result)
    ok ("bit_read_TU_size (len 2^31)");
  else
    fail ("bit_read_TU_size (len 2^31)");
  free (result);
  bitfree (&bitchain);
}

static void
bit_write_TF_tests (void)
{
  Bit_Chain bitchain;
  bitprepare (&bitchain, 3);
  bit_write_TF (&bitchain, (BITCODE_TF) "GNU", 3);
  if (bitchain.byte == 3 && bitchain.bit == 0)
    ok ("bit_write_TF");
  else
    fail ("bit_write_TF @%" PRIuSIZE ".%u", bitchain.byte, bitchain.bit);

  bitfree (&bitchain);
}

static void
bit_read_BE_tests (void)
{
  double x, y, z;
  Bit_Chain bitchain;

  bitchain = strtobt ("1");
  bitchain.from_version = R_2000;
  bit_read_BE (&bitchain, &x, &y, &z);
  if (x == 0.0 && y == 0.0 && z == 1.0)
    ok ("bit_read_BE (0.0 0.0 1.1) R_2000");
  else
    fail ("bit_read_BE (%f,%f,%f) R_2000", x, y, z);
  bitfree (&bitchain);

  bitprepare (&bitchain, 25);
  bitchain.from_version = R_2000;
  bit_write_B (&bitchain, 0);
  bit_write_BD (&bitchain, 20.2535);
  bit_write_BD (&bitchain, 10.2523);
  bit_write_BD (&bitchain, 52.32563);
  bit_set_position (&bitchain, 0);
  bit_read_BE (&bitchain, &x, &y, &z);
  if (x == 20.2535 && y == 10.2523 && z == 52.32563)
    ok ("bit_read_BE (20.2535 10.2523 52.32563) R_2000");
  else
    fail ("bit_read_BE (%f,%f,%f) R_2000", x, y, z);
  bitfree (&bitchain);

  bitchain = strtobt ("10100100");
  bitchain.from_version = R_14;
  bit_read_BE (&bitchain, &x, &y, &z);
  if (x == 0.0 && y == 0.0 && z == 1.0)
    ok ("bit_read_BE (0.0 0.0 1.1) R_14");
  else
    fail ("bit_read_BE (%f,%f,%f) R_14", x, y, z);
  bitfree (&bitchain);

  bitprepare (&bitchain, 25);
  bitchain.from_version = R_14;
  bit_write_BD (&bitchain, 20.2535);
  bit_write_BD (&bitchain, 10.2523);
  bit_write_BD (&bitchain, 52.32563);
  bit_set_position (&bitchain, 0);
  bit_read_BE (&bitchain, &x, &y, &z);
  if (x == 20.2535 && y == 10.2523 && z == 52.32563)
    ok ("bit_read_BE (20.2535 10.2523 52.32563) R_14");
  else
    fail ("bit_read_BE (%f,%f,%f) R_14", x, y, z);

  bitfree (&bitchain);
}

static void
bit_write_BE_tests (void)
{
  Bit_Chain bitchain;

  bitprepare (&bitchain, 25);
  bitchain.version = R_2000;
  bit_write_BE (&bitchain, 0.0, 0.0, 1.0);
  if (bitchain.byte == 0 && bitchain.bit == 1)
    ok ("bit_write_BE (0.0 0.0 1.1) R_2000");
  else
    fail ("bit_write_BE @%" PRIuSIZE ".%u R_2000", bitchain.byte,
          bitchain.bit);

  bit_set_position (&bitchain, 0);
  bit_write_BE (&bitchain, 20.2535, 10.2523, 52.32563);
  if (bitchain.byte == 24 && bitchain.bit == 7)
    ok ("bit_write_BE (20.2535 10.2523 52.32563) R_2000");
  else
    fail ("bit_write_BE @%" PRIuSIZE ".%u R_2000", bitchain.byte,
          bitchain.bit);

  bit_set_position (&bitchain, 0);
  bitchain.version = R_14;
  bit_write_BE (&bitchain, 0.0, 0.0, 1.0);
  if (bitchain.byte == 0 && bitchain.bit == 6)
    ok ("bit_write_BE (0.0 0.0 1.1) R_14");
  else
    fail ("bit_write_BE @%" PRIuSIZE ".%u R_14", bitchain.byte, bitchain.bit);

  bit_set_position (&bitchain, 0);
  bitchain.version = R_14;
  bit_write_BE (&bitchain, 20.2535, 10.2523, 52.32563);
  if (bitchain.byte == 24 && bitchain.bit == 6)
    ok ("bit_write_BE (20.2535 10.2523 52.32563) R_14");
  else
    fail ("bit_write_BE @%" PRIuSIZE ".%u R_14", bitchain.byte, bitchain.bit);

  bitfree (&bitchain);
}

static void
bit_read_CMC_tests (void)
{
  Dwg_Color color;
  unsigned int result;
  Bit_Chain bitchain;

  /* pre R_13 version. */
  bitchain = strtobt ("1111111100000001"); // RS
  bitchain.from_version = bitchain.version = R_11;
  result = bit_read_CMC (&bitchain, &bitchain, &color);
  if (result == 0 && color.index == 511)
    ok ("bit_read_CMC (<R_13)");
  else
    fail ("bit_read_CMC: index=%d (<R_13)", color.index);
  bitfree (&bitchain);

  /* pre R_2004 version. */
  bitchain = strtobt ("00"                 // BB
                      "1111111100000001"); // index RS
  bitchain.from_version = bitchain.version = R_2000;
  result = bit_read_CMC (&bitchain, &bitchain, &color);
  if (result == 0 && color.index == 511)
    ok ("bit_read_CMC (<R_2004)");
  else
    fail ("bit_read_CMC: index=%d (<R_2004)", color.index);
  bitfree (&bitchain);

  /* R_2004 version. */
  bitchain = strtobt ("10" // index BB
                      "00" // rgb BB
                      // B       G          R          method
                      "00000000"
                      "00000000"
                      "00000000"
                      "11000011"   // rgb RL
                      "00000000"); // flag RC
  bitchain.from_version = bitchain.version = R_2004;
  result = bit_read_CMC (&bitchain, &bitchain, &color);
  if (result == 0 && color.index == 0 && color.rgb == 0xc3000000
      && color.method == 195 && color.flag == 0)

    ok ("bit_read_CMC (R_2004 - white)");
  else
    fail ("bit_read_CMC: index=%d, flag=%d, method=0x%0x, rgb=0x%08x (R_2004 "
          "- white)",
          color.index, color.flag, color.method, color.rgb);
  bitfree (&bitchain);

  /* R_2004 version. */
  bitchain = strtobt ("10" // index BB
                      "00" // rgb BB
                      // B       G          R          method
                      "00000000"
                      "00000000"
                      "11111111"
                      "11000011"   // rgb RL
                      "00000000"); // flag RC
  bitchain.from_version = bitchain.version = R_2004;
  result = bit_read_CMC (&bitchain, &bitchain, &color);
  if (result == 0 && color.index == 1 && color.rgb == 0xc3ff0000
      && color.method == 195 && color.flag == 0)

    ok ("bit_read_CMC (R_2004 - red)");
  else
    fail ("bit_read_CMC: index=%d, flag=%d, method=0x%0x, rgb=0x%08x (R_2004 "
          "- red)",
          color.index, color.flag, color.method, color.rgb);
  bitfree (&bitchain);

  /* R_2004 ACI 76: the low byte is the index, not blue. */
  bitchain = strtobt ("10" // index BB
                      "00" // rgb BB
                      // B       G          R          method
                      "01001100"
                      "00000000"
                      "00000000"
                      "11000011"   // rgb RL
                      "00000000"); // flag RC
  bitchain.from_version = bitchain.version = R_2004;
  result = bit_read_CMC (&bitchain, &bitchain, &color);
  if (result == 0 && color.index == 76 && color.rgb == 0xc300004c
      && color.method == 195 && color.flag == 0)
    ok ("bit_read_CMC (R_2004 - ACI 76)");
  else
    fail ("bit_read_CMC: index=%d, flag=%d, method=0x%0x, rgb=0x%08x (R_2004 "
          "- ACI 76)",
          color.index, color.flag, color.method, color.rgb);
  bitfree (&bitchain);

  /* R_2004 true color 0xAAAAAA without index: no palette entry equals it,
     so the nearest one, not 256 (ByLayer): 254 0xBEBEBE. GH #1703 */
  bitchain = strtobt ("10" // index BB
                      "00" // rgb BB
                      // B       G          R          method
                      "10101010"
                      "10101010"
                      "10101010"
                      "11000010"   // rgb RL
                      "00000000"); // flag RC
  bitchain.from_version = bitchain.version = R_2004;
  result = bit_read_CMC (&bitchain, &bitchain, &color);
  if (result == 0 && color.index == 254 && color.rgb == 0xc2aaaaaa
      && color.method == 0xc2)
    ok ("bit_read_CMC (R_2004 - true color AAAAAA)");
  else
    fail ("bit_read_CMC: index=%d, method=0x%0x, rgb=0x%08x (R_2004 - true "
          "color AAAAAA)",
          color.index, color.method, color.rgb);
  bitfree (&bitchain);

  /* R_2004 true color black without index: not 0 (ByBlock). */
  bitchain = strtobt ("10" // index BB
                      "00" // rgb BB
                      // B       G          R          method
                      "00000000"
                      "00000000"
                      "00000000"
                      "11000010"   // rgb RL
                      "00000000"); // flag RC
  bitchain.from_version = bitchain.version = R_2004;
  result = bit_read_CMC (&bitchain, &bitchain, &color);
  if (result == 0 && color.index > 0 && color.index < 256
      && color.rgb == 0xc2000000 && color.method == 0xc2)
    ok ("bit_read_CMC (R_2004 - true color black)");
  else
    fail ("bit_read_CMC: index=%d, method=0x%0x, rgb=0x%08x (R_2004 - true "
          "color black)",
          color.index, color.method, color.rgb);

  /* The r2000 index 257 is none, not the ACI 1 */
  memset (&color, 0, sizeof (color));
  color.index = 257;
  bitchain.from_version = R_2000;
  bit_upconvert_CMC (&bitchain, &color);
  if (color.index == 257 && color.rgb == 0xc8000000 && color.method == 0xc8)
    ok ("bit_upconvert_CMC (none)");
  else
    fail ("bit_upconvert_CMC: index=%d, method=0x%0x, rgb=0x%08x (none)",
          color.index, color.method, color.rgb);
  bitfree (&bitchain);
}

static void
bit_read_fixed_tests (void)
{
  Bit_Chain bitchain = strtobt ("01010101");
  BITCODE_RC *dest = (BITCODE_RC *)malloc (1);
  int result;

  bitchain.byte = bitchain.size; // at the end: a 1-byte read must fail
  dest[0] = 0xff;
  result = bit_read_fixed (&bitchain, dest, 1);
  if (result == 1 && dest[0] == 0 && bitchain.byte == bitchain.size)
    ok ("bit_read_fixed overflow");
  else
    fail ("bit_read_fixed overflow: result=%d dest=%u", result,
          (unsigned)dest[0]);
  free (dest);
  bitfree (&bitchain);
}

static void
bit_read_MS_tests (void)
{
  Bit_Chain bitchain = strtobt ("11111111"
                                "01111111");
  unsigned int result = bit_read_MS (&bitchain);
  if (result == 32767)
    ok ("bit_read_MS - 32767");
  else
    fail ("bit_read_MS");
  bitfree (&bitchain);

  bitchain = strtobt ("11111111"
                      "11111111"
                      "11111111"
                      "01111111");
  result = bit_read_MS (&bitchain);
  if (result == 1073741823)
    ok ("bit_read_MS - 1073741823");
  else
    fail ("bit_read_MS");
  bitfree (&bitchain);
}

static void
bit_read_UMC_tests (void)
{
  Bit_Chain bitchain;
  BITCODE_UMC umc;
  // Handle delta and following address delta from the R2000 object map.
  unsigned char entry[] = { 0xc7, 0xff, 0xff, 0xff, 0xff, 0xff,
                            0xff, 0xff, 0xff, 0x01, 0xf9, 0x4e };
  unsigned char output[sizeof (entry)] = { 0 };
  Bit_Chain map = EMPTY_CHAIN (sizeof (entry));
  const BITCODE_UMC delta = UINT64_C (0xFFFFFFFFFFFFFFC7);

#define test_UMC(s, x)                                                        \
  bitchain = strtobt (s);                                                     \
  umc = bit_read_UMC (&bitchain);                                             \
  if (umc == x)                                                               \
    ok ("bit_read_UMC - " FORMAT_UMC, (BITCODE_UMC)x);                        \
  else                                                                        \
    fail ("bit_read_UMC " FORMAT_UMC " != " FORMAT_UMC, umc, (BITCODE_UMC)x); \
  bitfree (&bitchain)

  test_UMC ("00000000", 0x0);
  test_UMC ("01111111", 0x7F);
  test_UMC ("11100101"
            "10001110"
            "00100110",
            0x98765);
  test_UMC ("11010010"
            "11101100"
            "10101001"
            "11110010"
            "10010010"
            "10100010"
            "00000001",
            0x5112E4A7652);
  test_UMC ("11111111"
            "11111111"
            "11111111"
            "11111111"
            "11111111"
            "11111111"
            "11111111"
            "01111111",
            0xFFFFFFFFFFFFFF);
  test_UMC ("11111111"
            "11111111"
            "11111111"
            "11111111"
            "11111111"
            "11111111"
            "11111111"
            "11111111"
            "01111111",
            0x7FFFFFFFFFFFFFFF);
  test_UMC ("11111111"
            "11111111"
            "11111111"
            "11111111"
            "11111111"
            "11111111"
            "11111111"
            "11111111"
            "11111111"
            "00000001",
            UINT64_MAX);

  map.chain = entry;
  map.opts = loglevel;
  umc = bit_read_UMC (&map);
  if (umc == delta && map.byte == 10 && bit_read_MC (&map) == -1913)
    ok ("bit_read_UMC preserves the following MC");
  else
    fail ("bit_read_UMC preserves the following MC");

  map.chain = output;
  map.byte = 0;
  bit_write_UMC (&map, delta);
  if (map.byte == 10 && !memcmp (output, entry, 10))
    ok ("bit_write_UMC 64-bit handle delta");
  else
    fail ("bit_write_UMC 64-bit handle delta");

  map.chain = entry;
  map.byte = 0;
  map.size = 9;
  if (bit_read_UMC (&map) == 0 && map.byte == 9)
    ok ("bit_read_UMC rejects truncated input");
  else
    fail ("bit_read_UMC rejects truncated input");

  map.byte = 0;
  map.size = sizeof (entry);
  entry[9] = 0x02;
  if (bit_read_UMC (&map) == 0 && map.byte == 10)
    ok ("bit_read_UMC rejects values wider than 64 bits");
  else
    fail ("bit_read_UMC rejects values wider than 64 bits");
}

static void
bit_read_MC_tests (void)
{
  Bit_Chain bitchain;
  BITCODE_MC mc;

#define test_MC(s, x)                                                         \
  bitchain = strtobt (s);                                                     \
  mc = bit_read_MC (&bitchain);                                               \
  if (mc == x)                                                                \
    ok ("bit_read_MC - %d", (BITCODE_MC)x);                                   \
  else                                                                        \
    fail ("bit_read_MC " FORMAT_MC " != " FORMAT_MC, mc, (BITCODE_MC)x);      \
  bitfree (&bitchain)

  test_MC ("00000000", 0);
  test_MC ("00111111", 63);
  test_MC ("01111111", -63);
  test_MC ("11111111"
           "00000000",
           127);
  test_MC ("11111111"
           "01000000",
           -127);
  test_MC ("11111111"
           "00111111",
           8191);
  test_MC ("11111111"
           "01111111",
           -8191);
  test_MC ("11111111"
           "11111111"
           "00000000",
           16383);
  test_MC ("11111111"
           "11111111"
           "01000000",
           -16383);
  test_MC ("11000000"
           "10111011"
           "01111000",
           -925120);
  test_MC ("11111111"
           "11111111"
           "11111111"
           "00111111",
           134217727);
  test_MC ("11111111"
           "11111111"
           "11111111"
           "01111111",
           -134217727);
  test_MC ("11111111"
           "11111111"
           "11111111"
           "11111111",
           268435455);
}

static void
bit_read_modular_checked_tests (void)
{
  unsigned char data[] = { 0x00, 0x80, 0x45, 0xff, 0xff, 0xff, 0xff, 0x00 };
  Bit_Chain dat = EMPTY_CHAIN (sizeof (data));
  BITCODE_UMC umc = 1;
  BITCODE_MC mc = 1;

  dat.chain = data;
  if (bit_read_UMC_checked (&dat, &umc) && umc == 0 && dat.byte == 1)
    ok ("bit_read_UMC_checked accepts zero");
  else
    fail ("bit_read_UMC_checked accepts zero");

  dat.size = 2;
  umc = 1;
  if (!bit_read_UMC_checked (&dat, &umc) && umc == 1 && dat.byte == 2)
    ok ("bit_read_UMC_checked rejects a missing final byte");
  else
    fail ("bit_read_UMC_checked rejects a missing final byte");

  dat.byte = 1;
  if (!bit_read_MC_checked (&dat, &mc) && mc == 1 && dat.byte == 2)
    ok ("bit_read_MC_checked rejects a missing final byte");
  else
    fail ("bit_read_MC_checked rejects a missing final byte");

  dat.byte = 0;
  dat.size = sizeof (data);
  if (bit_read_MC_checked (&dat, &mc) && mc == 0 && dat.byte == 1)
    ok ("bit_read_MC_checked accepts zero");
  else
    fail ("bit_read_MC_checked accepts zero");

  if (bit_read_MC_checked (&dat, &mc) && mc == -640 && dat.byte == 3)
    ok ("bit_read_MC_checked reads a signed value");
  else
    fail ("bit_read_MC_checked reads a signed value");

  dat.byte = 3;
  if (!bit_read_MC_checked (&dat, &mc) && mc == -640 && dat.byte == 7)
    ok ("bit_read_MC_checked respects the four-byte limit");
  else
    fail ("bit_read_MC_checked respects the four-byte limit");

  dat.byte = 3;
  if (bit_read_MC (&dat) == 268435455 && dat.byte == 8)
    ok ("bit_read_MC accepts the same five-byte value");
  else
    fail ("bit_read_MC accepts the same five-byte value");
}

static void
codepage_bounds_tests (void)
{
  /* out-of-range header.codepage (valid 0..CP_ANSI_1258) must be rejected,
     not used to index the 46-entry codepage tables. */
  const Dwg_Codepage bad = (Dwg_Codepage)5000;
  if (dwg_codepage_uc (bad, 0xA0) == 0 && dwg_codepage_wc (bad, 0xA0) == 0
      && !dwg_codepage_isalnum (bad, 0xA0))
    ok ("out-of-range codepage rejected");
  else
    fail ("out-of-range codepage rejected");
}

static void
in_hexbin_tests (void)
{
  Bit_Chain dat = { 0 };
  char hex[] = "0921FFA02921FF302821FF302821FF302821FF30";
  const unsigned char result[]
      = { 0x09, 0x21, 0xFF, 0xA0, 0x29, 0x21, 0xFF, 0x30, 0x28, 0x21,
          0xFF, 0x30, 0x28, 0x21, 0xFF, 0x30, 0x28, 0x21, 0xFF, 0x30 };
  size_t written;
  dat.size = ((sizeof (hex) - 1) / 2);
  dat.chain = calloc (dat.size + 1, 1);
  written = in_hex2bin (dat.chain, hex, dat.size);
  if (written == dat.size && memcmp (dat.chain, result, dat.size) == 0)
    {
      ok ("in_hexbin");
    }
  else
    {
      fail ("in_hexbin \"%.*s\" %" PRIuSIZE " (%" PRIuSIZE ")", (int)written,
            dat.chain, written, dat.size);
      for (size_t i = 0; i < dat.size; i++)
        {
          unsigned char c = bit_read_RC (&dat);
          fprintf (stderr, "0x%02x", c);
        }
      fputs ("", stderr);
    }
  // all valid hex bytes
  memset (dat.chain, 0, dat.size);
  dat.size = 1;
  hex[2] = '\0';
  for (unsigned char c = '0'; c <= '9'; c++)
    {
      hex[0] = (char)c;
      for (unsigned char d = '0'; d <= '9'; d++)
        {
          hex[1] = (char)d;
          if (1 != in_hex2bin (dat.chain, hex, 1)
              || dat.chain[0] != (unsigned char)(((c - '0') << 4) + (d - '0')))
            fail ("in_hexbin \"%c%c\" => %02X", c, d, dat.chain[0]);
        }
    }
  for (unsigned char c = 'A'; c <= 'F'; c++)
    {
      hex[0] = (char)c;
      for (unsigned char d = 'A'; d <= 'F'; d++)
        {
          hex[1] = (char)d;
          if (1 != in_hex2bin (dat.chain, hex, 1)
              || dat.chain[0]
                     != (unsigned char)(((c - 'A' + 10) << 4)
                                        + (d - 'A' + 10)))
            fail ("in_hexbin \"%c%c\" => %02X", c, d, dat.chain[0]);
        }
    }
    // only with DEBUG we can detect wrong chars
#ifndef NDEBUG
  hex[0] = 'g';
  fprintf (stderr,
           "NOTE: ignore the next ERROR Invalid hex string member gF:\n");
  written = in_hex2bin (dat.chain, hex, dat.size);
  if (written == 0)
    ok ("in_hexbin error (ignore the ERROR above)");
  else
    fail ("in_hexbin error");
#endif

  free (dat.chain);
}

int
main (int argc, char const *argv[])
{

  Bit_Chain bitchain;
  BITCODE_BD dbl;
  BITCODE_RLL rll;
  BITCODE_BL bl;
  BITCODE_BS bs;
  BITCODE_MC mc;
  BITCODE_UMC umc;
  size_t pos, size;
  unsigned char sentinel[]
      = { 0xCF, 0x7B, 0x1F, 0x23, 0xFD, 0xDE, 0x38, 0xA9,
          0x5F, 0x7C, 0x68, 0xB8, 0x4E, 0x6D, 0x33, 0x5F };
  loglevel = is_make_silent () ? 0 : 3;

  bit_read_B_tests ();
  bit_write_B_tests ();
  bit_advance_position_tests ();
  bit_read_BB_tests ();
  bit_write_BB_tests ();
#if 0
  bit_read_3B_tests ();
  bit_write_3B_tests ();
#endif
  bit_read_4BITS_tests ();
  bit_write_4BITS_tests ();
  bit_BLL_tests ();
  bit_read_RC_tests ();
  bit_write_RC_tests ();
  bit_RS_tests ();
  bit_RS_BE_tests ();
  bit_BS_tests ();
  bit_BOT_tests ();
  bit_RL_tests ();
  bit_BL_tests ();
  bit_RD_tests ();
  bit_BD_tests ();
  bit_RLL_tests ();
  bit_RLL_BE_tests ();
  bit_utf8_to_TV_tests ();
  bit_utf8_to_TU_tests ();
  bit_TV_to_utf8_tests ();
  codepage_bounds_tests ();
  bit_read_H_tests ();
  bit_write_H_tests ();
  bit_UMC_bug_tests ();
  bit_TF_wrap_tests ();
  bit_ENC_null_handle_tests ();
  bit_read_TV_tests ();
  bit_write_TV_tests ();
  bit_T_tests ();
  bit_read_TF_tests ();
  bit_read_TU_size_tests ();
  bit_write_TF_tests ();
  bit_read_BE_tests ();
  bit_write_BE_tests ();
  bit_read_CMC_tests ();
  bit_read_fixed_tests ();
  bit_read_MS_tests ();
  bit_read_UMC_tests ();
  bit_read_MC_tests ();
  bit_read_modular_checked_tests ();
  in_hexbin_tests ();

  // Prepare the testcase
  bitchain.size = 100;
  bitchain.bit = 0;
  bitchain.byte = 0;
  bitchain.opts = 1;
  bitchain.fh = NULL;
  bitchain.version = bitchain.from_version = R_2000;
  bitchain.codepage = CP_ANSI_1252;
  bitchain.chain = (unsigned char *)calloc (bitchain.size, 1);

  bit_write_RD (&bitchain, 1.2345);
  if (bitchain.byte == 8 && bitchain.bit == 0)
    pass ();
  else
    fail ("bit_write_RD %g @%" PRIuSIZE ".%u", 1.2345, bitchain.byte,
          bitchain.bit);

  bit_set_position (&bitchain, 0);
  // #ifdef WORDS_BIGENDIAN
  //   bit_print (&bitchain, sizeof (double));
  // #endif
  if ((dbl = bit_read_RD (&bitchain)) == 1.2345)
    pass ();
  else
    fail ("bit_read_RD %g != 1.2345", dbl);

  bit_set_position (&bitchain, 1);
  bit_write_RD (&bitchain, 1.2345);
  if (bitchain.byte == 8 && bitchain.bit == 1)
    pass ();
  else
    fail ("bit_write_RD bit=1 %g @%" PRIuSIZE ".%u", 1.2345, bitchain.byte,
          bitchain.bit);

  bit_set_position (&bitchain, 1);
  // #ifdef WORDS_BIGENDIAN
  //   bit_print (&bitchain, sizeof (double));
  // #endif
  if ((dbl = bit_read_RD (&bitchain)) == 1.2345)
    pass ();
  else
    fail ("bit_read_RD bit=1 %g != 1.2345", dbl);

  bit_set_position (&bitchain, 9 * 8); // 9.0
  for (umc = 1; umc <= 0x88000000UL; umc <<= 4)
    {
      umc += 7;
      pos = bit_position (&bitchain);
      bit_write_MC (&bitchain, umc);
      if (bitchain.byte <= 14)
        pass ();
      else
        fail ("bit_write_MC @%" PRIuSIZE ".%u", bitchain.byte, bitchain.bit);

      bit_set_position (&bitchain, pos);
      // bit_print (&bitchain, 5);
      if ((mc = bit_read_MC (&bitchain) == (BITCODE_MC)umc))
        pass ();
      else
        fail ("bit_read_MC " FORMAT_MC, mc);
      bit_set_position (&bitchain, pos);
      // beware of wrap here on 32bit: 0x8777 7777 => 0x7777 7777
      if (umc >= 0x87777777UL)
        break;
    }

  for (umc = 1; umc <= 0x88000000UL; umc <<= 4)
    {
      BITCODE_UMC umc1;
      umc += 7;
      pos = bit_position (&bitchain);
      bit_write_UMC (&bitchain, umc);
      if (bitchain.byte <= 14)
        pass ();
      else
        fail ("bit_write_UMC @%" PRIuSIZE ".%u", bitchain.byte, bitchain.bit);

      bit_set_position (&bitchain, pos);
      // bit_print (&bitchain, 5);
      if ((umc1 = bit_read_UMC (&bitchain) == umc))
        pass ();
      else
        fail ("bit_read_UMC " FORMAT_UMC, umc1);
      bit_set_position (&bitchain, pos);
      // beware of wrap here on 32bit: 0x8777 7777 => 0x7777 7777
      if (umc >= 0x87777777UL)
        break;
    }

  bit_advance_position (&bitchain, 16L);
  bit_write_MS (&bitchain, 5000);
  if (bitchain.byte == 13)
    pass ();
  else
    fail ("bit_write_MS @%" PRIuSIZE ".%u", bitchain.byte, bitchain.bit);

  bit_advance_position (&bitchain, -16L);
  if ((bs = bit_read_MS (&bitchain)) == 5000)
    pass ();
  else
    fail ("bit_read_MS %d", bs);

  bit_advance_position (&bitchain, 199L);
  pos = bit_position (&bitchain);
  bit_write_DD (&bitchain, 1.2345, 1.0);
  if ((bitchain.byte == 42 || bitchain.byte == 46) && bitchain.bit == 1)
    pass ();
  else
    fail ("bit_write_DD @%" PRIuSIZE ".%u", bitchain.byte, bitchain.bit);

  bit_set_position (&bitchain, pos);
  dbl = bit_read_DD (&bitchain, 1.0);
  if (dbl == 1.2345 || fabs (dbl - 1.2345) < 1e-6)
    pass ();
  else
    fail ("bit_read_DD %f", dbl);

  bit_advance_position (&bitchain, 64L);
  pos = bit_position (&bitchain);
  bit_write_BT (&bitchain, 3.0);
  if ((bitchain.byte == 58 || bitchain.byte == 62) && bitchain.bit == 4)
    pass ();
  else
    fail ("bit_write_BT @%" PRIuSIZE ".%u", bitchain.byte, bitchain.bit);

  bit_set_position (&bitchain, pos);
  if ((dbl = bit_read_BT (&bitchain)) == 3.0)
    pass ();
  else
    fail ("bit_read_BT %f", dbl);

/* the bits written before are independent of the host byte order */
#define _CRC 0x141C

  bit_advance_position (&bitchain, -2L);
  {
    uint16_t crc = bit_write_CRC (&bitchain, 0UL, 0x64);
    if (crc == _CRC)
      pass ();
    else
      fail ("bit_write_CRC %X", crc);
  }

  bit_advance_position (&bitchain, -16L);
  if (bit_check_CRC (&bitchain, 0UL, 0x64))
    pass ();
  else
    fail ("bit_check_CRC");

  bit_advance_position (&bitchain, -16L);
  if ((bs = bit_read_CRC (&bitchain)) == _CRC)
    pass ();
  else
    fail ("bit_read_CRC %X", bs);
  bit_advance_position (&bitchain, -16L);

  if ((bs = bit_calc_CRC (0x64, (unsigned char *)&bitchain.chain, 0L)) == 0x64)
    pass ();
  else
    fail ("bit_calc_CRC %X", bs);
  bit_advance_position (&bitchain, 16L);

  bit_set_position (&bitchain, 65 * 8);
  for (int i = 0; i < 6; i++)
    // padding for the T BS, to have aligned strings at 67
    bit_write_B (&bitchain, 0);
  // printf ("@%" PRIuSIZE ".%u\n", bitchain.byte, bitchain.bit);
  pos = bit_position (&bitchain);

  {
    BITCODE_T wstr, tv;
#ifdef WORDS_BIGENDIAN
    BITCODE_TU ws;
#endif
    const uint16_t exp[] = { 'T', 'e', 'i', 'g', 'h', 'a', 0x2122, 0 };
    char *emb = bit_embed_TU ((BITCODE_TU)exp);
    if (strEQc (emb, "Teigha\\U+2122"))
      pass ();
    else
      fail ("bit_embed_TU \"%s\"", emb);
    bitchain.from_version = R_2000;
    bitchain.version = R_2007; // @65.6
    // wlen = 8
    tv = bit_TV_to_T ("Teigha\\U+2122", bitchain.codepage);
    bit_write_T (&bitchain, tv); // convert to unicode
    free (tv);
    // containing the ending 0L
    // printf ("TU @%" PRIuSIZE ".%u\n", bitchain.byte, bitchain.bit);
    if (bitchain.byte == 83 && bitchain.bit == 0 && bitchain.chain[79] == 0x22
        && bitchain.chain[80] == 0x21)
      pass ();
    else
      fail ("bit_write_T => TU %x %x @%" PRIuSIZE ".%u", bitchain.chain[79],
            bitchain.chain[80], bitchain.byte, bitchain.bit);

    bit_set_position (&bitchain, pos);
    // fprintf (stderr, "bit_write_T => TU\n");
    // bit_print (&bitchain, 18);
    bitchain.from_version = R_2007;
    bitchain.version = R_2007;
    wstr = bit_read_T (&bitchain);
#ifdef WORDS_BIGENDIAN
    ws = T_TU (wstr);
#endif
    // printf ("@%" PRIuSIZE ".%u\n", bitchain.byte, bitchain.bit);
    if (bitchain.byte == 83 && bitchain.bit == 0 && T_IS_TU (wstr)
        && wstr->len == 7 && wstr->codepage == CP_UTF16 &&
#ifndef WORDS_BIGENDIAN
        !memcmp (wstr->str, exp, sizeof (exp))
#else
        ws[0] == 'T' && ws[1] == 'e' && ws[6] == 0x2122 && ws[7] == 0
#endif
    )
      pass ();
    else
      {
        fail ("bit_read_T => TU @%" PRIuSIZE ".%u", bitchain.byte,
              bitchain.bit);
#ifdef WORDS_BIGENDIAN
        bit_set_position (&bitchain, pos);
        bit_print (&bitchain, 18);
        fprintf (stderr, "ws[]: %u %u ... %x %u\n", ws[0], ws[1], ws[6],
                 ws[7]);
#endif
      }
    bit_set_position (&bitchain, pos);
    free (wstr);

    // U+2122 is not representable in ISO-8859-7: embedded as \U+2122.
    // r2004+ includes the final \0 in the length.
    bitchain.from_version = R_2007;
    bitchain.version = R_2004;
    bitchain.codepage = CP_ISO_8859_7;
    tv = bit_TU_to_T ((BITCODE_TU)exp);
    bit_write_T (&bitchain, tv); // convert to the codepage via \U+XXXX
    free (tv);
    // printf ("TV @%" PRIuSIZE ".%u\n", bitchain.byte, bitchain.bit);
    if (bitchain.byte == 81 && bitchain.bit == 0)
      pass ();
    else
      fail ("bit_write_T => TV \"%s\" @%" PRIuSIZE ".%u", &bitchain.chain[67],
            bitchain.byte, bitchain.bit);

    bit_set_position (&bitchain, pos);
    bitchain.from_version = R_2000;
    bitchain.version = R_2000;
    tv = bit_read_T (&bitchain); // via bit_read_TV
    // printf ("@%" PRIuSIZE ".%u\n", bitchain.byte, bitchain.bit);
    if (tv && tv->width == 1 && tv->len == 13 && tv->codepage == CP_ISO_8859_7
        && !strcmp (tv->str, "Teigha\\U+2122"))
      pass ();
    else
      {
        size_t pos1;
        fail ("bit_read_T => TV \"%s\" @%" PRIuSIZE ".%u", T_STR (tv),
              bitchain.byte, bitchain.bit);
        pos1 = bit_position (&bitchain);
        bit_set_position (&bitchain, pos);
        bit_print (&bitchain, 16);
        bit_set_position (&bitchain, pos1);
      }
    bitchain.from_version = bitchain.version = R_2004;
    bitchain.codepage = CP_ANSI_1252;
    free (tv);
    free (emb);
  }

  pos = bit_position (&bitchain);
  // printf ("@%" PRIuSIZE ".%u\n", bitchain.byte, bitchain.bit);
  {
    Dwg_Color color;
    bitchain.from_version = bitchain.version = R_2000;
    memset (&color, 0, sizeof (color));
    color.index = 19;
    bit_write_CMC (&bitchain, &bitchain, &color);
    if (bitchain.byte == 82 && bitchain.bit == 2)
      pass ();
    else
      fail ("bit_write_CMC @%" PRIuSIZE ".%u", bitchain.byte, bitchain.bit);
  }
  size = bit_position (&bitchain) - pos;
  if (size == 10)
    pass ();
  else
    fail ("CMC size: %" PRIuSIZE "", size);

  bit_advance_position (&bitchain, -(long)size);
  {
    Dwg_Color color_read;
    bit_read_CMC (&bitchain, &bitchain, &color_read);

    if (color_read.index == 19)
      pass ();
    else
      fail ("bit_read_CMC %d (r2000)", color_read.index);
    free (color_read.name);
    free (color_read.book_name);
  }

  bit_advance_position (&bitchain, -(long)size);
  {
    Dwg_Color color;
    BITCODE_T name = bit_utf8_to_T ("Some color");
    BITCODE_T book_name = bit_utf8_to_T ("DIC(3) Catalog");
    pos = bit_position (&bitchain);
    bitchain.from_version = bitchain.version = R_2004;
    memset (&color, 0, sizeof (color));
    color.index = 19;
    color.rgb = 0xc2ff00ff;
    color.flag = 3; // write both. to skip book set it to NULL
    color.name = name;
    color.book_name = book_name;
    bit_write_CMC (&bitchain, &bitchain, &color);
    if (bitchain.byte == 115 && bitchain.bit == 0)
      pass ();
    else
      fail ("bit_write_CMC (r2004) @%" PRIuSIZE ".%u", bitchain.byte,
            bitchain.bit);

    bit_set_position (&bitchain, pos);
    bit_read_CMC (&bitchain, &bitchain, &color);

    // index is fixed up for dxf
    if (color.rgb == 0xc2ff00ff && color.method == 0xc2 && color.flag == 3
        && bit_eq_T (color.name, "Some color")
        && bit_eq_T (color.book_name, "DIC(3) Catalog"))
      pass ();
    else
      fail ("bit_read_CMC (%d,%x,%d) %s", color.index, color.rgb, color.flag,
            T_STR (color.name));
    free (color.name);
    free (color.book_name);
    free (name);
    free (book_name);
  }

  bitchain.byte++;
  bitchain.bit = 0;
  {
    bit_write_TF (&bitchain, sentinel, 16);
    if (bitchain.chain[--bitchain.byte] == 0x5F)
      pass ();
    else
      fail ("bit_write_sentinel 0x%X", bitchain.chain[bitchain.byte]);
  }

  bitchain.bit = 0;
  bitchain.byte = 0;
  {
    int ret = bit_search_sentinel (&bitchain, sentinel);
    if (bitchain.byte == 132)
      pass ();
    else
      {
        fail ("bit_search_sentinel %" PRIuSIZE "", bitchain.byte);
        bitchain.byte = 150;
      }
  }
  {
    unsigned int check
        = bit_calc_CRC (0xC0C1, (unsigned char *)bitchain.chain, 124L);
    if (check == 0x572B)
      pass ();
    else
      fail ("bit_calc_CRC %04X", check);
  }

  bit_chain_alloc (&bitchain);
  if (bitchain.size == 8292)
    pass ();
  else
    fail ("bit_chain_alloc %" PRIuSIZE, bitchain.size);

  {
    dwg_wchar_t w[] = { 0x4e2d, 0x5fc3, 0x7ebf, 0 };
    unsigned char expect[]
        = { 0xe4, 0xb8, 0xad, 0xe5, 0xbf, 0x83, 0xe7, 0xba, 0xbf, 0 };
    unsigned char *s = (unsigned char *)bit_TU_to_utf8 (w);
    int fails = 0;
    for (unsigned int i = 0; i < sizeof (expect); i++)
      {
        if (s[i] != expect[i])
          {
            fails++;
            fail ("bit_TU_to_utf8 s[%d] %x != %x", i, s[i], expect[i]);
          }
      }
    if (!fails)
      pass ();
    free (s);
  }

  /* Reed-Solomon (255,239) of the r2007+ system pages: up to 8 errors are
     corrected, parity of a short block is that of the zero-padded one */
  {
    unsigned char data[239], blk[255], good[255], padded[239], par1[16],
        par2[16];
    unsigned seed = 12345;
    int round, i, k, err;
    for (round = 0; round < 40; round++)
      {
        const int nerr = round % 9; // 0..8
        for (i = 0; i < 239; i++)
          {
            seed = seed * 1103515245u + 12345u;
            data[i] = (unsigned char)(seed >> 16);
          }
        memcpy (good, data, 239);
        rs_encode_block (good + 239, data, 239);
        memcpy (blk, good, 255);
        for (k = 0; k < nerr; k++)
          {
            seed = seed * 1103515245u + 12345u;
            i = (int)((seed >> 8) % 255);
            while (blk[i] != good[i]) // a position of its own
              i = (i + 1) % 255;
            blk[i] ^= (unsigned char)(1 + (seed >> 24) % 255);
          }
        err = rs_decode_block (blk, 0);
        if ((nerr && err != -1) || (!nerr && err != 0))
          fail ("rs_decode_block fix=0 %d errors: %d", nerr, err);
        err = rs_decode_block (blk, 1);
        if (err != nerr || memcmp (blk, good, 255))
          fail ("rs_decode_block fix=1 %d errors: %d", nerr, err);
        else
          pass ();
      }
    // a block with 9 errors in the same codeword cannot be corrected
    memcpy (blk, good, 255);
    for (i = 0; i < 9; i++)
      blk[i * 27] ^= (unsigned char)(i + 1);
    if (rs_decode_block (blk, 1) == 9)
      fail ("rs_decode_block claims to fix 9 errors");
    else
      pass ();
    // the parity of 100 bytes is the one of the zero-padded 239 bytes
    memset (padded, 0, sizeof padded);
    memcpy (padded, data, 100);
    rs_encode_block (par1, data, 100);
    rs_encode_block (par2, padded, 239);
    if (memcmp (par1, par2, 16))
      fail ("rs_encode_block short block != zero-padded");
    else
      pass ();
  }

  /* The same for the data pages: (255,251), up to 2 errors are corrected */
  {
    unsigned char data[251], good[255], blk[255];
    unsigned seed = 777;
    int round, i, k, err;
    for (round = 0; round < 30; round++)
      {
        const int nerr = round % 3; // 0..2
        for (i = 0; i < 251; i++)
          {
            seed = seed * 1103515245u + 12345u;
            data[i] = (unsigned char)(seed >> 16);
          }
        memcpy (good, data, 251);
        rs_encode_data_block (good + 251, data, 251);
        memcpy (blk, good, 255);
        for (k = 0; k < nerr; k++)
          {
            seed = seed * 1103515245u + 12345u;
            i = (int)((seed >> 8) % 255);
            while (blk[i] != good[i])
              i = (i + 1) % 255;
            blk[i] ^= (unsigned char)(1 + (seed >> 24) % 255);
          }
        err = rs_decode_data_block (blk, 1);
        if (err != nerr || memcmp (blk, good, 255))
          fail ("rs_decode_data_block %d errors: %d", nerr, err);
        else
          pass ();
      }
  }

  free (bitchain.chain);
  return failed;
}
