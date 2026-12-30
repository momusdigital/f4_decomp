#pragma once
#include "f4_common.h"
#include "shared/Vector3.h"

struct SegmentSource {
    char header[8];
    Vector3 origin;
    float extra;
    Vector3 extent;
};
