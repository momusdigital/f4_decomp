// Functions of gamebryo/corelibs/niparticle/NiParticleInfo in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141c7fe60  gamebryo/corelibs/niparticle/NiParticleInfo.cpp:61
// One entry of the particle data array of a NiPSysData object: six floats followed by two
// 16-bit values, laid out as the save/load code for the same array writes them.
// src: RTTI (the only caller is a NiPSysData virtual, which walks this array)
struct NiParticleInfo {
    float m_kVelocity_x;
    float m_kVelocity_y;
    float m_kVelocity_z;
    float m_fAge;
    float m_fLifeSpan;
    float m_fLastUpdate;
    uint16_t m_usGeneration;
    uint16_t m_usCode;
};

bool NiParticleInfo_IsEqual(const NiParticleInfo& lhs, const NiParticleInfo& kData)
{
    return lhs.m_kVelocity_x == kData.m_kVelocity_x && lhs.m_kVelocity_y == kData.m_kVelocity_y && lhs.m_kVelocity_z == kData.m_kVelocity_z &&
           lhs.m_fAge == kData.m_fAge && lhs.m_fLifeSpan == kData.m_fLifeSpan && lhs.m_fLastUpdate == kData.m_fLastUpdate &&
           lhs.m_usGeneration == kData.m_usGeneration && lhs.m_usCode == kData.m_usCode;
}
