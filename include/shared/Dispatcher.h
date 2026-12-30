#pragma once
#include "f4_common.h"
#include "shared/DispatchSink.h"

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};
