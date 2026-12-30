// hclSimClothInstance: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hclContactPointSet.h"
#include "types/hkAabb.h"
#include "types/hkTransformf.h"

class hclCollidable;
class hclCollisionConvexes;
class hclCollisionTriangles;
class hclSimClothData;
class hkReferencedObject;
class hkVector4f;

class hclAction;
class hclBuffer;
class hclSimClothInstance : public hkReferencedObject
{
public:
    virtual ~hclSimClothInstance();
    hkReferencedObject *getConstraintInstanceData(int) const;
    void updateParticlesAabb();
    void updateAabbs();
    void enableCollisionAabbsUpdate(bool);
    const hclCollidable *getRuntimeCollidable(int) const;
    const hclCollidable *getRuntimeCollidable(const char *) const;
    bool isPinchDetectionRequired() const;
    void addLandscapeCollision(hclCollisionTriangles *, hclCollisionConvexes *);
    bool isLandscapeCollisionEnabled() const;

    const hclSimClothData *m_simClothData;   // 0x10
    __declspec(align(8)) uint8_t m_particlePositions[0x10];   // hkArray<hkVector4f,hkContainerHeapAllocator>, 0x18
    __declspec(align(8)) uint8_t m_particlePositionsPrevious[0x10];   // hkArray<hkVector4f,hkContainerHeapAllocator>, 0x28
    __declspec(align(8)) uint8_t m_particleNormals[0x10];   // hkArray<hkVector4f,hkContainerHeapAllocator>, 0x38
    hkAabb m_particlesAabb;   // 0x50
    hkAabb m_collisionParticlesAabb;   // 0x70
    hkAabb m_landscapeCollisionParticlesAabb;   // 0x90
    __declspec(align(8)) uint8_t m_constraintInstanceDatas[0x10];   // hkArray<hclSimClothInstance::ConstraintInstanceData,hkContainerHeapAllocator>, 0xb0
    __declspec(align(8)) uint8_t m_antiPinchConstraintInstanceDatas[0x10];   // hkArray<hclSimClothInstance::ConstraintInstanceData,hkContainerHeapAllocator>, 0xc0
    __declspec(align(8)) uint8_t m_instanceCollidables[0x10];   // hkArray<hclCollidable *,hkContainerHeapAllocator>, 0xd0
    __declspec(align(8)) uint8_t m_worldCollidables[0x10];   // hkArray<hclCollidable const *,hkContainerHeapAllocator>, 0xe0
    hclCollidable *m_landscapePlanes;   // 0xf0
    hclCollisionTriangles *m_landscapeTriangles;   // 0xf8
    hclCollisionConvexes *m_landscapeConvexes;   // 0x100
    float m_lastTimeStepUsed;   // 0x108
    float m_effectiveGlobalDampingInv;   // 0x10c
    __declspec(align(8)) uint8_t m_actions[0x10];   // hkArray<hclAction const *,hkContainerHeapAllocator>, 0x110
    hkTransformf m_previousTransferWorldFromModel;   // 0x120
    hkVector4f *m_forceAccumulator;   // 0x160
    __declspec(align(8)) uint8_t m_allActions[0x10];   // hkArray<hclAction const *,hkContainerHeapAllocator>, 0x168
    __declspec(align(8)) uint8_t m_allActionIds[0x10];   // hkArray<enum hclActionSpuDispatchId,hkContainerHeapAllocator>, 0x178
    hclContactPointSet m_contactPointSet;   // 0x188
    int m_runtimeCollidablesSize;   // 0x1b8
    int m_runtimeCollidablesCapacity;   // 0x1bc
    hclCollidable *m_runtimeCollidables;   // 0x1c0
    bool m_updateCollisionAabbs;   // 0x1c8
    int m_constraintStiffnessModelType;   // 0x1cc
    float m_slowMotionFactor;   // 0x1d0
    float m_worldSteppingFactor;   // 0x1d4
    void *m_overriddenSimulationInfo;   // hclSimClothData::OverridableSimulationInfo *, 0x1d8

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    hclBuffer *createCurrentPositionsPlug();
    hclBuffer *createPreviousPositionsPlug();
    void addAction(const hclAction *);
    void resetSimulationInfo();
    void removeLandscapeCollision();
};   // 0x1e0
