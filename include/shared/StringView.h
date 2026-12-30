#pragma once
#include "f4_common.h"

struct StringView
{
    const char* data;   // 0x00
    size_t length;      // 0x08
};
