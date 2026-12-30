#pragma once
#include "f4_common.h"

struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};
