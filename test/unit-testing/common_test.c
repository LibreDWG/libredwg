#define COMMON_TEST_C
#include <stdlib.h>
#include <stddef.h>
#include <locale.h>
#include <assert.h>
#include "tests_common.h"
#include "../../src/codepages.h"
#include "../../programs/escape.c"
#ifdef _WIN32
#undef EXPORT
#define EXPORT
GCC31_DIAG_IGNORE(-Wattributes)
#endif
#include "../../src/common.c"

extern unsigned int loglevel;

#include "tests_common.h"

static void
common_memmem_tests (void)
{
  static char *hay = (char *)"0123456789";
  char *needle = (char *)"01";
  void *p;

  // positive
  if (my_memmem (hay, 10, needle, 2) != hay)
    fail ("memmem %s not at 0", needle);
  needle = (char *)"1234567890";
  if (my_memmem (hay, 10, needle, 9) != &hay[1])
    fail ("memmem %s not at 0", needle);
  needle = (char *)"789";
  if ((p = my_memmem (hay, 10, needle, 3)) != &hay[7])
    fail ("memmem %s not at 7 but at %p of %p", needle, p, hay);

  // not found
  needle = (char *)"012344567890";
  if (my_memmem (hay, 10, needle, 11))
    fail ("memmem %s found", needle);
  needle = (char *)"1234456780";
  if (my_memmem (hay, 10, needle, 9))
    fail ("memmem %s found", needle);
  needle = (char *)"7890";
  if (my_memmem (hay, 10, needle, 4))
    fail ("memmem %s found", needle);
  else
    ok ("memmem");
}

// test versions:
// strict ordering of dwg_version
// matching enum <=> release type
static void
common_versions_tests (void)
{
  uint8_t prev_version = 0;
#ifndef _WIN32
  assert (R_AFTER + 1 == ARRAY_SIZE (dwg_versions));
  assert (strEQc (dwg_versions[R_2018].type, "r2018"));
  assert (strEQc (dwg_versions[R_2007].type, "r2007"));
  assert (strEQc (dwg_versions[R_2004].type, "r2004"));
  assert (strEQc (dwg_versions[R_2000].type, "r2000"));
  assert (strEQc (dwg_versions[R_13].type, "r13"));
  assert (strEQc (dwg_versions[R_11].type, "r11"));
  assert (strEQc (dwg_versions[R_2_20].type, "r2.20"));
  assert (strEQc (dwg_versions[R_AFTER].type, "r>2022"));
  assert (!dwg_versions[R_AFTER].hdr);
  if (!failed)
    ok ("dwg_versions messup");

  for (int i = 0; i < R_AFTER; i++)
    {
      const uint8_t dwg_version = dwg_versions[i].dwg_version;
      // strict ordering of dwg_versions
      if (dwg_version < prev_version)
        fail ("dwg_versions[%d].dwg_version %x >= %x", i, dwg_version,
              prev_version);
      prev_version = dwg_version;
    }
  if (!failed)
    ok ("dwg_versions ordered");
#endif // _WIN32

  if (!dwg_version_struct (R_AFTER))
    ok ("!dwg_version_struct (R_AFTER)");
  else
    fail ("!dwg_version_struct (R_AFTER)");

  assert (strEQc (dwg_version_codes (R_2018), "AC1032"));
  assert (strEQc (dwg_version_codes (R_2000), "AC1015"));
  assert (dwg_version_as ("r2000") == R_2000);
  assert (dwg_version_as ("r2018") == R_2018);

  assert (dwg_version_hdr_type ("AC1032") == R_2018);
  assert (dwg_version_hdr_type ("AC1015") == R_2000);
  assert (dwg_version_hdr_type2 ("AC1500", 0x16) == R_2000b);
  assert (dwg_version_hdr_type2 ("AC1016", 0x17) == R_2000i);
  assert (dwg_version_hdr_type2 ("AC1017", 0x17) == R_2000i);
  // R_2004a/b/c are disabled
  assert (dwg_version_hdr_type2 ("AC1018", 0x18) == R_INVALID);
  assert (dwg_version_hdr_type2 ("AC402b", 0) == R_INVALID);
  assert (dwg_version_hdr_type2 ("AC1018", 0x19) == R_2004);
  assert (dwg_version_hdr_type2 ("AC1019", 0x18) == R_INVALID);
  assert (dwg_version_hdr_type2 ("AC1021", 0x1a) == R_2007);
  assert (dwg_version_hdr_type2 ("AC1021", 0x1b) == R_2007);
  assert (dwg_version_hdr_type ("AC1018") == R_2004);

  ok ("versions");
}

