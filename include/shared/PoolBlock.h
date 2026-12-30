#pragma once
#include "f4_common.h"

struct PoolBlock
{
    void* items[32];
    PoolBlock* next;
};
