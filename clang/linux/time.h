// Native Linux: the C library's <time.h> plus the Visual C++ names the source uses. Declarations only; nothing implements them yet.
#pragma once
#include_next <time.h>
#ifdef __cplusplus
extern "C" {
#endif
long _time64(long *);
#ifdef __cplusplus
}
#endif