// basic sanity: no illegal struct tm fields
static void
common_cvt_TIMEBLL_tests (void)
{
  const unsigned long maxtries = 10000000LU;
  static struct tm tm = { 0 };
  static BITCODE_TIMEBLL date = { 0U, 0U, 0.0 };
  int g_failed = failed;
  failed = 0;
  setlocale (LC_TIME, "en_UK.utf8");

  date.days = 2456795;
  date.ms = 18527023;
  cvt_TIMEBLL (&tm, date);
  if (tm.tm_year + 1900 != 2014)
    fail ("tm.tm_year %d != 2014 with 2456795.18527023", tm.tm_year + 1900);

  // check over- and underflows of each field
  for (unsigned long i = 0; i < maxtries; i++)
    {
      time_t time;
      struct tm tm1;
      char buf[30];
      char buf1[30];

      date.days = rand ();
      date.ms = rand ();
      if (sizeof (long) > sizeof (int))
        {
          date.days |= (uint64_t)rand () << 32;
          date.ms |= (uint64_t)rand () << 32;
        }
      // 2020 is the latest possible year for these tests
      if (date.days > 2459191)
        date.days %= 2459191;
      // 1970 is the oldest possible year for gmtime cross-checks
      if (date.days < 25567)
        date.days += 25567;
      if (date.ms > 24 * 60 * 60 * 1000)
        date.ms %= 24 * 60 * 60 * 1000;

      cvt_TIMEBLL (&tm, date);

      if (tm.tm_mon < 0 || tm.tm_mon > 11)
        fail ("tm.tm_mon %d [0-11] with %u.%u", tm.tm_mon, date.days, date.ms);
      if (tm.tm_mday < 1 || tm.tm_mday > 31)
        fail ("tm.tm_mday %d [1-31] with %u.%u", tm.tm_mday, date.days,
              date.ms);
      if (tm.tm_hour < 0 || tm.tm_hour > 23)
        fail ("tm.tm_hour %d [0-23] with %u.%u", tm.tm_hour, date.days,
              date.ms);
      if (tm.tm_min < 0 || tm.tm_min > 60)
        fail ("tm.tm_min %d [0-60] with %u.%u", tm.tm_min, date.days, date.ms);
      if (tm.tm_sec < 0 || tm.tm_sec > 60)
        fail ("tm.tm_sec %d [0-60] with %u.%u", tm.tm_sec, date.days, date.ms);

#if 0
    // and compare against UTC time
    time = 3600 * (date.days - 25567); // 1970 - 1900 in days => seconds since 1970
    time += (date.ms / 1000);
    tm1 = *gmtime(&time);
    strftime (buf, sizeof (buf), "%F %X", &tm);
    strftime (buf1, sizeof (buf1), "%F %X", &tm1);

    if (tm.tm_year != tm1.tm_year)
      fail ("tm.tm_year %d != %d with %u.%u\n    %s vs %s", tm.tm_year + 1900,
            tm1.tm_year + 1900, date.days, date.ms, buf, buf1);
    if (tm.tm_mon != tm1.tm_mon)
      fail ("tm.tm_mon %d != %d", tm.tm_mon, tm1.tm_mon);
    if (tm.tm_mday != tm1.tm_mday)
      fail ("tm.tm_mday %d != %d", tm.tm_mday, tm1.tm_mday);
    if (tm.tm_hour != tm1.tm_hour)
      fail ("tm.tm_hour %d != %d", tm.tm_hour, tm1.tm_hour);
    if (tm.tm_min != tm1.tm_min)
      fail ("tm.tm_mon %d != %d", tm.tm_mon, tm1.tm_mon);
    if (tm.tm_sec != tm1.tm_sec)
      fail ("tm.tm_sec %d != %d", tm.tm_sec, tm1.tm_sec);
#endif

      if (failed)
        break;
    }

  failed += g_failed;
  if (g_failed == failed)
    ok ("cvt_TIMEBLL");
}

