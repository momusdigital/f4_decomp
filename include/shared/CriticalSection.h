#pragma once
#include "f4_common.h"

struct CriticalSection
{
    void* debugInfo;
    long lockCount;
    long recursionCount;
    void* owningThread;
    void* lockSemaphore;
    uintptr_t spinCount;
};
