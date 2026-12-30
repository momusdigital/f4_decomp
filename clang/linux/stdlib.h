// Native Linux: the C library's <stdlib.h> plus the Visual C++ names the source uses. Declarations only; nothing implements them yet.
#pragma once
#include_next <stdlib.h>
#include <stddef.h>
#define _countof(a) (sizeof(a) / sizeof((a)[0]))
#ifdef __cplusplus
extern "C" {
#endif
unsigned long _strtoui64(const char *, char **, int);
long _strtoi64(const char *, char **, int);
char *_itoa(int, char *, int);
int _itoa_s(int, char *, size_t, int);
#ifdef __cplusplus
}
#endif