// GH #1719: the timezone offset carries into the days, both ways
static void
common_timebll_add_ms_tests (void)
{
  const BITCODE_TIMEBLL src = { 2454762, 3600000, 0.0 }; // 01:00
  BITCODE_TIMEBLL t;

  timebll_add_ms (&t, &src, -5 * 3600000L);
  if (t.days != 2454761 || t.ms != 72000000
      || t.value != 2454761 + (72000000 / 86400000.0))
    fail ("timebll_add_ms -5h: %u %u", (unsigned)t.days, (unsigned)t.ms);
  else
    ok ("timebll_add_ms -5h");
  timebll_add_ms (&t, &src, 23 * 3600000L + 1800000L);
  if (t.days != 2454763 || t.ms != 1800000)
    fail ("timebll_add_ms +23.5h: %u %u", (unsigned)t.days, (unsigned)t.ms);
  else
    ok ("timebll_add_ms +23.5h");
  timebll_add_ms (&t, &src, 0);
  if (t.days != src.days || t.ms != src.ms)
    fail ("timebll_add_ms 0: %u %u", (unsigned)t.days, (unsigned)t.ms);
  else
    ok ("timebll_add_ms 0");
}

static void
dwg_find_color_index_tests (void)
{
  BITCODE_BL rgb;
  BITCODE_BS ret;

#define test_rgb_case(_rgb, _ret)                                             \
  rgb = _rgb;                                                                 \
  ret = dwg_find_color_index (rgb);                                           \
  if (ret == _ret)                                                            \
    ok ("dwg_find_color_index (0x%0x) -> %u", rgb, ret);                      \
  else                                                                        \
    fail ("dwg_find_color_index (0x%0x) -> %u != %u", rgb, ret, _ret);

  test_rgb_case (0xabff0000, 1);
  test_rgb_case (0xab00ff00, 3);
  test_rgb_case (0xab0000ff, 5);
  test_rgb_case (0xabffffff, 7);
  test_rgb_case (0xabbebebe, 254);
  test_rgb_case (0xab000007, 256);
}

static void
common_strcasecmp_tests (void)
{
  // equal
  if (my_strcasecmp ("abc", "abc") != 0)
    fail ("strcasecmp abc == abc");
  if (my_strcasecmp ("ABC", "abc") != 0)
    fail ("strcasecmp ABC == abc");
  if (my_strcasecmp ("abc", "ABC") != 0)
    fail ("strcasecmp abc == ABC");
  if (my_strcasecmp ("AbC", "aBc") != 0)
    fail ("strcasecmp AbC == aBc");
  if (my_strcasecmp ("", "") != 0)
    fail ("strcasecmp empty == empty");

  // less-than (negative result)
  if (my_strcasecmp ("abc", "abd") >= 0)
    fail ("strcasecmp abc < abd");
  if (my_strcasecmp ("abc", "abcd") >= 0)
    fail ("strcasecmp abc < abcd");
  if (my_strcasecmp ("", "a") >= 0)
    fail ("strcasecmp empty < a");

  // greater-than (positive result)
  if (my_strcasecmp ("abd", "abc") <= 0)
    fail ("strcasecmp abd > abc");
  if (my_strcasecmp ("abcd", "abc") <= 0)
    fail ("strcasecmp abcd > abc");
  if (my_strcasecmp ("a", "") <= 0)
    fail ("strcasecmp a > empty");

  if (!failed)
    ok ("my_strcasecmp");
}

static void
escape_htmlescape_tests (void)
{
  char *s = htmlescape ("'test'&{}", CP_ISO_8859_1); // forces a realloc
  if (strEQc (s, "&#39;test&#39;&amp;&#123;&#125;"))
    pass ();
  else
    fail ("htmlescape => %s", s);
  free (s);

  // to multi-byte
  s = htmlescape ("'%test'&{}", CP_CP864);
  if (strEQc (s, "&#39;&#x66A;test&#39;&amp;&#123;&#125;"))
    pass ();
  else
    fail ("htmlescape CP864 => %s", s);
  free (s);

  // from multi-byte: echo -n "시험" | iconv -f utf-8 -t cp949 | od -t x1
  // to: echo -n "시험" | iconv -f utf-8 -t ucs-2 | od -t x2
  s = htmlescape ("'\xbc\xc3\xc7\xe8", CP_CP949); // "시험"
  if (strEQc (s, "&#39;&#xC14C;&#xD5D8;"))
    pass ();
  else
    fail ("htmlescape CP949 => %s", s);
  free (s);
}

