#include <stddef.h>

extern const char pcre_posix_names[];
extern const unsigned char pcre_posix_name_lengths[];

int strncmp_2(const char *, const char *, size_t);

int check_posix_name(const unsigned char *ptr, int len)
{
  const char *pn = pcre_posix_names;
  int yield = 0;
  do
  {
    if (len == pcre_posix_name_lengths[yield] &&
        strncmp_2(ptr, pn, len) == 0) return yield;
    pn += pcre_posix_name_lengths[yield] + 1;
    yield++;
  } while (pcre_posix_name_lengths[yield] != 0);
  return -1;
}
