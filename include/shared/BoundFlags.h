#pragma once
#include "f4_common.h"

struct BoundFlags
{
    char bits;

    BoundFlags() : bits(0) {}
    bool IsActive() const { return (bool)(((uint32_t)bits >> 1) & 1); }
};
