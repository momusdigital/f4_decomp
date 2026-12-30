#pragma once
#include "f4_common.h"

class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};
