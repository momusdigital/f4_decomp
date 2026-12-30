#pragma once
// The members of hkbHoldFromBlendingTransitionEffect by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hkbHoldFromBlendingTransitionEffect
{
    char pad00[0x8];
    unsigned int m_memSizeAndRefCount;   // 0x08
    char pad0c[0x4];
    void *m_variableBindingSet_m_pntr;   // 0x10
    void *m_cachedBindables_m_data;   // 0x18
    int m_cachedBindables_m_size;   // 0x20
    int m_cachedBindables_m_capacityAndFlags;   // 0x24
    char m_areBindablesCached_m_bool;   // 0x28
    char m_hasEnableChanged_m_bool;   // 0x29
    char pad2a[0x6];
    unsigned __int64 m_userData;   // 0x30
    void *m_name_m_stringAndFlag;   // 0x38
    unsigned short m_id;   // 0x40
    signed char m_cloneState_m_storage;   // 0x42
    unsigned char m_type_m_storage;   // 0x43
    char pad44[0x4];
    void *m_nodeInfo;   // 0x48
    char pad50[0x24];
    short m_partitionInfo_m_numBones;   // 0x74
    short m_partitionInfo_m_numMaxPartitions;   // 0x76
    void *m_syncInfo;   // 0x78
    char pad80[0x8];
    signed char m_selfTransitionMode_m_storage;   // 0x88
    signed char m_eventMode_m_storage;   // 0x89
    signed char m_defaultEventMode_m_storage;   // 0x8a
    char pad8b[0x5];
    void *m_patchedBindingInfo_m_pntr;   // 0x90
    void *m_fromGenerator;   // 0x98
    void *m_toGenerator;   // 0xa0
    float m_duration;   // 0xa8
    float m_toGeneratorStartTimeFraction;   // 0xac
    unsigned short m_flags_m_storage;   // 0xb0
    signed char m_endMode_m_storage;   // 0xb2
    signed char m_blendCurve_m_storage;   // 0xb3
    short m_alignmentBone;   // 0xb4
    char padb6[0x6a];
    void *m_characterPoseAtBeginningOfTransition_m_data;   // 0x120
    int m_characterPoseAtBeginningOfTransition_m_size;   // 0x128
    int m_characterPoseAtBeginningOfTransition_m_capacityAndFlags;   // 0x12c
    float m_timeRemaining;   // 0x130
    float m_timeInTransition;   // 0x134
    signed char m_toGeneratorSelfTranstitionMode_m_storage;   // 0x138
    char m_initializeCharacterPose_m_bool;   // 0x139
    char m_alignThisFrame_m_bool;   // 0x13a
    char m_alignmentFinished_m_bool;   // 0x13b
    char pad13c[0x4];
    void *m_heldFromPose;   // 0x140
    int m_heldFromPoseSize;   // 0x148
    char pad14c[0x34];
    void *m_heldFromSkeleton;   // 0x180
    char pad188[0x8];
};
}
