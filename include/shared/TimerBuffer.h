#pragma once
#include "f4_common.h"
#include "shared/TimerEntry.h"

struct TimerBuffer {
    uint64_t field_00;
    TimerEntry* cursor;
    uint64_t field_10;
    TimerEntry* end;
};
