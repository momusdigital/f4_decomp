#pragma once
#include "f4_common.h"
#include "shared/HandleRefObject.h"

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};
