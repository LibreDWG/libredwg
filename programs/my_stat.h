#ifndef MY_STAT_H
#define MY_STAT_H

#ifdef HAVE_SYS_STAT_H
#  include <sys/stat.h>
#else
#  include <stdint.h>
#  if defined _MSC_VER
struct _stat
#  else
struct stat
#  endif
{
  uint32_t st_dev;
  uint32_t st_ino;
  uint16_t st_mode;
  int16_t st_nlink;
  int16_t st_uid;
  int16_t st_gid;
  uint32_t st_rdev;
  size_t st_size;
  size_t st_atime;
  size_t st_mtime;
  size_t st_ctime;
};
#endif

#if defined _MSC_VER & !defined HAVE_SYS_STAT_H
typedef struct _stat struct_stat_t;
#else
typedef struct stat struct_stat_t;
#endif

#if defined _MSC_VER
#  include <io.h> // _access
#  define access(fn, m) _access (fn, m)
#  ifndef S_ISREG
#    define S_ISREG(m) ((m & 0170000) == _S_IFREG)
#  endif
#  ifndef S_ISDIR
#    define S_ISDIR(m) ((m & 0170000) == _S_IFDIR)
#  endif
#  ifndef W_OK
#    define W_OK 0
#  endif
#endif // _MSC_VER

#include <stdio.h>
#include <string.h>
#include <errno.h>
#include <fcntl.h>
#ifdef HAVE_UNISTD_H
#  include <unistd.h>
#endif
#ifdef _WIN32
#  define lstat stat
#endif
#if defined __GNUC__ || defined __clang__
#  define MY_STAT_FUNC static __attribute__ ((unused))
#else
#  define MY_STAT_FUNC static
#endif

/* The devices which may be written to although they exist */
MY_STAT_FUNC int
is_output_device (const char *restrict filename)
{
#ifdef _WIN32
  return !strcmp (filename, "NUL") || !strcmp (filename, "CON");
#else
  return !strcmp (filename, "/dev/null") || !strcmp (filename, "/dev/stdout");
#endif
}

/* Create a new file, failing with EEXIST when the path exists, also as a
   symlink. Checking with stat before fopen is racy: a symlink planted in
   between would be followed. mode is "wb" or "w+b". */
MY_STAT_FUNC FILE *
fopen_new (const char *restrict filename, const char *restrict mode)
{
  FILE *fp;
  int fd;
  int flags = O_CREAT | O_EXCL | (mode[1] == '+' ? O_RDWR : O_WRONLY);
  if (is_output_device (filename))
    return fopen (filename, mode);
#ifdef O_NOFOLLOW
  flags |= O_NOFOLLOW;
#endif
#ifdef O_BINARY
  flags |= O_BINARY;
#endif
  fd = open (filename, flags, 0666);
  if (fd < 0)
    return NULL;
  fp = fdopen (fd, mode);
  if (!fp)
    close (fd);
  return fp;
}

/* Remove an existing output file, if allowed: only a writable regular
   file, never a directory or symlink. Returns -1 with errno EEXIST without
   overwrite, EPERM if not removable. */
MY_STAT_FUNC int
remove_output (const char *restrict filename, const int overwrite)
{
  struct_stat_t attrib;
  if (is_output_device (filename) || lstat (filename, &attrib))
    return 0; // missing
  if (!overwrite)
    {
      errno = EEXIST;
      return -1;
    }
  if (!S_ISREG (attrib.st_mode) || access (filename, W_OK))
    {
      errno = EPERM;
      return -1;
    }
  /* A file swapped in meanwhile fails in fopen_new with EEXIST */
  return unlink (filename);
}

/* Open the output file for writing, replacing an existing regular file
   only with overwrite. */
MY_STAT_FUNC FILE *
fopen_output (const char *restrict filename, const int overwrite)
{
  if (remove_output (filename, overwrite))
    return NULL;
  return fopen_new (filename, "wb");
}

/* The error message for a failed remove_output or fopen_output */
MY_STAT_FUNC const char *
output_error (void)
{
  return errno == EEXIST ? "File not overwritten, use -y"
         : errno == EPERM ? "Not writable file or symlink"
                          : strerror (errno);
}

#endif // MY_STAT_H
