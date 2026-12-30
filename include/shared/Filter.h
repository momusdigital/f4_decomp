#pragma once
#include "f4_common.h"

struct Filter
{
    char pad00[0x14];
    unsigned int filterInfo;    // 0x14
};
