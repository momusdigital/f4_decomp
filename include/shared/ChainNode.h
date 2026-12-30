#pragma once
#include "f4_common.h"

struct ChainNode {
    uint64_t key;
    void* value;
    ChainNode* next;
};
