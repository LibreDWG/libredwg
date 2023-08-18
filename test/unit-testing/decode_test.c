#define DECODE_TEST_C
#define _DEFAULT_SOURCE 1
#if defined(__linux__)
#  define _GNU_SOURCE 1 /* for memmem on linux */
#endif
#define _BSD_SOURCE 1
#ifdef __STDC_ALLOC_LIB__
#  define __STDC_WANT_LIB_EXT2__ 1 /* for strdup */
#else
#  define _USE_BSD 1
#endif

extern unsigned int loglevel;

#define IS_DECODER
#include <stdlib.h>
#include <stdio.h> // remove
// #include "common.h"
// CLANG_DIAG_IGNORE (-Wpragma-pack)
#include "decode.c"
#include "common.c"
// CLANG_DIAG_RESTORE
#include "tests_common.h"

// from out_json.h
extern int dwg_write_json_dat (Bit_Chain *restrict dat,
                               Dwg_Data *restrict dwg);

/* the test's own loglevel, for its ok/fail lines */
static unsigned int test_loglevel;

static void
read_literal_length_tests (void)
{
  struct _test
  {
    const char *bits;
    unsigned char opcode;
    int result;
  } tests[] = {
    { "00000101", 5, 8 },
    { "00000001", 14, 17 },
    { "1000000010000000", 0xf0, 146 },
  };
  for (int i = 0; i < ARRAY_SIZE (tests); i++)
    {
      Bit_Chain bitchain = strtobt (tests[i].bits);
      int result = read_literal_length (&bitchain, tests[i].opcode);
      if (result == tests[i].result)
        {
          if (i == ARRAY_SIZE (tests) - 1)
            ok ("read_literal_length");
          else
            pass ();
        }
      else
        fail ("read_literal_length [%d]: %d", i, result);
      bitfree (&bitchain);
    }
}

static void
read_compressed_bytes_tests (void)
{
  struct _test
  {
    const char *bits;
    unsigned char opcode;
    unsigned mask;
    int result;
  } tests[] = {
    { "11011101", 5, 7, 7 },
    { "11011101", 5, 1, 3 },
    { "0000000010000000", 4, 1, 386 },
  };
  for (int i = 0; i < ARRAY_SIZE (tests); i++)
    {
      Bit_Chain bitchain = strtobt (tests[i].bits);
      int result
          = read_compressed_bytes (&bitchain, tests[i].opcode, tests[i].mask);
      if (result == tests[i].result)
        {
          if (i == ARRAY_SIZE (tests) - 1)
            ok ("read_compressed_bytes");
          else
            pass ();
        }
      else
        fail ("read_compressed_bytes [%d]: %d", i, result);
      bitfree (&bitchain);
    }
}

static void
two_byte_offset_tests (void)
{
  struct _test
  {
    const char *bits;
    int offset;
    BITCODE_RC result;
  } tests[] = {
    { "1111000000000111", 509, 0xf0 },
    { "1111000000000110", 445, 0xf0 },
    { "1100000000000110", 433, 0xc0 },
  };
  for (int i = 0; i < ARRAY_SIZE (tests); i++)
    {
      Bit_Chain bitchain = strtobt (tests[i].bits);
      int offset = 0;
      BITCODE_RC result = two_byte_offset (&bitchain, 1, &offset);
      if (result == tests[i].result && offset == tests[i].offset)
        {
          if (i == ARRAY_SIZE (tests) - 1)
            ok ("two_byte_offset");
          else
            pass ();
        }
      else
        fail ("two_byte_offset [%d]: %d, 0x%x", i, offset, result);
      bitfree (&bitchain);
    }
}

