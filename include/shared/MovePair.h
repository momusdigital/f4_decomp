#pragma once
#include "f4_common.h"

struct MovePair {
    uint64_t p18;
    uint64_t p20;
    MovePair(MovePair& o)
        : p18(o.p18), p20(o.p20)
    {
        o.p18 = 0;
        o.p20 = 0;
    }
};
