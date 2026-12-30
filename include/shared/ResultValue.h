#pragma once
#include "f4_common.h"

struct ResultValue
{
    bool flag;
    uint64_t extra;

    explicit ResultValue(bool newFlag) : flag(newFlag) {}
};