static void
decompress_R2004_section_tests (void)
{
  int result;
  static Bit_Chain src, dec = { 0 };
  // from example_2004 via DEBUG
  unsigned char comp_auxh_bin[225] = {
    // very bad compression indeed
    0x00, 0x01, 0xff, 0x88, 0x01, 0x21, 0x00, 0x1d, 0x00, 0x19, 0x00, 0x00,
    0x00, 0xff, 0xff, 0xff, 0xff, 0x0f, 0x00, 0x02, 0x00, 0x50, 0x00, 0x01,
    0x16, 0x00, 0x2e, 0x00, 0x5c, 0x00, 0x01, 0x04, 0x00, 0x65, 0x05, 0x5f,
    0x03, 0x02, 0x00, 0x01, 0x58, 0x01, 0xbc, 0x00, 0x00, 0x07, 0x01, 0x00,
    0x00, 0x02, 0x00, 0x07, 0x00, 0xea, 0x74, 0x25, 0x00, 0x9a, 0xe6, 0x33,
    0x04, 0xb0, 0x82, 0x25, 0x00, 0xe0, 0x1c, 0xf7, 0x01, 0xe9, 0x0b, 0x9a,
    0x08, 0x0d, 0x00, 0x54, 0x08, 0x94, 0x03, 0x5c, 0x17, 0x5d, 0x02, 0x11,
    0x50, 0x01, 0x20, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xce, 0x0c,
    0x00, 0x0d, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x11, 0x00, 0x00
  };
  unsigned char decomp_auxh_bin[123]
      = { 0xff, 0x88, 0x01, 0x21, 0x00, 0x1d, 0x00, 0x19, 0x00, 0x00, 0x00,
          0xff, 0xff, 0xff, 0xff, 0x0f, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00,
          0x00, 0x16, 0x00, 0x2e, 0x00, 0x16, 0x00, 0x2e, 0x00, 0x04, 0x00,
          0x65, 0x05, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x01, 0x00, 0x00,
          0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
          0x00, 0x01, 0x00, 0x00, 0x02, 0x00, 0x07, 0x00, 0xea, 0x74, 0x25,
          0x00, 0x9a, 0xe6, 0x33, 0x04, 0xb0, 0x82, 0x25, 0x00, 0xe0, 0x1c,
          0xf7, 0x01, 0xe9, 0x0b, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
          0x00, 0x0d, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00,
          0x00, 0x00, 0x00, 0x00, 0x19, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
          0x00, 0x11, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
          0x00, 0x00 };
  unsigned char comp_ofs_bin[181]
      = { 0x00, 0x04, 0x00, 0x00, 0xff, 0xff, 0x00, 0x00, 0xff, 0xff, 0xb0,
          0x82, 0x25, 0x00, 0xe0, 0x1c, 0xf7, 0x01, 0x00, 0x00, 0x00, 0x00,
          0x04, 0x32, 0x54, 0x01, 0x01, 0x00, 0x00, 0x00, 0x64, 0x8e, 0x01,
          0x00, 0x02, 0x70, 0x02, 0x01, 0xff, 0xff, 0xff, 0xff, 0x74, 0x02,
          0x20, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
          0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
          0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
          0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
          0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
          0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
          0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
          0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
          0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
          0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
          0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0f, 0x14, 0x00, 0x0a,
          0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
          0x00, 0x00, 0x11, 0x00, 0x00 };
  unsigned char decomp_ofs_bin[53]
      = { 0x00, 0x00, 0xff, 0xff, 0x00, 0x00, 0xff, 0xff, 0xb0, 0x82, 0x25,
          0x00, 0xe0, 0x1c, 0xf7, 0x01, 0x00, 0x00, 0x00, 0x00, 0x04, 0x32,
          0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x64, 0x00, 0x00, 0x00,
          0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00,
          0x00, 0xff, 0xff, 0xff, 0xff, 0x00, 0x00, 0x00, 0x00 };

  src.chain = comp_auxh_bin;
  src.size = sizeof comp_auxh_bin;
  src.bit = 0;
  src.byte = 0UL;
  /* The real decoder allocates dec at max_decomp_size (0x7400=29696).
   * auxh: the LZ77 stream ends with a >C 29564 copy at dec[116], giving
   * end=29680 < 29696.  The test was broken: using sizeof(expected)=123
   * caused DWG_ERR_VALUEOUTOFBOUNDS.  Use 29696 like the real decoder. */
  bit_chain_alloc_size (&dec, 29696);
  dec.size = 29696;
  dec.bit = 0;
  dec.byte = 0UL;
  result = decompress_R2004_section (&src, &dec);
  if (result == 0
      && memcmp (dec.chain, decomp_auxh_bin, sizeof decomp_auxh_bin) == 0)
    pass ();
  else
    fail ("decompress_R2004_section auxh %d", result);

  src.chain = comp_ofs_bin;
  src.size = sizeof comp_ofs_bin;
  src.byte = 0;
  /* ofs: the LZ77 stream ends with a >C 30137 copy landing at dec[30192],
   * then 13 literal bytes -> total 30205.  32768 covers both sections. */
  bit_chain_alloc_size (&dec, 32768);
  dec.size = 32768;
  dec.byte = 0;
  result = decompress_R2004_section (&src, &dec);
  if (result == 0
      && memcmp (dec.chain, decomp_ofs_bin, sizeof decomp_ofs_bin) == 0)
    ok ("decompress_R2004_section");
  else
    fail ("decompress_R2004_section ofs %d", result);
}

/* Regression tests for CWE-125 OOB reads in decompress_r2007().
 *
 * Test B: read_literal_length() 0xFFFF tail-walk.
 *   opcode 0x0f enters the length==0x17 path; the 0xff-filled tail keeps
 *   n==0xFFFF in the do/while loop.  Unguarded: walks past the allocation.
 *   With fix: returns DWG_ERR_INTERNALERROR before the first OOB read.
 *
 * Test A: read_instructions() case-0 two-byte read at the buffer boundary.
 *   Stream ends exactly after the instruction opcode (case 0 needs 2 more
 *   bytes that aren't there).  With fix: returns DWG_ERR_INTERNALERROR.
 *
 * Test C: the 0x20 header, which skips two bytes and reads the fourth,
 *   while only src_size < 2 was rejected.  With fix: DWG_ERR_INTERNALERROR.
 *
 * src_size = 8*251 = 2008 mirrors calloc(block_count=8, 251) in
 * read_data_page(); size_comp is an attacker-controlled page-header field.
 */
