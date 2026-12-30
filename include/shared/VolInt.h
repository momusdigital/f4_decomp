#pragma once
#include "f4_common.h"

struct VolInt {
    volatile long v;
    VolInt() {}
    explicit VolInt(long x) : v(x) {}
};
