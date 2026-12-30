#pragma once
#include "f4_common.h"

struct RefCount {
    virtual void Slot0();
    virtual void DeleteThis();
    volatile long count;
};
