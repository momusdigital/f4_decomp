// Functions of Havok/cloth/internal/cloth/constraint/volume/hclVolumeConstraint in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <math.h>

// @f4 0x142011020  Havok/cloth/internal/cloth/constraint/volume/hclVolumeConstraint.cpp:18
// void hclVolumeConstraint::_calculateFramePosition(hkTransformf& instanceTransform, hkVector4f const* positionsIn) const
// src: PC_PDB_2019 0x142011020
struct LocalHkVector4f
{
    __m128 m_quad;
};

struct FrameData
{
    LocalHkVector4f m_frameVector;
    unsigned short m_particleIndex;
    float m_weight;
    char pad[8];
};

struct LocalHkTransformf
{
    LocalHkVector4f m_rotation[3];
    LocalHkVector4f m_translation;
};

struct hclVolumeConstraint
{
    char pad[0x20];
    FrameData* m_frameDatas_m_data;
    int m_frameDatas_m_size;
    int m_frameDatas_m_capacityAndFlags;
    void hclVolumeConstraint_calculateFramePosition(LocalHkTransformf& instanceTransform, const LocalHkVector4f* positionsIn) const;
};

void hclVolumeConstraint::hclVolumeConstraint_calculateFramePosition(LocalHkTransformf& instanceTransform, const LocalHkVector4f* positionsIn) const
{
    const int numFrames = m_frameDatas_m_size;
    const FrameData* fd = m_frameDatas_m_data;
    __m128 pos = _mm_setzero_ps();
    for (int i = 0; i < numFrames; i++, fd++)
    {
        pos = _mm_add_ps(pos, _mm_mul_ps(_mm_set1_ps(fd->m_weight), positionsIn[fd->m_particleIndex].m_quad));
    }
    instanceTransform.m_translation.m_quad = pos;
}
