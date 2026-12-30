#pragma once
#include "f4_common.h"
#include "shared/SetEntry.h"

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};
