#pragma once
#include "f4_common.h"

struct Writer
{
    uint32_t unk00;
    uint32_t unk04;
    uint8_t* data;
    uint32_t capacity;
    uint32_t used;
};