static void
decompress_r2007_tests (void)
{
  /* Test B */
  {
    const size_t block_count = 8;
    const size_t src_size = block_count * 251; /* 2008 */
    BITCODE_RC *src = (BITCODE_RC *)calloc (block_count, 251);
    BITCODE_RC *dst = (BITCODE_RC *)calloc (1, 1 << 20);
    Bit_Chain in_dat = { 0 }, out_dat = { 0 };
    int r;

    memset (src, 0xff, src_size);
    src[0] = 0x0f; /* read_literal_length: opcode+8==0x17, then 0xff-loop */

    in_dat.chain = src;
    in_dat.size = src_size;
    in_dat.byte = 0;
    out_dat.chain = dst;
    out_dat.size = 1 << 20;
    out_dat.byte = 0;
    r = decompress_r2007 (&in_dat, &out_dat);
    if (r == (int)DWG_ERR_INTERNALERROR)
      pass ();
    else
      fail ("decompress_r2007 B (read_literal_length OOB): r=%d", r);
    free (src);
    free (dst);
  }

  /* Test A */
  {
    /* Stream: opcode 0x02 => literal length 10, 10 literal bytes, then
     * instruction opcode 0x05 (>>4 == 0, needs 2 more bytes) at src_end. */
    const unsigned char stream[]
        = { 0x02, 'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J', 0x05 };
    BITCODE_RC *src = (BITCODE_RC *)calloc (1, sizeof stream);
    BITCODE_RC *dst = (BITCODE_RC *)calloc (1, 4096);
    Bit_Chain in_dat = { 0 }, out_dat = { 0 };
    int r;

    memcpy (src, stream, sizeof stream);

    in_dat.chain = src;
    in_dat.size = (unsigned)sizeof stream;
    in_dat.byte = 0;
    out_dat.chain = dst;
    out_dat.size = 4096;
    out_dat.byte = 0;
    r = decompress_r2007 (&in_dat, &out_dat);
    if (r == (int)DWG_ERR_INTERNALERROR)
      ok ("decompress_r2007 (A read_instructions, B read_literal_length OOB)");
    else
      fail ("decompress_r2007 A (read_instructions OOB): r=%d", r);
    free (src);
    free (dst);
  }

  /* Test C */
  {
    BITCODE_RC *src = (BITCODE_RC *)calloc (1, 2);
    BITCODE_RC *dst = (BITCODE_RC *)calloc (1, 4096);
    int r;

    src[0] = 0x20;
    r = decompress_r2007 (dst, 4096, src, 2, dst + 4096);
    if (r == (int)DWG_ERR_INTERNALERROR)
      ok ("decompress_r2007 C (0x20 header OOB)");
    else
      fail ("decompress_r2007 C (0x20 header OOB): r=%d", r);
    free (src);
    free (dst);
  }
}

/* Regression test for GHSA-pcp5-hv9w-8f78: read_data_section() set the
 * source cursor from an unbounded page->offset (dat->byte = page->offset)
 * without checking it against dat->size. In the uncompressed branch
 * (comp_size == uncomp_size) the guard
 *   uncomp_size > dat->size - dat->byte
 * then underflowed (both size_t) once page->offset > dat->size, letting the
 * following memcpy read past the file buffer. Build a minimal one-page,
 * one-section, uncompressed setup with page->offset past dat->size and
 * confirm it is rejected up front instead of read OOB. */
static void
read_data_section_tests (void)
{
  Bit_Chain dat = { 0 };
  Bit_Chain sec_dat = { 0 };
  unsigned char filebuf[64];
  r2007_page page = { 0 };
  r2007_section_page section_page = { 0 };
  r2007_section_page *pages_arr[1];
  r2007_section section = { 0 };
  int error;

  memset (filebuf, 0, sizeof (filebuf));
  dat.chain = filebuf;
  dat.size = sizeof (filebuf);

  page.id = 1;
  page.size = 32;
  page.offset = dat.size + 1000; /* attacker: past the file buffer */

  section_page.offset = 0; /* dest into decomp: in-bounds */
  section_page.size = 16;
  section_page.id = 1; /* matches page.id */
  section_page.uncomp_size = 16;
  section_page.comp_size
      = 16; /* uncompressed branch: comp_size==uncomp_size */
  pages_arr[0] = &section_page;

  section.data_size = 64; /* max_decomp_size */
  section.num_pages = 1;
  section.type = SECTION_HEADER;
  section.pages = pages_arr;

  error = read_data_section (&sec_dat, &dat, &section, &page, SECTION_HEADER);
  if (error == (int)DWG_ERR_VALUEOUTOFBOUNDS)
    ok ("read_data_section: rejects out-of-bounds page->offset");
  else
    fail ("read_data_section: page->offset OOB not rejected: 0x%x", error);
  free (sec_dat.chain);
}

