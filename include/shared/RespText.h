#pragma once
#include "f4_common.h"

template<size_t Cap>
struct RespText {
    size_t len;
    char text[Cap];

    void Clear()
    {
        len = 0;
        text[0] = '\0';
    }
};
