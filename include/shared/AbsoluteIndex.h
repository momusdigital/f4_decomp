#pragma once
#include "f4_common.h"

struct AbsoluteIndex {
    long long Index;
    unsigned int Get() const { return static_cast<unsigned int>(Index); }
    bool operator<(unsigned long long other) const
    {
        return Index < 0 ? true : static_cast<unsigned long long>(Index) < other;
    }
};
