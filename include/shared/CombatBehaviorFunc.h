#pragma once
#include "f4_common.h"

template <class F>
class CombatBehaviorFunc {
public:
    CombatBehaviorFunc(F f) : func(f) {}
    F func;
};
