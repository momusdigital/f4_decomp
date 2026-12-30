// hkbComputeWorldFromModelModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkbModifier.h"

class hkbBehaviorGraph;
class hkbContext;
class hkbGeneratorOutput;
class hkbNode;

class hkbComputeWorldFromModelModifier : public hkbModifier
{
public:
    virtual ~hkbComputeWorldFromModelModifier();
    virtual hkbNode *cloneNode(hkbBehaviorGraph &) const;
    virtual void modify(const hkbContext &, hkbGeneratorOutput &);

    short m_poseMatchingRootBoneIndex;   // 0x58
    short m_poseMatchingOtherBoneIndex;   // 0x5a
    short m_poseMatchingAnotherBoneIndex;   // 0x5c
};   // 0x60
