#pragma once
// The members of hkbDockingGenerator by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hkbDockingGenerator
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
    short m_dockingBone;   // 0x88
    char pad8a[0x26];
    signed char m_blendType_m_storage;   // 0xb0
    char padb1[0x1];
    unsigned short m_flags_m_storage;   // 0xb2
    char padb4[0x4];
    void *m_child_m_pntr;   // 0xb8
    int m_intervalStart;   // 0xc0
    int m_intervalEnd;   // 0xc4
    float m_localTime;   // 0xc8
    float m_previousLocalTime;   // 0xcc
    float m_intervalStartLocalTime;   // 0xd0
    float m_intervalEndLocalTime;   // 0xd4
    char padd8[0x8];
};
}
