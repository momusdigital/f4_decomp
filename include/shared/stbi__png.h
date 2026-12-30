#pragma once
#include "f4_common.h"
#include "shared/stbi__context.h"

// stb_image PNG decoder state.  src: stb_image
struct stbi__png
{
    stbi__context* s;
    uint8_t* idata;     // 0x08
    uint8_t* expanded;  // 0x10
    uint8_t* out;       // 0x18
};
