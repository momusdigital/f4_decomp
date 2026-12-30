// Functions of Havok/cloth/cloth/constraint/boneplanes/hclBonePlanesConstraintSetCpu in the original source (src: PDB 1.10.155).
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hclBonePlanesConstraintSetCpu
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hclAction.h"

// @f4 0x141f7ec10  Havok/cloth/cloth/constraint/boneplanes/hclBonePlanesConstraintSetCpu.cpp:62
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_MASKTOCMP_F")
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hclBonePlanesConstraintSetCpu

class hclSimClothData;
class hclClothData;
class hclBuffer;

// src: PDB 1.10.155 (base, m_transforms at its offset; the rest of the layout is unproven)
class hclTransformSet : public hkReferencedObject
{
public:
    hkArray<hkMatrix4f, hkContainerHeapAllocator> m_transforms;
};

// src: PDB 1.10.155 (base, members at their offsets, size 0x1e0; unnamed bytes are gaps named by their offset)
class hclSimClothInstance : public hkReferencedObject
{
public:
    const hclSimClothData* m_simClothData;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_particlePositions;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_particlePositionsPrevious;
    unsigned char unknown038[0x1a8];
};

// src: PDB 1.10.155 (base, members at their offsets, size 0x60)
class hclClothInstance : public hkReferencedObject
{
public:
    const hclClothData* m_clothData;
    unsigned int m_currentState;
    float m_stateTiming;
    hkArray<hclSimClothInstance*, hkContainerHeapAllocator> m_simClothInstances;
    hkArray<hclBuffer*, hkContainerHeapAllocator> m_buffers;
    hkArray<hclTransformSet*, hkContainerHeapAllocator> m_transformSets;
    hkArray<const hclAction*, hkContainerHeapAllocator> m_actions;
};

enum hclConstraintSetType : unsigned int;

// src: PDB 1.10.155 (base, the nested functor and its members, size 0x20)
class hclConstraintSet : public hkReferencedObject
{
public:
    class PreserveVelocityFunctor
    {
    public:
        PreserveVelocityFunctor(hkVector4f& prevPos, const hkVector4f& curPos)
            : m_prevPos(prevPos)
        {
            m_origVel.setSub(curPos, prevPos);
        }

        void updateVelocity(const hkVector4f& curPos)
        {
            m_prevPos.setSub(curPos, m_origVel);
        }

        hkVector4f m_origVel;
        hkVector4f& m_prevPos;
    };

    hkStringPtr m_name;
    hkEnum<hclConstraintSetType, unsigned int> m_type;
};

// src: PDB 1.10.155 (base, the nested struct and its members, members at their offsets, size 0x38)
class hclBonePlanesConstraintSet : public hclConstraintSet
{
public:
    struct BonePlane
    {
        hkVector4f m_planeEquationBone;
        hkUint16 m_particleIndex;
        hkUint16 m_transformIndex;
        float m_stiffness;
        unsigned char unknown018[8];
    };

    template<class VelocityFunctor>
    void applyBonePlanes(hclSimClothInstance* simClothInstance, const hclClothInstance* clothInstance,
                         int index, float constraintStiffness) const;

    hkArray<BonePlane, hkContainerHeapAllocator> m_bonePlanes;
    unsigned int m_transformSetIndex;
};

// src: PC_PDB_2019 0x141f7ec10
template<class VelocityFunctor>
void hclBonePlanesConstraintSet::applyBonePlanes(hclSimClothInstance* simClothInstance, const hclClothInstance* clothInstance,
                                                 int index, float constraintStiffness) const
{
    const int count = m_bonePlanes.getSize();
    const hclTransformSet* transformSet = clothInstance->m_transformSets[m_transformSetIndex];
    hkVector4f* positions = simClothInstance->m_particlePositions.begin();
    hkVector4f* previousPositions = simClothInstance->m_particlePositionsPrevious.begin();
    const BonePlane* bonePlane = m_bonePlanes.begin();
    for (int i = 0; i < count; ++i)
    {
        hkVector4f normal;
        hkVector4f origin = hkVector4f::getZero();
        transformSet->m_transforms[bonePlane->m_transformIndex].transformDirection(bonePlane->m_planeEquationBone, normal);
        transformSet->m_transforms[bonePlane->m_transformIndex].transformPosition(origin, origin);
        hkVector4f& position = positions[bonePlane->m_particleIndex];
        hkVector4f& previousPosition = previousPositions[bonePlane->m_particleIndex];
        VelocityFunctor functor(previousPosition, position);
        hkVector4f relative;
        relative.setSub(position, origin);
        const hkSimdFloat32 distance = relative.dot<3>(normal) + bonePlane->m_planeEquationBone.getComponent(3);
        hkVector4f corrected;
        corrected.setAddMul(position, normal, hkSimdFloat32(constraintStiffness * bonePlane->m_stiffness) * -distance);
        position.setSelect(distance.signBitSet(), corrected, position);
        functor.updateVelocity(position);
        ++bonePlane;
    }
}

template void hclBonePlanesConstraintSet::applyBonePlanes<hclConstraintSet::PreserveVelocityFunctor>(
    hclSimClothInstance* simClothInstance, const hclClothInstance* clothInstance,
    int index, float constraintStiffness) const;
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_MASKTOCMP_F")
