#pragma once
#include "f4_common.h"

// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock {
    uint32_t writerThread;
    uint32_t lockCount;
};
