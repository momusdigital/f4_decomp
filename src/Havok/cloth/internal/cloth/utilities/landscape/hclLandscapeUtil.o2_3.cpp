// Functions of Havok/cloth/internal/cloth/utilities/landscape/hclLandscapeUtil in the original source (src: PDB 1.10.155).
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hclLandscapeUtil
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkAabb16.h"

// @f4 0x141fb8f90  Havok/cloth/internal/cloth/utilities/landscape/hclLandscapeUtil.cpp:371
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hclLandscapeUtil

// src: PC_PDB_2019, triangle vertex layout
class hclCollisionTriangles
{
public:
    struct Triangle
    {
        hkVector4f m_vertices[3];
    };
};

// src: PC_PDB_2019 0x141fbe170
class hclAabb16Sorter
{
public:
    static void sort(int numAabbs, hkAabb16* __restrict aabbs);
};

extern "C" const __m128 xmm_46fffc0046fffc0046fffc0046fffc00; // quantization scale factor for 16-bit AABB bounds

// src: PC_PDB_2019 0x141fb8f90
void sortTriangleAabbs(const hkAabb& aabb_cloth,
                       const hclCollisionTriangles::Triangle* __restrict triangles,
                       int numTriangles, hkAabb16* __restrict triangleAabbs)
{
    const hkVector4f clothMin = aabb_cloth.m_min;
    const hkVector4f clothMax = aabb_cloth.m_max;

    unsigned short triangleIndex = 0;
    hkVector4f extents;
    aabb_cloth.getExtents(extents);
    hkVector4f halfExtents;
    aabb_cloth.getHalfExtents(halfExtents);
    const ptrdiff_t primaryAxis = halfExtents.getIndexOfMaxAbsComponent<3>();

    hkVector4f inverseExtents;
    inverseExtents.setReciprocal3(extents);
    hkVector4f quantizationScale;
    quantizationScale.m_quad = _mm_mul_ps(inverseExtents.m_quad, xmm_46fffc0046fffc0046fffc0046fffc00);

    if (numTriangles > 0)
    {
        const ptrdiff_t secondaryAxis = (static_cast<int>(primaryAxis) + 1) % 3;
        const ptrdiff_t tertiaryAxis = (static_cast<int>(primaryAxis) + 2) % 3;
        do
        {
            const ptrdiff_t index = triangleIndex;
            hkAabb bounds;
            bounds.setFromTriangle(triangles[index].m_vertices[0],
                                   triangles[index].m_vertices[1],
                                   triangles[index].m_vertices[2]);
            hkAabb16& quantized = triangleAabbs[index];

            bounds.m_max.setMax(bounds.m_max, clothMin);
            bounds.m_min.setMax(bounds.m_min, clothMin);
            bounds.m_max.setMin(bounds.m_max, clothMax);
            bounds.m_min.setMin(bounds.m_min, clothMax);
            bounds.m_max.sub(clothMin);
            bounds.m_min.sub(clothMin);
            bounds.m_max.mul(quantizationScale);
            bounds.m_min.mul(quantizationScale);

            quantized.m_min[primaryAxis] = static_cast<unsigned short>(bounds.m_min.getComponent<0>().getReal());
            quantized.m_min[secondaryAxis] = static_cast<unsigned short>(bounds.m_min.getComponent<1>().getReal());
            quantized.m_min[tertiaryAxis] = static_cast<unsigned short>(bounds.m_min.getComponent<2>().getReal());
            quantized.m_max[primaryAxis] = static_cast<unsigned short>(static_cast<unsigned short>(bounds.m_max.getComponent<0>().getReal()) + 1);
            quantized.m_max[secondaryAxis] = static_cast<unsigned short>(static_cast<unsigned short>(bounds.m_max.getComponent<1>().getReal()) + 1);
            quantized.m_max[tertiaryAxis] = static_cast<unsigned short>(static_cast<unsigned short>(bounds.m_max.getComponent<2>().getReal()) + 1);
            triangleAabbs[index].m_key = triangleIndex;
            ++triangleIndex;
        }
        while (triangleIndex < numTriangles);
    }

    const ptrdiff_t endIndex = numTriangles;
    triangleAabbs[endIndex].m_min[0] = 0xffff;
    (triangleAabbs + endIndex)[1].m_min[0] = 0xffff;
    triangleAabbs[endIndex + 2].m_min[0] = 0xffff;
    triangleAabbs[endIndex + 3].m_min[0] = 0xffff;
    return hclAabb16Sorter::sort(numTriangles, triangleAabbs);
}
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")
