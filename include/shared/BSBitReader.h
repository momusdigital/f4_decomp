#pragma once
#include "f4_common.h"

// src: reasoned reader for the packed variable user flags
class BSBitReader {
public:
    const uint64_t* words;
    size_t bitOffset;
    size_t consumed;
};
