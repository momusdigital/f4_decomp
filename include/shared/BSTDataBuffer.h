#pragma once
#include "f4_common.h"

template <int N, class Allocator>
class BSTDataBuffer
{
public:
    void* data;             // 0x00
    uint32_t uiCapacity;    // 0x08
    uint32_t uiUnknown;     // 0x0c
};
