#pragma once
#include "f4_common.h"

struct RefCounted {
    uint8_t unk00[8];
    volatile long refCount;
};
