#pragma once
#include "f4_common.h"

struct CellSet;

struct Area
{
    float x;
    float y;
    uint8_t unknown008[0x8];
    CellSet* cells;
};
