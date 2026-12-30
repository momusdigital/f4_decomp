#pragma once
#include "f4_common.h"

struct Group {
    char pad1[0x78];
    uint32_t count;
    char pad2[0xc];
    uint32_t flags;
    void* array;
    char pad3[0x30];
    uint32_t index;
};
