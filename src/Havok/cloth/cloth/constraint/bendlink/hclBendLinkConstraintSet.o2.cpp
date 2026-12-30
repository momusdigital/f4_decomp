// Functions of Havok/cloth/cloth/constraint/bendlink/hclBendLinkConstraintSet in the original source (src: PDB 1.10.155).
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hclBendLinkConstraintSet
#include "f4_common.h"
#include "hkPlanarPrelude.h"
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_hclBendLinkConstraintSet[16*4]; }

// @f4 0x141f799f0  Havok/cloth/cloth/constraint/bendlink/hclBendLinkConstraintSet.cpp:52
#pragma push_macro("HK_MASKTOCMP_F")
// This unit's float comparison mask table, declared 16-byte aligned.
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hclBendLinkConstraintSet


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

// Link member names: the class reflection strings in the executable.
class hclBendLinkConstraintSet
{
public:
    struct Link
    {
        hkUint16 particleA;
        hkUint16 particleB;
        hkReal bendMinLength;
        hkReal stretchMaxLength;
        hkReal bendStiffness;
        hkReal stretchStiffness;
    };
};

// src: PC_PDB_2019 0x141f799f0
void solveBendLinkBatch(int batchSize, hkVector4f* positions, hclSimClothData::ParticleData const* datas,
                        void const* linkData, hkSimdFloat32 const& constraintStiffness)
{
    const hclBendLinkConstraintSet::Link* links = static_cast<const hclBendLinkConstraintSet::Link*>(linkData);
    const hclBendLinkConstraintSet::Link* link = links;
    for (int i = 0; i < batchSize; i++, link++)
    {
        hkMath::prefetch128(&links[i + 4]);
        const hclBendLinkConstraintSet::Link& nextLink = link[2];
        hkMath::prefetch128(&positions[nextLink.particleA]);
        hkMath::prefetch128(&positions[nextLink.particleB]);

        const int particleA = link->particleA;
        const int particleB = link->particleB;

        hkVector4f direction;
        direction.setSub(positions[particleB], positions[particleA]);
        const hkSimdFloat32 lengthSquared = direction.lengthSquared<3>();
        const hkSimdFloat32 invLength = lengthSquared.sqrtInverse<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
        direction.mul(invLength);
        const hkSimdFloat32 length = invLength * lengthSquared;

        // Each particle's inverse mass, broadcast to all four lanes.
        hkVector4f invMassA;
        invMassA.load<4, HK_IO_NATIVE_ALIGNED>(&datas[particleA].m_invMass);
        invMassA.setAll(invMassA.getComponent(0));
        hkVector4f invMassB;
        invMassB.load<4, HK_IO_NATIVE_ALIGNED>(&datas[particleB].m_invMass);
        invMassB.setAll(invMassB.getComponent(0));

        hkVector4f stretchMaxLength;
        stretchMaxLength.setAll(link->stretchMaxLength);
        hkVector4f stretchStiffness;
        stretchStiffness.setAll(link->stretchStiffness);
        hkVector4f bendMinLength;
        bendMinLength.setAll(link->bendMinLength);
        hkVector4f bendStiffness;
        bendStiffness.setAll(link->bendStiffness);
        hkVector4f currentLength;
        currentLength.setAll(length);

        // Push apart below the bend minimum, pull together above the stretch maximum.
        hkVector4f stretch;
        stretch.setSub(currentLength, stretchMaxLength);
        stretch.setMax(hkVector4f::getZero(), stretch);
        hkVector4f bend;
        bend.setSub(bendMinLength, currentLength);
        bend.setMax(hkVector4f::getZero(), bend);
        hkVector4f force;
        force.setMul(stretch, stretchStiffness);
        hkVector4f bendForce;
        bendForce.setMul(bend, bendStiffness);
        force.sub(bendForce);
        force.mul(constraintStiffness);

        hkVector4f correction;
        correction.setMul(direction, force);
        positions[particleA].addMul(correction, invMassA);
        positions[particleB].subMul(correction, invMassB);
    }
}
#pragma pop_macro("HK_MASKTOCMP_F")
