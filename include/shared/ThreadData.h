#pragma once
#include "f4_common.h"
#include "shared/Handler.h"

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};
