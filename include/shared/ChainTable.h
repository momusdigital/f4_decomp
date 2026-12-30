#pragma once
#include "f4_common.h"
#include "shared/ChainNode.h"

struct ChainTable {
    uint32_t field_00;
    uint32_t bucket_count;
    uint64_t field_08;
    ChainNode* end_marker;
};
