// Native Linux: the C library's <stdio.h> plus the Visual C++ names the source uses. Declarations only; nothing implements them yet.
#pragma once
#include_next <stdio.h>
#include <stdarg.h>
#ifdef __cplusplus
extern "C" {
#endif
int sprintf_s(char *, size_t, const char *, ...);
int _snprintf(char *, size_t, const char *, ...);
int _vsnprintf(char *, size_t, const char *, va_list);
int _vsnprintf_s(char *, size_t, size_t, const char *, va_list);
int _fseeki64(FILE *, long, int);
long _ftelli64(FILE *);
#ifdef __cplusplus
}
#endif
