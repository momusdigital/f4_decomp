// Functions of gamebryo/corelibs/nicollision/NiSegment in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141c076a0  gamebryo/corelibs/nicollision/NiSegment.cpp:27
extern "C" bool NiSegment_operator_eq(const float* self, const float* kSegment)
{
    if (self[0] == kSegment[0] &&
        self[1] == kSegment[1] &&
        self[2] == kSegment[2] &&
        self[3] == kSegment[3] &&
        self[4] == kSegment[4] &&
        self[5] == kSegment[5])
    {
        return true;
    }
    return false;
}

// @f4 0x141c076f0  gamebryo/corelibs/nicollision/NiSegment.cpp:33
class NiPoint3 {
public:
    float x, y, z;

    bool operator==(const NiPoint3& rhs) const
    {
        return x == rhs.x && y == rhs.y && z == rhs.z;
    }
};

class NiSegment {
public:
    NiPoint3 origin;
    NiPoint3 direction;

    bool operator==(const NiSegment& rhs) const
    {
        return origin == rhs.origin && direction == rhs.direction;
    }
    bool operator!=(const NiSegment& rhs) const;
};

// src: PC_PDB_2019 0x141c076f0
bool NiSegment::operator!=(const NiSegment& rhs) const
{
    return !(*this == rhs);
}
