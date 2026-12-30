#include "f4_common.h"

typedef int (__cdecl* _onexit_t)();

// _onexit  src: reasoned (the CRT's exit-function list)
_onexit_t __cdecl onexit(_onexit_t function);

// Registers a function to run at exit; 0 on success, -1 on failure.  src: Microsoft CRT (atexit.c)
int __cdecl atexit(void (__cdecl* func)())
{
    return (onexit((_onexit_t)func) == 0) ? -1 : 0;
}