/* Regression test for GHSA-2m5x-9p64-6m3f: read_2004_compressed_section()
 * computed
 *   max_decomp_size = info->num_sections * info->max_decomp_size;
 * with both factors uint32 (BITCODE_RL) into a uint32_t, wrapping mod 2^32.
 * The old guard checked the WRAPPED value against 0x2f000000 and passed,
 * while a second guard used a non-wrapping int64 product and admitted
 * info->size up to ~4.29e9 -- under-allocating the section buffer while
 * later stamping sec_dat->size from the huge info->size, letting a
 * subsequent sentinel/bit_read_* scan run gigabytes past the allocation.
 * Reproduce the advisory's exact numbers (num_sections=3235,
 * max_decomp_size=0x144400 -> true product 4,296,494,080, 32-bit wrap
 * 1,526,784) and confirm the fixed 64-bit guard rejects it up front,
 * before any allocation or per-section scan happens. */
static void
read_2004_compressed_section_tests (void)
{
  Dwg_Data dwg;
  Bit_Chain dat = { 0 };
  Bit_Chain sec_dat = { 0 };
  Dwg_Section_Info info;
  int error;

  memset (&dwg, 0, sizeof (dwg));
  memset (&info, 0, sizeof (info));
  info.num_sections = 3235;
  info.max_decomp_size = 0x144400;
  info.size = 0xFFFFFFFF;
  info.compressed = 2;
  info.fixedtype = SECTION_CLASSES;
  strcpy (info.name, "AcDb:Classes");
  info.sections = (Dwg_Section **)calloc ((size_t)info.num_sections,
                                          sizeof (Dwg_Section *));

  dwg.header.section_infohdr.num_desc = 1;
  dwg.header.section_info = &info;

  error = read_2004_compressed_section (&dat, &dwg, &sec_dat, SECTION_CLASSES);
  if (error == (int)DWG_ERR_VALUEOUTOFBOUNDS && sec_dat.chain == NULL)
    ok ("read_2004_compressed_section: rejects 32-bit overflow "
        "(num_sections * max_decomp_size)");
  else
    fail ("read_2004_compressed_section: overflow not rejected: err=0x%x "
          "chain=%p",
          error, (void *)sec_dat.chain);
  free (info.sections);
}

/* Regression test for GHSA-6v3v-3gmq-63v4: decode_3dsolid()'s bound check
 *   AVAIL_BITS(dat) > 8 * FIELD_VALUE(block_size[i])
 * multiplied in 32-bit unsigned, wrapping for block_size > 0x1FFFFFFF and
 * bypassing the guard, so FIELD_TFv() then tried to read the attacker's
 * huge block_size from the bitstream -- a heap OOB read that manifested
 * as heap corruption / a double-free during dwg_free cleanup on a crafted
 * DWG. Encode a minimal ACIS v1 3DSOLID prefix (acis_empty=0, unknown=0,
 * version=1, block_size[0]=0x20000000) into a tiny 16-byte Bit_Chain:
 * 8 * 0x20000000 wraps to 0 in 32-bit, so the old check
 * "AVAIL_BITS(dat) > 0" would pass and attempt to read ~512MB past the
 * buffer. Confirm the fix rejects the oversized block_size instead. */
static void
decode_3dsolid_tests (void)
{
  Bit_Chain dat = { 0 };
  Bit_Chain hdl_dat = { 0 };
  Dwg_Object obj;
  Dwg_Entity_3DSOLID _obj;
  int error;

  bitprepare (&dat, 16);
  bit_write_B (&dat, 0);           /* acis_empty = 0 */
  bit_write_B (&dat, 0);           /* unknown = 0 */
  bit_write_BS (&dat, 1);          /* version = 1 (SAT) */
  bit_write_BL (&dat, 0x20000000); /* block_size[0]: overflows *8 in 32-bit */
  dat.bit = 0;
  dat.byte = 0;

  memset (&obj, 0, sizeof (obj));
  memset (&_obj, 0, sizeof (_obj));

  error = decode_3dsolid (&dat, &hdl_dat, &obj, &_obj);
  if (error < DWG_ERR_CRITICAL && _obj.block_size && _obj.block_size[0] == 0)
    ok ("decode_3dsolid: rejects oversized block_size (32-bit *8 overflow)");
  else
    fail ("decode_3dsolid: oversized block_size not rejected: err=0x%x "
          "block_size[0]=%u",
          error, _obj.block_size ? (unsigned)_obj.block_size[0] : ~0u);

  free (_obj.block_size);
  if (_obj.encr_sat_data)
    {
      free (_obj.encr_sat_data[0]);
      free (_obj.encr_sat_data);
    }
  free (_obj.acis_data);
  bitfree (&dat);
}

