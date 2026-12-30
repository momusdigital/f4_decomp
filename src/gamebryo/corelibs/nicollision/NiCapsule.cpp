// Functions of gamebryo/corelibs/nicollision/NiCapsule in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x141bfe310  gamebryo/corelibs/nicollision/NiCapsule.cpp:22
struct FloatData;

bool NiSegment_operator_eq(const FloatData* self, const FloatData* other);

struct FloatData
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    float value;

    bool NiCapsule_operator_eq(const FloatData* other) const;
};

// Equal when the base data is equal and the values are equal.
bool FloatData::NiCapsule_operator_eq(const FloatData* kCapsule) const
{
    if (NiSegment_operator_eq(this, kCapsule) && value == kCapsule->value)
        return true;
    return false;
}

// @f4 0x141bfe360  gamebryo/corelibs/nicollision/NiCapsule.cpp:28
class NiSegment {
    float origin[3], direction[3];
public:
    bool operator==(const NiSegment&) const;
};
class NiCapsule {
    NiSegment m_kSegment;
    float m_fRadius;
public:
    bool operator==(const NiCapsule& other) const {
        return m_kSegment == other.m_kSegment && m_fRadius == other.m_fRadius;
    }
    bool operator!=(const NiCapsule&) const;
};
// src: PC_PDB_2019 0x141bfe360
bool NiCapsule::operator!=(const NiCapsule& other) const {
    return !(*this == other);
}
