#pragma once
#include "f4_common.h"

// Bound native method: the target object derives from two bases, so the stored member pointer carries a this adjustment.
struct NativeBaseA
{
    virtual ~NativeBaseA();
};
