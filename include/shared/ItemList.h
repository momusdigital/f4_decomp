#pragma once
#include "f4_common.h"

// A small growable list; the top bit of capacity marks storage that must not be freed.
struct ItemList {
    void* data;             // 0x00
    uint32_t size;          // 0x08
    uint32_t capacity;      // 0x0C
};
