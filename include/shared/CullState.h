#pragma once
#include "f4_common.h"

struct CullState {
    bool planes[5];

    CullState()
    {
        planes[0] = false;
        planes[1] = false;
        planes[2] = false;
        planes[3] = false;
        planes[4] = false;
    }
};
