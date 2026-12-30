#pragma once
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "shared/RefOwner.h"

struct RefPtr {
    RefOwner* ptr;

    RefPtr& operator=(RefOwner* newPtr)
    {
        ptr = newPtr;
        if (newPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&newPtr->refCount));
        return *this;
    }

    RefOwner* operator->() const { return ptr; }
};
