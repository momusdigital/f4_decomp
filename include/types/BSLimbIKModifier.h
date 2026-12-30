// BSLimbIKModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkbModifier.h"

class hkbContext;
class hkbGeneratorOutput;

class BSLimbIKModifier : public hkbModifier
{
public:
    virtual ~BSLimbIKModifier();
    virtual void modify(const hkbContext &, hkbGeneratorOutput &);

    float m_limitAngleDegrees;   // 0x58
    float m_currentAngle;   // 0x5c
    short m_startBoneIndex;   // 0x60
    short m_endBoneIndex;   // 0x62
    float m_gain;   // 0x64
    float m_boneRadius;   // 0x68
    float m_castOffset;   // 0x6c
    float m_timeStep;   // 0x70
    char *m_pSkeletonMemory;   // 0x78
};   // 0x80
