#pragma once
#include "f4_common.h"

struct SmallFunctor {
    void** vtable;
    void* allocator;
};