static void
escape_htmlwescape_tests (void)
{
  uint16_t tu[] = { 'T', 'e', 'i', 'g', 'h', 'a', 0x2122, 0 };
  char *s = htmlwescape (tu);
  if (strEQc (s, "Teigha&#x2122;"))
    pass ();
  else
    fail ("htmlwescape => %s", s);
  free (s);
}

static void
escape_mtext_plaintext_tests (void)
{
  static const struct
  {
    const char *in;
    const char *out;
  } cases[] = {
    { "a\\Pb", "a\nb" },
    { "a\\~b", "a b" },
    { "\\H2.5;x", "x" },
    { "\\U+00E4", "\\U+00E4" },
    /* unterminated codes end at the NUL. They must not read past it */
    { "a\\H2.5", "a" },
    { "a\\Fsimplex", "a" },
    { "a\\S1^2", "a" },
    { "x\\p", "x" },
    /* the TrueType font and true color codes, and the { } groups */
    { "{\\fCalibri|b1|i0|c0|p34;DESIGN}", "DESIGN" },
    { "a{\\c16711680;red}b", "aredb" },
    { "\\{x\\}", "{x}" },
  };
  for (unsigned i = 0; i < ARRAY_SIZE (cases); i++)
    {
      // exactly sized, so that ASan sees a read past the terminator
      char *in = strdup (cases[i].in);
      char *out = mtext_plaintext (in);
      if (out && strEQ (out, cases[i].out))
        pass ();
      else
        fail ("mtext_plaintext (\"%s\") => \"%s\", expected \"%s\"",
              cases[i].in, out ? out : "(null)", cases[i].out);
      free (out);
      free (in);
    }
}

/* UTF-8 MTEXT text must pass unchanged through the SVG line escaper and
   the word wrapper, which must not split a multi-byte char. */
static void
escape_mtext_utf8_tests (void)
{
  double num_lines = 0.0;
  char *s = mtext_escape_line ("\xc3\xa4<\xe2\x82\xac"); // ä<€
  if (s && strEQc (s, "\xc3\xa4&lt;\xe2\x82\xac"))
    pass ();
  else
    fail ("mtext_escape_line UTF-8 => %s", s ? s : "(null)");
  free (s);
  // width for 2 chars per line, 4 chars: ä€ äb
  s = mtext_wrap_text ("\xc3\xa4\xe2\x82\xac\xc3\xa4"
                       "b",
                       1.3, 1.0, &num_lines);
  if (s
      && strEQc (s, "\xc3\xa4\xe2\x82\xac\n\xc3\xa4"
                    "b")
      && num_lines == 2.0)
    pass ();
  else
    fail ("mtext_wrap_text UTF-8 => %s, %g lines", s ? s : "(null)",
          num_lines);
  free (s);
}

/* The wide codepage converters had no tables for US-ASCII and ISO-8859-1
   and hit an assertion with chars >= 0x80, e.g. from SVG text. */
static void
codepage_wide_ascii_latin1_tests (void)
{
  if (dwg_codepage_uwc (CP_ISO_8859_1, 0xE4) != 0xE4
      || dwg_codepage_uwc (CP_ISO_8859_1, 0x41) != 0x41
      || dwg_codepage_uwc (CP_ISO_8859_1, 0x1234) != 0
      || dwg_codepage_uwc (CP_US_ASCII, 0xE4) != 0
      || dwg_codepage_uwc (CP_US_ASCII, 0x41) != 0x41
      || dwg_codepage_wc (CP_ISO_8859_1, 0xE4) != 0xE4
      || dwg_codepage_wc (CP_ISO_8859_1, 0x20AC) != 0
      || dwg_codepage_wc (CP_US_ASCII, 0xE4) != 0)
    fail ("codepage_wide_ascii_latin1");
  else
    pass ();
}

int
main (int argc, char const *argv[])
{
  loglevel = is_make_silent () ? 0 : 2;
  common_memmem_tests ();
  common_versions_tests ();
  common_cvt_TIMEBLL_tests ();
  common_timebll_add_ms_tests ();
  dwg_find_color_index_tests ();
  common_strcasecmp_tests ();
  escape_htmlescape_tests ();
  escape_htmlwescape_tests ();
  escape_mtext_plaintext_tests ();
  escape_mtext_utf8_tests ();
  codepage_wide_ascii_latin1_tests ();
  return failed;
}
