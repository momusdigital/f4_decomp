#pragma once
#include "f4_common.h"

struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};