/* Class objects have separate data and string streams in R2007+. */
static void
class_object_stream_tests (void)
{
  const char *srcdir = getenv ("top_srcdir");
  char path[1024];
  Dwg_Data dwg = { 0 };
  BITCODE_BL i;
  int found = 0;
  int error;

  if (!srcdir)
    srcdir = "../..";
  if (snprintf (path, sizeof (path), "%s/test/test-data/2018/Dynblocks.dwg",
                srcdir)
      >= (int)sizeof (path))
    {
      fail ("class object streams: fixture path too long");
      return;
    }
  error = dwg_read_file (path, &dwg);
  loglevel = test_loglevel; // dwg_read_file sets it from dwg.opts
  for (i = 0; i < dwg.num_objects; i++)
    if (dwg.object[i].handle.value == 0x96
        && dwg.object[i].fixedtype == DWG_TYPE_MATERIAL)
      {
        found = 1;
        break;
      }
  if (error < DWG_ERR_CRITICAL && found)
    ok ("class object streams: MATERIAL handle 96");
  else
    fail ("class object streams: MATERIAL handle 96 missing (error %d)",
          error);
  dwg_free (&dwg);
}

/* The data pages of r2007 DWGs are Reed-Solomon coded. A flipped byte in
   such a page is corrected, the objects are the same as of the clean file. */
static void
r2007_rs_correction_tests (void)
{
  const char *srcdir = getenv ("top_srcdir");
  const char *bad = "decode_test_rs_bad.dwg";
  const long off = 327731; // inside a RS coded data page of example_2007.dwg
  char path[1024];
  Dwg_Data clean = { 0 }, dwg = { 0 };
  FILE *fp;
  unsigned char *buf;
  long size;
  BITCODE_BL i;
  int error1, error2, same = 1;

  if (!srcdir)
    srcdir = "../..";
  if (snprintf (path, sizeof (path), "%s/test/test-data/example_2007.dwg",
                srcdir)
      >= (int)sizeof (path))
    {
      fail ("r2007 RS: fixture path too long");
      return;
    }
  fp = fopen (path, "rb");
  if (!fp)
    {
      fail ("r2007 RS: cannot open %s", path);
      return;
    }
  fseek (fp, 0, SEEK_END);
  size = ftell (fp);
  fseek (fp, 0, SEEK_SET);
  buf = (unsigned char *)malloc (size > 0 ? size : 1);
  if (!buf || size <= off || fread (buf, 1, size, fp) != (size_t)size)
    {
      fail ("r2007 RS: cannot read %s", path);
      fclose (fp);
      free (buf);
      return;
    }
  fclose (fp);
  buf[off] ^= 0x5a;
  fp = fopen (bad, "wb");
  if (!fp || fwrite (buf, 1, size, fp) != (size_t)size)
    {
      fail ("r2007 RS: cannot write %s", bad);
      if (fp)
        fclose (fp);
      free (buf);
      return;
    }
  fclose (fp);
  free (buf);
  error1 = dwg_read_file (path, &clean);
  error2 = dwg_read_file (bad, &dwg);
  loglevel = test_loglevel; // dwg_read_file sets it from dwg.opts
  remove (bad);
  if (error1 >= DWG_ERR_CRITICAL || error2 >= DWG_ERR_CRITICAL
      || clean.num_objects != dwg.num_objects)
    same = 0;
  for (i = 0; same && i < clean.num_objects; i++)
    if (clean.object[i].handle.value != dwg.object[i].handle.value
        || clean.object[i].fixedtype != dwg.object[i].fixedtype)
      same = 0;
  if (same)
    ok ("r2007 RS: a flipped byte in a data page is corrected");
  else
    fail ("r2007 RS: objects differ after a flipped byte (errors 0x%x 0x%x)",
          error1, error2);
  dwg_free (&clean);
  dwg_free (&dwg);
}

/* The classes of r2007 DWGs store dwg_version and maint_version as BL, as
   in r2004 and r2010+. 2007/block_acad2027.dwg is AutoCAD LT 2027's r2007
   save of r2.10/block.dxf: its MLEADERSTYLE class has maint_version 427,
   which a BS reads with the wrong size, and all the classes after it go
   wrong with it. */
static void
r2007_class_versions_test (void)
{
  const char *srcdir = getenv ("top_srcdir");
  static const struct
  {
    const char *dxfname;
    unsigned dwg_version, maint_version, num_instances;
  } want[] = { { "MLEADERSTYLE", 33, 427, 1 },
               { "ACDBSECTIONVIEWSTYLE", 27, 50, 1 },
               { "ACDBDETAILVIEWSTYLE", 33, 427, 1 },
               { "CELLSTYLEMAP", 27, 1, 10 } };
  char path[1024];
  Dwg_Data dwg = { 0 };
  int error, good = 0;
  unsigned i, k;

  if (!srcdir)
    srcdir = "../..";
  if (snprintf (path, sizeof (path),
                "%s/test/test-data/2007/block_acad2027.dwg", srcdir)
      >= (int)sizeof (path))
    {
      fail ("r2007 classes: fixture path too long");
      return;
    }
  error = dwg_read_file (path, &dwg);
  loglevel = test_loglevel; // dwg_read_file sets it from dwg.opts
  if (error >= DWG_ERR_CRITICAL || dwg.num_classes != 10 || !dwg.dwg_class)
    {
      fail ("r2007 classes: %s: error 0x%x, %u classes", path, error,
            (unsigned)dwg.num_classes);
      dwg_free (&dwg);
      return;
    }
  for (k = 0; k < sizeof (want) / sizeof (want[0]); k++)
    for (i = 0; i < dwg.num_classes; i++)
      {
        const Dwg_Class *c = &dwg.dwg_class[i];
        if (c->dxfname && !strcmp (c->dxfname, want[k].dxfname)
            && c->dwg_version == want[k].dwg_version
            && c->maint_version == want[k].maint_version
            && c->num_instances == want[k].num_instances)
          good++;
      }
  if (good == (int)(sizeof (want) / sizeof (want[0])))
    ok ("r2007 classes: BL dwg_version and maint_version (maint 427)");
  else
    fail ("r2007 classes: %d of %u classes read as AutoCAD wrote them", good,
          (unsigned)(sizeof (want) / sizeof (want[0])));
  dwg_free (&dwg);
}

