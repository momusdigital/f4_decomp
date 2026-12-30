#pragma once
#include "f4_common.h"

struct Batch {
    uint8_t pad_00[0x20];
    uint32_t count;
    uint32_t signalCount;
    uint32_t releaseCount;
};
