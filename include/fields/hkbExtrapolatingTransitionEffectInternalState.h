#pragma once
// The members of hkbExtrapolatingTransitionEffectInternalState by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hkbExtrapolatingTransitionEffectInternalState
{
    char pad00[0x8];
    unsigned int m_memSizeAndRefCount;   // 0x08
    char pad0c[0x84];
    float m_fromGeneratorSyncInfo_m_duration;   // 0x90
    float m_fromGeneratorSyncInfo_m_localTime;   // 0x94
    float m_fromGeneratorSyncInfo_m_playbackSpeed;   // 0x98
    signed char m_fromGeneratorSyncInfo_m_numSyncPoints;   // 0x9c
    char m_fromGeneratorSyncInfo_m_isCyclic_m_bool;   // 0x9d
    char m_fromGeneratorSyncInfo_m_isMirrored_m_bool;   // 0x9e
    char m_fromGeneratorSyncInfo_m_isAdditive_m_bool;   // 0x9f
    char pada0[0x10];
    float m_fromGeneratorSyncInfo_m_activeInterval_m_fraction;   // 0xb0
    float m_fromGeneratorSyncInfo_m_nativePlaybackSpeed;   // 0xb4
    char padb8[0x24];
    short m_fromGeneratorPartitionInfo_m_numBones;   // 0xdc
    short m_fromGeneratorPartitionInfo_m_numMaxPartitions;   // 0xde
    char pade0[0x60];
    void *m_pose_m_data;   // 0x140
    int m_pose_m_size;   // 0x148
    int m_pose_m_capacityAndFlags;   // 0x14c
    void *m_additivePose_m_data;   // 0x150
    int m_additivePose_m_size;   // 0x158
    int m_additivePose_m_capacityAndFlags;   // 0x15c
    void *m_boneWeights_m_data;   // 0x160
    int m_boneWeights_m_size;   // 0x168
    int m_boneWeights_m_capacityAndFlags;   // 0x16c
    float m_toGeneratorDuration;   // 0x170
    char m_isFromGeneratorActive_m_bool;   // 0x174
    char m_gotPose_m_bool;   // 0x175
    char m_gotAdditivePose_m_bool;   // 0x176
    char pad177[0x9];
};
}
