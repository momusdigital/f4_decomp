// Native Linux: Visual C++'s <process.h>, as far as the source uses it. Declarations only.
#pragma once
#ifdef __cplusplus
extern "C" {
#endif
unsigned long _beginthreadex(void *, unsigned int, unsigned int (*)(void *), void *, unsigned int, unsigned int *);
void _endthreadex(unsigned int);
#ifdef __cplusplus
}
#endif
