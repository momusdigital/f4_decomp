#pragma once
#include "f4_common.h"

struct StackBlock {
    uint64_t field_00;
    uint64_t field_08;
    int32_t limit;
    uint32_t field_14;
    char* cursor;
    char* end;
    char* previous;
};
