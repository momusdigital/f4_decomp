// Functions of bspathfinding/BSNavmeshBounds in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include "MemoryManager.h"

// @f4 0x142510150  bspathfinding/BSNavmeshBounds.cpp:51
// A 3-component float vector.
struct BoundsCorner {
    BoundsCorner(float value) : x(value), y(value), z(value) {}

    float x, y, z;
};

// An axis-aligned box that starts empty (max below min) so the first point sets both corners.
struct EmptyBoundsBox {
    EmptyBoundsBox();

    BoundsCorner max;
    BoundsCorner min;
    void* first;
    void* last;
    uint32_t count;
};

// src: reasoned name (starts the box inverted at -FLT_MAX/+FLT_MAX and clears the rest)
EmptyBoundsBox::EmptyBoundsBox() : max(-3.402823466e+38f), min(3.402823466e+38f), first(0), last(0), count(0)
{
}
