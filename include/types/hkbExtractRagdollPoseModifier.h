// hkbExtractRagdollPoseModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"
#include "types/hkbModifier.h"

class hkStringPtr;
class hkbCharacter;
class hkbContext;
class hkbGeneratorOutput;

class hkbExtractRagdollPoseModifier : public hkbModifier
{
public:
    virtual ~hkbExtractRagdollPoseModifier();
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
    virtual void modify(const hkbContext &, hkbGeneratorOutput &);

    short m_poseMatchingBone0;   // 0x58
    short m_poseMatchingBone1;   // 0x5a
    short m_poseMatchingBone2;   // 0x5c
    hkBool m_enableComputeWorldFromModel;   // 0x5e
};   // 0x60
