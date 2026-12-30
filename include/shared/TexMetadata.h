#pragma once
#include "f4_common.h"

struct TexMetadata
{
    size_t   width;
    size_t   height;
    size_t   depth;
    size_t   arraySize;
    size_t   mipLevels;
    uint32_t miscFlags;
    int32_t  format;
    int32_t  dimension;
};
