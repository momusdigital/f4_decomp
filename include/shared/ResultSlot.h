#pragma once
#include "f4_common.h"
#include "shared/ResultValue.h"

struct ResultSlot
{
    uint32_t flags;  // bit 0: holds a value; bits 1-4: value kind
    uint32_t unknown04;
    uint64_t unknown08;
    ResultValue value;  // 0x10
};
