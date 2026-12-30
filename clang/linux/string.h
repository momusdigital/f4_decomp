// Native Linux: the C library's <string.h> plus the Visual C++ names the source uses. Declarations only; nothing implements them yet.
#pragma once
#include_next <string.h>
#include <stddef.h>
#include <wchar.h>
#ifdef __cplusplus
extern "C" {
#endif
typedef int errno_t;
int memcpy_s(void *, size_t, const void *, size_t);
int memmove_s(void *, size_t, const void *, size_t);
int strcpy_s(char *, size_t, const char *);
int strncpy_s(char *, size_t, const char *, size_t);
int strcat_s(char *, size_t, const char *);
int strncat_s(char *, size_t, const char *, size_t);
char *strtok_s(char *, const char *, char **);
int strerror_s(char *, size_t, int);
int _strlwr_s(char *, size_t);
int _strupr_s(char *, size_t);
int _stricmp(const char *, const char *);
int _strnicmp(const char *, const char *, size_t);
int _wcsicmp(const wchar_t *, const wchar_t *);
int _wcsnicmp(const wchar_t *, const wchar_t *, size_t);
int wcscpy_s(wchar_t *, size_t, const wchar_t *);
int wcsncpy_s(wchar_t *, size_t, const wchar_t *, size_t);
int wcscat_s(wchar_t *, size_t, const wchar_t *);
#ifdef __cplusplus
}
#endif
