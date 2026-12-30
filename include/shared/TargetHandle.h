#pragma once
#include "f4_common.h"

// Handle held by the first argument; the predicate may clear the instance.
struct TargetHandle {
    void* instance;
};
