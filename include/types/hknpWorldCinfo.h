// hknpWorldCinfo: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkAabb.h"
#include "types/hkBool.h"
#include "types/hkVector4f.h"

class hkBlockStreamAllocator;
class hknpBody;
class hknpConstraint;
class hknpMotion;

struct hknpWorldCinfo
{
public:
    void setBroadPhaseSize(float);
    void setSolverType(int);

    int m_bodyBufferCapacity;   // 0x0
    hknpBody *m_userBodyBuffer;   // 0x8
    int m_motionBufferCapacity;   // 0x10
    hknpMotion *m_userMotionBuffer;   // 0x18
    int m_constraintBufferCapacity;   // 0x20
    hknpConstraint *m_userConstraintBuffer;   // 0x28
    hkBlockStreamAllocator *m_persistentStreamAllocator;   // 0x30
    __declspec(align(8)) uint8_t m_materialLibrary[0x8];   // hkRefPtr<hknpMaterialLibrary>, 0x38
    __declspec(align(8)) uint8_t m_motionPropertiesLibrary[0x8];   // hkRefPtr<hknpMotionPropertiesLibrary>, 0x40
    __declspec(align(8)) uint8_t m_qualityLibrary[0x8];   // hkRefPtr<hknpBodyQualityLibrary>, 0x48
    uint8_t m_simulationType[0x1];   // hkEnum<enum hknpWorldCinfo::SimulationType,unsigned char>, 0x50
    int m_numSplitterCells;   // 0x54
    hkVector4f m_gravity;   // 0x60
    hkBool m_enableContactCaching;   // 0x70
    hkBool m_mergeEventsBeforeDispatch;   // 0x71
    uint8_t m_leavingBroadPhaseBehavior[0x1];   // hkEnum<enum hknpWorldCinfo::LeavingBroadPhaseBehavior,unsigned char>, 0x72
    hkAabb m_broadPhaseAabb;   // 0x80
    __declspec(align(8)) uint8_t m_broadPhaseConfig[0x8];   // hkRefPtr<hknpBroadPhaseConfig>, 0xa0
    __declspec(align(8)) uint8_t m_collisionFilter[0x8];   // hkRefPtr<hknpCollisionFilter>, 0xa8
    __declspec(align(8)) uint8_t m_shapeTagCodec[0x8];   // hkRefPtr<hknpShapeTagCodec>, 0xb0
    float m_collisionTolerance;   // 0xb8
    float m_relativeCollisionAccuracy;   // 0xbc
    hkBool m_enableWeldingForDefaultObjects;   // 0xc0
    hkBool m_enableWeldingForCriticalObjects;   // 0xc1
    float m_solverTau;   // 0xc4
    float m_solverDamp;   // 0xc8
    int m_solverIterations;   // 0xcc
    int m_solverMicrosteps;   // 0xd0
    float m_defaultSolverTimestep;   // 0xd4
    float m_maxApproachSpeedForHighQualitySolver;   // 0xd8
    hkBool m_enableDeactivation;   // 0xdc
    hkBool m_deleteCachesOnDeactivation;   // 0xdd
    int m_largeIslandSize;   // 0xe0
    hkBool m_enableSolverDynamicScheduling;   // 0xe4
    int m_contactSolverType;   // 0xe8
    float m_unitScale;   // 0xec
    hkBool m_applyUnitScaleToStaticConstants;   // 0xf0
};   // 0x100
