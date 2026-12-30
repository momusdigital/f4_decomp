#pragma once
#include "f4_common.h"

// Compares stack entries by unique ID; vtable set by hand.  src: RTTI (GameScript::UniqueIDCompareFunctor)
struct UniqueIDCompareFunctor {
    const void* vtable;
    uint16_t id;
};
