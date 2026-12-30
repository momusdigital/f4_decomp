// Native Linux: stand-in for a header inside Visual C++ 2012's own library.
#pragma once
#include <time.h>
#ifdef __cplusplus
extern "C" {
#endif
typedef struct xtime { long sec; int nsec; } xtime;
int xtime_get(xtime *, int);
long _Xtime_get_ticks(void);
#ifdef __cplusplus
}
#endif
