#pragma once
#include "f4_common.h"
#include <intrin.h>
#include <new>

struct QueryCollector {
    uint8_t unk00[0x10];
    __m128 m_maxDistance;
};
