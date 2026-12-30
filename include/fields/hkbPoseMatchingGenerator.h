#pragma once
// The members of hkbPoseMatchingGenerator by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hkbPoseMatchingGenerator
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
    float m_referencePoseWeightThreshold;   // 0x88
    float m_blendParameter;   // 0x8c
    float m_minCyclicBlendParameter;   // 0x90
    float m_maxCyclicBlendParameter;   // 0x94
    short m_indexOfSyncMasterChild;   // 0x98
    short m_flags;   // 0x9a
    char m_subtractLastChild_m_bool;   // 0x9c
    char pad9d[0x3];
    void *m_children_m_data;   // 0xa0
    int m_children_m_size;   // 0xa8
    int m_children_m_capacityAndFlags;   // 0xac
    void *m_childrenInternalStates_m_data;   // 0xb0
    int m_childrenInternalStates_m_size;   // 0xb8
    int m_childrenInternalStates_m_capacityAndFlags;   // 0xbc
    void *m_sortedChildren_m_data;   // 0xc0
    int m_sortedChildren_m_size;   // 0xc8
    int m_sortedChildren_m_capacityAndFlags;   // 0xcc
    float m_endIntervalWeight;   // 0xd0
    int m_numActiveChildren;   // 0xd4
    short m_beginIntervalIndex;   // 0xd8
    short m_endIntervalIndex;   // 0xda
    char m_initSync_m_bool;   // 0xdc
    char m_doSubtractiveBlend_m_bool;   // 0xdd
    char padde[0x12];
    float m_blendSpeed;   // 0xf0
    float m_minSpeedToSwitch;   // 0xf4
    float m_minSwitchTimeNoError;   // 0xf8
    float m_minSwitchTimeFullError;   // 0xfc
    int m_startPlayingEventId;   // 0x100
    int m_startMatchingEventId;   // 0x104
    short m_rootBoneIndex;   // 0x108
    short m_otherBoneIndex;   // 0x10a
    short m_anotherBoneIndex;   // 0x10c
    short m_pelvisIndex;   // 0x10e
    signed char m_mode_m_storage;   // 0x110
    char pad111[0x3];
    int m_currentMatch;   // 0x114
    int m_bestMatch;   // 0x118
    float m_timeSinceBetterMatch;   // 0x11c
    float m_error;   // 0x120
    char m_resetCurrentMatchLocalTime_m_bool;   // 0x124
    char pad125[0x3];
    void *m_poseMatchingUtility;   // 0x128
};
}
