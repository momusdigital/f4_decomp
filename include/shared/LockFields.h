#pragma once
#include "f4_common.h"

struct LockFields {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    LockFields() : owningThread(0), lockCount(0) {}
};
