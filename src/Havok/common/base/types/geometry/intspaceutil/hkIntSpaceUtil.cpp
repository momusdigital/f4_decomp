// Functions of Havok/common/base/types/geometry/intspaceutil/hkIntSpaceUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <windows.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x141699530  Havok/common/base/types/geometry/intspaceutil/hkIntSpaceUtil.cpp:20
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatTwo hkMath_hkSse_floatTwo

extern const float real_38000100;
extern const float real_46fffe00;

class hkIntSpaceUtil
{
public:
    void set(const hkAabb& aabb);

private:
    hkVector4f m_offsetLow;
    hkVector4f m_offsetHigh;
    hkVector4f m_scale;
    hkVector4f m_inverseScale;
    hkAabb m_aabb;
};

// src: PC_PDB_2019 0x141699530
void hkIntSpaceUtil::set(const hkAabb& aabb)
{
    m_aabb = aabb;
    hkVector4f range;
    range.setSub(aabb.m_max, aabb.m_min);
    hkVector4f inverseRange;
    inverseRange.setReciprocal3(range);

    float cells = real_38000100;
    hkVector4f cellSize;
    cellSize.setMul(hkSimdFloat32::fromFloat(cells), range);
    cells = real_46fffe00;
    m_scale.setMul(hkSimdFloat32::fromFloat(cells), inverseRange);
    m_offsetLow.setNeg<4>(aabb.m_min);
    m_offsetHigh.setAdd(cellSize, m_offsetLow);
    m_scale.zeroComponent<3>();
    m_offsetLow.zeroComponent<3>();
    m_offsetHigh.zeroComponent<3>();
    m_inverseScale.setReciprocal4(m_scale);
    m_inverseScale.zeroComponent<3>();
}
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")
