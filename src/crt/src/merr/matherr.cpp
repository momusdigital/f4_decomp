#include "f4_common.h"

#include <math.h>

// src: reasoned name (the default math error handler of the C runtime, passed to __setusermatherr at startup)
int __cdecl _matherr(struct _exception* pexcept)
{
    return 0;     // the runtime reports the error itself
}
