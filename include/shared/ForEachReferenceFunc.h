#pragma once
#include "f4_common.h"

template<class F> struct ForEachReferenceFunc {
    const F& arFunc;
    ForEachReferenceFunc(const F& f) : arFunc(f) {}
};