static void
object_map_handle_test (void)
{
  // The R2000 POINT at the end of a wrapped handle delta, including its CRC.
  unsigned char point[]
      = { 0x18, 0x00, 0x46, 0xe5, 0x80, 0x00, 0x00, 0x02, 0x3f, 0xff,
          0xff, 0xff, 0xff, 0xff, 0xff, 0xfe, 0x65, 0x34, 0x21, 0xda,
          0xb8, 0xc1, 0x01, 0x01, 0x44, 0x9c, 0x21, 0xc4 };
  unsigned char delta[]
      = { 0xc7, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x01 };
  const BITCODE_HV handle = UINT64_C (0xFFFFFFFFFFFFFFF9);
  Bit_Chain map = EMPTY_CHAIN (sizeof (delta));

  map.chain = delta;
  for (int i = 0; i < 2; i++)
    {
      Bit_Chain dat = EMPTY_CHAIN (sizeof (point));
      Dwg_Data dwg = { 0 };
      BITCODE_HV map_handle;
      int prescan, error;

      map.byte = 0;
      map_handle = 0x32 + bit_read_UMC (&map);
      dwg.header.version = dwg.header.from_version = R_2000;
      dwg.object_map = hash_new (16);
      dat.version = dat.from_version = R_2000;
      dat.chain = point;
      prescan = dwg_decode_add_object (&dwg, &dat, &dat, 0, 0, 1, map_handle);
      loglevel = test_loglevel;
      if (prescan <= 0 && hash_get (dwg.object_map, handle) == 0
          && (!i || hash_get (dwg.object_map, map_handle) == HASH_NOT_FOUND))
        pass ();
      else
        fail ("Object prescan reads the embedded 64-bit handle");
      error = dwg_decode_add_object (&dwg, &dat, &dat, 0, 0, 2, map_handle);
      loglevel = test_loglevel;
      if (error == (i ? DWG_ERR_INVALIDHANDLE : 0)
          && dwg.object[0].handle.value == handle)
        ok ("Object map %s", i ? "reports a mismatched handle"
                               : "accepts a wrapped handle delta");
      else
        fail ("Object map handle check returned 0x%x", error);
      dwg_free (&dwg);
      delta[0]++;
    }
}

/* The AcDs segment index may be the last segment, encode_acds writes it so
   with blob01 segments. An entry has 12 bytes there. */
static void
acds_segidx_at_end_test (void)
{
  enum
  {
    entries = 100,
    offset = 0x80,
    total = offset + 48 + entries * 12
  };
  unsigned char chain[total] = { 0 };

  for (int i = 0; i < 2; i++)
    {
      Dwg_Data dwg = { 0 };
      Bit_Chain dat = { 0 };
      int error;

      dat.chain = chain;
      dat.size = total;
      dat.version = dat.from_version = R_2013;
      dwg.header.version = dwg.header.from_version = R_2013;
      chain[24] = offset; // segidx_offset
      // num_segidx. The second time more than the bytes left
      chain[32] = i ? entries + 5 : entries;
      memcpy (&chain[offset], "\xac\xd5segidx", 8);
      chain[total - 12] = offset; // the last entry
      chain[total - 4] = 48;
      error = acds_private (&dat, &dwg);
      loglevel = test_loglevel;
      if (i)
        {
          if (error & DWG_ERR_VALUEOUTOFBOUNDS)
            ok ("AcDs segidx past the end is refused");
          else
            fail ("AcDs segidx past the end: error 0x%x", error);
        }
      else if (!error && dwg.acds.segidx
               && dwg.acds.segidx[entries - 1].offset == offset
               && dwg.acds.segidx[entries - 1].size == 48)
        ok ("AcDs segidx at the end of the section");
      else
        fail ("AcDs segidx at the end of the section: error 0x%x", error);
      if (!dwg.acds.segidx)
        dwg.acds.num_segidx = 0; // as read_2004_section_acds
      dwg_free (&dwg);
    }
}

/* A R2018 multi-line ATTRIB with 65536 reactors of its embedded MTEXT, but
   without their handles. They were all read past the handle stream, also
   when the object was freed: with a 32-bit number and a logged error for
   each handle this never ended. GH #1642 */
