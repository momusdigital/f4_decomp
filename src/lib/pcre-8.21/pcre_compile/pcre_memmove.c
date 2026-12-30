#include <stddef.h>

void *pcre_memmove(void *d, const void *s, size_t n)
{
  size_t i;
  unsigned char *dest = (unsigned char *)d;
  const unsigned char *src = (const unsigned char *)s;
  if (dest > src)
  {
    dest += n;
    src += n;
    for (i = 0; i < n; ++i) *(--dest) = *(--src);
    return dest;
  }
  else
  {
    for (i = 0; i < n; ++i) *dest++ = *src++;
    return (void *)(dest - n);
  }
}
