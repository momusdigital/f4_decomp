#pragma once
#include "f4_common.h"

template<class L, class R>
struct ArrayEqualFunctor {
    bool operator()(const L& left, const R& right) const { return left == right; }
};
