// Functions of shared/nvflex/Simulation in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "hkPlanarPrelude.h"
#include "hkAabb16.h"

// @f4 0x14026c160  shared/nvflex/simulation.cpp:275
extern float fBS2HkScaleSC_Simulation;          // fBS2HkScaleSC
extern hkQuadReal hkIntSpaceUtil_s_aabb16Max;     // hkIntSpaceUtil::s_aabb16Max
extern hkQuadReal hkIntVector_setConvertF32toS32_two31;     // hkIntVector::setConvertF32toS32 two31


struct hkIntSpaceUtil
{
    hkVector4 m_bitOffsetLow;
    hkVector4 m_bitOffsetHigh;
    hkVector4 m_bitScale;
    hkVector4 m_bitScaleInv;
    hkAabb m_aabb;
};

struct hknpBSWorld
{
    unsigned char m_pad[0x180];
    hkIntSpaceUtil m_intSpaceUtil;
};

const hknpBSWorld* NVFlex_getHavokWorld();

namespace NVFlex
{
class Simulation
{
public:
    hkAabb* computeBounds(hkAabb* bounds, hkAabb16& aabb);

private:
    unsigned char m_pad[0x738];
    NiPoint3* simLower;
    NiPoint3* simUpper;
};
}

// src: PC_PDB_2019 0x14026c160
hkAabb* NVFlex::Simulation::computeBounds(hkAabb* bounds, hkAabb16& aabb)
{
    const hknpBSWorld* world = NVFlex_getHavokWorld();
    if (!world)
        return bounds;

    const float scale = fBS2HkScaleSC_Simulation;

    hkVector4 aabbMin;
    aabbMin.m_quad.m128_f32[0] = scale * simLower->x;
    aabbMin.m_quad.m128_f32[1] = scale * simLower->y;
    aabbMin.m_quad.m128_f32[2] = scale * simLower->z;
    aabbMin.m_quad.m128_f32[3] = 0.0f;

    hkVector4 aabbMax;
    aabbMax.m_quad.m128_f32[0] = scale * simUpper->x;
    aabbMax.m_quad.m128_f32[1] = scale * simUpper->y;
    aabbMax.m_quad.m128_f32[2] = scale * simUpper->z;
    aabbMax.m_quad.m128_f32[3] = 0.0f;

    bounds->m_min = aabbMin;
    bounds->m_max = aabbMax;

    const hkIntSpaceUtil& intSpaceUtil = world->m_intSpaceUtil;

    hkVector4 mi;
    mi.setAdd(intSpaceUtil.m_bitOffsetLow, aabbMin);

    hkVector4 ma;
    ma.setAdd(intSpaceUtil.m_bitOffsetHigh, aabbMax);

    mi.mul(intSpaceUtil.m_bitScale);
    ma.mul(intSpaceUtil.m_bitScale);

    hkVector4 minVal;
    minVal.setZero();

    hkVector4 maxVal;
    maxVal.m_quad = hkIntSpaceUtil_s_aabb16Max;

    mi.setMax(minVal, mi);
    ma.setMax(minVal, ma);

    mi.setMin(maxVal, mi);
    ma.setMin(maxVal, ma);

    hkIntVector imi;
    imi.m_quad = _mm_xor_si128(_mm_cvttps_epi32(mi.m_quad),
                               _mm_castps_si128(_mm_cmple_ps(hkIntVector_setConvertF32toS32_two31, mi.m_quad)));

    hkIntVector ima;
    ima.m_quad = _mm_xor_si128(_mm_cvttps_epi32(ma.m_quad),
                               _mm_castps_si128(_mm_cmple_ps(hkIntVector_setConvertF32toS32_two31, ma.m_quad)));

    ((hkIntVector&)aabb).setConvertU32ToU16(imi, ima);

    return bounds;
}
