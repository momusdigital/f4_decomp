#pragma once
#include "f4_common.h"

struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};
