// Functions of Havok/cloth/internal/cloth/utilities/landscape/hclLandscapeUtil in the original source (src: PDB 1.10.155).
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hclLandscapeUtil
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkAabb16.h"

// @f4 0x141fb9180  Havok/cloth/internal/cloth/utilities/landscape/hclLandscapeUtil.cpp:392
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hclLandscapeUtil
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PC_PDB_2019
class hclSimClothData
{
public:
    struct ParticleData
    {
        float m_mass;
        float m_invMass;
        float m_radius;
        float m_friction;
    };
};

// src: PC_PDB_2019 0x141fbe170
class hclAabb16Sorter
{
public:
    static void sort(int count, hkAabb16* __restrict aabbs);
};

// src: PC_PDB_2019 0x141fb9180
int sortParticleAabbs(const hkAabb& aabb_cloth, const hkAabb& collidableAabb,
                      const hkVector4f* __restrict particlePositions,
                      const hkVector4f* __restrict prevParticlePositions,
                      const hclSimClothData::ParticleData* particleData,
                      const unsigned int* __restrict collisionsMasks, int numParticles,
                      const hkSimdFloat32& collisionTolerance, hkAabb16* __restrict particleAabbs)
{
    int count = 0;
    hkVector4f scale;
    scale.setAll(32766.0f);
    const hkVector4f clothMin = aabb_cloth.m_min;
    const hkVector4f clothMax = aabb_cloth.m_max;

    hkVector4f extent;
    extent.setSub(clothMax, clothMin);
    hkVector4f halfExtent;
    halfExtent.setMul(extent, hkVector4f::getConstant<HK_QUADREAL_INV_2>());
    const int primaryAxis = halfExtent.getMajorAxis3();

    hkVector4f reciprocalExtent;
    reciprocalExtent.setReciprocal3(extent);
    scale.mul(reciprocalExtent);

    unsigned short particleIndex = 0;
    if (particleIndex < numParticles)
    {
        hkAabb16* nextAabb = particleAabbs;
        const hkVector4f colliderMax = collidableAabb.m_max;
        const hkVector4f colliderMin = collidableAabb.m_min;
        do
        {
            const hkVector4f& position = particlePositions[particleIndex];
            const hkVector4fComparison aboveMin = colliderMin.lessEqual(position);
            const hkVector4fComparison belowMax = position.lessEqual(colliderMax);
            hkVector4fComparison contained;
            contained.setAnd(belowMax, aboveMin);
            if (contained.allAreSet<hkVector4ComparisonMask::MASK_XYZ>() &&
                0.0f != particleData[particleIndex].m_invMass &&
                (collisionsMasks[particleIndex] & 0x80000000u))
            {
                const hkVector4f& prevPosition = prevParticlePositions[particleIndex];
                hkVector4f lower;
                hkVector4f upper;
                lower.setMin(position, prevPosition);
                upper.setMax(position, prevPosition);
                lower.setSub(lower, collisionTolerance);
                upper.setAdd(upper, collisionTolerance);
                lower.setMax(lower, clothMin);
                upper.setMax(upper, clothMin);
                lower.setMin(lower, clothMax);
                upper.setMin(upper, clothMax);
                lower.sub(clothMin);
                upper.sub(clothMin);
                lower.mul(scale);
                upper.mul(scale);

                ++count;
                // Q14: Group the signed axis indices before storing either bound.
                const int rotatedAxes[] = {primaryAxis, (primaryAxis + 1) % 3, (primaryAxis + 2) % 3};
                nextAabb->m_min[rotatedAxes[0]] = static_cast<unsigned short>(lower.getComponent<0>().getReal());
                nextAabb->m_min[rotatedAxes[1]] = static_cast<unsigned short>(lower.getComponent<1>().getReal());
                nextAabb->m_min[rotatedAxes[2]] = static_cast<unsigned short>(lower.getComponent<2>().getReal());
                nextAabb->m_max[rotatedAxes[0]] = static_cast<unsigned short>(static_cast<unsigned short>(upper.getComponent<0>().getReal()) + 1);
                nextAabb->m_max[rotatedAxes[1]] = static_cast<unsigned short>(static_cast<unsigned short>(upper.getComponent<1>().getReal()) + 1);
                nextAabb->m_max[rotatedAxes[2]] = static_cast<unsigned short>(static_cast<unsigned short>(upper.getComponent<2>().getReal()) + 1);
                nextAabb++->m_key = particleIndex;
            }
        } while (++particleIndex < numParticles);
    }

    const ptrdiff_t endIndex = count;
    particleAabbs[endIndex].m_min[0] = 0xffff;
    particleAabbs[endIndex + 1].m_min[0] = 0xffff;
    particleAabbs[endIndex + 2].m_min[0] = 0xffff;
    particleAabbs[endIndex + 3].m_min[0] = 0xffff;
    hclAabb16Sorter::sort(count, particleAabbs);
    return count;
}
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")
