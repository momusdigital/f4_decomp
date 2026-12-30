#pragma once
#include "f4_common.h"

struct VarType {
    union {
        uint64_t raw64;
        uint32_t raw;
    };
};
