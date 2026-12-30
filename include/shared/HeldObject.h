#pragma once
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "shared/RefPtr.h"

struct HeldObject {
    const void* vtable;
    uint32_t refCount;
    RefPtr owner;
    void* value;
};
