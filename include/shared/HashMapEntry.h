#pragma once
#include "f4_common.h"

struct HashMapEntry
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HashMapEntry* next;
};
