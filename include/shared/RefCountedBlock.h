#pragma once
#include "f4_common.h"

// Intrusive reference count of the block released below.
struct RefCountedBlock
{
    volatile long refCount;
};
