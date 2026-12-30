// Functions of gamebryo/corelibs/nicollision/NiSphere in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>

// @f4 0x141c02630  gamebryo/corelibs/nicollision/NiSphere.cpp:22
extern "C" bool NiSphere_operator_eq(const float* self, const float* kSphere)
{
    if (self[0] == kSphere[0] &&
        self[1] == kSphere[1] &&
        self[2] == kSphere[2] &&
        self[3] == kSphere[3])
    {
        return true;
    }
    return false;
}

// @f4 0x141c02670  gamebryo/corelibs/nicollision/NiSphere.cpp:27
// A four-float vector.  src: reasoned name
struct Vec4 {
    float m_fX, m_fY, m_fZ, m_fW;
};

// Tells whether the two vectors differ.  src: reasoned name
bool NiSphere_operator_ne(const Vec4* a, const Vec4* kSphere)
{
    int nEqual = a->m_fX == kSphere->m_fX && a->m_fY == kSphere->m_fY &&
                 a->m_fZ == kSphere->m_fZ && a->m_fW == kSphere->m_fW;

    return (uint8_t)nEqual == 0;
}
