// Native Linux: Visual C++'s <io.h>, as far as the source uses it. Declarations only.
#pragma once
#include <stdlib.h>
#include <stdio.h>
#ifdef __cplusplus
extern "C" {
#endif
int _close(int);
int _read(int, void *, unsigned int);
int _write(int, const void *, unsigned int);
int _access(const char *, int);
long _get_osfhandle(int);
int _fileno(FILE *);
int _commit(int);
#ifdef __cplusplus
}
#endif