static void
attrib_mtext_reactors_test (void)
{
  // with its sizes and the CRC
  unsigned char attrib[]
      = { 0x7f, 0x00, 0x23, 0x00, 0x80, 0x4c, 0x65, 0x5a, 0x00, 0x00, 0x87,
          0x7b, 0x26, 0xa6, 0x66, 0x66, 0x66, 0x66, 0x72, 0x4f, 0xc0, 0x00,
          0x00, 0x00, 0x00, 0x00, 0x3e, 0x0f, 0xc0, 0x00, 0x00, 0x00, 0x00,
          0x00, 0x01, 0x10, 0x30, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
          0x0c, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00,
          0x00, 0x00, 0x00, 0x00, 0xf0, 0x3f, 0x00, 0x00, 0x00, 0x00, 0x00,
          0x00, 0x00, 0x00, 0x00, 0x02, 0x80, 0x00, 0x00, 0x10, 0x0a, 0x80,
          0x00, 0x10, 0x04, 0x00, 0x42, 0xd8, 0x80, 0x1b, 0x00, 0x1b, 0xc0,
          0x1a, 0xc0, 0x1b, 0xc0, 0x1d, 0x00, 0x19, 0x40, 0x1a, 0xc0, 0x1c,
          0xc0, 0x1d, 0x00, 0x00, 0x00, 0x10, 0x96, 0x20, 0x06, 0xc0, 0x06,
          0xf0, 0x06, 0xb0, 0x06, 0xf0, 0x07, 0x40, 0x06, 0x10, 0x06, 0x70,
          0x00, 0x00, 0x05, 0x40, 0x1a, 0x88, 0x82, 0x88, 0x88, 0xdb, 0x7f };
  const BITCODE_HV handle = 0x31;
  Bit_Chain dat = EMPTY_CHAIN (sizeof (attrib));
  Dwg_Data dwg = { 0 };
  Dwg_Entity_ATTRIB *_obj = NULL;
  int error;

  dwg.header.version = dwg.header.from_version = R_2018;
  dwg.object_map = hash_new (16);
  dat.version = dat.from_version = R_2018;
  dat.chain = attrib;
  error = dwg_decode_add_object (&dwg, &dat, &dat, 0, 0, 1, handle);
  if (error <= 0)
    error = dwg_decode_add_object (&dwg, &dat, &dat, 0, 0, 2, handle);
  loglevel = test_loglevel;
  if (dwg.num_objects == 1 && dwg.object[0].fixedtype == DWG_TYPE_ATTRIB
      && dwg.object[0].tio.entity)
    _obj = dwg.object[0].tio.entity->tio.ATTRIB;
  if (!_obj || _obj->mtext_type != 2)
    fail ("ATTRIB with an embedded MTEXT: error 0x%x", error);
  else if (error > 0 && (error & DWG_ERR_VALUEOUTOFBOUNDS)
           && !_obj->mtext.num_reactors)
    ok ("ATTRIB rejects MTEXT reactors past the handle stream");
  else
    fail ("ATTRIB reads %u MTEXT reactors past the handle stream, error 0x%x",
          (unsigned)_obj->mtext.num_reactors, error);
  dwg_free (&dwg);
}

static void
section_growth_test (void)
{
  Dwg_Data dwg = { 0 };
  Dwg_Section_Info info = { 0 };
  Dwg_Section *pages[2];
  int error;

  error = add_section (&dwg);
  if (error)
    {
      fail ("Cannot allocate section map");
      return;
    }
  dwg.header.section[0].address = 1234;
  pages[0] = dwg.header.section;
  pages[1] = NULL;
  info.sections = pages;
  info.num_sections = 2;
  dwg.header.section_info = &info;
  dwg.header.section_infohdr.num_desc = 1;
  error = add_section (&dwg);
  if (!error && pages[0] == dwg.header.section && pages[0]->address == 1234
      && !pages[1] && dwg.header.num_sections == 2)
    ok ("Section map growth preserves borrowed page pointers");
  else
    fail ("Section map growth invalidates borrowed page pointers");
  free (dwg.header.section);
}

/* An AcDs section with more than 0x7ff segments, most of them empty. The data
   record of the last segment is read, but not a second datidx segment, and
   the JSON has the datidx only once. */
