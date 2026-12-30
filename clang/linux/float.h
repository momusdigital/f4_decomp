// Native Linux: the C library's <float.h> plus the Visual C++ names the source uses. Declarations only; nothing implements them yet.
#pragma once
#include_next <float.h>
#ifdef __cplusplus
extern "C" {
#endif
int _finite(double);
int _isnan(double);
#ifdef __cplusplus
}
#endif
