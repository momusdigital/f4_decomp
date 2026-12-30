// Functions of Havok/behavior/behavior/classes/reflections/hkbExtrapolatingTransitionEffectInternalStateReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141de3950  Havok/behavior/behavior/transitioneffect/blending/extrapolating/hkbExtrapolatingTransitionEffectInternalState.h:34
namespace ns_hkbExtrapolatingTransitionEffectInternalState_ctor_hkFinishLoadedObjectFlag {
// src: PC_PDB_2019 0x141de3950 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)


class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    uint8_t pad08[0x8];
};

class hkbGeneratorSyncInfo
{
public:
    hkbGeneratorSyncInfo(hkFinishLoadedObjectFlag);
    ~hkbGeneratorSyncInfo();

    uint8_t data[0xa8];
};

class hkbExtrapolatingTransitionEffectInternalState : public hkReferencedObject
{
public:
    hkbExtrapolatingTransitionEffectInternalState(hkFinishLoadedObjectFlag);

    hkbGeneratorSyncInfo m_fromGeneratorSyncInfo;   // 10
    uint8_t m_fromGeneratorPartitionInfo[0x28];   // B8 hkbGeneratorPartitionInfo
    uint8_t m_worldFromModel[0x30];   // E0 hkQsTransformf
    uint8_t m_motion[0x30];   // 110 hkQsTransformf
    uint8_t m_pose[0x10];   // 140 hkArray<hkQsTransformf,hkContainerHeapAllocator>
    uint8_t m_additivePose[0x10];   // 150 hkArray<hkQsTransformf,hkContainerHeapAllocator>
    uint8_t m_boneWeights[0x10];   // 160 hkArray<float,hkContainerHeapAllocator>
    float m_toGeneratorDuration;   // 170
    uint8_t m_isFromGeneratorActive[0x1];   // 174 hkBool
    uint8_t m_gotPose[0x1];   // 175 hkBool
    uint8_t m_gotAdditivePose[0xa];   // 176 hkBool
};

hkbExtrapolatingTransitionEffectInternalState::hkbExtrapolatingTransitionEffectInternalState(hkFinishLoadedObjectFlag flag)
    : m_fromGeneratorSyncInfo(flag)
{
}
}   // namespace ns_hkbExtrapolatingTransitionEffectInternalState_ctor_hkFinishLoadedObjectFlag
