// hkbExtrapolatingTransitionEffectInternalState: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "shared/hkbGeneratorPartitionInfo.h"
#include "types/hkBool.h"
#include "types/hkQsTransformf.h"
#include "types/hkbGeneratorSyncInfo.h"

class hkbExtrapolatingTransitionEffectInternalState : public hkReferencedObject
{
public:
    virtual ~hkbExtrapolatingTransitionEffectInternalState();

    hkbGeneratorSyncInfo m_fromGeneratorSyncInfo;   // 0x10
    hkbGeneratorPartitionInfo m_fromGeneratorPartitionInfo;   // 0xb8
    hkQsTransformf m_worldFromModel;   // 0xe0
    hkQsTransformf m_motion;   // 0x110
    __declspec(align(8)) uint8_t m_pose[0x10];   // hkArray<hkQsTransformf,hkContainerHeapAllocator>, 0x140
    __declspec(align(8)) uint8_t m_additivePose[0x10];   // hkArray<hkQsTransformf,hkContainerHeapAllocator>, 0x150
    __declspec(align(8)) uint8_t m_boneWeights[0x10];   // hkArray<float,hkContainerHeapAllocator>, 0x160
    float m_toGeneratorDuration;   // 0x170
    hkBool m_isFromGeneratorActive;   // 0x174
    hkBool m_gotPose;   // 0x175
    hkBool m_gotAdditivePose;   // 0x176
};   // 0x180
