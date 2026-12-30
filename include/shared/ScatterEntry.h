#pragma once
#include "f4_common.h"

struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};
