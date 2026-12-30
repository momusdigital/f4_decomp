#pragma once
#include "f4_common.h"
#include "shared/DispatchField.h"

struct DispatchSource
{
    uint8_t unknown000[0x20];
    DispatchField* unknown020;
};
