#pragma once
#include "f4_common.h"

struct CallbackObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};
