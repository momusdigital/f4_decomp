// hclSimClothData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkBool.h"
#include "types/hkStringPtr.h"

class hclAction;
class hclBuffer;
class hclCollidable;
class hclSimClothInstance;
class hkBool;
class hkTransformf;

class hclSimClothData : public hkReferencedObject
{
public:
    virtual ~hclSimClothData();
    void addAction(const hclAction *);
    void addPerInstanceCollidable(const hclCollidable *, hkBool, signed char, float);
    hclSimClothInstance *createInstance(const hkTransformf &) const;
    hclBuffer *createPoseBuffer(unsigned int) const;

    __declspec(align(8)) uint8_t m_simulationInfo[0x20];   // hclSimClothData::OverridableSimulationInfo, 0x10
    hkStringPtr m_name;   // 0x30
    __declspec(align(8)) uint8_t m_particleDatas[0x10];   // hkArray<hclSimClothData::ParticleData,hkContainerHeapAllocator>, 0x38
    __declspec(align(8)) uint8_t m_fixedParticles[0x10];   // hkArray<unsigned short,hkContainerHeapAllocator>, 0x48
    __declspec(align(8)) uint8_t m_triangleIndices[0x10];   // hkArray<unsigned short,hkContainerHeapAllocator>, 0x58
    __declspec(align(8)) uint8_t m_triangleFlips[0x10];   // hkArray<unsigned char,hkContainerHeapAllocator>, 0x68
    float m_totalMass;   // 0x78
    __declspec(align(8)) uint8_t m_collidableTransformMap[0x28];   // hclSimClothData::CollidableTransformMap, 0x80
    __declspec(align(8)) uint8_t m_perInstanceCollidables[0x10];   // hkArray<hclCollidable const *,hkContainerHeapAllocator>, 0xa8
    __declspec(align(8)) uint8_t m_staticConstraintSets[0x10];   // hkArray<hclConstraintSet const *,hkContainerHeapAllocator>, 0xb8
    __declspec(align(8)) uint8_t m_antiPinchConstraintSets[0x10];   // hkArray<hclConstraintSet const *,hkContainerHeapAllocator>, 0xc8
    __declspec(align(8)) uint8_t m_simClothPoses[0x10];   // hkArray<hclSimClothPose const *,hkContainerHeapAllocator>, 0xd8
    __declspec(align(8)) uint8_t m_actions[0x10];   // hkArray<hclAction const *,hkContainerHeapAllocator>, 0xe8
    __declspec(align(8)) uint8_t m_staticCollisionMasks[0x10];   // hkArray<unsigned int,hkContainerHeapAllocator>, 0xf8
    __declspec(align(8)) uint8_t m_perParticlePinchDetectionEnabledFlags[0x10];   // hkArray<hkBool,hkContainerHeapAllocator>, 0x108
    __declspec(align(8)) uint8_t m_collidablePinchingDatas[0x10];   // hkArray<hclSimClothData::CollidablePinchingData,hkContainerHeapAllocator>, 0x118
    unsigned short m_minPinchedParticleIndex;   // 0x128
    unsigned short m_maxPinchedParticleIndex;   // 0x12a
    unsigned int m_maxCollisionPairs;   // 0x12c
    float m_maxParticleRadius;   // 0x130
    __declspec(align(4)) uint8_t m_landscapeCollisionData[0x14];   // hclSimClothData::LandscapeCollisionData, 0x134
    unsigned int m_numLandscapeCollidableParticles;   // 0x148
    hkBool m_doNormals;   // 0x14c
    __declspec(align(8)) uint8_t m_transferMotionData[0x30];   // hclSimClothData::TransferMotionData, 0x150

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void disableTransferMotion();
};   // 0x180