static void
acds_many_segments_test (void)
{
  enum
  {
    entries = 0x900,
    segidx = 0x80,
    datidx = 0x7000,
    datidx2 = 0x7080,
    data = 0x7100,
    total = 0x9200
  };
  const BITCODE_RL values[][2]
      = { { 24, segidx },  // segidx_offset
          { 32, entries }, // num_segidx
          { 40, 2 },       // datidx_segidx
          // the offsets of the segments
          { segidx + 48 + 12, segidx },
          { segidx + 48 + 2 * 12, datidx },
          { segidx + 48 + 3 * 12, datidx2 },
          { segidx + 48 + (entries - 1) * 12, data },
          { datidx + 48, 1 },           // num_entries
          { datidx + 56, entries - 1 }, // the segment of the record
          { datidx2 + 48, 2 },
          { data + 36, 5 },  // objdata_algn_offset
          { data + 48, 20 }, // the record header, with the handle
          { data + 56, 0x1234 },
          { data + 80, 4 }, // the size and the data
          { data + 84, 0x12345678 } };
  Bit_Chain dat = EMPTY_CHAIN (total);
  Dwg_Data dwg = { 0 };
  int error;

  dat.version = dat.from_version = R_2013;
  dat.chain = (unsigned char *)calloc (total, 1);
  if (!dat.chain)
    {
      fail ("Out of memory");
      return;
    }
  for (size_t i = 0; i < ARRAY_SIZE (values); i++)
    {
      dat.byte = values[i][0];
      bit_write_RL (&dat, values[i][1]);
    }
  memcpy (&dat.chain[segidx], "\254\325segidx", 8);
  memcpy (&dat.chain[datidx], "\254\325datidx", 8);
  memcpy (&dat.chain[datidx2], "\254\325datidx", 8);
  memcpy (&dat.chain[data], "\254\325_data_", 8);
  dat.byte = 0;
  dwg.header.version = dwg.header.from_version = R_2013;
  dwg.object_map = hash_new (16);
  error = acds_private (&dat, &dwg);
  acds_assign_sab (&dwg, &dat, &dwg.acds);
  loglevel = test_loglevel;
  if (!error && dwg.acds.num_records == 1
      && dwg.acds.records[0].handle == 0x1234 && dwg.acds.records[0].size == 4
      && !memcmp (dwg.acds.records[0].data, &dat.chain[data + 84], 4))
    ok ("AcDs record in segment %d", entries - 1);
  else
    fail ("AcDs record in segment %d: error 0x%x, %u records", entries - 1,
          error, (unsigned)dwg.acds.num_records);
  if (dwg.acds.datidx.num_entries == 1)
    ok ("AcDs second datidx is skipped");
  else
    fail ("AcDs datidx with %u entries, not 1",
          (unsigned)dwg.acds.datidx.num_entries);
#ifndef DISABLE_JSON
  {
    Bit_Chain json = { 0 };
    char line[256];
    int found = 0;

    json.version = json.from_version = R_2013;
    json.fh = tmpfile ();
    if (!json.fh)
      fail ("no tmpfile");
    else
      {
        error = dwg_write_json_dat (&json, &dwg);
        rewind (json.fh);
        while (fgets (line, sizeof line, json.fh))
          if (strstr (line, "\"di_unknown\""))
            found++;
        fclose (json.fh);
        if (error < DWG_ERR_CRITICAL && found == 1)
          ok ("AcDs datidx once in the JSON");
        else
          fail ("AcDs datidx %d times in the JSON: error 0x%x", found, error);
      }
  }
#endif
  dwg_free (&dwg);
  free (dat.chain);
}

static void
template_section_growth_test (void)
{
  Dwg_Data dwg = { 0 };
  Dwg_Section_Info infos[2] = { { 0 } };
  Dwg_Section *page;
  Bit_Chain dat = { 0 }, sec_dat = { 0 };
  int saved_teigha = is_teigha;
  int error;

  if (add_section (&dwg))
    {
      fail ("Cannot allocate template regression section map");
      return;
    }
  dwg.header.section[0].address = 1234;
  page = dwg.header.section;
  infos[0].fixedtype = SECTION_TEMPLATE;
  infos[0].size = 4;
  infos[0].unknown = 1;
  infos[1].fixedtype = SECTION_ACDS;
  infos[1].num_sections = 1;
  infos[1].sections = &page;
  dwg.header.section_info = infos;
  dwg.header.section_infohdr.num_desc = 2;
  is_teigha = 1;
  /* Stop at the decompression-size guard, after the real template fixup. */
  error
      = read_2004_compressed_section (&dat, &dwg, &sec_dat, SECTION_TEMPLATE);
  is_teigha = saved_teigha;
  if (error == DWG_ERR_VALUEOUTOFBOUNDS && dwg.header.num_sections == 2
      && infos[0].num_sections == 1
      && infos[0].sections[0] == &dwg.header.section[1]
      && page == dwg.header.section && page->address == 1234)
    ok ("Teigha template growth preserves the later ACDS page");
  else
    fail ("Teigha template growth invalidates section pages");
  free (infos[0].sections);
  free (dwg.header.section);
}

int
main (int argc, char const *argv[])
{
  loglevel = test_loglevel = is_make_silent () ? 0 : 2;

  read_literal_length_tests ();
  read_compressed_bytes_tests ();
  two_byte_offset_tests ();
  decompress_R2004_section_tests ();
  decompress_r2007_tests ();
  read_data_section_tests ();
  read_2004_compressed_section_tests ();
  decode_3dsolid_tests ();
  class_object_stream_tests ();
  r2007_rs_correction_tests ();
  r2007_class_versions_test ();
  object_map_handle_test ();
  acds_segidx_at_end_test ();
  attrib_mtext_reactors_test ();
  section_growth_test ();
  acds_many_segments_test ();
  template_section_growth_test ();

  return numfailed () ? 1 : 0;
}
