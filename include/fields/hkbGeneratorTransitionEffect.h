#pragma once
// The members of hkbGeneratorTransitionEffect by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hkbGeneratorTransitionEffect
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
    void *m_transitionGenerator_m_pntr;   // 0xa8
    float m_blendInDuration;   // 0xb0
    float m_blendOutDuration;   // 0xb4
    char m_syncToGeneratorStartTime_m_bool;   // 0xb8
    char padb9[0x3];
    float m_timeInTransition;   // 0xbc
    float m_duration;   // 0xc0
    float m_effectiveBlendInDuration;   // 0xc4
    float m_effectiveBlendOutDuration;   // 0xc8
    signed char m_toGeneratorState_m_storage;   // 0xcc
    char m_echoTransitionGenerator_m_bool;   // 0xcd
    signed char m_toGeneratorSelfTransitionMode_m_storage;   // 0xce
    char m_justActivated_m_bool;   // 0xcf
    char m_updateActiveNodes_m_bool;   // 0xd0
    signed char m_stage_m_storage;   // 0xd1
    char padd2[0x6];
};
}
