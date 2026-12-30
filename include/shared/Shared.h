#pragma once
#include "f4_common.h"

class Shared {
public:
    virtual ~Shared();

    volatile long refCount;  // 08
};
