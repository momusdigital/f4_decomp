#pragma once
#include "f4_common.h"

struct Counted {
    char field_00[0x20];
    uint32_t refs;
};
