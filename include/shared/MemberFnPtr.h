#pragma once
#include "f4_common.h"

struct MemberFnPtr {
    void (*fn)(void*, uint32_t&);
    int32_t adj;
};
