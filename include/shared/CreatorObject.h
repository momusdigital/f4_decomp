#pragma once
#include "f4_common.h"

// Auto-registering creator: only the vtable pointer is touched here.
struct CreatorObject {
    void* vtable;
};
