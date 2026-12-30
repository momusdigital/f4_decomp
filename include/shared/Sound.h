#pragma once
#include "f4_common.h"

// src: reasoned layout: a float at +0xa4
struct Sound {
    char unk00[0xa4];
    float volume;  // a4
};
