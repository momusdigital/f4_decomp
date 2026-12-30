#pragma once
#include "f4_common.h"

struct BSStream {
    void (**vtbl)(void);
    __forceinline void ReadU32(uint32_t& out) {
        ((void (*)(BSStream*, uint32_t&))vtbl[4])(this, out);
    }
};
