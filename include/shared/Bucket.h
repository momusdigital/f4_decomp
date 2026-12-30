#pragma once
#include "f4_common.h"

struct Bucket {
    uint32_t count;        // 00
    uint32_t entries[31];  // 04
};
