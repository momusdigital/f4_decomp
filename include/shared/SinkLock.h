#pragma once
#include "f4_common.h"

// Spin lock of the sink: two words zeroed by its constructor.  src: shared BSSpinLock layout
struct SinkLock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    SinkLock() : owningThread(0), lockCount(0) {}
};
