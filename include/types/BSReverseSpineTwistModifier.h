// BSReverseSpineTwistModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSSpringState.h"
#include "types/hkBool.h"
#include "types/hkQuaternionf.h"
#include "types/hkVector4f.h"
#include "types/hkbModifier.h"

class hkStringPtr;
class hkbCharacter;
class hkbContext;
class hkbGeneratorOutput;

class BSReverseSpineTwistModifier : public hkbModifier
{
public:
    virtual ~BSReverseSpineTwistModifier();
    virtual void activate(const hkbContext &);
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
    virtual void modify(const hkbContext &, hkbGeneratorOutput &);

    hkBool m_isAdditive;   // 0x58
    short m_COMIndex;   // 0x5a
    short m_Bone0Index;   // 0x5c
    hkVector4f m_Bone0Translate;   // 0x60
    hkQuaternionf m_Bone0Rotate;   // 0x70
    short m_Bone1Index;   // 0x80
    hkVector4f m_Bone1Translate;   // 0x90
    hkQuaternionf m_Bone1Rotate;   // 0xa0
    short m_Bone2Index;   // 0xb0
    float m_RunSpeed;   // 0xb4
    float m_WalkSpeed;   // 0xb8
    float m_MaxZRotationRun;   // 0xbc
    float m_MaxZRotationWalk;   // 0xc0
    float m_MaxTurnDeltaRun;   // 0xc4
    float m_MaxTurnDeltaWalk;   // 0xc8
    float m_IN_Speed;   // 0xcc
    BSSpringState m_SpringZ;   // 0xd0
    __declspec(align(8)) uint8_t m_parentOfBone0ToCOMIndices[0x10];   // hkArray<short,hkContainerHeapAllocator>, 0xe8
};   // 0x100
