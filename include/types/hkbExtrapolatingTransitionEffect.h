// hkbExtrapolatingTransitionEffect: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/hkbGeneratorPartitionInfo.h"
#include "types/hkBool.h"
#include "types/hkQsTransformf.h"
#include "types/hkbBlendingTransitionEffect.h"
#include "types/hkbGeneratorSyncInfo.h"

class hkReferencedObject;
class hkbBehaviorGraph;
class hkbContext;
class hkbGeneratorOutput;
class hkbGeneratorSyncInfo;

class hkbExtrapolatingTransitionEffect : public hkbBlendingTransitionEffect
{
public:
    virtual ~hkbExtrapolatingTransitionEffect();
    virtual void activate(const hkbContext &);
    virtual void generate(const hkbContext &, const hkbGeneratorOutput **, hkbGeneratorOutput &, float) const;
    virtual bool isSyncable(hkbBehaviorGraph &);
    virtual const hkbGeneratorSyncInfo &getFromGeneratorSyncInfo(hkbBehaviorGraph &);
    virtual void getInternalState(hkReferencedObject &) const;
    virtual void setInternalState(const hkReferencedObject &);

    hkbGeneratorSyncInfo m_fromGeneratorSyncInfo;   // 0x140
    hkbGeneratorPartitionInfo m_fromGeneratorPartitionInfo;   // 0x1e8
    hkQsTransformf m_worldFromModel;   // 0x210
    hkQsTransformf m_motion;   // 0x240
    __declspec(align(8)) uint8_t m_pose[0x10];   // hkArray<hkQsTransformf,hkContainerHeapAllocator>, 0x270
    __declspec(align(8)) uint8_t m_additivePose[0x10];   // hkArray<hkQsTransformf,hkContainerHeapAllocator>, 0x280
    __declspec(align(8)) uint8_t m_boneWeights[0x10];   // hkArray<float,hkContainerHeapAllocator>, 0x290
    float m_toGeneratorDuration;   // 0x2a0
    hkBool m_isFromGeneratorActive;   // 0x2a4
    hkBool m_gotPose;   // 0x2a5
    hkBool m_gotAdditivePose;   // 0x2a6
};   // 0x2b0
