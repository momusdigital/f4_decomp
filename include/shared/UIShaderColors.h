#pragma once
#include "f4_common.h"

struct UIShaderColors {
    UIShaderColors()
        : horizontalRange(0), verticalRange(0), backgroundRedGreen(0), backgroundBlueAlpha(0),
          multiplierRedGreen(0), multiplierBlueAlpha(0), alpha(1.0f), flags(0) {}

    uint64_t horizontalRange;
    uint64_t verticalRange;
    uint64_t backgroundRedGreen;
    uint64_t backgroundBlueAlpha;
    uint64_t multiplierRedGreen;
    uint64_t multiplierBlueAlpha;
    float alpha;
    unsigned int flags;
};
