// hkbHoldFromBlendingTransitionEffect: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkQsTransformf.h"
#include "types/hkbBlendingTransitionEffect.h"

class hkQsTransformf;
class hkaSkeleton;
class hkbContext;
class hkbGeneratorOutput;

class hkbHoldFromBlendingTransitionEffect : public hkbBlendingTransitionEffect
{
public:
    virtual ~hkbHoldFromBlendingTransitionEffect();
    virtual void generate(const hkbContext &, const hkbGeneratorOutput **, hkbGeneratorOutput &, float) const;
    virtual void updateSync(const hkbContext &);

    hkQsTransformf *m_heldFromPose;   // 0x140
    int m_heldFromPoseSize;   // 0x148
    hkQsTransformf m_heldWorldFromModel;   // 0x150
    const hkaSkeleton *m_heldFromSkeleton;   // 0x180
};   // 0x190
