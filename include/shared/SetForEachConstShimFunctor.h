#pragma once
#include "f4_common.h"

template <class F>
struct SetForEachConstShimFunctor {
    SetForEachConstShimFunctor(const F& functor) : pFunctor(&functor) {}

    const F* pFunctor;
};
