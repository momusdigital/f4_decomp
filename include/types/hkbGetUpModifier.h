// hkbGetUpModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"
#include "types/hkVector4f.h"
#include "types/hkbModifier.h"

class hkReferencedObject;
class hkbContext;
class hkbGeneratorOutput;

class hkbGetUpModifier : public hkbModifier
{
public:
    virtual ~hkbGetUpModifier();
    virtual void activate(const hkbContext &);
    virtual void update(const hkbContext &, float);
    virtual void modify(const hkbContext &, hkbGeneratorOutput &);
    virtual hkReferencedObject *createInternalState();

    hkVector4f m_groundNormal;   // 0x60
    float m_duration;   // 0x70
    float m_alignWithGroundDuration;   // 0x74
    short m_rootBoneIndex;   // 0x78
    short m_otherBoneIndex;   // 0x7a
    short m_anotherBoneIndex;   // 0x7c
    float m_timeSinceBegin;   // 0x80
    float m_timeStep;   // 0x84
    hkBool m_initNextModify;   // 0x88
};   // 0x90
