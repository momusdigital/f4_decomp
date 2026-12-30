#pragma once
#include "f4_common.h"
#include "shared/HashEntry.h"

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};
