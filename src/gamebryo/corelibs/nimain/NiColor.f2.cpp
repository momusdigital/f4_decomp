// Functions of gamebryo/corelibs/nimain/NiColor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>

// @f4 0x141ba98e0  gamebryo/corelibs/nimain/NiColor.cpp:47
struct NiColor {
    float r;
    float g;
    float b;
    void Clamp();
};

// src: reasoned; clamps each channel to at most 1. Name unknown.
void NiColor::Clamp()
{
    if (r > 1.0f) {
        r = 1.0f;
    }
    if (g > 1.0f) {
        g = 1.0f;
    }
    if (b > 1.0f) {
        b = 1.0f;
    }
}
